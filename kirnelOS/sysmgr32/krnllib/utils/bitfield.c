#include "bitfield.h"
#include <stdint.h>

/// @brief Gives the bit mask for the given bit field configuration starting at the lower bits.
/// @param config The bit field configuration to use.
/// @return The bit mask at the lower bits.
static inline uint32_t mask_length(BitFieldConfiguration config)
{
    return ((1U << config.Length) - 1);
}

uint32_t bit_get(uintptr_t reference, BitFieldConfiguration config)
{
    // Shift the needed bits to the low part by the offset, then mask the lower bits.
    return (*(uint32_t *)reference >> config.Offset) & mask_length(config);
}

void bit_set(uintptr_t reference, uint32_t source, BitFieldConfiguration config)
{
    uint32_t mask = mask_length(config);

    // Trim source.
    source &= mask;

    *(uint32_t *)reference &= ~(mask << config.Offset); // Reset the bit field.
    *(uint32_t *)reference |= source << config.Offset;  // Set it.
}
