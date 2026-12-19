/* SPDX-License-Identifier: 0BSD */
/* QNX's struct passwd has SysV's pw_age and pw_comment */
#ifndef _PWD_H_INCLUDED
#define _PWD_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

struct passwd {
	char *pw_name;
	char *pw_passwd;
	uid_t pw_uid;
	gid_t pw_gid;
	char *pw_age;
	char *pw_comment;
	char *pw_gecos;
	char *pw_dir;
	char *pw_shell;
};

__QNX_BEGIN_DECLS
struct passwd *getpwnam(const char *name);
struct passwd *getpwuid(uid_t uid);
int getpwnam_r(const char *name, struct passwd *pw, char *buf, size_t n,
               struct passwd **res);
int getpwuid_r(uid_t uid, struct passwd *pw, char *buf, size_t n,
               struct passwd **res);
struct passwd *getpwent(void);
int            setpwent(void);
int            endpwent(void);
__QNX_END_DECLS

#endif /* _PWD_H_INCLUDED */
