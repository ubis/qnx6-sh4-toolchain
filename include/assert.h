/* SPDX-License-Identifier: 0BSD */
#undef assert
#ifdef NDEBUG
#define assert(e) ((void)0)
#else
#include <_qnx.h>
__QNX_BEGIN_DECLS
void __assert(const char *expr, const char *file, unsigned line,
              const char *func);
__QNX_END_DECLS
#define assert(e) ((e) ? (void)0 : __assert(#e, __FILE__, __LINE__, __func__))
#endif // NDEBUG
