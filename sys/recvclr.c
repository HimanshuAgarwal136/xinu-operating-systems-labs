#include <lab0.h>
/* recvclr.c - recvclr */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>
/*------------------------------------------------------------------------
 *  recvclr  --  clear messages, returning waiting message (if any)
 *------------------------------------------------------------------------
 */
static SYSCALL recvclr_impl()
{
	STATWORD ps;    
	WORD	msg;

	disable(ps);
	if (proctab[currpid].phasmsg) {
		proctab[currpid].phasmsg = 0;
		msg = proctab[currpid].pmsg;
	} else
		msg = OK;
	restore(ps);
	return(msg);
}

SYSCALL recvclr(void)
{
    struct syscall_trace trace = syscall_trace_begin(SYSCALL_RECVCLR);
    int result = recvclr_impl();
    syscall_trace_end(SYSCALL_RECVCLR, trace);
    return result;
}
