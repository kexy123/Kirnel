#pragma once

#include <stdint.h>

/// @brief List of memory segment types.
typedef enum : uint32_t
{
    /// @brief The memory is usable to code in the operating system.
    Usable = 1,

    /// @brief The memory is reserved to hardware components.
    Reserved = 2,

    /// @brief Memory that can be used after the [ACPI](https://en.wikipedia.org/wiki/ACPI) reads them.
    ACPIReclaimable = 3,

    /// @brief Memory that must be preserved by the [ACPI](https://en.wikipedia.org/wiki/ACPI).
    ACPINVS = 4,

    /// @brief Unusable memory and must be avoided.
    Unusable = 5,

    /// @brief Memory that must be accepted before use.
    Unaccepted = 6
} MemorySegmentType;

/// @brief A memory segment entry.
typedef struct __attribute__((packed))
{
    /// @brief The starting address of the segment entry.
    uint64_t BaseAddress;

    /// @brief The length of the segment.
    uint64_t SegmentLength;

    /// @brief The memory segment type.
    MemorySegmentType RegionType;

    /// @brief Extended attributes by the [ACPI](https://en.wikipedia.org/wiki/ACPI).
    uint32_t ExtendedAttributes;
} MemorySegmentEntry;

extern const MemorySegmentEntry *const memorySegments;

/// @brief The number of memory segments.
extern uint32_t numSegments;

/// @brief The start of the physical memory.
extern uint32_t memoryStart;

/// @brief The end of the physical memory.
extern uint32_t memoryEnd;

/// @brief Analyses the memory segments given by the BIOS.
void analyse_mem_segments();
