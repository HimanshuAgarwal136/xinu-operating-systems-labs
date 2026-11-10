#ifndef LAB0_H
#define LAB0_H

struct syscall_stats {
    unsigned long count;
    unsigned long total_time;
    unsigned long completed;
};

enum syscall_id {
    SYSCALL_FREEMEM,
    SYSCALL_CHPRIO,
    SYSCALL_GETPID,
    SYSCALL_GETPRIO,
    SYSCALL_GETTIME,
    SYSCALL_KILL,
    SYSCALL_RECEIVE,
    SYSCALL_RECVCLR,
    SYSCALL_RECVTIM,
    SYSCALL_RESUME,
    SYSCALL_SCOUNT,
    SYSCALL_SDELETE,
    SYSCALL_SEND,
    SYSCALL_SETDEV,
    SYSCALL_SETNOK,
    SYSCALL_SCREATE,
    SYSCALL_SIGNAL,
    SYSCALL_SIGNALN,
    SYSCALL_SLEEP,
    SYSCALL_SLEEP10,
    SYSCALL_SLEEP100,
    SYSCALL_SLEEP1000,
    SYSCALL_SRESET,
    SYSCALL_STACKTRACE,
    SYSCALL_SUSPEND,
    SYSCALL_UNSLEEP,
    SYSCALL_WAIT,
    SYSCALL_COUNT
};
    
struct syscall_trace {
    int pid;
    unsigned long started;
    unsigned long generation;
    int active;
};

struct syscall_trace syscall_trace_begin(int syscall_id);
void syscall_trace_end(int syscall_id, struct syscall_trace trace);
void syscallsummary_start(void);
void syscallsummary_stop(void);
void printsyscallsummary(void);

#endif
