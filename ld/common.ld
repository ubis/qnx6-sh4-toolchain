/* SPDX-License-Identifier: FSFAP */
/* Sections shared by qnx-exe.ld and qnx-so.ld (INCLUDEd after the headers).
   Based on GNU ld 2.42's default shlelf_nto script:
   Copyright (C) 2014-2024 Free Software Foundation, Inc.
   Copying and distribution of this script, with or without modification,
   are permitted in any medium without royalty provided the copyright
   notice and this notice are preserved.

   For ldqnx.so.2: named segments (no PT_GNU_STACK/RELRO) and no DT_INIT_ARRAY (crt/ runs the tables). */
  .hash           : { *(.hash) } :text
  .dynsym         : { *(.dynsym) }
  .dynstr         : { *(.dynstr) }
  .rela.dyn       :
    {
      *(.rela.init) *(.rela.text .rela.text.*) *(.rela.fini)
      *(.rela.rodata .rela.rodata.*) *(.rela.data.rel.ro .rela.data.rel.ro.*)
      *(.rela.data .rela.data.*) *(.rela.sh4qnx_ctors) *(.rela.sh4qnx_dtors)
      *(.rela.init_array .rela.init_array.*) *(.rela.fini_array .rela.fini_array.*)
      *(.rela.ctors .rela.ctors.*) *(.rela.dtors .rela.dtors.*)
      *(.rela.got) *(.rela.bss .rela.bss.*)
    }
  .rela.plt       : { *(.rela.plt) }
  .init           : { KEEP (*(SORT_NONE(.init))) }
  .plt            : { *(.plt) }
  .text           :
  {
    *(.text.unlikely .text.*_unlikely .text.unlikely.*)
    *(.text.exit .text.exit.*)
    *(.text.startup .text.startup.*)
    *(.text.hot .text.hot.*)
    *(.text .stub .text.*)
  }
  .fini           : { KEEP (*(SORT_NONE(.fini))) }
  PROVIDE (etext = .);
  .rodata         : { *(.rodata .rodata.* .gnu.linkonce.r.*) }
  .eh_frame       : { KEEP (*(.eh_frame)) *(.eh_frame.*) }
  .gcc_except_table : { *(.gcc_except_table .gcc_except_table.*) }
  . = ALIGN(CONSTANT (MAXPAGESIZE)) + (. & (CONSTANT (MAXPAGESIZE) - 1));
  .sh4qnx_ctors      :
  {
    PROVIDE_HIDDEN (__sh4qnx_ctors_start = .);
    KEEP (*(SORT_BY_INIT_PRIORITY(.init_array.*) SORT_BY_INIT_PRIORITY(.ctors.*)))
    KEEP (*(.init_array .ctors))
    PROVIDE_HIDDEN (__sh4qnx_ctors_end = .);
  } :data
  .sh4qnx_dtors      :
  {
    PROVIDE_HIDDEN (__sh4qnx_dtors_start = .);
    KEEP (*(SORT_BY_INIT_PRIORITY(.fini_array.*) SORT_BY_INIT_PRIORITY(.dtors.*)))
    KEEP (*(.fini_array .dtors))
    PROVIDE_HIDDEN (__sh4qnx_dtors_end = .);
  }
  .data.rel.ro    : { *(.data.rel.ro.local* .gnu.linkonce.d.rel.ro.local.*) *(.data.rel.ro .data.rel.ro.*) }
  .data           : { *(.data .data.* .gnu.linkonce.d.*) }
  .dynamic        : { *(.dynamic) } :data :dynamic
  .got            : { *(.got.plt) *(.got) } :data
  _edata = .; PROVIDE (edata = .);
  __bss_start = .;
  .bss            :
  {
    *(.dynbss) *(.bss .bss.* .gnu.linkonce.b.*) *(COMMON)
    . = ALIGN(. != 0 ? 32 / 8 : 1);
  }
  . = ALIGN(32 / 8);
  _end = .; PROVIDE (end = .);
  .comment 0      : { *(.comment) }
  .debug_info 0   : { *(.debug_info .gnu.linkonce.wi.*) }
  .debug_abbrev 0 : { *(.debug_abbrev) }
  .debug_line 0   : { *(.debug_line .debug_line.* .debug_line_end) }
  .debug_str 0    : { *(.debug_str) }
  .debug_aranges 0 : { *(.debug_aranges) }
  .debug_ranges 0 : { *(.debug_ranges) }
  .debug_frame 0  : { *(.debug_frame) }
  .debug_loc 0    : { *(.debug_loc) }
  .debug_line_str 0 : { *(.debug_line_str) }
  .debug_loclists 0 : { *(.debug_loclists) }
  .debug_rnglists 0 : { *(.debug_rnglists) }
  /DISCARD/ : { *(.note.GNU-stack) *(.gnu_debuglink) *(.gnu.lto_*) *(.note.gnu.build-id) }
