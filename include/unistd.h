/* SPDX-License-Identifier: 0BSD */
#ifndef _UNISTD_H_INCLUDED
#define _UNISTD_H_INCLUDED

#include <stddef.h>
#include <sys/types.h>
#include <_qnx.h>

#define _POSIX_VERSION         200112L
#define _POSIX_THREADS         200112L
#define _POSIX_TIMERS          200112L
#define _POSIX_MONOTONIC_CLOCK 200112L

#define STDIN_FILENO  0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2
#define F_OK          0
#define X_OK          1
#define W_OK          2
#define R_OK          4
#ifndef SEEK_SET
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#endif // !SEEK_SET

/* sysconf() and pathconf() names */
#define _SC_ARG_MAX                      1
#define _SC_CHILD_MAX                    2
#define _SC_CLK_TCK                      3
#define _SC_NGROUPS_MAX                  4
#define _SC_OPEN_MAX                     5
#define _SC_JOB_CONTROL                  6
#define _SC_SAVED_IDS                    7
#define _SC_VERSION                      8
#define _SC_PASS_MAX                     9
#define _SC_LOGNAME_MAX                  10
#define _SC_PAGESIZE                     11
#define _SC_PAGE_SIZE                    11
#define _SC_XOPEN_VERSION                12
#define _SC_STREAM_MAX                   13
#define _SC_TZNAME_MAX                   14
#define _SC_AIO_LISTIO_MAX               15
#define _SC_AIO_MAX                      16
#define _SC_AIO_PRIO_DELTA_MAX           17
#define _SC_DELAYTIMER_MAX               18
#define _SC_MQ_OPEN_MAX                  19
#define _SC_MQ_PRIO_MAX                  20
#define _SC_RTSIG_MAX                    21
#define _SC_SEM_NSEMS_MAX                22
#define _SC_SEM_VALUE_MAX                23
#define _SC_SIGQUEUE_MAX                 24
#define _SC_TIMER_MAX                    25
#define _SC_ASYNCHRONOUS_IO              26
#define _SC_FSYNC                        27
#define _SC_MAPPED_FILES                 28
#define _SC_MEMLOCK                      29
#define _SC_MEMLOCK_RANGE                30
#define _SC_MEMORY_PROTECTION            31
#define _SC_MESSAGE_PASSING              32
#define _SC_PRIORITIZED_IO               33
#define _SC_PRIORITY_SCHEDULING          34
#define _SC_REALTIME_SIGNALS             35
#define _SC_SEMAPHORES                   36
#define _SC_SHARED_MEMORY_OBJECTS        37
#define _SC_SYNCHRONIZED_IO              38
#define _SC_TIMERS                       39
#define _SC_GETGR_R_SIZE_MAX             40
#define _SC_GETPW_R_SIZE_MAX             41
#define _SC_LOGIN_NAME_MAX               42
#define _SC_THREAD_DESTRUCTOR_ITERATIONS 43
#define _SC_THREAD_KEYS_MAX              44
#define _SC_THREAD_STACK_MIN             45
#define _SC_THREAD_THREADS_MAX           46
#define _SC_TTY_NAME_MAX                 47
#define _SC_THREADS                      48
#define _SC_THREAD_ATTR_STACKADDR        49
#define _SC_THREAD_ATTR_STACKSIZE        50
#define _SC_THREAD_PRIORITY_SCHEDULING   51
#define _SC_THREAD_PRIO_INHERIT          52
#define _SC_THREAD_PRIO_PROTECT          53
#define _SC_THREAD_PROCESS_SHARED        54
#define _SC_THREAD_SAFE_FUNCTIONS        55
#define _SC_2_CHAR_TERM                  56
#define _SC_2_C_BIND                     57
#define _SC_2_C_DEV                      58
#define _SC_2_C_VERSION                  59
#define _SC_2_FORT_DEV                   60
#define _SC_2_FORT_RUN                   61
#define _SC_2_LOCALEDEF                  62
#define _SC_2_SW_DEV                     63
#define _SC_2_UPE                        64
#define _SC_2_VERSION                    65
#define _SC_ATEXIT_MAX                   66
#define _SC_AVPHYS_PAGES                 67
#define _SC_BC_BASE_MAX                  68
#define _SC_BC_DIM_MAX                   69
#define _SC_BC_SCALE_MAX                 70
#define _SC_BC_STRING_MAX                71
#define _SC_CHARCLASS_NAME_MAX           72
#define _SC_CHAR_BIT                     73
#define _SC_CHAR_MAX                     74
#define _SC_CHAR_MIN                     75
#define _SC_COLL_WEIGHTS_MAX             76
#define _SC_EQUIV_CLASS_MAX              77
#define _SC_EXPR_NEST_MAX                78
#define _SC_INT_MAX                      79
#define _SC_INT_MIN                      80
#define _SC_LINE_MAX                     81
#define _SC_LONG_BIT                     82
#define _SC_MB_LEN_MAX                   83
#define _SC_NL_ARGMAX                    84
#define _SC_NL_LANGMAX                   85
#define _SC_NL_MSGMAX                    86
#define _SC_NL_NMAX                      87
#define _SC_NL_SETMAX                    88
#define _SC_NL_TEXTMAX                   89
#define _SC_NPROCESSORS_CONF             90
#define _SC_NPROCESSORS_ONLN             91
#define _SC_NZERO                        92
#define _SC_PHYS_PAGES                   93
#define _SC_PII                          94
#define _SC_PII_INTERNET                 95
#define _SC_PII_INTERNET_DGRAM           96
#define _SC_PII_INTERNET_STREAM          97
#define _SC_PII_OSI                      98
#define _SC_PII_OSI_CLTS                 99
#define _SC_PII_OSI_COTS                 100
#define _SC_PII_OSI_M                    101
#define _SC_PII_SOCKET                   102
#define _SC_PII_XTI                      103
#define _SC_POLL                         104
#define _SC_RE_DUP_MAX                   105
#define _SC_SCHAR_MAX                    106
#define _SC_SCHAR_MIN                    107
#define _SC_SELECT                       108
#define _SC_SHRT_MAX                     109
#define _SC_SHRT_MIN                     110
#define _SC_SSIZE_MAX                    111
#define _SC_T_IOV_MAX                    112
#define _SC_UCHAR_MAX                    113
#define _SC_UINT_MAX                     114
#define _SC_UIO_MAXIOV                   115
#define _SC_ULONG_MAX                    116
#define _SC_USHRT_MAX                    117
#define _SC_WORD_BIT                     118
#define _SC_XOPEN_CRYPT                  119
#define _SC_XOPEN_ENH_I18N               120
#define _SC_XOPEN_SHM                    121
#define _SC_XOPEN_UNIX                   122
#define _SC_XOPEN_XCU_VERSION            123
#define _SC_XOPEN_XPG2                   124
#define _SC_XOPEN_XPG3                   125
#define _SC_XOPEN_XPG4                   126
#define _SC_XBS5_ILP32_OFF32             127
#define _SC_XBS5_ILP32_OFFBIG            128
#define _SC_XBS5_LP64_OFF64              129
#define _SC_XBS5_LPBIG_OFFBIG            130
#define _SC_ADVISORY_INFO                131
#define _SC_CPUTIME                      132
#define _SC_SPAWN                        133
#define _SC_SPORADIC_SERVER              134
#define _SC_THREAD_CPUTIME               135
#define _SC_THREAD_SPORADIC_SERVER       136
#define _SC_TIMEOUTS                     137
#define _SC_BARRIERS                     138
#define _SC_CLOCK_SELECTION              139
#define _SC_MONOTONIC_CLOCK              140
#define _SC_READER_WRITER_LOCKS          141
#define _SC_SPIN_LOCKS                   142
#define _SC_TYPED_MEMORY_OBJECTS         143
#define _SC_TRACE_EVENT_FILTER           144
#define _SC_TRACE                        145
#define _SC_TRACE_INHERIT                146
#define _SC_TRACE_LOG                    147
#define _SC_2_PBS                        148
#define _SC_2_PBS_ACCOUNTING             149
#define _SC_2_PBS_CHECKPOINT             150
#define _SC_2_PBS_LOCATE                 151
#define _SC_2_PBS_MESSAGE                152
#define _SC_2_PBS_TRACK                  153
#define _SC_HOST_NAME_MAX                154
#define _SC_IOV_MAX                      155
#define _SC_IPV6                         156
#define _SC_RAW_SOCKETS                  157
#define _SC_REGEXP                       158
#define _SC_SHELL                        159
#define _SC_SS_REPL_MAX                  160
#define _SC_SYMLOOP_MAX                  161
#define _SC_TRACE_EVENT_NAME_MAX         162
#define _SC_TRACE_NAME_MAX               163
#define _SC_TRACE_SYS_MAX                164
#define _SC_TRACE_USER_EVENT_MAX         165
#define _SC_V6_ILP32_OFF32               166
#define _SC_V6_ILP32_OFFBIG              167
#define _SC_V6_LP64_OFF64                168
#define _SC_V6_LPBIG_OFFBIG              169
#define _SC_XOPEN_REALTIME               170
#define _SC_XOPEN_REALTIME_THREADS       171
#define _SC_XOPEN_LEGACY                 172
#define _SC_XOPEN_STREAMS                173
#define _PC_LINK_MAX                     1
#define _PC_MAX_CANON                    2
#define _PC_MAX_INPUT                    3
#define _PC_NAME_MAX                     4
#define _PC_PATH_MAX                     5
#define _PC_PIPE_BUF                     6
#define _PC_NO_TRUNC                     7
#define _PC_VDISABLE                     8
#define _PC_CHOWN_RESTRICTED             9
#define _PC_DOS_SHARE                    10
#define _PC_IMAGE_VADDR                  11
#define _PC_ASYNC_IO                     12
#define _PC_PRIO_IO                      13
#define _PC_SYNC_IO                      14
#define _PC_SOCK_MAXBUF                  15
#define _PC_FILESIZEBITS                 16
#define _PC_SYMLINK_MAX                  17
#define _PC_SYMLOOP_MAX                  18
#define _PC_LINK_DIR                     19
#define _PC_2_SYMLINKS                   20
#define _PC_ALLOC_SIZE_MIN               21
#define _PC_REC_INCR_XFER_SIZE           22
#define _PC_REC_MAX_XFER_SIZE            23
#define _PC_REC_MIN_XFER_SIZE            24
#define _PC_REC_XFER_ALIGN               25

/* lockf() commands */
#define F_ULOCK 0
#define F_LOCK  1
#define F_TLOCK 2
#define F_TEST  3

__QNX_BEGIN_DECLS

ssize_t read(int fd, void *buf, size_t n);
ssize_t write(int fd, const void *buf, size_t n);
ssize_t pread(int fd, void *buf, size_t n, off_t off);
ssize_t pwrite(int fd, const void *buf, size_t n, off_t off);
int     close(int fd);
off_t   lseek(int fd, off_t off, int whence);
off64_t lseek64(int fd, off64_t off, int whence);
int     dup(int fd);
int     dup2(int fd, int to);
int     pipe(int fds[2]);
int     fsync(int fd);
int     fdatasync(int fd);
int     ftruncate(int fd, off_t len);
int     truncate(const char *path, off_t len);
int     isatty(int fd);

int     access(const char *path, int mode);
int     unlink(const char *path);
int     rmdir(const char *path);
int     link(const char *from, const char *to);
int     symlink(const char *from, const char *to);
ssize_t readlink(const char *__QNX_RESTRICT path, char *__QNX_RESTRICT buf,
                 size_t n);
int     chdir(const char *path);
char   *getcwd(char *buf, size_t n);
int     chown(const char *path, uid_t uid, gid_t gid);
void    sync(void);

pid_t         getpid(void);
pid_t         getsid(pid_t pid);
extern char **environ;
pid_t         getppid(void);
uid_t         getuid(void);
uid_t         geteuid(void);
gid_t         getgid(void);
gid_t         getegid(void);
pid_t         fork(void);
pid_t         vfork(void);
int           execl(const char *path, const char *arg0, ...);
int           execle(const char *path, const char *arg0, ...);
int           execlp(const char *file, const char *arg0, ...);
int           execv(const char *path, char *const argv[]);
int           execve(const char *path, char *const argv[], char *const envp[]);
int           execvp(const char *file, char *const argv[]);
__QNX_NORETURN void _exit(int status);

unsigned sleep(unsigned seconds);
int      usleep(useconds_t usec);
unsigned alarm(unsigned seconds);
int      pause(void);
long     sysconf(int name);

/* QNX: sleep for msec milliseconds */
unsigned delay(unsigned msec);

int          getopt(int argc, char *const argv[], const char *opts);
extern char *optarg;
extern int   optind;
extern int   opterr;
extern int   optopt;
pid_t        setsid(void);
int          setuid(uid_t uid);
int          setgid(gid_t gid);
int          seteuid(uid_t uid);
int          setegid(gid_t gid);
int          setreuid(uid_t ruid, uid_t euid);
int          setregid(gid_t rgid, gid_t egid);
int          setpgid(pid_t pid, pid_t pgrp);
pid_t        getpgrp(void);
pid_t        getpgid(pid_t pid);
int          getgroups(int n, gid_t list[]);
int          setgroups(int n, const gid_t *list);
int          chroot(const char *path);
int          fchdir(int fd);
int          fchown(int fd, uid_t uid, gid_t gid);
int          lchown(const char *path, uid_t uid, gid_t gid);
char        *ttyname(int fd);
int          ttyname_r(int fd, char *buf, size_t n);
long         pathconf(const char *path, int name);
long         fpathconf(int fd, int name);
size_t       confstr(int name, char *buf, size_t n);
int          gethostname(char *name, size_t n);
int          sethostname(const char *name, size_t n);
int          nice(int incr);
int          lockf(int fd, int cmd, off_t len);
useconds_t   ualarm(useconds_t usecs, useconds_t interval);
int          getdtablesize(void);
__QNX_END_DECLS

#endif /* _UNISTD_H_INCLUDED */
