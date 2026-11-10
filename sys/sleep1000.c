#include <lab0.h>
/* sleep1000.c - sleep1000 */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <q.h>
#include <sleep.h>
#include <stdio.h>
/*------------------------------------------------------------------------
 * sleep1000 --  delay the caller for a time specified in 1/100 of seconds
 *------------------------------------------------------------------------
 */
static SYSCALL sleep1000_impl(int n)
{
	STATWORD ps;    

	if (n < 0  || clkruns==0)
	         return(SYSERR);
	disable(ps);
	if (n == 0) {		/* sleep1000(0) -> end time slice */
	        ;
	} else {
		insertd(currpid,clockq,n);
		slnempty = TRUE;
		sltop = &q[q[clockq].qnext].qkey;
		proctab[currpid].pstate = PRSLEEP;
	}
	resched();
        restore(ps);
	return(OK);
}

SYSCALL sleep1000(int n)
{
    struct syscall_trace trace = syscall_trace_begin(SYSCALL_SLEEP1000);
    int result = sleep1000_impl(n);
    syscall_trace_end(SYSCALL_SLEEP1000, trace);
    return result;
}
