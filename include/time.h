/* SPDX-License-Identifier: 0BSD */
#ifndef _TIME_H_INCLUDED
#define _TIME_H_INCLUDED

#include <stddef.h>
#include <sys/types.h>
#include <_qnx.h>

#include <bits/time.h>

struct itimerspec {
	struct timespec it_value;
	struct timespec it_interval;
};

struct tm {
	int         tm_sec;
	int         tm_min;
	int         tm_hour;
	int         tm_mday;
	int         tm_mon;
	int         tm_year;
	int         tm_wday;
	int         tm_yday;
	int         tm_isdst;
	long        tm_gmtoff;
	const char *tm_zone;
};

struct sigevent;

__QNX_BEGIN_DECLS

time_t     time(time_t *t);
clock_t    clock(void);
double     difftime(time_t a, time_t b);
time_t     mktime(struct tm *tm);
struct tm *gmtime(const time_t *t);
struct tm *localtime(const time_t *t);
struct tm *gmtime_r(const time_t *__QNX_RESTRICT t,
                    struct tm *__QNX_RESTRICT    tm);
struct tm *localtime_r(const time_t *__QNX_RESTRICT t,
                       struct tm *__QNX_RESTRICT    tm);
char      *asctime(const struct tm *tm);
char      *ctime(const time_t *t);
size_t     strftime(char *__QNX_RESTRICT s, size_t n,
                    const char *__QNX_RESTRICT      fmt,
                    const struct tm *__QNX_RESTRICT tm);
void       tzset(void);

int clock_gettime(clockid_t id, struct timespec *ts);
int clock_settime(clockid_t id, const struct timespec *ts);
int clock_getres(clockid_t id, struct timespec *ts);
int clock_nanosleep(clockid_t id, int flags, const struct timespec *req,
                    struct timespec *rem);
int nanosleep(const struct timespec *req, struct timespec *rem);
int timer_create(clockid_t id, struct sigevent *__QNX_RESTRICT ev,
                 timer_t *__QNX_RESTRICT t);
int timer_delete(timer_t t);
int timer_settime(timer_t t, int flags,
                  const struct itimerspec *__QNX_RESTRICT v,
                  struct itimerspec *__QNX_RESTRICT       old);

char *asctime_r(const struct tm *__QNX_RESTRICT tm, char *__QNX_RESTRICT buf);
char *ctime_r(const time_t *t, char *buf);
extern char *tzname[2];
extern long  timezone;
extern int   daylight;
__QNX_END_DECLS

#endif /* _TIME_H_INCLUDED */
