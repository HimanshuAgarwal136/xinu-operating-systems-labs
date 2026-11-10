#include <conf.h>
#include <kernel.h>
#include <proc.h>
#include <stdio.h>

void printprocstks(int priority)
{
    int i;
    unsigned long stack_pointer;

    for (i = 0; i < NPROC; i++) {
        if (proctab[i].pstate == PRFREE || proctab[i].pprio <= priority)
            continue;

        if (i == currpid)
            asm volatile("movl %%esp, %0" : "=r"(stack_pointer));
        else
            stack_pointer = (unsigned long)proctab[i].pesp;

        kprintf("Process [%s]\n", proctab[i].pname);
        kprintf("    pid: %d\n", i);
        kprintf("    priority: %d\n", proctab[i].pprio);
        kprintf("    base: 0x%08X\n", proctab[i].pbase);
        kprintf("    limit: 0x%08X\n", proctab[i].plimit);
        kprintf("    len: %d\n", proctab[i].pstklen);
        kprintf("    pointer: 0x%08X\n", stack_pointer);
    }
}
