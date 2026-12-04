#pragma once

#include <stdint.h>

/// @brief The kernel code segment.
extern uint16_t kernelCodeSegment;

/// @brief The kernel data segment.
extern uint16_t kernelDataSegment;

/// @brief The user code segment.
extern uint16_t userCodeSegment;

/// @brief The user data segment.
extern uint16_t userDataSegment;

/// @brief Creates and initialises the global descriptor table for this operating system.
void create_os_gdt();

/// @brief Configures the variables from the existing global descriptor table.
void check_os_gdt();
