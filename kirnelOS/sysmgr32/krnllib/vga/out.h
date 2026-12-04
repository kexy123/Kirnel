#pragma once

#include "string.hpp"
#include <stdbool.h>
#include <stdint.h>

/// @brief A character in the [VGA (video graphics array)](https://en.wikipedia.org/wiki/Video_Graphics_Array).
typedef struct __attribute__((packed))
{
    /// @brief The character at this array.
    uint8_t Character;

    /// @brief The foreground and background color for the given character.
    uint8_t Color;
} VGACharacter;

#define print(message) \
    _Generic((message), \
        char *: print_s, \
        const char *: print_s, \
        StringView: print_sv, \
        char: print_c, \
        uint32_t: print_uint, \
        uint16_t: print_uint, \
        uint8_t: print_uint, \
        bool: print_bool \
    )(message)

#define print_ln(message) \
    print(message); \
    print_newl()

/// @brief Prints a single character to the VGA and moves the cursor.
/// @param character The character to print.
void print_c(char character);

/// @brief Prints a null-terminating message to the VGA and moves the cursor to the end of the string.
/// @param message The null-terminating string.
void print_s(const char *message);

/// @brief Prints a message to the VGA by a StringView.
/// @param message The StringView to print out.
void print_sv(StringView message);

/// @brief Prints an unsigned integer to the VGA in base-10 and moves the cursor.
/// @param num The number to print in base-10.
void print_uint(uint32_t num);

/// @brief Prints an unsigned integer to the VGA in base-16 and moves the cursor.
/// @param num The number to print in base-16.
void print_uintx(uint32_t num);

/// @brief Prints the truth value of a boolean as text. "True" if true; otherwise "False".
/// @param boolean The boolean whose truth value to print.
void print_bool(bool boolean);

/// @brief Prints the bytes from a given source in big-endian hexadecimal and moves the cursor.
/// @param source The source whose bytes to print.
/// @param numBytes The number of bytes to print in hexadecimal.
void print_hex(void *source, uint32_t numBytes);

/// @brief Fills the text after the cursor in the current line with spaces and moves the cursor to the next line in the VGA.
void print_newl();

/// @brief Clears the VGA buffer and moves the cursor to the beginning.
void clear_screen();

/// @brief Changes the location of the VGA buffer.
/// @param location The new location to go to.
void change_vga_output(VGACharacter *location);