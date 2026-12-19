/* SPDX-License-Identifier: MIT */
/* QNX 6.3 SH4 shared library (see common.ld). */
OUTPUT_FORMAT("elf32-shl")
OUTPUT_ARCH(sh)
PHDRS
{
  text PT_LOAD FILEHDR PHDRS;
  data PT_LOAD;
  dynamic PT_DYNAMIC;
}
SECTIONS
{
  . = SIZEOF_HEADERS;
  INCLUDE common.ld
}
