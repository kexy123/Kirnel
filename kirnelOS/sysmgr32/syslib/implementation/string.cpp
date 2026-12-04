#include "string.hpp"
#include <stdint.h>

uint32_t KirnelOS::String::LengthOf(const char *string)
{
    const char *old = string;

    while (*string != '\0')
    {
        string++;
    }

    return string - old;
}

// Initializes the FirstChar and Length fields from a different String.
KirnelOS::String::String(const KirnelOS::String &string) : FirstChar(string.FirstChar), Length(string.Length) {}

// Initializes the FirstChar and Length fields from a character pointer.
KirnelOS::String::String(const char *string) : FirstChar(string), Length(KirnelOS::String::LengthOf(string)) {}
