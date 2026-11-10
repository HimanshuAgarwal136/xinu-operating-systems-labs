#include <lab0.h>
/* receive.c - receive */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>
/*------------------------------------------------------------------------
 *  receive  -  wait for a message and return it
 *------------------------------------------------------------------------
 */
static SYSCALL receive_impl()
{
	STATWORD ps;    
	struct	pentry	*pptr;
	WORD	msg;

	disable(ps);
	pptr = &proctab[currpid];
	if ( !pptr->phasmsg ) {		/* if no message, wait for one	*/
		pptr->pstate = PRRECV;
		resched();
	}
	msg = pptr->pmsg;		/* retrieve message		*/
	pptr->phasmsg = FALSE;
	restore(ps);
	return(msg);
}

SYSCALL receive(void)
{
    struct syscall_trace trace = syscall_trace_begin(SYSCALL_RECEIVE);
    int result = receive_impl();
    syscall_trace_end(SYSCALL_RECEIVE, trace);
    return result;
}
