/* SPDX-License-Identifier: MIT */
/* A C++ shared library: static constructors, new/delete from libecpp-ne.so.4, a virtual call. */
#include <stdio.h>
#include <stdlib.h>

struct Base {
	virtual int value() const = 0;
	virtual ~Base()
	{
	}
};

struct Seven : Base {
	int value() const
	{
		return 7;
	}
};

static int g_init = 0;

struct Init {
	Init()
	{
		g_init = 1;
	}
};

static Init g_once;

extern "C" int cxx_probe()
{
	Base *b = new Seven;
	int   v = b->value() + g_init;

	delete b;
	return v;
}
