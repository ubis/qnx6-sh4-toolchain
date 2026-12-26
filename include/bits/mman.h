/* SPDX-License-Identifier: 0BSD */
#define PROT_NONE    0x0000
#define PROT_READ    0x0100
#define PROT_WRITE   0x0200
#define PROT_EXEC    0x0400
#define PROT_NOCACHE 0x0800

#define MAP_SHARED     0x00000001
#define MAP_PRIVATE    0x00000002
#define MAP_TYPE       0x0000000f
#define MAP_FIXED      0x00000010
#define MAP_ELF        0x00000020
#define MAP_NOSYNCFILE 0x00000040
#define MAP_LAZY       0x00000080
#define MAP_STACK      0x00001000
#define MAP_BELOW      0x00002000
#define MAP_NOINIT     0x00004000
#define MAP_PHYS       0x00010000
#define MAP_NOX64K     0x00020000
#define MAP_BELOW16M   0x00040000
#define MAP_ANON       0x00080000
#define MAP_SYSRAM     0x01000000

#define MS_ASYNC             1
#define MS_SYNC              2
#define MS_INVALIDATE        4
#define MS_INVALIDATE_ICACHE 0x01000000
