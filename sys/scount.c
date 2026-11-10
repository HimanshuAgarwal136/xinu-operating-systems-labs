#include <lab0.h>
/* scount.c - scount */

#include <conf.h>
#include <kernel.h>
#include <sem.h>
/*------------------------------------------------------------------------
 *  scount  --  return a semaphore count
 *------------------------------------------------------------------------
 */
static SYSCALL scount_impl(int sem)
{
extern	struct	sentry	semaph[];
	if (isbadsem(sem) || semaph[sem].sstate==SFREE)
		return(SYSERR);
	return(semaph[sem].semcnt);
}

SYSCALL scount(int sem)
{
    struct syscall_trace trace = syscall_trace_begin(SYSCALL_SCOUNT);
    int result = scount_impl(sem);
    syscall_trace_end(SYSCALL_SCOUNT, trace);
    return result;
}
