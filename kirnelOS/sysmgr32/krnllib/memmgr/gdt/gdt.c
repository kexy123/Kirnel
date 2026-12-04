#include "gdt.h"
#include "memmgr/kernel_virtual_layout.h"
#include "memmgr/paging/paging.h"
#include "memory/memcopy.h"
#include <stdint.h>
#include <stdbool.h>

/// @brief The location of the global descriptor table.
DescriptorTable *table;

/// @brief The descriptor defining metadata of the global descriptor table.
TableDescriptorRegister *memDescriptor;

/// @brief The number of entries in the current descriptor table.
uint16_t maxEntries;

/// @brief Loads the given global descriptor table to the CPU.
/// @param descriptor The descriptor of the global descriptor table.
__attribute__((__cdecl__)) extern void load_gdt(TableDescriptorRegister *descriptor);

void generate_descriptor()
{
    map_to_free(selfMemorySpace, kernelGDT, 1, 1, 0, 1);
    memDescriptor = (TableDescriptorRegister *)kernelGDT.Address;
    memDescriptor->SegmentStart = table = (DescriptorTable *)(kernelGDT.Raw + sizeof(TableDescriptorRegister));

    // Zero-fill the first entry.
    zero_fill(table, sizeof(SegmentEntry));

    maxEntries = 1;
    memDescriptor->Length = sizeof(SegmentEntry) - 1;
}

void check_descriptor()
{
    memDescriptor = (TableDescriptorRegister *)kernelGDT.Address;
    table = memDescriptor->SegmentStart;

    maxEntries = memDescriptor->Length / sizeof(SegmentEntry) + 1;
}

uint16_t append_segment(uint32_t base, uint32_t limit, SegmentAttributes attributes, bool granular, SegmentSize size)
{
    (*table)[maxEntries] = (SegmentEntry){
        .LimitLow = (uint16_t)limit, // Extract low 16 bits of the limit.
        .BaseLow = base & 0x00FFFFFF,      // Extract low 24 bits of the base.
        .Attributes = attributes,
        .LimitHigh = (limit >> 16) & 0x000F, // Extract next 4 bits of the limit.

        .LongMode = size == Bits64,
        .DescriptorSize = size == Bits32,
        .Granularity = granular,

        .BaseHigh = base >> 24, // Extract last 8 bits of the base.
    };

    maxEntries++;
    memDescriptor->Length = maxEntries * sizeof(SegmentEntry) - 1;

    load_gdt(memDescriptor);

    return ((maxEntries - 1) * sizeof(SegmentEntry)) | attributes.PrivilegeLevel;
}
