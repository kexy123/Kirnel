#pragma once

#include <stdint.h>

/// @brief Defines a variable typed BitFieldConfiguration. The variable ends with Bitmask. Used for top-level defining.
#define BITFIELD_DEFINE(name) extern BitFieldConfiguration name##Bitmask

/// @brief Initializes a variable typed BitFieldConfiguration for the given offset and length. The variable ends with Bitmask. Used for top-level initialization.
#define BITFIELD(name, offset, length) BitFieldConfiguration name##Bitmask = {.Offset = offset, .Length = length}

/// @brief The configuration for a bit field for bit field operations.
typedef const struct __attribute__((packed))
{
    /// @brief The offset of the bit field. 0 starts at the least significant bit.
    uint8_t Offset;

    /// @brief The length of the bit field to mask. 0 is not a valid value to use.
    uint8_t Length;
} BitFieldConfiguration;

/// @brief Gets the value of the assigned bit field of the reference.
/// @param source The source to read from.
/// @param config The bit field configuration to use.
/// @return The value of the source.
uint32_t bit_get(uint32_t source, BitFieldConfiguration config);

/// @brief Copies the lower bits of the source to the assigned bit field of the reference.
/// @param reference The location to modify.
/// @param source The source to copy from. If larger than the bit field configuration, only the lower bits are copied.
/// @param config The bit field configuration to use.
void bit_set(void *reference, uint32_t source, BitFieldConfiguration config);

/// @brief Clears the bits from the assigned bit field of the reference.
/// @param reference The location to modify.
/// @param config The bit field configuration to use.
void bit_clear(void *reference, BitFieldConfiguration config);
