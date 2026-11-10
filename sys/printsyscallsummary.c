#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>
#include <lab0.h>

static struct syscall_stats stats[NPROC][SYSCALL_COUNT];
static int tracing_enabled = 0;
static unsigned long generation = 0;
extern volatile unsigned long ctr1000;

static const char *syscall_names[SYSCALL_COUNT] = {
    "freemem", "chprio", "getpid", "getprio", "gettime", "kill",
    "receive", "recvclr", "recvtim", "resume", "scount", "sdelete",
    "send", "setdev", "setnok", "screate", "signal", "signaln",
    "sleep", "sleep10", "sleep100", "sleep1000", "sreset", "stacktrace",
    "suspend", "unsleep", "wait"
};

void syscallsummary_start(void)
{
    STATWORD ps;
    int pid, id;
    disable(ps);
    tracing_enabled = 0;
    generation++;
    for (pid = 0; pid < NPROC; pid++) {
        for (id = 0; id < SYSCALL_COUNT; id++) {
            stats[pid][id].count = 0;
            stats[pid][id].total_time = 0;
            stats[pid][id].completed = 0;
        }
    }
    tracing_enabled = 1;
    restore(ps);
}

void syscallsummary_stop(void)
{
    STATWORD ps;
    disable(ps);
    tracing_enabled = 0;
    restore(ps);
}

struct syscall_trace syscall_trace_begin(int syscall_id)
{
    STATWORD ps;
    struct syscall_trace trace;
    disable(ps);
    trace.pid = currpid;
    trace.active = tracing_enabled;
    trace.generation = generation;
    trace.started = ctr1000;
    if (trace.active)
        stats[trace.pid][syscall_id].count++;
    restore(ps);
    return trace;
}

void syscall_trace_end(int syscall_id, struct syscall_trace trace)
{
    STATWORD ps;
    disable(ps);
    if (trace.active && tracing_enabled && trace.generation == generation) {
        stats[trace.pid][syscall_id].total_time += ctr1000 - trace.started;
        stats[trace.pid][syscall_id].completed++;
    }
    restore(ps);
}

void printsyscallsummary(void)
{
    int pid, id, printed;
    unsigned long count, completed, total;
    STATWORD ps;
    kprintf("void printsyscallsummary()\n");
    for (pid = 0; pid < NPROC; pid++) {
        printed = 0;
        for (id = 0; id < SYSCALL_COUNT; id++) {
            disable(ps);
            count = stats[pid][id].count;
            completed = stats[pid][id].completed;
            total = stats[pid][id].total_time;
            restore(ps);
            if (count == 0)
                continue;
            if (!printed) {
                kprintf("Process [pid:%d]\n", pid);
                printed = 1;
            }
            if (completed)
                kprintf("    Syscall: sys_%s, count: %d, average execution time: %d (ms)\n",
                        syscall_names[id], count, total / completed);
            else
                kprintf("    Syscall: sys_%s, count: %d, average execution time: unavailable\n",
                        syscall_names[id], count);
        }
    }
}
