#pragma once

#include "devices/ports/ps_2/ps_2.h"
#include "keycodes.h"
#include <stdint.h>

/// @brief The [commands](https://wiki.osdev.org/PS/2_Keyboard#Commands) of the PS/2 keyboard.
typedef enum : uint8_t
{
    /// @brief Identifies the keyboard.
    PS2KEYC_IDENTIFY = 0xF2,

    /// @brief Enables the keyboard to send scan codes.
    PS2KEYC_ENABLE_SCANNING = 0xF4,

    /// @brief Resend the last byte. Also retrieved by the PS/2 keyboard to state that the data should be resent.
    PS2KEYC_RESEND = 0xFE,
} PS2KeyboardCommands;

/// @brief Initializes the PS/2 keyboard.
/// @return The PS/2 Controller status.
PS2ControllerStatus init_ps2_keyboard();

/// @brief Translates the PS/2 keyboard's sent key code as a key code.
/// @return A KeyCode translated from the keyboard.
KeyCode read_sent_keycode();
