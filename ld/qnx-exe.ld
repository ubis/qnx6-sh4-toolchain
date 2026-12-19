/* SPDX-License-Identifier: MIT */
/* QNX 6.3 SH4 executable, loaded at 0x08040000 (see common.ld). */
OUTPUT_FORMAT("elf32-shl")
OUTPUT_ARCH(sh)
ENTRY(_start)
PHDRS
{
  headers PT_PHDR PHDRS;
  interp PT_INTERP;
  text PT_LOAD FILEHDR PHDRS;
  data PT_LOAD;
  dynamic PT_DYNAMIC;
}
SECTIONS
{
  . = 0x08040000 + SIZEOF_HEADERS;
  .interp         : { *(.interp) } :text :interp
  INCLUDE common.ld
}
