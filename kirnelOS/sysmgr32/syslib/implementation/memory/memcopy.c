#include "memory/memcopy.h"

void copy_to(void *source, void *destination, unsigned long byteCount)
{
    char *sourcePtr = (char *)source;
    char *destinationPtr = (char *)destination;

    for (unsigned long i = 0; i < byteCount; i++)
    {
        destinationPtr[i] = sourcePtr[i];
    }
}

void zero_fill(void *source, unsigned long bytes)
{
    char *sourcePtr = (char *)source;

    for (unsigned long i = 0; i < bytes; i++)
    {
        sourcePtr[i] = 0x00;
    }
}

void one_fill(void *source, unsigned long bytes)
{
    char *sourcePtr = (char *)source;

    for (unsigned long i = 0; i < bytes; i++)
    {
        sourcePtr[i]= 0xFF;
    }
}

void byte_fill(void *source, unsigned long bytes, char character)
{
    char *sourcePtr = (char *)source;

    for (unsigned long i = 0; i < bytes; i++)
    {
        sourcePtr[i] = character;
    }
}

// Implementation of byte_fill(); use that function instead.
void *memset(void *dest, char ch, unsigned long count)
{
    byte_fill(dest, count, ch);
    return dest;
}

// Implementation of copy_to(); use that function instead.
void *memcpy(void *dest, void *src, unsigned long count)
{
    copy_to(src, dest, count);
    return dest;
}
