/* SPDX-License-Identifier: MIT */
/* The shared library hello.c loads. */
static int               ready;
static int              *closed;
static const char *const names[] = {"zero", "one", "two"};

__attribute__((constructor)) static void lib_ctor(void)
{
	ready = 42;
}

__attribute__((destructor)) static void lib_dtor(void)
{
	if (closed) {
		*closed = 1;
	}
}

void lib_watch(int *flag)
{
	closed = flag;
}

int lib_ready(void)
{
	return ready;
}

const char *lib_name(int i)
{
	return names[i];
}

double lib_scale(double a, float b)
{
	return a * b;
}

int lib_call(int (*cb)(int), int v)
{
	return cb(v) + 1;
}
