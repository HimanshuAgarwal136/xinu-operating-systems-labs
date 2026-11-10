#include <lab0.h>
/* setnok.c - setnok */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>
/*------------------------------------------------------------------------
 *  setnok  -  set next-of-kin (notified at death) for a given process
 *------------------------------------------------------------------------
 */
static SYSCALL setnok_impl(int nok, int pid)
{
	STATWORD ps;    
	struct	pentry	*pptr;

	disable(ps);
	if (isbadpid(pid)) {
		restore(ps);
		return(SYSERR);
	}
	pptr = &proctab[pid];
	pptr->pnxtkin = nok;
	restore(ps);
	return(OK);
}

SYSCALL setnok(int nok, int pid)
{
    struct syscall_trace trace = syscall_trace_begin(SYSCALL_SETNOK);
    int result = setnok_impl(nok, pid);
    syscall_trace_end(SYSCALL_SETNOK, trace);
    return result;
}
