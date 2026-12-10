#include "gdt.h"
#include "memmgr/kernel_virtual_layout.h"
#include "memmgr/paging/paging.h"
#include "memory/memcopy.h"
#include "utils/bitfield.h"
#include <stdbool.h>
#include <stdint.h>

BITFIELD(segmentAttributesAccessed, 0, 1);
BITFIELD(segmentAttributesReadable, 1, 1); // Readable and writable are grouped.
BITFIELD(segmentAttributesWritable, 1, 1);
BITFIELD(segmentAttributesConforming, 2, 1); // Conforming and direction are grouped.
BITFIELD(segmentAttributesDirection, 2, 1);
BITFIELD(segmentAttributesExecutable, 3, 1);
BITFIELD(segmentAttributesSystem, 4, 1);
BITFIELD(segmentAttributesPrivilegeLevel, 5, 2);
BITFIELD(segmentAttributesPresent, 7, 1);

BITFIELD(segmentFlagsLimitHigh, 0, 4);
// The bit here is reserved and always zero.
BITFIELD(segmentFlagsLongMode, 5, 1);
BITFIELD(segmentFlagsDescriptorSize, 6, 1);
BITFIELD(segmentFlagsGranularity, 7, 1);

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
        .Attributes = attributes,

        .BaseLow = (uint16_t)base,        // Extract low 16 bits of the base.
        .BaseMid = (base >> 16) & 0x00FF, // Extract next 8 bits of the base.
        .BaseHigh = base >> 24,           // Extract high 8 bits of the base.
    };

    // Set the flags.
    SegmentFlags *flags = &(*table)[maxEntries].Flags;
    bit_set(flags, (limit >> 16) & 0x000F, segmentFlagsLimitHighBitmask); // Extract high 4 bits of the limit.
    bit_set(flags, size == Bits64, segmentFlagsLongModeBitmask);
    bit_set(flags, size == Bits32, segmentFlagsDescriptorSizeBitmask);
    bit_set(flags, granular, segmentFlagsGranularityBitmask);

    maxEntries++;
    memDescriptor->Length = maxEntries * sizeof(SegmentEntry) - 1;

    load_gdt(memDescriptor);

    return ((maxEntries - 1) * sizeof(SegmentEntry)) | bit_get(attributes, segmentAttributesPrivilegeLevelBitmask);
}
