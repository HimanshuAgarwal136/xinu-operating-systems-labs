#include <lab0.h>
/* getpid.c - getpid */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
/*------------------------------------------------------------------------
 * getpid  --  get the process id of currently executing process
 *------------------------------------------------------------------------
 */
static SYSCALL getpid_impl()
{	
	return(currpid);
}

SYSCALL getpid(void)
{
    struct syscall_trace trace = syscall_trace_begin(SYSCALL_GETPID);
    int result = getpid_impl();
    syscall_trace_end(SYSCALL_GETPID, trace);
    return result;
}
