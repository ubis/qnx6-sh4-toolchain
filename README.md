# qnx6-sh4-toolchain

A GCC cross toolchain for QNX 6.3 on SH-4 (little-endian), as a Docker image: GNU binutils 2.42 and
GCC 13.5.0 for `sh-unknown-nto-qnx6.3.0`, with a sysroot of headers, startup code, linker scripts and
link stubs of the target's libraries.

## Use

```sh
docker run --rm -u "$(id -u):$(id -g)" -v "$PWD":/src -w /src ghcr.io/ubis/qnx6-sh4-toolchain:latest \
	qnx6-sh4-gcc -O2 -o hello hello.c
```

The tools are `sh-unknown-nto-qnx6.3.0-*`, also named `qnx6-sh4-*` (`qnx6-sh4-gcc`, `qnx6-sh4-g++`,
...), in `/opt/qnx6-sh4/bin`. Link through `gcc` or `g++`, which add the startup code, the linker script
and libc; `g++` links QNX's C++ runtime, `libecpp-ne`. Other libraries: `-lm`, `-lsocket`, `-lasound`,
`-lusbdi`, `-lgf`. There are no C++ standard library headers (`<new>`, `<iostream>`, ...): C++ is
tested without exceptions and RTTI.

## Build and test

```sh
make                # build the image, qnx6-sh4-toolchain, then run make check in it:
                    # test programs in qemu-sh4, and the headers against abi/
```

## Licence

`crt/` and `include/` are 0BSD (`LICENSE.0BSD`). The rest is MIT (`LICENSE`), except `gcc/patches/`,
GPL-3.0-or-later like GCC, and `ld/common.ld`, which derives from GNU ld's default script and keeps
its FSF notice. The headers are written from scratch.

The image's binutils and GCC are GPL; their licences are in `/opt/qnx6-sh4/share/doc`, and their
source is the git tag the image was built from with the tarballs its Dockerfile pins.

Not affiliated with or endorsed by BlackBerry or QNX.
