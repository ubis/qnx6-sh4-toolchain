/* SPDX-License-Identifier: 0BSD */
#ifndef _FTW_H_INCLUDED
#define _FTW_H_INCLUDED

#include <sys/stat.h>
#include <_qnx.h>

#define FTW_F   0
#define FTW_D   1
#define FTW_DNR 2
#define FTW_DP  3
#define FTW_NS  4
#define FTW_SL  5
#define FTW_SLN 6

#define FTW_CHDIR 0x01
#define FTW_DEPTH 0x02
#define FTW_MOUNT 0x04
#define FTW_PHYS  0x08

struct FTW {
	int base;
	int level;
	int __rsvd;
};

__QNX_BEGIN_DECLS
int ftw(const char *path, int (*fn)(const char *, const struct stat *, int),
        int         depth);
int nftw(const char *path,
         int (*fn)(const char *, const struct stat *, int, struct FTW *),
         int depth, int flags);
__QNX_END_DECLS

#endif /* _FTW_H_INCLUDED */
