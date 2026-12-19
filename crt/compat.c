/* SPDX-License-Identifier: 0BSD */
/* GCC emits these for a glibc target; QNX 6.3's libraries lack them */
#include <math.h>
#include <string.h>

#define HIDDEN __attribute__((visibility("hidden")))

HIDDEN void  sincos(double x, double *s, double *c);
HIDDEN void  sincosf(float x, float *s, float *c);
HIDDEN char *stpcpy(char *dst, const char *src);

void sincos(double x, double *s, double *c)
{
	*s = sin(x);
	*c = cos(x);
}

void sincosf(float x, float *s, float *c)
{
	*s = sinf(x);
	*c = cosf(x);
}

char *stpcpy(char *dst, const char *src)
{
	size_t n = strlen(src);

	memcpy(dst, src, n + 1);
	return dst + n;
}
