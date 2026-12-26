/* SPDX-License-Identifier: MIT */
/* Startup code, libc calls and shared-library loading. */
#include <dlfcn.h>
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

struct test {
	const char *name;
	int (*run)(void);
};

/* the functions of libtest.so (lib.c) */
struct lib_api {
	int (*ready)(void);
	const char *(*name)(int);
	double (*scale)(double, float);
	int (*call)(int (*)(int), int);
	void (*watch)(int *);
};

static const char    *lib_path = "./libtest.so";
static void          *lib;
static struct lib_api api;
static int            lib_closed;
static int            ctor_ran;
static pthread_t      thread_id;
static int            thread_started;
static volatile int   thread_flag;

__attribute__((constructor)) static void ctor(void)
{
	ctor_ran = 1;
}

static int twice(int v)
{
	return v * 2;
}

static void *thread(void *arg)
{
	*(volatile int *)arg = 7;
	return arg;
}

static int test_ctor(void)
{
	return ctor_ran;
}

static int test_div(void)
{
	volatile int a = 1000, b = 7;

	return a / b == 142 && a % b == 6;
}

static int test_div64(void)
{
	volatile unsigned long long big = 1000000000000ULL;

	return big / 7 == 142857142857ULL;
}

static int test_varargs(void)
{
	volatile int                a   = 1000;
	volatile unsigned long long big = 1000000000000ULL;
	char                        buf[64];

	snprintf(buf, sizeof(buf), "%.3f %llu", a / 8.0, big);
	return !strcmp(buf, "125.000 1000000000000");
}

static int test_double(void)
{
	volatile double x = 0.5;
	char            buf[16];

	snprintf(buf, sizeof(buf), "%.4f", x * x + 0.25);
	return !strcmp(buf, "0.5000");
}

static int test_malloc(void)
{
	void *p = malloc(100000);

	free(p);
	return !!p;
}

static int test_errno(void)
{
	return access("/no/such/file", F_OK) == -1 && errno == ENOENT;
}

static int test_popen_read(void)
{
	char  buf[16] = "";
	FILE *f       = popen("echo one; exit 3", "r");

	if (!f) {
		return 0;
	}

	fgets(buf, sizeof(buf), f);

	return WEXITSTATUS(pclose(f)) == 3 && !strcmp(buf, "one\n");
}

static int test_popen_write(void)
{
	FILE *f = popen("read v; exit $v", "w");

	if (!f) {
		return 0;
	}

	fputs("5\n", f);

	return WEXITSTATUS(pclose(f)) == 5;
}

static int test_popen_two(void)
{
	FILE *a = popen("read v; exit $v", "w");
	FILE *b = popen("exit 2", "r");
	int   ok;

	if (!a || !b) {
		return 0;
	}

	/* the second child holds no end of the first one's pipe */
	fputs("4", a);
	ok = WEXITSTATUS(pclose(a)) == 4;

	return WEXITSTATUS(pclose(b)) == 2 && ok;
}

static int test_popen_errors(void)
{
	FILE *f = fopen("/dev/null", "r");
	int   ok;

	ok = !popen("exit 0", "x") && errno == EINVAL;
	ok = ok && f && pclose(f) == -1 && errno == EINVAL;

	if (f) {
		fclose(f);
	}

	return ok;
}

static int test_thread_create(void)
{
	thread_started =
		!pthread_create(&thread_id, NULL, thread, (void *)&thread_flag);
	return thread_started;
}

static int test_thread_join(void)
{
	void *ret = NULL;

	if (!thread_started) {
		return 0;
	}

	return !pthread_join(thread_id, &ret) && thread_flag == 7 &&
	       ret == (void *)&thread_flag;
}

static int test_dlopen(void)
{
	lib = dlopen(lib_path, RTLD_NOW);
	if (!lib) {
		printf("     %s\n", dlerror());
	}

	return !!lib;
}

static int test_dlsym(void)
{
	if (!lib) {
		return 0;
	}

	api.ready = (int (*)(void))dlsym(lib, "lib_ready");
	api.name  = (const char *(*)(int))dlsym(lib, "lib_name");
	api.scale = (double (*)(double, float))dlsym(lib, "lib_scale");
	api.call  = (int (*)(int (*)(int), int))dlsym(lib, "lib_call");
	api.watch = (void (*)(int *))dlsym(lib, "lib_watch");

	return api.ready && api.name && api.scale && api.call && api.watch;
}

static int test_lib_ctor(void)
{
	return api.ready && api.ready() == 42;
}

static int test_lib_data(void)
{
	return api.name && !strcmp(api.name(2), "two");
}

static int test_lib_float(void)
{
	return api.scale && api.scale(1.5, 4.0f) == 6.0;
}

static int test_lib_callback(void)
{
	return api.call && api.call(twice, 20) == 41;
}

static int test_lib_dtor(void)
{
	if (!lib || !api.watch) {
		return 0;
	}

	api.watch(&lib_closed);

	return !dlclose(lib) && lib_closed;
}

static const struct test tests[] = {
	{"program constructor", test_ctor},
	{"divide", test_div},
	{"64-bit divide", test_div64},
	{"varargs double and 64-bit", test_varargs},
	{"double arithmetic", test_double},
	{"malloc", test_malloc},
	{"errno", test_errno},
	{"popen read", test_popen_read},
	{"popen write", test_popen_write},
	{"popen two at once", test_popen_two},
	{"popen errors", test_popen_errors},
	{"pthread_create", test_thread_create},
	{"pthread_join", test_thread_join},
	{"dlopen", test_dlopen},
	{"dlsym", test_dlsym},
	{"library constructor", test_lib_ctor},
	{"library relocated data", test_lib_data},
	{"library floating point", test_lib_float},
	{"library callback", test_lib_callback},
	{"dlclose runs library destructor", test_lib_dtor},
};

static int check(const char *name, int ok)
{
	printf("%s %s\n", (ok) ? "ok  " : "FAIL", name);
	return !ok;
}

int main(int argc, char **argv)
{
	unsigned int i;
	int          failed = 0;

	if (argc > 1) {
		lib_path = argv[1];
	}

	printf("hello from GCC %s\n", __VERSION__);

	for (i = 0; i < sizeof(tests) / sizeof(tests[0]); i++) {
		failed += check(tests[i].name, tests[i].run());
	}

	printf("%s: %d failed\n", (failed) ? "FAILED" : "PASSED", failed);

	return !!failed;
}
