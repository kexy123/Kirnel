#include "cpu.h"
#include <stdbool.h>
#include <stdint.h>

static bool hasCPUID = false;

/// @brief Gets the CPUID bitset of features from the given register type.
/// @param registerType The register to read from. 0 for EBX, 1 for ECX, and 2 for EDX.
/// @return The bitset of the specified register.
__attribute__((__cdecl__)) extern uint32_t get_cpuid_feature(uint32_t registerType);

/// @brief Checks if the CPU contains a CPUID.
/// @return True if the CPU contains a CPUID; otherwise false.
__attribute__((__cdecl__)) extern bool has_cpuid();

bool check_cpuid()
{
    hasCPUID = has_cpuid();
    return hasCPUID;
}

bool has_feature(CPUIDFeature feature)
{
    if (!hasCPUID)
    {
        return false;
    }

    uint32_t registerType = feature / 0x20;
    uint32_t bit = feature % 0x20;

    uint32_t bitset = get_cpuid_feature(registerType);
    return bitset & (1UL << bit);
}
