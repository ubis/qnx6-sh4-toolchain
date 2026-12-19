/* SPDX-License-Identifier: 0BSD */
#ifndef _SYS_STAT_H_INCLUDED
#define _SYS_STAT_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

#include <bits/stat.h>

#define S_IFMT      0170000
#define S_IFIFO     0010000
#define S_IFCHR     0020000
#define S_IFDIR     0040000
#define S_IFNAM     0050000
#define S_IFBLK     0060000
#define S_IFREG     0100000
#define S_IFLNK     0120000
#define S_IFSOCK    0140000
#define S_ISUID     0004000
#define S_ISGID     0002000
#define S_ISVTX     0001000
#define S_IRWXU     0000700
#define S_IRUSR     0000400
#define S_IWUSR     0000200
#define S_IXUSR     0000100
#define S_IRWXG     0000070
#define S_IRGRP     0000040
#define S_IWGRP     0000020
#define S_IXGRP     0000010
#define S_IRWXO     0000007
#define S_IROTH     0000004
#define S_IWOTH     0000002
#define S_IXOTH     0000001
#define S_ISREG(m)  (((m) & S_IFMT) == S_IFREG)
#define S_ISDIR(m)  (((m) & S_IFMT) == S_IFDIR)
#define S_ISCHR(m)  (((m) & S_IFMT) == S_IFCHR)
#define S_ISBLK(m)  (((m) & S_IFMT) == S_IFBLK)
#define S_ISFIFO(m) (((m) & S_IFMT) == S_IFIFO)
#define S_ISLNK(m)  (((m) & S_IFMT) == S_IFLNK)
#define S_ISSOCK(m) (((m) & S_IFMT) == S_IFSOCK)

__QNX_BEGIN_DECLS
int    stat(const char *__QNX_RESTRICT path, struct stat *__QNX_RESTRICT st);
int    lstat(const char *__QNX_RESTRICT path, struct stat *__QNX_RESTRICT st);
int    fstat(int fd, struct stat *st);
int    mkdir(const char *path, mode_t mode);
int    chmod(const char *path, mode_t mode);
int    fchmod(int fd, mode_t mode);
mode_t umask(mode_t mask);
int    mkfifo(const char *path, mode_t mode);
__QNX_END_DECLS

#endif /* _SYS_STAT_H_INCLUDED */
