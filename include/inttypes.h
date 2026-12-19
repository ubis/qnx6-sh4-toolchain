/* SPDX-License-Identifier: 0BSD */
#ifndef _INTTYPES_H_INCLUDED
#define _INTTYPES_H_INCLUDED

#include <stdint.h>
#include <_qnx.h>

#define PRId8   "d"
#define PRId16  "d"
#define PRId32  "d"
#define PRId64  "lld"
#define PRIi8   "i"
#define PRIi16  "i"
#define PRIi32  "i"
#define PRIi64  "lli"
#define PRIu8   "u"
#define PRIu16  "u"
#define PRIu32  "u"
#define PRIu64  "llu"
#define PRIx8   "x"
#define PRIx16  "x"
#define PRIx32  "x"
#define PRIx64  "llx"
#define PRIX8   "X"
#define PRIX16  "X"
#define PRIX32  "X"
#define PRIX64  "llX"
#define PRIo32  "o"
#define PRIo64  "llo"
#define PRIdMAX "lld"
#define PRIuMAX "llu"
#define PRIxMAX "llx"
#define PRIdPTR "d"
#define PRIuPTR "u"
#define PRIxPTR "x"
#define SCNd32  "d"
#define SCNu32  "u"
#define SCNx32  "x"
#define SCNd64  "lld"
#define SCNu64  "llu"
#define SCNx64  "llx"

__QNX_BEGIN_DECLS
intmax_t  strtoimax(const char *__QNX_RESTRICT s, char **__QNX_RESTRICT end,
                    int base);
uintmax_t strtoumax(const char *__QNX_RESTRICT s, char **__QNX_RESTRICT end,
                    int base);
__QNX_END_DECLS

#endif /* _INTTYPES_H_INCLUDED */
