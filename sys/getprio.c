#include <lab0.h>
/* getprio.c - getprio */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>
/*------------------------------------------------------------------------
 * getprio -- return the scheduling priority of a given process
 *------------------------------------------------------------------------
 */
static SYSCALL getprio_impl(int pid)
{
	STATWORD ps;    
	struct	pentry	*pptr;

	disable(ps);
	if (isbadpid(pid) || (pptr = &proctab[pid])->pstate == PRFREE) {
		restore(ps);
		return(SYSERR);
	}
	restore(ps);
	return(pptr->pprio);
}

SYSCALL getprio(int pid)
{
    struct syscall_trace trace = syscall_trace_begin(SYSCALL_GETPRIO);
    int result = getprio_impl(pid);
    syscall_trace_end(SYSCALL_GETPRIO, trace);
    return result;
}
