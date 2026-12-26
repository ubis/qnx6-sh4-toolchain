# SPDX-License-Identifier: MIT
#
#   make                 build the Docker image qnx6-sh4-toolchain and run make check in it
#   make image           build the image only
#   make image-check     run make check in the image
#
# In the image, or with the cross compiler on PATH:
#   make sysroot         the sysroot in build/sysroot
#   make headers         install the headers in /opt/qnx6-sh4/sysroot/usr/include
#   make check           run the tests and the ABI checks
#   make install         install the sysroot, tools and export lists in /opt/qnx6-sh4
#   make clean           remove build/
#   make help            this list

TARGET ?= sh-unknown-nto-qnx6.3.0
PREFIX ?= /opt/qnx6-sh4
IMAGE ?= qnx6-sh4-toolchain
PYTHON ?= python3

OBJ := build
SYSROOT := $(OBJ)/sysroot
LIB := $(SYSROOT)/usr/lib
CC = $(TARGET)-gcc --sysroot=$(abspath $(SYSROOT))
LD = $(TARGET)-ld -m shlelf_nto --no-warn-execstack
HEADERS := $(shell find include -name '*.h')
STUBS := $(patsubst abi/%.syms,$(LIB)/%,$(wildcard abi/*.syms))
SCRIPTS := $(patsubst ld/%,$(LIB)/%,$(wildcard ld/*.ld))

all: image
	$(MAKE) image-check

image:
	docker build -t $(IMAGE) .

sysroot: $(SYSROOT)/usr/include $(SCRIPTS) $(LIB)/crt-start.o $(LIB)/crt-so.o $(LIB)/libqnxcompat.a \
	$(STUBS) $(LIB)/.links

$(SYSROOT)/usr/include:
	mkdir -p $(SYSROOT)/usr
	ln -s ../../../include $@

headers:
	mkdir -p $(PREFIX)/sysroot/usr/include
	cp -R include/. $(PREFIX)/sysroot/usr/include/

$(LIB)/%.ld: ld/%.ld
	@mkdir -p $(LIB)
	cp $< $@

$(LIB)/crt-start.o: crt/start.S crt/start.c crt/ctors.h $(HEADERS) | $(SYSROOT)/usr/include
	@mkdir -p $(OBJ) $(LIB)
	$(CC) -O2 -c crt/start.S -o $(OBJ)/start-s.o
	$(CC) -O2 -Wall -Wextra -Werror -c crt/start.c -o $(OBJ)/start-c.o
	$(LD) -r -o $@ $(OBJ)/start-s.o $(OBJ)/start-c.o

$(LIB)/crt-so.o: crt/so.c crt/ctors.h $(HEADERS) | $(SYSROOT)/usr/include
	@mkdir -p $(LIB)
	$(CC) -O2 -fPIC -Wall -Wextra -Werror -c crt/so.c -o $@

$(LIB)/libqnxcompat.a: $(OBJ)/compat.o $(OBJ)/popen.o
	@mkdir -p $(LIB)
	$(TARGET)-ar rcs $@ $^

$(OBJ)/%.o: crt/%.c $(HEADERS) | $(SYSROOT)/usr/include
	@mkdir -p $(OBJ)
	$(CC) -O2 -fPIC -fno-builtin -Wall -Wextra -Werror -c $< -o $@

# libgcc's helpers are linked statically, never imported (tools/mkstub.py)
$(OBJ)/libgcc.names:
	@mkdir -p $(OBJ)
	$(TARGET)-nm -g --defined-only --quiet $$($(TARGET)-gcc -print-libgcc-file-name) > $@.nm
	awk 'NF == 3 { print $$3 }' $@.nm | sort -u > $@

$(LIB)/%: abi/%.syms $(OBJ)/libgcc.names tools/mkstub.py | $(SYSROOT)/usr/include
	@mkdir -p $(LIB)
	$(PYTHON) tools/mkstub.py $< --skip $(OBJ)/libgcc.names > $(OBJ)/$*.s
	$(CC) -c -o $(OBJ)/$*.o $(OBJ)/$*.s
	$(LD) -shared --hash-style=sysv -soname $* -o $@ $(OBJ)/$*.o

# -lc, -lm, ...: lib<name>.so next to lib<name>.so.N
$(LIB)/.links: $(STUBS)
	cd $(LIB) && for f in *.so.*; do ln -sf $$f $${f%%.so.*}.so; done
	touch $@

check: sysroot
	TARGET=$(TARGET) SYSROOT=$(abspath $(SYSROOT)) OUT=$(abspath $(OBJ))/test sh test/run.sh
	TARGET=$(TARGET) SYSROOT=$(abspath $(SYSROOT)) $(PYTHON) tools/check_abi.py

install: sysroot headers
	mkdir -p $(PREFIX)/sysroot/usr/lib $(PREFIX)/bin
	cp -R $(LIB)/. $(PREFIX)/sysroot/usr/lib/
	cp -R tools abi $(PREFIX)/
	mkdir -p $(PREFIX)/share/doc/qnx6-sh4-toolchain
	cp -R LICENSE LICENSE.0BSD gcc/patches $(PREFIX)/share/doc/qnx6-sh4-toolchain/
	cd $(PREFIX)/bin && for t in $(TARGET)-*; do ln -sf $$t qnx6-sh4-$${t#$(TARGET)-}; done

image-check:
	docker run --rm --network none -u $$(id -u):$$(id -g) -v "$(CURDIR)":/src -w /src $(IMAGE) make check

clean:
	rm -rf $(OBJ)

help:
	@sed -n '/^#   make /,/^$$/s/^# *//p' $(firstword $(MAKEFILE_LIST))

.PHONY: all image image-check sysroot headers check install clean help
