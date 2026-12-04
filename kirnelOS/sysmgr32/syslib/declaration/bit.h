#pragma once

#include <stdint.h>

/// @brief Gets the lowest exponent power of two whose value is greater than or equal to the given number. If 0, returns 0.
/// @param num The number.
/// @return The exponent power of two.
uint32_t lowest_exp2(uint32_t num);

/// @brief Gets the highest exponent power of two whose value is less than or equal to the given number. If 0, returns 0.
/// @param num The number.
/// @return The exponent power of two.
uint32_t highest_exp2(uint32_t num);
