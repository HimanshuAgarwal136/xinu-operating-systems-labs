#include <lab0.h>
/* signal.c - signal */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <q.h>
#include <sem.h>
#include <stdio.h>
/*------------------------------------------------------------------------
 * signal  --  signal a semaphore, releasing one waiting process
 *------------------------------------------------------------------------
 */
static SYSCALL signal_impl(int sem)
{
	STATWORD ps;    
	register struct	sentry	*sptr;

	disable(ps);
	if (isbadsem(sem) || (sptr= &semaph[sem])->sstate==SFREE) {
		restore(ps);
		return(SYSERR);
	}
	if ((sptr->semcnt++) < 0)
		ready(getfirst(sptr->sqhead), RESCHYES);
	restore(ps);
	return(OK);
}

SYSCALL signal(int sem)
{
    struct syscall_trace trace = syscall_trace_begin(SYSCALL_SIGNAL);
    int result = signal_impl(sem);
    syscall_trace_end(SYSCALL_SIGNAL, trace);
    return result;
}
