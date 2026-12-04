#pragma once

#include "devices/disk/structure.h"
#include <stdint.h>

#define SECTORS_PER_CYLINDER (18) // Specification for CHS in a 1.44 MB floppy disk.

/// @brief Converts a logical block address to [CHS](https://en.wikipedia.org/wiki/Cylinder-head-sector) positioning for a floppy disk.
/// @param address The logical block address to convert.
/// @param cylinder The location to assign the cylinder value at.
/// @param head The location to assign the head value at.
/// @param sector The location to assign the sector value at.
void lba_to_chs(LogicalBlockAddress address, uint8_t *cylinder, uint8_t *head, uint8_t *sector);
