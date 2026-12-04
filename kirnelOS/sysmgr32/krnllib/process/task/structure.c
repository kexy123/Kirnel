#include "structure.h"
#include "memmgr/gdt/gdt.h"
#include "memmgr/gdt/master.h"
#include "memmgr/kernel_virtual_layout.h"
#include "memory/memory.h"
#include <stdint.h>

TSSObject create_tss()
{
    TaskStateSegment *location = allocate_empty(sizeof(TaskStateSegment));
    *location = (TaskStateSegment){
        .ESP0 = kernelStack1End.Address,
        .SS0 = kernelDataSegment,
    };

    uint32_t segmentSelector = append_segment((uint32_t)location, sizeof(TaskStateSegment) - 1, (SegmentAttributes){.Raw = 0b10001001}, 0, 0);
    return (TSSObject){
        .Selector = segmentSelector,
        .TSS = location,
    };
}
