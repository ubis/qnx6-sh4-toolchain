/* SPDX-License-Identifier: 0BSD */
/* SysV bit values; 76 bytes, the speeds at 68 */
#ifndef _TERMIOS_H_INCLUDED
#define _TERMIOS_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

typedef unsigned long tcflag_t;
typedef unsigned char cc_t;
typedef long          speed_t;

#define NCCS 40

struct termios {
	tcflag_t      c_iflag;
	tcflag_t      c_oflag;
	tcflag_t      c_cflag;
	tcflag_t      c_lflag;
	cc_t          c_cc[NCCS];
	unsigned long __rsvd[3];
	speed_t       c_ispeed;
	speed_t       c_ospeed;
};

/* c_cc indices */
#define VINTR    0
#define VQUIT    1
#define VERASE   2
#define VKILL    3
#define VEOF     4
#define VEOL     5
#define VEOL2    6
#define VSTART   8
#define VSTOP    9
#define VSUSP    10
#define VREPRINT 12
#define VDISCARD 13
#define VWERASE  14
#define VLNEXT   15
#define VMIN     16
#define VTIME    17

#define IGNBRK  0x00000001
#define BRKINT  0x00000002
#define IGNPAR  0x00000004
#define PARMRK  0x00000008
#define INPCK   0x00000010
#define ISTRIP  0x00000020
#define INLCR   0x00000040
#define IGNCR   0x00000080
#define ICRNL   0x00000100
#define IXON    0x00000400
#define IXANY   0x00000800
#define IXOFF   0x00001000
#define IMAXBEL 0x00002000

#define OPOST  0x00000001
#define ONLCR  0x00000004
#define OCRNL  0x00000008
#define ONOCR  0x00000010
#define ONLRET 0x00000020

#define CSIZE  0x00000030
#define CS5    0x00000000
#define CS6    0x00000010
#define CS7    0x00000020
#define CS8    0x00000030
#define CSTOPB 0x00000040
#define CREAD  0x00000080
#define PARENB 0x00000100
#define PARODD 0x00000200
#define HUPCL  0x00000400
#define CLOCAL 0x00000800

#define ISIG    0x00000001
#define ICANON  0x00000002
#define ECHO    0x00000008
#define ECHOE   0x00000010
#define ECHOK   0x00000020
#define ECHONL  0x00000040
#define NOFLSH  0x00000080
#define TOSTOP  0x00000100
#define ECHOCTL 0x00000200
#define ECHOKE  0x00000800
#define IEXTEN  0x00008000

/* speeds are bits per second */
#define B0      0
#define B50     50
#define B75     75
#define B110    110
#define B134    134
#define B150    150
#define B200    200
#define B300    300
#define B600    600
#define B1200   1200
#define B1800   1800
#define B2400   2400
#define B4800   4800
#define B9600   9600
#define B19200  19200
#define B38400  38400
#define B57600  57600
#define B76800  76800
#define B115200 115200

#define TCSANOW   0x0001
#define TCSADRAIN 0x0002
#define TCSAFLUSH 0x0004
#define TCIFLUSH  0
#define TCOFLUSH  1
#define TCIOFLUSH 2
#define TCOOFF    0
#define TCOON     1
#define TCIOFF    2
#define TCION     3
#define TCOOFFHW  4
#define TCOONHW   5
#define TCIOFFHW  6
#define TCIONHW   7

__QNX_BEGIN_DECLS
int     tcgetattr(int fd, struct termios *t);
int     tcsetattr(int fd, int when, const struct termios *t);
int     tcdrain(int fd);
int     tcflow(int fd, int action);
int     tcflush(int fd, int queue);
int     tcsendbreak(int fd, int duration);
pid_t   tcgetpgrp(int fd);
int     tcsetpgrp(int fd, pid_t pgrp);
pid_t   tcgetsid(int fd);
speed_t cfgetispeed(const struct termios *t);
speed_t cfgetospeed(const struct termios *t);
int     cfsetispeed(struct termios *t, speed_t speed);
int     cfsetospeed(struct termios *t, speed_t speed);
int     cfmakeraw(struct termios *t);
int     tcgetsize(int fd, int *rows, int *cols);
int     tcsetsize(int fd, int rows, int cols);
__QNX_END_DECLS

#endif /* _TERMIOS_H_INCLUDED */
