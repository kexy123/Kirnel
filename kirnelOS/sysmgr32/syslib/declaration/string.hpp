#pragma once

#ifdef __cplusplus

#include "size.hpp"
#include <stdint.h>

namespace KirnelOS
{
    /// @brief An object that is the view of a sequence of characters.
    class String final
    {
    private:
        /// @brief The starting location of the string.
        const char *FirstChar;

    public:
        /// @brief Reads the length of a string by its character pointer up to its first null-terminating byte.
        /// @param string The string whose length to read.
        /// @return The length of the string.
        static SizeType LengthOf(const char *string);

        /// @brief The length of the String.
        const SizeType Length;

        /// @brief Creates a reference copy of the given String object, but does not duplicate the text data.
        /// @param string The String to copy.
        /// @return The new String object.
        String(const String &string);

        /// @brief Creates a String object from a character pointer.
        /// @param string The character pointer whose string to create.
        String(const char *string);
    };

    /// @brief A class that implements an ability to convert it to a formatted String.
    class IFormattable
    {
    public:
        /// @brief Converts the instance as a string.
        /// @return The created String object.
        virtual String ToString() = 0;
    };
}

#else

#include <stdbool.h>
#include <stdint.h>

/// @brief The string.
typedef struct
{
    /// @brief The location of the string.
    const char *String;

    /// @brief The length of the string.
    const uint32_t Length;
} StringView;

/// @brief Duplicates a string to a free location in the heap.
/// @param string The string to duplicate.
/// @param length The length of the string to copy into a heap.
/// @return A string view pointing to the new string.
StringView dupe_string(const char *string, uint32_t length);

/// @brief Duplicates a null-terminating string to a free location in the heap.
/// @param string The null-terminating string to duplicate.
/// @return A string view pointing to the string.
StringView dupe_string_terminating(const char *string);

/// @brief Creates a view of a string by its index. Note that it does not duplicate the string contents.
/// @param string The string to split.
/// @param index The index of where to split the string.
/// @param getRight Get the right hand side of the string; otherwise get the left hand side.
/// @return The left string (default) gets the characters [0..index), while the right string (when getRight is set) gets the characters [index, length - 1].
StringView split_string(StringView string, uint32_t index, bool getRight);

/// @brief Destroys a given string.
/// @param string The string to destroy.
void destroy_string(StringView string);

#endif
