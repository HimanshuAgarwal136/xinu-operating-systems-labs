#include <lab0.h>
/* setdev.c - setdev */

#include <conf.h>
#include <kernel.h>
#include <proc.h>
/*------------------------------------------------------------------------
 *  setdev  -  set the two device entries in the process table entry
 *------------------------------------------------------------------------
 */
static SYSCALL setdev_impl(int pid, int dev1, int dev2)
{
	short	*nxtdev;

	if (isbadpid(pid))
		return(SYSERR);
	nxtdev = (short *) proctab[pid].pdevs;
	*nxtdev++ = dev1;
	*nxtdev = dev2;
	return(OK);
}

SYSCALL setdev(int pid, int dev1, int dev2)
{
    struct syscall_trace trace = syscall_trace_begin(SYSCALL_SETDEV);
    int result = setdev_impl(pid, dev1, dev2);
    syscall_trace_end(SYSCALL_SETDEV, trace);
    return result;
}
