#pragma once

#include "process/thread/master.h"
#include <stdint.h>

/// @brief Specification of the [task state segment](https://wiki.osdev.org/Task_State_Segment#Protected_Mode).
// TODO: Add documentation.
typedef struct __attribute__((packed))
{
    uint32_t PreviousTaskSegmentSelector;

    /// @brief The stack pointer to go to for privilege level change to ring 0.
    void *ESP0;

    /// @brief The stack segment to use for privilege level change to ring 0.
    uint32_t SS0;

    /// @brief The stack pointer to go to for privilege level change to ring 1.
    void *ESP1;

    /// @brief The stack segment to use for privilege level change to ring 1.
    uint32_t SS1;

    /// @brief The stack pointer to go to for privilege level change to ring 2.
    void *ESP2;

    /// @brief The stack segment to use for privilege level change to ring 2.
    uint32_t SS2;

    uint32_t CR3;
    void *EIP;
    EFlags EFLAGS;

    uint32_t EAX, ECX, EDX, EBX;
    uint32_t ESP, EBP;
    uint32_t ESI, EDI;

    uint32_t ES, CS, SS, DS, FS, GS;
    uint32_t LDTR;

    /// @brief Must only set or clear its lowest bit, as it is a flag.
    uint16_t DebugTrap;
    uint16_t IOBitmapOffset;

    uint32_t SSP;
} TaskStateSegment;

/// @brief Information about the task state segment.
typedef struct
{
    /// @brief The selector for the task state segment.
    const uint32_t Selector;

    /// @brief The location of the task state segment.
    TaskStateSegment const *TSS;
} TSSObject;

/// @brief Creates a task state segment in memory and appends it into the GDT.
/// @return The location of the task state segment.
TSSObject create_tss();

/// @brief Loads the task state segment.
/// @param object The task state segment to load.
__attribute__((__cdecl__)) extern void load_tss(TSSObject object);
