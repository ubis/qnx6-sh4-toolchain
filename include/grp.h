/* SPDX-License-Identifier: 0BSD */
#ifndef _GRP_H_INCLUDED
#define _GRP_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

struct group {
	char  *gr_name;
	char  *gr_passwd;
	gid_t  gr_gid;
	char **gr_mem;
};

__QNX_BEGIN_DECLS
struct group *getgrnam(const char *name);
struct group *getgrgid(gid_t gid);
int getgrnam_r(const char *name, struct group *gr, char *buf, size_t n,
               struct group **res);
int getgrgid_r(gid_t gid, struct group *gr, char *buf, size_t n,
               struct group **res);
struct group *getgrent(void);
int           setgrent(void);
int           endgrent(void);
int           initgroups(const char *user, gid_t group);
int getgrouplist(const char *user, gid_t group, gid_t *groups, int *n);
__QNX_END_DECLS

#endif /* _GRP_H_INCLUDED */
