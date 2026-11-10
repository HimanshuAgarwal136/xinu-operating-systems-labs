#include <conf.h>
#include <kernel.h>
#include <stdio.h>

void printtos(void)
{
    unsigned long *frame;
    unsigned long *before;
    unsigned long *after;
    unsigned long *item;
    unsigned long values[4];
    int count;
    int i;

    // This assumes the compiler uses the usual 32-bit x86 frame pointer.
    asm("movl %%ebp, %0" : "=r"(frame));
    asm volatile("movl %%esp, %0" : "=r"(item));
    after = frame + 1;
    before = frame + 2;

    // Save the values before printing, which also uses the stack.
    for (count = 0; count < 4 && item + count < after; count++)
        values[count] = item[count];

    kprintf("void printtos()\n");
    kprintf("Before[0x%08X]: 0x%08X\n", (unsigned long)before, *before);
    kprintf("After [0x%08X]: 0x%08X\n", (unsigned long)after, *after);

    for (i = 0; i < count; i++)
        kprintf("    element[0x%08X]: 0x%08X\n",
                (unsigned long)(item + i), values[i]);
}
