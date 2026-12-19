/* SPDX-License-Identifier: 0BSD */
/* numbered as libc.so.2's signal-name table */
#define SIGHUP    1
#define SIGINT    2
#define SIGQUIT   3
#define SIGILL    4
#define SIGTRAP   5
#define SIGABRT   6
#define SIGIOT    SIGABRT
#define SIGEMT    7
#define SIGDEADLK 7
#define SIGFPE    8
#define SIGKILL   9
#define SIGBUS    10
#define SIGSEGV   11
#define SIGSYS    12
#define SIGPIPE   13
#define SIGALRM   14
#define SIGTERM   15
#define SIGUSR1   16
#define SIGUSR2   17
#define SIGCHLD   18
#define SIGCLD    SIGCHLD
#define SIGPWR    19
#define SIGWINCH  20
#define SIGURG    21
#define SIGPOLL   22
#define SIGIO     SIGPOLL
#define SIGSTOP   23
#define SIGTSTP   24
#define SIGCONT   25
#define SIGTTIN   26
#define SIGTTOU   27
#define SIGVTALRM 28
#define SIGPROF   29
#define SIGXCPU   30
#define SIGXFSZ   31
#define SIGRTMIN  41
#define SIGRTMAX  56
#define _SIGMAX   64

#define SA_NOCLDSTOP 0x0001
#define SA_SIGINFO   0x0002
#define SA_RESETHAND 0x0004
#define SA_NODEFER   0x0010
#define SA_NOCLDWAIT 0x0020

#define SIG_BLOCK   0
#define SIG_UNBLOCK 1
#define SIG_SETMASK 2

#define SIGEV_NONE          0
#define SIGEV_SIGNAL        1
#define SIGEV_SIGNAL_CODE   2
#define SIGEV_SIGNAL_THREAD 3
#define SIGEV_PULSE         4
#define SIGEV_UNBLOCK       5
#define SIGEV_INTR          6
#define SIGEV_THREAD        7

union sigval {
	int   sival_int;
	void *sival_ptr;
};

/* the inner member names are this library's own */
typedef struct {
	int si_signo;
	int si_code;
	int si_errno;
	union {
		int __si_words[7];
		struct {
			pid_t __src_pid;
			union {
				uid_t   __src_uid;
				clock_t __exit_utime;
			} __w1;
			union {
				union sigval __src_val;
				int          __exit_status;
			} __w2;
			clock_t __exit_stime;
		} __si_proc;
		struct {
			int   __trap_no;
			void *__trap_pc;
			void *__trap_addr;
		} __si_trap;
	} __si_u;
} siginfo_t;
#define si_pid    __si_u.__si_proc.__src_pid
#define si_uid    __si_u.__si_proc.__w1.__src_uid
#define si_value  __si_u.__si_proc.__w2.__src_val
#define si_status __si_u.__si_proc.__w2.__exit_status
#define si_fltno  __si_u.__si_trap.__trap_no
#define si_fltip  __si_u.__si_trap.__trap_pc
#define si_addr   __si_u.__si_trap.__trap_addr

/* handler before flags and mask, unlike Linux */
struct sigaction {
	union {
		void (*__act_plain)(int);
		void (*__act_info)(int, siginfo_t *, void *);
	} __act;
	int      sa_flags;
	sigset_t sa_mask;
};
#define sa_handler   __act.__act_plain
#define sa_sigaction __act.__act_info

struct sigevent {
	int sigev_notify;
	union {
		int __ev_num;
		void (*__ev_fn)(union sigval);
	} __ev_a;
	union sigval sigev_value;
	union {
		pthread_attr_t *__ev_attr;
		short           __ev_half[2];
	} __ev_b;
};
#define sigev_signo             __ev_a.__ev_num
#define sigev_coid              __ev_a.__ev_num
#define sigev_notify_function   __ev_a.__ev_fn
#define sigev_code              __ev_b.__ev_half[0]
#define sigev_priority          __ev_b.__ev_half[1]
#define sigev_notify_attributes __ev_b.__ev_attr
