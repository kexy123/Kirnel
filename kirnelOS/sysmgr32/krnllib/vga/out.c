#include "out.h"
#include "convert/int.h"
#include <stdbool.h>
#include <stdint.h>

#define VGA_WIDTH (80)  // The VGA width.
#define VGA_HEIGHT (25) // The VGA height.

/// @brief The starting character of the VGA buffer.
volatile VGACharacter *vgaStart = (volatile VGACharacter *)(0x000B8000);

/// @brief The current position of where to output text in the VGA.
volatile VGACharacter *vgaBuffer = (volatile VGACharacter *)(0x000B8000);

/// @brief Executes a carraige return.
void char_cr()
{
    vgaBuffer -= (vgaBuffer - vgaStart) % VGA_WIDTH;
}

/// @brief Executes a line feed.
void char_lf()
{
    for (int i = 0; i < VGA_WIDTH; i++)
    {
        vgaBuffer->Character = ' ';
        vgaBuffer++;
    }
}

void print_c(char character)
{
    switch (character)
    {
    case '\r':
        char_cr();
        break;
    case '\n':
        char_lf();
        break;
    default:
        vgaBuffer->Color = 0x0F;
        vgaBuffer->Character = character;
        vgaBuffer++;
        break;
    }
}

void print_s(const char *message)
{
    while (*message != '\0')
    {
        print_c(*message);

        // Move the message pointer.
        message++;
    }
}

void print_sv(StringView message)
{
    const char *str = message.String;
    for (uint32_t i = 0; i < message.Length; i++)
    {
        print_c(*str);

        // Move the pointer.
        str++;
    }
}

void print_uint(uint32_t num)
{
    const char *result = uint_to_str(num);
    print_s(result);
}

void print_uintx(uint32_t num)
{
    const char *result = uint_to_strx(num, 0);
    print_s("0x");
    print_s(result);
}

void print_bool(bool boolean)
{
    if (boolean == false)
    {
        print_s("False");
    }
    else
    {
        print_s("True");
    }
}

void print_hex(void *source, uint32_t numBytes)
{
    uint8_t *sourcePtr = (uint8_t *)source;

    for (uint32_t i = 0; i < numBytes; i++)
    {
        const char *result = uint_to_strx(*sourcePtr, 2);
        print_s(result);
        print_c(' ');

        sourcePtr++;
    }
}

void print_newl()
{
    print_c('\n');
    print_c('\r');
}

void clear_screen()
{
    vgaBuffer = vgaStart;
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
    {
        vgaBuffer[i].Character = ' ';
    }
}

void change_vga_output(VGACharacter *location)
{
    vgaStart = location;
    clear_screen();
}
