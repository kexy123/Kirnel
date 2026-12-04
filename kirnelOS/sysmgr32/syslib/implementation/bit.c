#include "bit.h"

#include <stdint.h>

uint32_t lowest_exp2(uint32_t num)
{
    if (num == 0)
    {
        return 0;
    }

    // Counts leading zeroes then determines the power of two from there.
    uint32_t power = 31 - __builtin_clz(num);

    // Bitwise form to determine if a number is a power of two.
    if ((num & (num - 1)) == 0)
    {
        return power;
    }

    // The number is slightly greater than 2 << power, so increment it once more.
    return power + 1;
}

uint32_t highest_exp2(uint32_t num)
{
    if (num == 0)
    {
        return 0;
    }

    return 31 - __builtin_clz(num);
}