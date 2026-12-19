/* SPDX-License-Identifier: 0BSD */
#define SCHED_NOCHANGE 0
#define SCHED_FIFO     1
#define SCHED_RR       2
#define SCHED_OTHER    3
#define SCHED_SPORADIC 4

struct sched_param {
	int sched_priority;
	int sched_curpriority;
	union {
		struct {
			int             __low;
			int             __repl_max;
			struct timespec __period;
			struct timespec __budget;
		} __sporadic;
		int __spare[8];
	} __sp;
};
#define sched_ss_low_priority __sp.__sporadic.__low
#define sched_ss_max_repl     __sp.__sporadic.__repl_max
#define sched_ss_repl_period  __sp.__sporadic.__period
#define sched_ss_init_budget  __sp.__sporadic.__budget
