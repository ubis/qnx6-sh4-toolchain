/* SPDX-License-Identifier: 0BSD */
#ifndef _STDIO_H_INCLUDED
#define _STDIO_H_INCLUDED

#include <stdarg.h> /* va_list too, as POSIX 2008 has it; the prototypes name GCC's type */
#include <stddef.h>
#include <sys/types.h>
#include <_qnx.h>

__QNX_BEGIN_DECLS

typedef struct _Filet FILE;
typedef struct {
	long long __off;
	int       __state[2];
} fpos_t;

extern FILE _Stdin, _Stdout, _Stderr;
#define stdin  (&_Stdin)
#define stdout (&_Stdout)
#define stderr (&_Stderr)

#define EOF          (-1)
#define BUFSIZ       1024
#define FILENAME_MAX 1024
#define FOPEN_MAX    16
#define L_tmpnam     255
#define _IOFBF       0
#define _IOLBF       1
#define _IONBF       2
#ifndef SEEK_SET
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2
#endif // !SEEK_SET

FILE *fopen(const char *__QNX_RESTRICT path, const char *__QNX_RESTRICT mode);
FILE *freopen(const char *__QNX_RESTRICT path, const char *__QNX_RESTRICT mode,
              FILE *__QNX_RESTRICT f);
FILE *fdopen(int fd, const char *mode);
int   fclose(FILE *f);
int   fflush(FILE *f);
int   fileno(FILE *f);
FILE *popen(const char *cmd, const char *mode); /* linked statically */
int   pclose(FILE *f);
void  setbuf(FILE *__QNX_RESTRICT f, char *__QNX_RESTRICT buf);
int   setvbuf(FILE *__QNX_RESTRICT f, char *__QNX_RESTRICT buf, int mode,
              size_t size);
void  setlinebuf(FILE *f);

size_t fread(void *__QNX_RESTRICT p, size_t size, size_t n,
             FILE *__QNX_RESTRICT f);
size_t fwrite(const void *__QNX_RESTRICT p, size_t size, size_t n,
              FILE *__QNX_RESTRICT f);
int    fgetc(FILE *f);
int    getc(FILE *f);
int    getchar(void);
char  *fgets(char *__QNX_RESTRICT s, int n, FILE *__QNX_RESTRICT f);
int    fputc(int c, FILE *f);
int    putc(int c, FILE *f);
int    putchar(int c);
int    fputs(const char *__QNX_RESTRICT s, FILE *__QNX_RESTRICT f);
int    puts(const char *s);
int    ungetc(int c, FILE *f);

int   fseek(FILE *f, long off, int whence);
long  ftell(FILE *f);
int   fseeko(FILE *f, off_t off, int whence);
off_t ftello(FILE *f);
void  rewind(FILE *f);
int   fgetpos(FILE *__QNX_RESTRICT f, fpos_t *__QNX_RESTRICT pos);
int   fsetpos(FILE *f, const fpos_t *pos);
int   feof(FILE *f);
int   ferror(FILE *f);
void  clearerr(FILE *f);
void  perror(const char *s);

int printf(const char *__QNX_RESTRICT fmt, ...) __QNX_PRINTF(1, 2);
int fprintf(FILE *__QNX_RESTRICT f, const char *__QNX_RESTRICT fmt, ...)
	__QNX_PRINTF(2, 3);
int sprintf(char *__QNX_RESTRICT s, const char *__QNX_RESTRICT fmt, ...)
	__QNX_PRINTF(2, 3);
int snprintf(char *__QNX_RESTRICT s, size_t n, const char *__QNX_RESTRICT fmt,
             ...) __QNX_PRINTF(3, 4);
int vprintf(const char *__QNX_RESTRICT fmt, __gnuc_va_list ap)
	__QNX_PRINTF(1, 0);
int vfprintf(FILE *__QNX_RESTRICT f, const char *__QNX_RESTRICT fmt,
             __gnuc_va_list ap) __QNX_PRINTF(2, 0);
int vsprintf(char *__QNX_RESTRICT s, const char *__QNX_RESTRICT fmt,
             __gnuc_va_list ap) __QNX_PRINTF(2, 0);
int vsnprintf(char *__QNX_RESTRICT s, size_t n, const char *__QNX_RESTRICT fmt,
              __gnuc_va_list ap) __QNX_PRINTF(3, 0);
int scanf(const char *__QNX_RESTRICT fmt, ...) __QNX_SCANF(1, 2);
int fscanf(FILE *__QNX_RESTRICT f, const char *__QNX_RESTRICT fmt, ...)
	__QNX_SCANF(2, 3);
int sscanf(const char *__QNX_RESTRICT s, const char *__QNX_RESTRICT fmt, ...)
	__QNX_SCANF(2, 3);
int vsscanf(const char *__QNX_RESTRICT s, const char *__QNX_RESTRICT fmt,
            __gnuc_va_list ap) __QNX_SCANF(2, 0);

int   remove(const char *path);
int   rename(const char *from, const char *to);
FILE *tmpfile(void);
char *tmpnam(char *s);

void  flockfile(FILE *f);
void  funlockfile(FILE *f);
int   ftrylockfile(FILE *f);
char *ctermid(char *s);
__QNX_END_DECLS

#endif /* _STDIO_H_INCLUDED */
