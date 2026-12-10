#include "master.h"
#include "memmgr/gdt/master.h"
#include "memory/memory.h"
#include "process/master.h"
#include "utils/bitfield.h"
#include <stdint.h>

BITFIELD(eflagsCarry, 0, 1);
BITFIELD(eflagsParity, 2, 1);
BITFIELD(eflagsZero, 4, 1);
BITFIELD(eflagsSign, 6, 1);
BITFIELD(eflagsTrap, 8, 1);
BITFIELD(eflagsInterruptEnabled, 9, 1);
BITFIELD(eflagsDirection, 10, 1);
BITFIELD(eflagsOverflow, 11, 1);
BITFIELD(eflagsPrivilegeLevel, 12, 2);
BITFIELD(eflagsNestedTask, 14, 1);
BITFIELD(eflagsResume, 16, 1);
BITFIELD(eflagsVirtual8086ModeFlag, 17, 1);
BITFIELD(eflagsAlignmentCheck, 18, 1);
BITFIELD(eflagsVirtualInterrupt, 19, 1);
BITFIELD(eflagsVirtualInterruptPending, 20, 1);
BITFIELD(eflagsCanUseCPUIDInstruction, 21, 1);

/// @brief Switches to the given thread via the given CPU context.
/// @param directory The page directory to switch to.
/// @param context The CPU context to switch to.
__attribute__((__cdecl__)) extern void context_switch(PageDirectory *directory, CPUContext context);

Thread *create_thread(Process *parentProcess, void *atInstruction, void *stack)
{
    Thread *thread = (Thread *)allocate_empty(sizeof(Thread));

    thread->Master = parentProcess;
    thread->State = THREAD_STATE_READY;
    thread->Context = (CPUContext){
        .CS = userCodeSegment,

        .DS = userDataSegment,
        .ES = userDataSegment,
        .FS = userDataSegment,
        .GS = userDataSegment,
        .SS = userDataSegment,

        .ESP = stack,
        .EBP = stack,

        .EIP = atInstruction,
    };

    bit_set((uintptr_t)&thread->Context.EFLAGS, 1, eflagsInterruptEnabledBitmask);

    return thread;
}

void run_thread(Thread *thread)
{
    if (thread->State & THREAD_STATE_NOT_RUNNABLE)
    {
        return;
    }

    context_switch(thread->Master->PageDirectory, thread->Context);
}
