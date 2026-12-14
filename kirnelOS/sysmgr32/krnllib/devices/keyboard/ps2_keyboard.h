#pragma once

#include "devices/ports/ps_2/ps_2.h"
#include "keycodes.h"
#include <stdint.h>

/// @brief The [commands](https://wiki.osdev.org/PS/2_Keyboard#Commands) of the PS/2 keyboard.
typedef enum : uint8_t
{
    /// @brief Sets the LEDs of the keyboard. Requires a bitset afterwards.
    PS2KEYC_SET_LEDS = 0xED,

    /// @brief Identifies the keyboard.
    PS2KEYC_IDENTIFY = 0xF2,

    /// @brief Enables the keyboard to send scan codes.
    PS2KEYC_ENABLE_SCANNING = 0xF4,

    /// @brief Resend the last byte. Also retrieved by the PS/2 keyboard to state that the data should be resent.
    PS2KEYC_RESEND = 0xFE,
} PS2KeyboardCommands;

/// @brief The possible outputs of the PS/2 keyboard. Should usually be PS2KEYO_ACKNOWLEDGED.
typedef enum : uint8_t
{
    /// @brief A command is not sent yet.
    PS2KEYO_NONE = 0x00,

    /// @brief The output is a scan code and not the result from a command.
    PS2KEYO_KEYCODE = 0x01,

    /// @brief The byte sent to the PS/2 keyboard was acknowledged.
    PS2KEYO_ACKNOWLEDGED = 0xFA,

    /// @brief The byte sent to the PS/2 keyboard needs to be resent.
    PS2KEYO_RESEND = 0xFE,
} PS2KeyboardOutput;

/// @brief Initializes the PS/2 keyboard.
/// @return The PS/2 Controller status.
PS2ControllerStatus init_ps2_keyboard();

/// @brief Translates the PS/2 keyboard's sent key code as a key code.
/// @param firstByte The first byte. Must be sent because the PS/2 output buffer clears the byte away which is used to check if it is a scan code.
/// @return A KeyCode translated from the keyboard.
KeyCode read_sent_keycode(uint8_t firstByte);
