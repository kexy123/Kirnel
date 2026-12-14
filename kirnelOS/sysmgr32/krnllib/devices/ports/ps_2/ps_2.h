#pragma once

#include "utils/bitfield.h"
#include <stdbool.h>
#include <stdint.h>

/// @brief Executes the given function inside, acquires its status, and returns early if the status is not PS2_OK.
#define PS2_STATUS_CHECK(func) \
{ \
    PS2ControllerStatus status = func; \
    if (status != PS2_OK) \
    { \
        return status; \
    } \
}

/// @brief The [commands](https://wiki.osdev.org/I8042_PS/2_Controller#PS/2_Controller_Commands) specifically for the PS/2 Controller.
typedef enum : uint16_t
{
    /// @brief Asks for the configuration byte layout of the PS/2 Controller.
    PS2C_READ_CONFIG_BYTE = 0x20,

    /// @brief Writes a configuration byte to the PS/2 Controller.
    PS2C_WRITE_CONFIG_BYTE = 0x60,

    /// @brief Disables the second PS/2 port.
    PS2C_DISABLE_PS2_PORT_2 = 0xA7,

    /// @brief Enables the second PS/2 port.
    PS2C_ENABLE_PS2_PORT_2 = 0xA8,

    /// @brief Tests the second PS/2 port. Must respond with 0x00 (pass).
    PS2C_TEST_PS2_PORT_2 = 0xA9,

    /// @brief Tests the PS/2 Controller. Must respond with 0x55 (pass). Note that it may reset the PS/2 Controller.
    PS2C_TEST_CONTROLLER = 0xAA,

    /// @brief Tests the first PS/2 port. Must respond with 0x00 (pass).
    PS2C_TEST_PS2_PORT_1 = 0xAB,

    /// @brief Disables the first PS/2 port and its clock interface bit.
    PS2C_DISABLE_PS2_PORT_1 = 0xAD,

    /// @brief Enables the first PS/2 port and its clock interface bit.
    PS2C_ENABLE_PS2_PORT_1 = 0xAE,

    /// @brief Writes the next byte to the second PS/2 port's input buffer.
    PS2C_SEND_COMMAND_TO_SECOND_PORT = 0xD4,

    /// @brief Resets the PS/2 device. Must respond with 0xFA and 0xAA in ambiguous order (pass).
    PS2C_RESET_PS2_PORT = 0xFF,
} PS2ControllerCommands;

/// @brief The [ports](https://wiki.osdev.org/I8042_PS/2_Controller#PS/2_Controller_IO_Ports) of the PS/2 Controller.
typedef enum : uint8_t
{
    /// @brief To send data (command or parameter) bytes to the PS/2 Controller and read response bytes. Is equivalent to PS2R_KEYBOARD.
    PS2R_SECONDARY = 0x60,

    /// @brief To send data to the PS/2 Keyboard. Is equivalent to PS2R_SECONDARY.
    PS2R_KEYBOARD = 0x60,

    /// @brief To send commands to the PS/2 Controller, and to read the status of a PS/2 Controller.
    PS2R_PRIMARY = 0x64,
} PS2ControllerRegisters;

/// @brief When set, the output buffer of the PS/2 Controller is full, so its response data should be read.
BITFIELD_DEFINE(ps2StatusByteOutputBufferFull);

/// @brief When set, the input buffer of the PS/2 Controller is full, so it must be clear before sending more data.
BITFIELD_DEFINE(ps2StatusByteInputBufferFull);

/// @brief Managed by firmware.
BITFIELD_DEFINE(ps2StatusByteSystemFlag);

/// @brief When set, the commands set are for the PS/2 Controller; otherwise they're for PS/2 devices.
BITFIELD_DEFINE(ps2StatusByteControllerOrDevice);

/// @brief When set, a time-out error occurred.
BITFIELD_DEFINE(ps2StatusByteTimeOutError);

/// @brief When set, a parity error occurred.
BITFIELD_DEFINE(ps2StatusByteParityError);

/// @brief The flags of the [status register](https://wiki.osdev.org/I8042_PS/2_Controller#Status_Register) of the PS/2 Controller.
typedef uint8_t PS2ControllerStatusByte;

/// @brief When set, the first PS/2 port can trigger an interrupt.
BITFIELD_DEFINE(ps2ConfigFirstPS2PortInterrupt);

/// @brief When set, and the second PS/2 port is supported, then the second PS/2 port can trigger an interrupt.
BITFIELD_DEFINE(ps2ConfigSecondPS2PortInterrupt);

/// @brief When set, the first PS/2 port's clock interface is disabled.
BITFIELD_DEFINE(ps2ConfigFirstPS2PortClock);

/// @brief When set, the second PS/2 port's clock interface is disabled.
BITFIELD_DEFINE(ps2ConfigSecondPS2PortClock);

/// @brief When set, the scan codes from the keyboard from the first PS/2 port get translated.
BITFIELD_DEFINE(ps2ConfigFirstPS2PortTranslation);

/// @brief The flags of the [PS/2 Controller configuration byte](https://wiki.osdev.org/I8042_PS/2_Controller#PS/2_Controller_Configuration_Byte).
typedef uint8_t PS2ControllerConfiguration;

/// @brief The status of the PS/2 Controller. Should be PS2_OK.
typedef enum
{
    PS2_OK,

    /// @brief A PS/2 Controller request was exhausted.
    PS2_CONTROLLER_REQUEST_EXHAUSTED_ERROR,

    /// @brief A PS/2 device request was exhausted.
    PS2_DEVICE_REQUEST_EXHAUSTED_ERROR,
    
    /// @brief A PS/2 device request errored.
    PS2_DEVICE_REQUEST_ERROR,

    /// @brief The PS/2 Controller failed its self-test.
    PS2_SELF_TEST_ERROR,

    /// @brief No ports are usable on the PS/2 Controller.
    PS2_NO_PORTS_AVAILABLE_ERROR,

    /// @brief The PS/2 Controller failed its reset.
    PS2_DEVICE_RESET_ERROR,

    /// @brief The PS/2 command did not come from the PS/2 Controller.
    PS2_COMMAND_NOT_FROM_CONTROLLER_ERROR,

    /// @brief The bytes read from the PS/2 did not come from the expected device or Controller.
    PS2_INVALID_RESPONDING_DEVICE_ERROR,
} PS2ControllerStatus;

/// @brief Determines if the ports of the PS/2 are usable.
/// @return True if usable; otherwise false.
bool is_ps2_usable();

/// @brief Sends a byte to a specific PS/2 port.
/// @param port The PS/2 port to send the byte to.
/// @param byte The byte to send.
/// @return The PS/2 Controller status.
PS2ControllerStatus send_ps2_port_byte(PS2ControllerRegisters port, uint8_t byte);

/// @brief Reads a status byte from the PS/2 Controller.
/// @param status The location to put the status byte in.
void read_ps2_controller_status(PS2ControllerStatusByte *statusByte);

/// @brief Reads a response byte from the PS/2 device commands.
/// @param isFromController If true, the response must come from the Controller; otherwise from a PS/2 device.
/// @param result The location to put the PS/2 output buffer response byte in.
/// @return The PS/2 Controller status.
PS2ControllerStatus read_ps2_response(bool isFromController, uint8_t *result);

/// @brief Empties the PS/2 output buffer onto a given buffer or up to a certain number of bytes.
/// @param buffer The buffer to load the output onto.
/// @param max The maximum number of bytes to offload. Note that it doesn't reflect how many bytes it must retrieve.
/// @return The number of bytes that were offloaded.
uint32_t offload_ps2_output(uint8_t *buffer, uint32_t max);

/// @brief Initializes the PS/2 Controller.
/// @return The PS/2 Controller status.
PS2ControllerStatus init_ps2_controller();
