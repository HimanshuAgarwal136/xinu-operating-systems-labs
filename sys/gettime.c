#include <lab0.h>
/* gettime.c - gettime */

#include <conf.h>
#include <kernel.h>
#include <date.h>

extern int getutim(unsigned long *);

/*------------------------------------------------------------------------
 *  gettime  -  get local time in seconds past Jan 1, 1970
 *------------------------------------------------------------------------
 */
static SYSCALL gettime_impl(long *timvar)
{
    /* long	now; */

	/* FIXME -- no getutim */
    return OK;
}

SYSCALL gettime(long *timvar)
{
    struct syscall_trace trace = syscall_trace_begin(SYSCALL_GETTIME);
    int result = gettime_impl(timvar);
    syscall_trace_end(SYSCALL_GETTIME, trace);
    return result;
}
