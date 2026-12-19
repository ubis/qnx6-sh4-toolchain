/* SPDX-License-Identifier: 0BSD */
#ifndef _SYS_MMAN_H_INCLUDED
#define _SYS_MMAN_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

#include <bits/mman.h>
#define MAP_FAILED ((void *)-1)
#define NOFD       (-1)

__QNX_BEGIN_DECLS
void *mmap(void *addr, size_t len, int prot, int flags, int fd, off_t off);
void *mmap64(void *addr, size_t len, int prot, int flags, int fd, off64_t off);
int   munmap(void *addr, size_t len);
int   mprotect(void *addr, size_t len, int prot);
int   msync(void *addr, size_t len, int flags);
int   mlock(const void *addr, size_t len);
int   munlock(const void *addr, size_t len);
int   mlockall(int flags);
int   shm_open(const char *name, int flags, mode_t mode);
int   shm_unlink(const char *name);
void *mmap_device_memory(void *addr, size_t len, int prot, int flags,
                         unsigned long long physical);
int   munmap_device_memory(void *addr, size_t len);
unsigned long mmap_device_io(size_t len, unsigned long long io);
int           munmap_device_io(unsigned long io, size_t len);
int           mem_offset(const void *addr, int fd, size_t len, off_t *off,
                         size_t *contig);
int           mem_offset64(const void *addr, int fd, size_t len, off64_t *off,
                           size_t *contig);
__QNX_END_DECLS

#endif /* _SYS_MMAN_H_INCLUDED */
