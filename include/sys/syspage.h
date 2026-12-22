/* SPDX-License-Identifier: 0BSD */
#ifndef _SYS_SYSPAGE_H_INCLUDED
#define _SYS_SYSPAGE_H_INCLUDED

#include <sys/types.h>
#include <sys/neutrino.h>
#include <_qnx.h>

struct syspage_entry_info {
	_Uint16t entry_off;
	_Uint16t entry_size;
};

struct syspage_entry {
	_Uint16t                  size;
	_Uint16t                  total_size;
	_Uint16t                  type;
	_Uint16t                  num_cpu;
	struct syspage_entry_info system_private;
	struct syspage_entry_info asinfo;
	struct syspage_entry_info meminfo;
	struct syspage_entry_info hwinfo;
	struct syspage_entry_info cpuinfo;
	struct syspage_entry_info cacheattr;
	struct syspage_entry_info qtime;
	struct syspage_entry_info callout;
	struct syspage_entry_info callin;
	struct syspage_entry_info typed_strings;
	struct syspage_entry_info strings;
	struct syspage_entry_info intrinfo;
	struct syspage_entry_info smp;
	struct syspage_entry_info pminfo;
	struct syspage_entry_info mdriver;
	_Uint32t                  spare[2];
	union {
		struct {
			struct syspage_entry_info boxinfo;
			void                     *exceptptr;
			_Uint32t                  imask;
			_Uint32t                  flags;
		} sh;
		struct {
			_Uint32t filler[20];
		} filler;
	} un;
};

struct asinfo_entry {
	_Uint64t start;
	_Uint64t end;
	_Uint16t owner;
	_Uint16t name;
	_Uint16t attr;
	_Uint16t priority;
	int      (*alloc_checker)(struct syspage_entry *, _Uint64t *, _Uint64t *,
	                          size_t, size_t);
	_Uint32t __rsvd;
};

struct strings_entry {
	char data[4];
};

struct qtime_entry {
	_Uint64t            cycles_per_sec;
	volatile _Uint64t   nsec_tod_adjust;
	volatile _Uint64t   nsec;
	_Uint32t            nsec_inc;
	_Uint32t            boot_time;
	struct _clockadjust adjust;
	_Uint32t            timer_rate;
	_Int32t             timer_scale;
	_Uint32t            timer_load;
	_Int32t             intr;
	_Uint32t            epoch;
	_Uint32t            flags;
	_Uint32t            rr_interval_mul;
	_Uint32t            spare0;
};

__QNX_BEGIN_DECLS
extern struct syspage_entry *_syspage_ptr;
__QNX_END_DECLS

#define SYSPAGE_ENTRY(e) \
	((struct e##_entry *)(void *)((char *)_syspage_ptr + \
	                              _syspage_ptr->e.entry_off))

#endif /* _SYS_SYSPAGE_H_INCLUDED */
