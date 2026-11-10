#include <conf.h>
#include <kernel.h>
#include <stdio.h>

void printsegaddress(void){
    extern int etext;
    extern int edata;
    extern int _end;

    // print the boundary address and values and 4 bytes before and after for text, data and end
    int *current;
    int *prev;
    int *next;

    kprintf("Text segment:\n");
    current = &etext;
    prev = current - 1;
    next = current + 1;

    kprintf("Previous Address: 0x%08x | Value (Hex): 0x%08X | Value (Dec): %d\n", 
           (unsigned int)prev, *prev, *prev);

    kprintf("Boundary Address: 0x%08x | Value (Hex): 0x%08X | Value (Dec): %d\n", 
           (unsigned int)current, *current, *current);

    kprintf("Next Address:     0x%08x | Value (Hex): 0x%08X | Value (Dec): %d\n", 
           (unsigned int)next, *next, *next);

    kprintf("Data segment:\n");
    current = &edata;
    prev = current - 1;
    next = current + 1;

    kprintf("Previous Address: 0x%08x | Value (Hex): 0x%08X | Value (Dec): %d\n", 
           (unsigned int)prev, *prev, *prev);

    kprintf("Boundary Address: 0x%08x | Value (Hex): 0x%08X | Value (Dec): %d\n", 
           (unsigned int)current, *current, *current);

    kprintf("Next Address:     0x%08x | Value (Hex): 0x%08X | Value (Dec): %d\n", 
           (unsigned int)next, *next, *next);

    kprintf("BSS segment:\n");
    current = &_end;
    prev = current - 1;
    next = current + 1;

    kprintf("Previous Address: 0x%08x | Value (Hex): 0x%08X | Value (Dec): %d\n", 
           (unsigned int)prev, *prev, *prev);

    kprintf("Boundary Address: 0x%08x | Value (Hex): 0x%08X | Value (Dec): %d\n", 
           (unsigned int)current, *current, *current);

    kprintf("Next Address:     0x%08x | Value (Hex): 0x%08X | Value (Dec): %d\n", 
           (unsigned int)next, *next, *next);
}