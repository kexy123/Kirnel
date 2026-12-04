#pragma once

#include <stdint.h>

/// @brief The extended BIOS parameter block.
typedef struct __attribute((packed))
{
    /// @brief The drive number.
    uint8_t DriveNumber;

    /// @brief Reserved.
    uint8_t Reserved;

    /// @brief The boot signature, which defines the format of the fields under this struct.
    uint8_t BootSignature;
} ExtendedBIOSParameterBlock;

/// @brief The structure of the BIOS parameter block from the FAT12 file system.
typedef struct __attribute__((packed))
{
    /// @brief Unused.
    uint8_t Jump[3];

    /// @brief The original equipment manufacturer.
    uint8_t OEM[8];

    /// @brief The number of bytes per sector.
    uint16_t BytesPerSector;

    /// @brief The number of sectors per cluster.
    uint8_t SectorsPerCluster;

    /// @brief The number of starting sectors that are reserved, usually for the boot loader.
    uint16_t ReservedSectors;

    /// @brief The number of FATs (File Allocation Tables) that exist.
    uint8_t FATCount;

    /// @brief The number of entries that can exist in the root directory.
    uint16_t RootEntryCount;

    /// @brief The total number of sectors that this FAT system can use.
    uint16_t TotalSectors;

    /// @brief ???
    uint8_t MediaDescriptor;

    /// @brief The number of sectors that each FAT has.
    uint16_t SectorsPerFAT;

    /// @brief ???
    uint16_t SectorsPerTrack;

    /// @brief ???
    uint16_t HeadCount;

    /// @brief ???
    uint32_t HiddenSectors;

    /// @brief Extra field for storing the number of total sectors.
    uint32_t LargeSectors;

    /// @brief The extended parameter block.
    ExtendedBIOSParameterBlock Extended;
} BIOSParameterBlock;

/// @brief The boot sector.
extern const BIOSParameterBlock *bpbObject;

#define DRIVE_NUMBER (bpbObject->Extended.DriveNumber) // The drive number.

#define SECTORS_IN_ROOT (bpbObject->RootEntryCount * sizeof(Entry) / bpbObject->BytesPerSector) // The number of sectors in the root.
#define BYTES_PER_CLUSTER (bpbObject->SectorsPerCluster * bpbObject->BytesPerSector)            // The number of bytes in a cluster.

#define FAT1_START_SECT (bpbObject->ReservedSectors)                                       // The FAT1 table lives directly after the reserved sectors.
#define ROOT_START_SECT (FAT1_START_SECT + bpbObject->FATCount * bpbObject->SectorsPerFAT) // The root directory lives directly after the FATs.
#define CLUSTER_START_SECT (ROOT_START_SECT + SECTORS_IN_ROOT)                             // The starting cluster lives directly after the root directory.
