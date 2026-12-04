#pragma once

#include <stdbool.h>
#include <stdint.h>

/// @brief The [ports](https://wiki.osdev.org/Floppy_Disk_Controller#Registers) of the floppy disk controller.
typedef enum : uint16_t
{
    /// @brief Used to configure the floppy disk controller.
    FDR_DIGITAL_OUTPUT_REGISTER = 0x3F2,

    /// @brief For data read and write operations as well as configuration for reading and writing.
    FDR_DATA_FIFO = 0x3F5
} FloppyDiskRegisters;

/// @brief The [commands](https://wiki.osdev.org/Floppy_Disk_Controller#Commands) of the floppy disk controller.
typedef enum : uint8_t
{
    /// @brief Generates an IRQ6.
    FDC_GEN_IRQ = 0x02,

    /// @brief Enables configuration of the floppy disk controller.
    FDC_SPECIFY = 0x03,

    /// @brief Begins a read from the floppy disk.
    FDC_READ = 0x06,

    /// @brief Recalibrates the floppy disk controller.
    FDC_RECALIBRATE = 0x07,

    /// @brief Acknowledge an incoming IRQ6.
    FDC_SENSE_INTERRUPT = 0x08,

    /// @brief Seek the heads of the floppy disk to a cylinder.
    FDC_SEEK = 0x0F,
} FloppyDiskCommands;

/// @brief Sends a byte to the floppy disk controller of the given port if the FDC allows it.
/// @param port The port to send the byte to.
/// @param byte The byte to send.
__attribute__((__cdecl__)) extern void send_fdc_command(uint16_t port, uint8_t byte);

/// @brief Reads the byte from a port in the floppy disk controller if it allows it.
/// @param port The port to read from.
/// @return The returned byte.
__attribute__((__cdecl__)) extern uint8_t read_fdc_command(uint16_t port);

/// @brief Waits until the floppy disk controller has completed its operation and raised an IRQ6.
/// @param senseInterrupt Once IRQ6 is raised, should a sense interrupt command (0x08) be sent to the FDR_DATA_FIFO.
void yield_fdc_finish(bool senseInterrupt);

/// @brief Initiates the floppy disk controller.
void init_fdc();
