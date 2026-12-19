#!/bin/sh
# SPDX-License-Identifier: MIT
# Builds the test programs against $SYSROOT into $OUT, checks them and runs them in qemu-sh4.
set -eu

src=$(cd "$(dirname "$0")" && pwd)
top=$(dirname "$src")
glibc=/usr/sh4-linux-gnu/lib
cc="$TARGET-gcc --sysroot=$SYSROOT"
cxx="$TARGET-g++ --sysroot=$SYSROOT"
warn="-Wall -Wextra -Werror"

build() {
	$cc -O2 $warn -o "$OUT/hello" "$src/hello.c"
	$cc -O2 $warn -fPIC -shared -Wl,-z,defs -Wl,-soname,libtest.so -o "$OUT/libtest.so" "$src/lib.c"
	$cxx -O2 $warn -fPIC -shared -fno-exceptions -fno-rtti -Wl,-z,defs -Wl,-soname,libcxx.so \
		-o "$OUT/libcxx.so" "$src/cxx.cpp" -lecpp-ne
}

check_elf() {
	python3 "$top/tools/elfcheck.py" "$OUT/hello" "$OUT/libtest.so" "$OUT/libcxx.so"
}

# 32-bit division calls libgcc's FPU helpers, also at -Os
check_div() {
	for opt in -O2 -Os; do
		$cc $opt -S -o "$OUT/div.s" "$src/div.c"

		if ! grep -q '__sdivsi3_i4$' "$OUT/div.s" || ! grep -q '__udivsi3_i4$' "$OUT/div.s"; then
			echo "FAIL division helpers ($opt)"
			return 1
		fi

		echo "ok   division helpers ($opt)"
	done
}

# glibc's loader stands in for ldqnx.so.2; shim.c adds libc.so.2's QNX-only names
run_qemu() {
	mkdir -p "$OUT/shim"
	$cc -O2 -fPIC -c -o "$OUT/shim/shim.o" "$src/shim.c"
	$TARGET-ld -m shlelf_nto -z max-page-size=0x1000 -shared -soname libc.so.2 \
		-o "$OUT/shim/libc.so.2" "$OUT/shim/shim.o" "$glibc/libc.so.6"

	cd "$OUT"
	qemu-sh4 -cpu sh7751r "$glibc/ld-linux.so.2" --library-path "shim:$glibc" ./hello ./libtest.so
}

mkdir -p "$OUT"
build
check_elf
check_div
run_qemu
