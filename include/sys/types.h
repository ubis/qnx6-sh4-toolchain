/* SPDX-License-Identifier: 0BSD */
#ifndef _SYS_TYPES_H_INCLUDED
#define _SYS_TYPES_H_INCLUDED

#include <stddef.h>
#include <_qnx.h>
#include <bits/alltypes.h>

typedef char          *caddr_t;
typedef unsigned char  u_char;
typedef unsigned short u_short;
typedef unsigned int   u_int;
typedef unsigned long  u_long;
typedef unsigned char  uchar_t;
typedef unsigned short ushort_t;
typedef unsigned int   uint_t;
typedef unsigned long  ulong_t;
typedef _Uint8t        _uint8;
typedef _Int8t _int8;
typedef _Uint16t _uint16;
typedef _Int16t _int16;
typedef _Uint32t _uint32;
typedef _Int32t _int32;
typedef _Uint64t _uint64;
typedef _Int64t _int64;

struct timespec {
	time_t tv_sec;
	long   tv_nsec;
};

#endif /* _SYS_TYPES_H_INCLUDED */
