/* SPDX-License-Identifier: 0BSD */
/* sigevent setters and si_code values; siginfo_t and struct sigevent are in <signal.h> */
#ifndef _SYS_SIGINFO_H_INCLUDED
#define _SYS_SIGINFO_H_INCLUDED

#include <signal.h>

#define SI_MINAVAIL (-128)
#define SI_MAXAVAIL (-64)
#define SI_IRQ      (-7)
#define SI_NOTIFY   (-6)
#define SI_MESGQ    (-5)
#define SI_ASYNCIO  (-4)
#define SI_TIMER    (-3)
#define SI_QUEUE    (-2)
#define SI_USER     0
#define SI_MAXSZ    126
#define SI_NOINFO   127

/* per-signal codes */
#define ILL_ILLOPC    1
#define ILL_ILLOPN    2
#define ILL_ILLADR    3
#define ILL_ILLTRP    4
#define ILL_PRVOPC    5
#define ILL_PRVREG    6
#define ILL_COPROC    7
#define ILL_BADSTK    8
#define FPE_INTDIV    1
#define FPE_INTOVF    2
#define FPE_FLTDIV    3
#define FPE_FLTOVF    4
#define FPE_FLTUND    5
#define FPE_FLTRES    6
#define FPE_FLTINV    7
#define FPE_FLTSUB    8
#define FPE_NOFPU     9
#define FPE_NOMEM     10
#define SEGV_MAPERR   1
#define SEGV_ACCERR   2
#define SEGV_STKERR   3
#define SEGV_GPERR    4
#define SEGV_IRQERR   5
#define BUS_ADRALN    1
#define BUS_ADRERR    2
#define BUS_OBJERR    3
#define TRAP_BRKPT    1
#define TRAP_TRACE    2
#define CLD_EXITED    1
#define CLD_KILLED    2
#define CLD_DUMPED    3
#define CLD_TRAPPED   4
#define CLD_STOPPED   5
#define CLD_CONTINUED 6

#define SIGEV_TYPE_MASK     0xff
#define SIGEV_FLAG_CRITICAL 0x100

/* a pulse at the receiving thread's priority */
#define SIGEV_PULSE_PRIO_INHERIT (-1)

#define SIGEV_NONE_INIT(e)    ((e)->sigev_notify = SIGEV_NONE)
#define SIGEV_UNBLOCK_INIT(e) ((e)->sigev_notify = SIGEV_UNBLOCK)
#define SIGEV_INTR_INIT(e)    ((e)->sigev_notify = SIGEV_INTR)
#define SIGEV_SIGNAL_INIT(e, sig) \
	((e)->sigev_notify = SIGEV_SIGNAL, (e)->sigev_signo = (sig))
#define SIGEV_SIGNAL_CODE_INIT(e, sig, val, code) \
	((e)->sigev_notify = SIGEV_SIGNAL_CODE, (e)->sigev_signo = (sig), \
	 (e)->sigev_value.sival_ptr = (void *)(val), (e)->sigev_code = (code))
#define SIGEV_SIGNAL_THREAD_INIT(e, sig, val, code) \
	((e)->sigev_notify = SIGEV_SIGNAL_THREAD, (e)->sigev_signo = (sig), \
	 (e)->sigev_value.sival_ptr = (void *)(val), (e)->sigev_code = (code))
#define SIGEV_PULSE_INIT(e, coid, prio, code, val) \
	((e)->sigev_notify = SIGEV_PULSE, (e)->sigev_coid = (coid), \
	 (e)->sigev_priority = (prio), (e)->sigev_code = (code), \
	 (e)->sigev_value.sival_ptr = (void *)(val))
#define SIGEV_THREAD_INIT(e, fn, val, attr) \
	((e)->sigev_notify = SIGEV_THREAD, (e)->sigev_notify_function = (fn), \
	 (e)->sigev_value.sival_ptr   = (void *)(val), \
	 (e)->sigev_notify_attributes = (attr))

#endif /* _SYS_SIGINFO_H_INCLUDED */
