/* SPDX-License-Identifier: 0BSD */
/* kernel calls; ClockCycles() reads TMU1, which the SH7785 startup runs free */
#ifndef _SYS_NEUTRINO_H_INCLUDED
#define _SYS_NEUTRINO_H_INCLUDED

#include <sys/types.h>
#include <signal.h>
#include <sys/uio.h>
#include <sys/siginfo.h>
#include <sched.h>
#include <time.h>
#include <_qnx.h>

#define _NTO_TCTL_IO                          1
#define _NTO_TCTL_RUNMASK                     4
#define _NTO_TCTL_NAME                        11
#define _NTO_CHF_FIXED_PRIORITY               0x0001
#define _NTO_CHF_UNBLOCK                      0x0002
#define _NTO_CHF_THREAD_DEATH                 0x0004
#define _NTO_CHF_DISCONNECT                   0x0008
#define _NTO_CHF_NET_MSG                      0x0010
#define _NTO_CHF_SENDER_LEN                   0x0020
#define _NTO_CHF_COID_DISCONNECT              0x0040
#define _NTO_CHF_REPLY_LEN                    0x0080
#define _NTO_SIDE_CHANNEL                     0x40000000
#define _NTO_INTR_FLAGS_PROCESS               0x04
#define _NTO_INTR_FLAGS_TRK_MSK               0x08
#define _NTO_COF_CLOEXEC                      0x0001
#define _NTO_COF_DEAD                         0x0002
#define _NTO_COF_NOSHARE                      0x0040
#define _NTO_COF_NETCON                       0x0080
#define _NTO_COF_NONBLOCK                     0x0100
#define _NTO_COF_ASYNC                        0x0200
#define _NTO_COF_GLOBAL                       0x0400
#define _NTO_CHF_STICKY                       0x0100
#define _NTO_CHF_ASYNC_NONBLOCK               0x0200
#define _NTO_CHF_ASYNC                        0x0400
#define _NTO_CHF_GLOBAL                       0x0800
#define _NTO_TCTL_THREADS_HOLD                2
#define _NTO_TCTL_THREADS_CONT                3
#define _NTO_TCTL_ALIGN_FAULT                 5
#define _NTO_TCTL_RUNMASK_GET_AND_SET         6
#define _NTO_TCTL_PERFCOUNT                   7
#define _NTO_TCTL_ONE_THREAD_HOLD             8
#define _NTO_TCTL_ONE_THREAD_CONT             9
#define _NTO_TCTL_RUNMASK_GET_AND_SET_INHERIT 10
#define _NTO_INTR_CLASS_EXTERNAL              0
#define _NTO_INTR_CLASS_SYNTHETIC             0x7fff0000
#define _NTO_INTR_SPARE                       0x7fffffff
#define _NTO_TIMEOUT_MASK                     0x00ffffff
#define _NTO_TIMEOUT_ACTIVE                   0x01000000
#define _NTO_TIMEOUT_IMMEDIATE                0x02000000
#define _NTO_INTR_FLAGS_END                   0x01

#define _PULSE_TYPE             0
#define _PULSE_SUBTYPE          0
#define _PULSE_CODE_UNBLOCK     (-32)
#define _PULSE_CODE_DISCONNECT  (-33)
#define _PULSE_CODE_THREADDEATH (-34)
#define _PULSE_CODE_COIDDEATH   (-35)
#define _PULSE_CODE_NET_ACK     (-36)
#define _PULSE_CODE_NET_UNBLOCK (-37)
#define _PULSE_CODE_NET_DETACH  (-38)
#define _PULSE_CODE_MINAVAIL    0
#define _PULSE_CODE_MAXAVAIL    127

/* TimerTimeout(): the kernel states a call may time out in, as bits (STATE_ in <sys/procfs.h>) */
#define _NTO_TIMEOUT_RECEIVE     (1 << 5)
#define _NTO_TIMEOUT_SEND        (1 << 4)
#define _NTO_TIMEOUT_REPLY       (1 << 6)
#define _NTO_TIMEOUT_SIGSUSPEND  (1 << 10)
#define _NTO_TIMEOUT_SIGWAITINFO (1 << 11)
#define _NTO_TIMEOUT_NANOSLEEP   (1 << 12)
#define _NTO_TIMEOUT_MUTEX       (1 << 13)
#define _NTO_TIMEOUT_CONDVAR     (1 << 14)
#define _NTO_TIMEOUT_JOIN        (1 << 15)
#define _NTO_TIMEOUT_INTR        (1 << 16)
#define _NTO_TIMEOUT_SEM         (1 << 17)

struct _msg_info {
	_Uint32t nd;
	_Uint32t srcnd;
	pid_t    pid;
	_Int32t  tid;
	_Int32t  chid;
	_Int32t  scoid;
	_Int32t  coid;
	_Int32t  msglen;
	_Int32t  srcmsglen;
	_Int32t  dstmsglen;
	_Int16t  priority;
	_Int16t  flags;
	_Uint32t reserved;
};
#define _server_info _msg_info

struct _pulse {
	_Uint16t     type;
	_Uint16t     subtype;
	_Int8t       code;
	_Uint8t      zero[3];
	union sigval value;
	_Int32t      scoid;
};

struct _itimer {
	_Uint64t nsec;
	_Uint64t interval_nsec;
};

struct _timer_info {
	struct _itimer  itime;
	struct _itimer  otime;
	_Uint32t        flags;
	_Int32t         tid;
	_Int32t         notify;
	clockid_t       clockid;
	_Uint32t        overruns;
	struct sigevent event;
};

struct _sched_info {
	int      priority_min;
	int      priority_max;
	_Uint64t interval;
	int      priority_priv;
	int      reserved[11];
};

struct _cred_info {
	uid_t    ruid;
	uid_t    euid;
	uid_t    suid;
	gid_t    rgid;
	gid_t    egid;
	gid_t    sgid;
	_Uint32t ngroups;
	gid_t    grouplist[8];
};

struct _client_info {
	_Uint32t          nd;
	pid_t             pid;
	pid_t             sid;
	_Uint32t          flags;
	struct _cred_info cred;
};

struct _sync_attr {
	int protocol;
	int flags;
	int prioceiling;
	int clockid;
	int __rsvd[4];
};
typedef struct _sync_attr sync_attr_t;
struct intrspin {
	volatile unsigned value;
};
typedef struct intrspin intrspin_t;
struct _clockadjust {
	unsigned long tick_count;
	long          tick_nsec_inc;
};
struct _clockperiod {
	unsigned long nsec;
	long          fract;
};

#define __SH4QNX_TMU_PAGE 0x7bff8000u
#define __SH4QNX_TCOR1    0x14
#define __SH4QNX_TCNT1    0x18

static __inline__ unsigned long long ClockCycles(void)
{
	unsigned tcor =
		*(volatile unsigned *)(__SH4QNX_TMU_PAGE + __SH4QNX_TCOR1);
	unsigned tcnt =
		*(volatile unsigned *)(__SH4QNX_TMU_PAGE + __SH4QNX_TCNT1);

	return (unsigned long long)(tcor - tcnt) << 32;
}

__QNX_BEGIN_DECLS

int ThreadCtl(int cmd, void *data);
int ThreadCtl_r(int cmd, void *data);
int ThreadCreate(pid_t pid, void *(*fn)(void *), void *arg,
                 const pthread_attr_t *attr);
int ThreadCreate_r(pid_t pid, void *(*fn)(void *), void *arg,
                   const pthread_attr_t *attr);
int ThreadDestroy(int tid, int priority, void *status);
int ThreadDestroy_r(int tid, int priority, void *status);
int ThreadDetach(int tid);
int ThreadDetach_r(int tid);
int ThreadJoin(int tid, void **status);
int ThreadJoin_r(int tid, void **status);
int ThreadCancel(int tid, void (*canstub)(void));
int ThreadCancel_r(int tid, void (*canstub)(void));

int ChannelCreate(unsigned flags);
int ChannelCreate_r(unsigned flags);
int ChannelDestroy(int chid);
int ChannelDestroy_r(int chid);
int ConnectAttach(_Uint32t nd, pid_t pid, int chid, unsigned index, int flags);
int ConnectAttach_r(_Uint32t nd, pid_t pid, int chid, unsigned index,
                    int flags);
int ConnectDetach(int coid);
int ConnectDetach_r(int coid);
int ConnectServerInfo(pid_t pid, int coid, struct _server_info *info);
int ConnectServerInfo_r(pid_t pid, int coid, struct _server_info *info);
int ConnectClientInfo(int scoid, struct _client_info *info, int ngroups);
int ConnectClientInfo_r(int scoid, struct _client_info *info, int ngroups);
int ConnectFlags(pid_t pid, int coid, unsigned mask, unsigned bits);
int ConnectFlags_r(pid_t pid, int coid, unsigned mask, unsigned bits);

int MsgSend(int coid, const void *smsg, int sbytes, void *rmsg, int rbytes);
int MsgSend_r(int coid, const void *smsg, int sbytes, void *rmsg, int rbytes);
int MsgSendnc(int coid, const void *smsg, int sbytes, void *rmsg, int rbytes);
int MsgSendnc_r(int coid, const void *smsg, int sbytes, void *rmsg, int rbytes);
int MsgSendv(int coid, const iov_t *siov, int sparts, const iov_t *riov,
             int rparts);
int MsgSendv_r(int coid, const iov_t *siov, int sparts, const iov_t *riov,
               int rparts);
int MsgSendvnc(int coid, const iov_t *siov, int sparts, const iov_t *riov,
               int rparts);
int MsgSendvnc_r(int coid, const iov_t *siov, int sparts, const iov_t *riov,
                 int rparts);
int MsgSendsv(int coid, const void *smsg, int sbytes, const iov_t *riov,
              int rparts);
int MsgSendsv_r(int coid, const void *smsg, int sbytes, const iov_t *riov,
                int rparts);
int MsgSendsvnc(int coid, const void *smsg, int sbytes, const iov_t *riov,
                int rparts);
int MsgSendsvnc_r(int coid, const void *smsg, int sbytes, const iov_t *riov,
                  int rparts);
int MsgSendvs(int coid, const iov_t *siov, int sparts, void *rmsg, int rbytes);
int MsgSendvs_r(int coid, const iov_t *siov, int sparts, void *rmsg,
                int rbytes);
int MsgSendvsnc(int coid, const iov_t *siov, int sparts, void *rmsg,
                int rbytes);
int MsgSendvsnc_r(int coid, const iov_t *siov, int sparts, void *rmsg,
                  int rbytes);
int MsgReceive(int chid, void *msg, int bytes, struct _msg_info *info);
int MsgReceive_r(int chid, void *msg, int bytes, struct _msg_info *info);
int MsgReceivev(int chid, const iov_t *riov, int rparts,
                struct _msg_info *info);
int MsgReceivev_r(int chid, const iov_t *riov, int rparts,
                  struct _msg_info *info);
int MsgReceivePulse(int chid, void *pulse, int bytes, struct _msg_info *info);
int MsgReceivePulse_r(int chid, void *pulse, int bytes, struct _msg_info *info);
int MsgReceivePulsev(int chid, const iov_t *riov, int rparts,
                     struct _msg_info *info);
int MsgReceivePulsev_r(int chid, const iov_t *riov, int rparts,
                       struct _msg_info *info);
int MsgReply(int rcvid, int status, const void *msg, int bytes);
int MsgReply_r(int rcvid, int status, const void *msg, int bytes);
int MsgReplyv(int rcvid, int status, const iov_t *riov, int rparts);
int MsgReplyv_r(int rcvid, int status, const iov_t *riov, int rparts);
int MsgError(int rcvid, int error);
int MsgError_r(int rcvid, int error);
int MsgRead(int rcvid, void *msg, int bytes, int offset);
int MsgRead_r(int rcvid, void *msg, int bytes, int offset);
int MsgReadv(int rcvid, const iov_t *riov, int rparts, int offset);
int MsgReadv_r(int rcvid, const iov_t *riov, int rparts, int offset);
int MsgWrite(int rcvid, const void *msg, int bytes, int offset);
int MsgWrite_r(int rcvid, const void *msg, int bytes, int offset);
int MsgWritev(int rcvid, const iov_t *iov, int parts, int offset);
int MsgWritev_r(int rcvid, const iov_t *iov, int parts, int offset);
int MsgInfo(int rcvid, struct _msg_info *info);
int MsgInfo_r(int rcvid, struct _msg_info *info);
int MsgCurrent(int rcvid);
int MsgCurrent_r(int rcvid);
int MsgSendPulse(int coid, int priority, int code, int value);
int MsgSendPulse_r(int coid, int priority, int code, int value);
int MsgDeliverEvent(int rcvid, const struct sigevent *event);
int MsgDeliverEvent_r(int rcvid, const struct sigevent *event);
int MsgVerifyEvent(int rcvid, const struct sigevent *event);
int MsgVerifyEvent_r(int rcvid, const struct sigevent *event);
int MsgKeyData(int rcvid, int op, _Uint32t key, _Uint32t *newkey,
               const iov_t *iov, int parts);
int MsgKeyData_r(int rcvid, int op, _Uint32t key, _Uint32t *newkey,
                 const iov_t *iov, int parts);

int SignalKill(_Uint32t nd, pid_t pid, int tid, int signo, int code, int value);
int SignalKill_r(_Uint32t nd, pid_t pid, int tid, int signo, int code,
                 int value);
int SignalProcmask(pid_t pid, int tid, int how, const sigset_t *set,
                   sigset_t *old);
int SignalProcmask_r(pid_t pid, int tid, int how, const sigset_t *set,
                     sigset_t *old);
int SignalSuspend(const sigset_t *set);
int SignalSuspend_r(const sigset_t *set);
int SignalWaitinfo(const sigset_t *set, siginfo_t *info);
int SignalWaitinfo_r(const sigset_t *set, siginfo_t *info);
int SignalAction(pid_t pid, void (*sigstub)(void), int signo,
                 const struct sigaction *act, struct sigaction *old);
int SignalAction_r(pid_t pid, void (*sigstub)(void), int signo,
                   const struct sigaction *act, struct sigaction *old);

int  InterruptAttach(int intr, const struct sigevent *(*handler)(void *, int),
                     const void *area, int size, unsigned flags);
int  InterruptAttach_r(int intr, const struct sigevent *(*handler)(void *, int),
                       const void *area, int size, unsigned flags);
int  InterruptAttachEvent(int intr, const struct sigevent *event,
                          unsigned flags);
int  InterruptAttachEvent_r(int intr, const struct sigevent *event,
                            unsigned flags);
int  InterruptDetach(int id);
int  InterruptDetach_r(int id);
int  InterruptWait(int flags, const _Uint64t *timeout);
int  InterruptWait_r(int flags, const _Uint64t *timeout);
int  InterruptMask(int intr, int id);
int  InterruptUnmask(int intr, int id);
void InterruptDisable(void);
void InterruptEnable(void);
void InterruptLock(intrspin_t *spin);
void InterruptUnlock(intrspin_t *spin);

int ClockTime(clockid_t id, const _Uint64t *nsec, _Uint64t *old);
int ClockTime_r(clockid_t id, const _Uint64t *nsec, _Uint64t *old);
int ClockAdjust(clockid_t id, const struct _clockadjust *adj,
                struct _clockadjust *old);
int ClockAdjust_r(clockid_t id, const struct _clockadjust *adj,
                  struct _clockadjust *old);
int ClockPeriod(clockid_t id, const struct _clockperiod *p,
                struct _clockperiod *old, int reserved);
int ClockPeriod_r(clockid_t id, const struct _clockperiod *p,
                  struct _clockperiod *old, int reserved);
int ClockId(pid_t pid, int tid);
int ClockId_r(pid_t pid, int tid);

int TimerCreate(clockid_t id, const struct sigevent *event);
int TimerCreate_r(clockid_t id, const struct sigevent *event);
int TimerDestroy(timer_t id);
int TimerDestroy_r(timer_t id);
int TimerSettime(timer_t id, int flags, const struct _itimer *itime,
                 struct _itimer *old);
int TimerSettime_r(timer_t id, int flags, const struct _itimer *itime,
                   struct _itimer *old);
int TimerInfo(pid_t pid, timer_t id, int flags, struct _timer_info *info);
int TimerInfo_r(pid_t pid, timer_t id, int flags, struct _timer_info *info);
int TimerAlarm(clockid_t id, const struct _itimer *itime, struct _itimer *old);
int TimerAlarm_r(clockid_t id, const struct _itimer *itime,
                 struct _itimer *old);
int TimerTimeout(clockid_t id, int flags, const struct sigevent *event,
                 const _Uint64t *ntime, _Uint64t *otime);
int TimerTimeout_r(clockid_t id, int flags, const struct sigevent *event,
                   const _Uint64t *ntime, _Uint64t *otime);

int SyncTypeCreate(unsigned type, sync_t *sync, const struct _sync_attr *attr);
int SyncTypeCreate_r(unsigned type, sync_t *sync,
                     const struct _sync_attr *attr);
int SyncDestroy(sync_t *sync);
int SyncDestroy_r(sync_t *sync);
int SyncCtl(int cmd, sync_t *sync, void *data);
int SyncCtl_r(int cmd, sync_t *sync, void *data);
int SyncMutexEvent(sync_t *sync, struct sigevent *event);
int SyncMutexEvent_r(sync_t *sync, struct sigevent *event);
int SyncMutexLock(sync_t *sync);
int SyncMutexLock_r(sync_t *sync);
int SyncMutexUnlock(sync_t *sync);
int SyncMutexUnlock_r(sync_t *sync);
int SyncMutexRevive(sync_t *sync);
int SyncMutexRevive_r(sync_t *sync);
int SyncCondvarWait(sync_t *sync, sync_t *mutex);
int SyncCondvarWait_r(sync_t *sync, sync_t *mutex);
int SyncCondvarSignal(sync_t *sync, int all);
int SyncCondvarSignal_r(sync_t *sync, int all);
int SyncSemPost(sync_t *sync);
int SyncSemPost_r(sync_t *sync);
int SyncSemWait(sync_t *sync, int tryto);
int SyncSemWait_r(sync_t *sync, int tryto);

int SchedYield(void);
int SchedYield_r(void);
int SchedGet(pid_t pid, int tid, struct sched_param *param);
int SchedGet_r(pid_t pid, int tid, struct sched_param *param);
int SchedSet(pid_t pid, int tid, int policy, const struct sched_param *param);
int SchedSet_r(pid_t pid, int tid, int policy, const struct sched_param *param);
int SchedInfo(pid_t pid, int policy, struct _sched_info *info);
int SchedInfo_r(pid_t pid, int policy, struct _sched_info *info);
int SchedCtl(int cmd, void *data, size_t length);
int SchedCtl_r(int cmd, void *data, size_t length);

__QNX_END_DECLS

#endif /* _SYS_NEUTRINO_H_INCLUDED */
