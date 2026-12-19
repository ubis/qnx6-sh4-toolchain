/* SPDX-License-Identifier: 0BSD */
/* ioctl words: direction in bits 30 (out) and 31 (in), parameter size in 16..29, group in 8..15, number in
 * 0..7; no bit for "no parameter", unlike BSD */
#ifndef _SYS_IOCTL_H_INCLUDED
#define _SYS_IOCTL_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

#define IOCPARM_MASK 0x3fff
#define IOC_VOID     0x00000000u
#define IOC_OUT      0x40000000u
#define IOC_IN       0x80000000u
#define IOC_INOUT    (IOC_IN | IOC_OUT)
#define IOC_DIRMASK  0xc0000000u

#define _IOC(dir, grp, nr, len) \
	((dir) | (((unsigned)(len) & IOCPARM_MASK) << 16) | \
	 ((unsigned)(grp) << 8) | (unsigned)(nr))
#define _IO(grp, nr)         _IOC(IOC_VOID, (grp), (nr), 0)
#define _IOR(grp, nr, type)  _IOC(IOC_OUT, (grp), (nr), sizeof(type))
#define _IOW(grp, nr, type)  _IOC(IOC_IN, (grp), (nr), sizeof(type))
#define _IOWR(grp, nr, type) _IOC(IOC_INOUT, (grp), (nr), sizeof(type))

struct winsize {
	unsigned short ws_row;
	unsigned short ws_col;
	unsigned short ws_xpixel;
	unsigned short ws_ypixel;
};

#define FIOCLEX  _IO('f', 1)
#define FIONCLEX _IO('f', 2)
#define FIONREAD _IOR('f', 127, int)
#define FIONBIO  _IOW('f', 126, int)
#define FIOASYNC _IOW('f', 125, int)

#define TIOCGWINSZ _IOR('t', 104, struct winsize)
#define TIOCSWINSZ _IOW('t', 103, struct winsize)

/* interfaces (struct ifreq, struct ifconf: <net/if.h>) */
#define SIOCSIFADDR    _IOW('i', 12, struct ifreq)
#define SIOCGIFADDR    _IOWR('i', 33, struct ifreq)
#define SIOCSIFFLAGS   _IOW('i', 16, struct ifreq)
#define SIOCGIFFLAGS   _IOWR('i', 17, struct ifreq)
#define SIOCGIFBRDADDR _IOWR('i', 35, struct ifreq)
#define SIOCGIFCONF    _IOWR('i', 36, struct ifconf)
#define SIOCGIFNETMASK _IOWR('i', 37, struct ifreq)
#define SIOCSIFNETMASK _IOW('i', 22, struct ifreq)
#define SIOCGIFMETRIC  _IOWR('i', 23, struct ifreq)
#define SIOCGIFMTU     _IOWR('i', 126, struct ifreq)

__QNX_BEGIN_DECLS
int ioctl(int fd, int request, ...);
__QNX_END_DECLS

#endif /* _SYS_IOCTL_H_INCLUDED */
