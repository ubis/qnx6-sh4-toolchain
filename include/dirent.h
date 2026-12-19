/* SPDX-License-Identifier: 0BSD */
#ifndef _DIRENT_H_INCLUDED
#define _DIRENT_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

#include <bits/dirent.h>

typedef struct _dir DIR;

__QNX_BEGIN_DECLS
DIR           *opendir(const char *path);
struct dirent *readdir(DIR *d);
int            readdir_r(DIR *__QNX_RESTRICT d, struct dirent *__QNX_RESTRICT e,
                         struct dirent **__QNX_RESTRICT res);
void           rewinddir(DIR *d);
int            closedir(DIR *d);
__QNX_END_DECLS

#endif /* _DIRENT_H_INCLUDED */
