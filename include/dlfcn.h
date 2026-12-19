/* SPDX-License-Identifier: 0BSD */
#ifndef _DLFCN_H_INCLUDED
#define _DLFCN_H_INCLUDED

#include <_qnx.h>

#define RTLD_LAZY    0x0001
#define RTLD_NOW     0x0002
#define RTLD_NOLOAD  0x0004
#define RTLD_GLOBAL  0x0100
#define RTLD_LOCAL   0x0200
#define RTLD_DEFAULT ((void *)-2)

typedef struct {
	const char *dli_fname;
	void       *dli_fbase;
	const char *dli_sname;
	void       *dli_saddr;
} Dl_info;

__QNX_BEGIN_DECLS
void *dlopen(const char *path, int mode);
void *dlsym(void *__QNX_RESTRICT handle, const char *__QNX_RESTRICT name);
int   dlclose(void *handle);
char *dlerror(void);
int   dladdr(void *addr, Dl_info *info);
__QNX_END_DECLS

#endif /* _DLFCN_H_INCLUDED */
