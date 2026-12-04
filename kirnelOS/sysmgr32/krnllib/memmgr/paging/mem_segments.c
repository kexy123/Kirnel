#include "mem_segments.h"
#include "memmgr/kernel_virtual_layout.h"
#include "utils/flow.h"
#include <stdint.h>

#define MEMORY_SEGMENT_START ((const MemorySegmentEntry *const)(0x00007E00))

const MemorySegmentEntry *const memorySegments = MEMORY_SEGMENT_START;

uint32_t numSegments;

uint32_t memoryStart;
uint32_t memoryEnd;

/// @brief Counts the number of memory segments.
void count_memory_segments()
{
    numSegments = 0;

    const MemorySegmentEntry *memorySegment = memorySegments;
    while (1)
    {
        if (!memorySegment->SegmentLength)
        {
            return;
        }

        memorySegment++;
        numSegments++;
    }
}

/// @brief Gets the range of memory that was specified by the BIOS.
void get_memory_range()
{
    uint32_t low = KERNEL_NULL_PTR;
    uint32_t high = 0x00000000;

    for (uint32_t i = 0; i < numSegments; i++)
    {
        // Update low if surpassed.
        if ((uint32_t)memorySegments[i].BaseAddress < low)
        {
            low = (uint32_t)memorySegments[i].BaseAddress;
        }

        // Update high if surpassed.
        if ((uint32_t)memorySegments[i].BaseAddress + (uint32_t)memorySegments[i].SegmentLength > high)
        {
            high = (uint32_t)memorySegments[i].BaseAddress + (uint32_t)memorySegments[i].SegmentLength;
        }
    }

    if (high < low)
    {
        panic();
    }

    memoryStart = low;
    memoryEnd = high;
}

void analyse_mem_segments()
{
    count_memory_segments();

    get_memory_range();
}
