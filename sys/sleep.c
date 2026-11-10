#include <lab0.h>
/* sleep.c - sleep */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <q.h>
#include <sleep.h>
#include <stdio.h>
/*------------------------------------------------------------------------
 * sleep  --  delay the calling process n seconds
 *------------------------------------------------------------------------
 */
static SYSCALL sleep_impl(int n)
{
	STATWORD ps;    
	if (n<0 || clkruns==0)
		return(SYSERR);
	if (n == 0) {
	        disable(ps);
		resched();
		restore(ps);
		return(OK);
	}
	while (n >= 1000) {
		sleep10(10000);
		n -= 1000;
	}
	if (n > 0)
		sleep10(10*n);
	return(OK);
}

SYSCALL sleep(int n)
{
    struct syscall_trace trace = syscall_trace_begin(SYSCALL_SLEEP);
    int result = sleep_impl(n);
    syscall_trace_end(SYSCALL_SLEEP, trace);
    return result;
}
