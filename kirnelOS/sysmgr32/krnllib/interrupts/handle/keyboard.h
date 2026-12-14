#pragma once

#include "interrupts/interrupts/interrupt_state.h"
#include "devices/keyboard/ps2_keyboard.h"

/// @brief The output of the PS/2 keyboard from the interrupt.
extern PS2KeyboardOutput keyboard_ps2_output;

/// @brief The handle for keyboard requests. Note that the interrupt occurs when the keyboard is sending any form of data.
void keyboard_handle(InterruptCPUState *state);
