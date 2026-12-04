#pragma once

#include "devices/disk/structure.h"
#include <stdint.h>

/// @brief The status from reading from the floppy disk; should be FLOPPY_READ_OK.
typedef enum
{
    FLOPPY_READ_OK = 0,

    /// @brief The floppy disk reading returned a status error.
    FLOPPY_READ_ERROR = 1
} FloppyDiskReadStatus;

/// @brief Reads from the floppy disk onto the given buffer.
/// @param driveNumber The drive number.
/// @param location The location in the floppy disk.
/// @param numberOfSectors The number of sectors to read from. The buffer must be able to fit that many sectors.
/// @param buffer The physical address of the buffer to load the data onto. Note that it must be contiguous.
/// @return The floppy disk read status.
FloppyDiskReadStatus read_data(uint8_t driveNumber, LogicalBlockAddress location, uint16_t numberOfSectors, char *buffer);
