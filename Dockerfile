# syntax=docker/dockerfile:1.7
# SPDX-License-Identifier: MIT
# binutils and GCC for sh-unknown-nto-qnx6.3.0, with this repository's sysroot, in /opt/qnx6-sh4.

ARG BINUTILS_VERSION=2.42
ARG BINUTILS_SHA256=f6e4d41fd5fc778b06b7891457b3620da5ecea1006c6a4a41ae998109f85a800
ARG GCC_VERSION=13.5.0
ARG GCC_SHA256=ec3df0015ed01411f91f9a9cd5b4da3070eb1222b02fadf4133c30c090399855

FROM debian:trixie-slim AS build
ARG BINUTILS_VERSION BINUTILS_SHA256 GCC_VERSION GCC_SHA256 JOBS=8
ARG TARGET=sh-unknown-nto-qnx6.3.0 PREFIX=/opt/qnx6-sh4
ENV PATH=/opt/qnx6-sh4/bin:$PATH

RUN apt-get update \
	&& DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
		build-essential libgmp-dev libmpfr-dev libmpc-dev xz-utils \
	&& rm -rf /var/lib/apt/lists/*

ADD --checksum=sha256:${BINUTILS_SHA256} \
	https://sourceware.org/pub/binutils/releases/binutils-${BINUTILS_VERSION}.tar.xz /src/
RUN cd /src \
	&& tar xf binutils-$BINUTILS_VERSION.tar.xz \
	&& mkdir build-binutils \
	&& cd build-binutils \
	&& ../binutils-$BINUTILS_VERSION/configure --target=$TARGET --prefix=$PREFIX \
		--with-sysroot=$PREFIX/sysroot --disable-nls --disable-werror --disable-gdb \
		--disable-gdbserver --disable-sim --disable-gprofng --disable-readline \
		--disable-libdecnumber --with-pkgversion=qnx6-sh4-toolchain \
		--with-bugurl=https://github.com/ubis/qnx6-sh4-toolchain/issues \
	&& make -j$JOBS MAKEINFO=true \
	&& make install-strip MAKEINFO=true \
	&& mkdir -p $PREFIX/share/doc/binutils \
	&& cp ../binutils-$BINUTILS_VERSION/COPYING* $PREFIX/share/doc/binutils/ \
	&& rm -rf /src/binutils-$BINUTILS_VERSION /src/build-binutils

ADD --checksum=sha256:${GCC_SHA256} \
	https://sourceware.org/pub/gcc/releases/gcc-${GCC_VERSION}/gcc-${GCC_VERSION}.tar.xz /src/
COPY gcc/patches /src/patches
RUN cd /src \
	&& tar xf gcc-$GCC_VERSION.tar.xz \
	&& for p in patches/*.patch; do patch -d gcc-$GCC_VERSION -p1 < "$p"; done

# libgcc and GCC's limits.h are built against the sysroot's headers
COPY include $PREFIX/sysroot/usr/include
RUN mkdir /src/build-gcc \
	&& cd /src/build-gcc \
	&& ../gcc-$GCC_VERSION/configure --target=$TARGET --prefix=$PREFIX \
		--with-sysroot=$PREFIX/sysroot --with-native-system-header-dir=/usr/include \
		--enable-languages=c,c++ --with-cpu=m4 --disable-multilib --disable-shared \
		--enable-sjlj-exceptions --enable-threads=posix --disable-tls --disable-__cxa_atexit \
		--disable-nls --disable-bootstrap --disable-libssp --disable-libquadmath \
		--disable-libgomp --disable-libatomic --disable-libsanitizer --disable-libstdcxx \
		--disable-libvtv --with-pkgversion=qnx6-sh4-toolchain \
		--with-bugurl=https://github.com/ubis/qnx6-sh4-toolchain/issues \
	&& make -j$JOBS all-gcc all-target-libgcc \
	&& make install-strip-gcc install-target-libgcc \
	&& mkdir -p $PREFIX/share/doc/gcc \
	&& cp ../gcc-$GCC_VERSION/COPYING* $PREFIX/share/doc/gcc/

FROM debian:trixie-slim
LABEL org.opencontainers.image.source=https://github.com/ubis/qnx6-sh4-toolchain \
	org.opencontainers.image.licenses="GPL-3.0-or-later AND GPL-3.0-or-later WITH GCC-exception-3.1 AND MIT AND 0BSD AND FSFAP"
# qemu-user and libc6-sh4-cross run make check; git and ca-certificates let CI jobs that run in the
# image check out their repository with submodules
RUN apt-get update \
	&& DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
		libgmp10 libmpfr6 libmpc3 make python3 qemu-user libc6-sh4-cross git ca-certificates \
	&& rm -rf /var/lib/apt/lists/*
ENV PATH=/opt/qnx6-sh4/bin:$PATH
COPY --from=build /opt/qnx6-sh4 /opt/qnx6-sh4
COPY . /src/qnx6-sh4-toolchain
RUN make -C /src/qnx6-sh4-toolchain install \
	&& rm -rf /src
