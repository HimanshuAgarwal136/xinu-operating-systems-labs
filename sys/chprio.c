#include <lab0.h>
/* chprio.c - chprio */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <q.h>
#include <stdio.h>
/*------------------------------------------------------------------------
 * chprio  --  change the scheduling priority of a process
 *------------------------------------------------------------------------
 */
static SYSCALL chprio_impl(int pid, int newprio)
{
	STATWORD ps;    
	struct	pentry	*pptr;

	disable(ps);
	if (isbadpid(pid) || newprio<=0 ||
	    (pptr = &proctab[pid])->pstate == PRFREE) {
		restore(ps);
		return(SYSERR);
	}
	pptr->pprio = newprio;
	restore(ps);
	return(newprio);
}

SYSCALL chprio(int pid, int newprio)
{
    struct syscall_trace trace = syscall_trace_begin(SYSCALL_CHPRIO);
    int result = chprio_impl(pid, newprio);
    syscall_trace_end(SYSCALL_CHPRIO, trace);
    return result;
}
