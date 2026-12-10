#pragma once

#include "utils/bitfield.h"
#include <stdint.h>

#define INTERRUPT_REQUEST_START (0x20) // The starting interrupt request vector.

/// @brief The gate type.
BITFIELD_DEFINE(idtEntryFlagsGateType);

/// @brief The CPU privilege level of this interrupt.
BITFIELD_DEFINE(idtEntryFlagsPrivilegeLevel);

/// @brief The interrupt is present. Must be set in order to be used.
BITFIELD_DEFINE(idtEntryFlagsPresent);

/// @brief The IDT entry flags.
typedef uint8_t IDTEntryFlags;

/// @brief Specification of an [interrupt descriptor table entry](https://wiki.osdev.org/Interrupt_Descriptor_Table#Gate_Descriptor).
typedef struct __attribute__((packed))
{
    /// @brief The low bits of the address to the entry point for when the interrupt is called.
    uint16_t OffsetLow;

    /// @brief The [segment selector](https://wiki.osdev.org/Segment_Selector) to use when accessing the address.
    uint16_t SegmentSelector;

    /// @brief Reserved; always 0.
    uint8_t Reserved;

    /// @brief The flags of the IDT entry.
    IDTEntryFlags Flags;

    /// @brief The high bits of the address to the entry point for when the interrupt is called.
    uint16_t OffsetHigh;
} IDTEntry;

/// @brief The descriptor for the interrupt descriptor table.
typedef struct __attribute__((packed))
{
    /// @brief The size of the interrupt descriptor table.
    uint16_t Limit;

    /// @brief The starting address of the interrupt descriptor table.
    uint32_t Base;
} IDTDescriptor;

typedef void (*InterruptFunction)(void);

/// @brief The array of interrupt descriptor table entries.
extern IDTEntry idtTable[256];

/// @brief The assigned interrupt descriptor table descriptor.
extern IDTDescriptor interruptDescriptor;

/// @brief Creates the interrupts.
void make_gates();
