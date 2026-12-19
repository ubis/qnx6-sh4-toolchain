/* SPDX-License-Identifier: 0BSD */
/* 168 bytes; the 32-bit counts each sit in an 8-byte slot */
#ifndef _SYS_STATVFS_H_INCLUDED
#define _SYS_STATVFS_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

typedef unsigned long fsblkcnt_t;
typedef unsigned long fsfilcnt_t;
typedef _Uint64t      fsblkcnt64_t;
typedef _Uint64t      fsfilcnt64_t;

struct statvfs {
	unsigned long f_bsize;
	unsigned long f_frsize;
	fsblkcnt_t    f_blocks;
	unsigned long __blocks_hi;
	fsblkcnt_t    f_bfree;
	unsigned long __bfree_hi;
	fsblkcnt_t    f_bavail;
	unsigned long __bavail_hi;
	fsfilcnt_t    f_files;
	unsigned long __files_hi;
	fsfilcnt_t    f_ffree;
	unsigned long __ffree_hi;
	fsfilcnt_t    f_favail;
	unsigned long __favail_hi;
	unsigned long f_fsid;
	char          f_basetype[16];
	unsigned long f_flag;
	unsigned long f_namemax;
	unsigned long __rsvd[21];
};

struct statvfs64 {
	unsigned long f_bsize;
	unsigned long f_frsize;
	fsblkcnt64_t  f_blocks;
	fsblkcnt64_t  f_bfree;
	fsblkcnt64_t  f_bavail;
	fsfilcnt64_t  f_files;
	fsfilcnt64_t  f_ffree;
	fsfilcnt64_t  f_favail;
	unsigned long f_fsid;
	char          f_basetype[16];
	unsigned long f_flag;
	unsigned long f_namemax;
	unsigned long __rsvd[21];
};

#define ST_RDONLY  0x01
#define ST_NOEXEC  0x02
#define ST_NOSUID  0x04
#define ST_NOCREAT 0x08
#define ST_OFF32   0x10
#define ST_NOATIME 0x20

__QNX_BEGIN_DECLS
int statvfs(const char *__QNX_RESTRICT path, struct statvfs *__QNX_RESTRICT s);
int fstatvfs(int fd, struct statvfs *s);
int statvfs64(const char *__QNX_RESTRICT       path,
              struct statvfs64 *__QNX_RESTRICT s);
int fstatvfs64(int fd, struct statvfs64 *s);
__QNX_END_DECLS

#endif /* _SYS_STATVFS_H_INCLUDED */
