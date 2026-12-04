#include "memory/memcopy.h"
#include <stdint.h>

void copy_to(void *source, void *destination, uint32_t byteCount)
{
    char *sourcePtr = (char *)source;
    char *destinationPtr = (char *)destination;

    for (uint32_t i = 0; i < byteCount; i++)
    {
        destinationPtr[i] = sourcePtr[i];
    }
}

void zero_fill(void *source, uint32_t bytes)
{
    char *sourcePtr = (char *)source;

    for (uint32_t i = 0; i < bytes; i++)
    {
        sourcePtr[i] = 0x00;
    }
}

void one_fill(void *source, uint32_t bytes)
{
    char *sourcePtr = (char *)source;

    for (uint32_t i = 0; i < bytes; i++)
    {
        sourcePtr[i] = 0xFF;
    }
}

void byte_fill(void *source, uint32_t bytes, char character)
{
    char *sourcePtr = (char *)source;

    for (uint32_t i = 0; i < bytes; i++)
    {
        sourcePtr[i] = character;
    }
}

// Implementation of byte_fill(); use that function instead.
void *memset(void *dest, char ch, uint32_t count)
{
    byte_fill(dest, count, ch);
    return dest;
}

// Implementation of copy_to(); use that function instead.
void *memcpy(void *dest, void *src, uint32_t count)
{
    copy_to(src, dest, count);
    return dest;
}
