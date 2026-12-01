#include "string.hpp"
#include "memory/memory.h"
#include "memory/memcopy.h"

StringView dupe_string(const char *string, unsigned long length)
{
    char *newString = (char *)allocate_bytes(length);

    copy_to((void *)string, (void *)newString, length);

    return (StringView){
        .String = newString,
        .Length = length,
    };
}

StringView dupe_string_terminating(const char *string)
{
    const char *old = string;
    while (*string != '\0')
    {
        string++;
    }

    return dupe_string(old, string - old);
}

StringView split_string(StringView string, unsigned long index, _Bool getRight)
{
    if (getRight)
    {
        // Right part of the string.
        return (StringView){
            .String = string.String + index,
            .Length = string.Length - index,
        };
    }

    // Left part of the string.
    return (StringView){
        .String = string.String,
        .Length = index,
    };
}

void destroy_string(StringView string)
{
    free_mem((void *)string.String);
}
