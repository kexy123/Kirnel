#include "ps_2.h"
#include "utils/bitfield.h"
#include "utils/portcall.h"
#include <stdbool.h>
#include <stdint.h>

BITFIELD(ps2StatusByteOutputBufferFull, 0, 1);
BITFIELD(ps2StatusByteInputBufferFull, 1, 1);
BITFIELD(ps2StatusByteSystemFlag, 2, 1);
BITFIELD(ps2StatusByteControllerOrDevice, 3, 1);
// Two bits here are unspecified.
BITFIELD(ps2StatusByteTimeOutError, 6, 1);
BITFIELD(ps2StatusByteParityError, 7, 1);

BITFIELD(ps2ConfigFirstPS2PortInterrupt, 0, 1);
BITFIELD(ps2ConfigSecondPS2PortInterrupt, 1, 1);
// The two bits here are system flags. Lower bit is set, and upper bit is reserved and always zero.
BITFIELD(ps2ConfigFirstPS2PortClock, 4, 1);
BITFIELD(ps2ConfigSecondPS2PortClock, 5, 1);
BITFIELD(ps2ConfigFirstPS2PortTranslation, 6, 1);
// The last bit is reserved and always zero.

/// @brief Determines if the first PS/2 port exists.
static bool firstPortExists;

/// @brief Determines if the second PS/2 port exists.
static bool secondPortExists;

/// @brief The current configuration of the PS/2 controller.
static PS2ControllerConfiguration ps2Config;

bool is_ps2_usable()
{
    return firstPortExists || secondPortExists;
}

/// @brief Waits for the PS/2's input buffer to be clear for sending data to it.
/// @return The PS/2 Controller status.
PS2ControllerStatus wait_for_ps2_input_buffer()
{
    for (uint32_t attempt = 0; attempt < 100000; attempt++)
    {
        PS2ControllerStatusByte statusByte;
        read_ps2_controller_status(&statusByte);

        if (!bit_get(statusByte, ps2StatusByteInputBufferFullBitmask))
        {
            return PS2_OK;
        }
    }

    return PS2_CONTROLLER_REQUEST_EXHAUSTED_ERROR;
}

/// @brief Waits for the PS/2's output buffer to be full for receiving data from it.
/// @param isFromController If true, the response must come from the Controller; otherwise from a PS/2 device.
/// @return The PS/2 Controller status.
PS2ControllerStatus wait_for_ps2_output_buffer(bool isFromController)
{
    for (uint32_t attempt = 0; attempt < 100000; attempt++)
    {
        PS2ControllerStatusByte statusByte;
        read_ps2_controller_status(&statusByte);

        if (bit_get(statusByte, ps2StatusByteOutputBufferFullBitmask))
        {
            if (bit_get(statusByte, ps2StatusByteControllerOrDeviceBitmask) ^ isFromController)
            {
                return PS2_INVALID_RESPONDING_DEVICE_ERROR;
            }

            return PS2_OK;
        }
    }

    return PS2_CONTROLLER_REQUEST_EXHAUSTED_ERROR;
}

PS2ControllerStatus send_ps2_port_byte(PS2ControllerRegisters port, uint8_t byte)
{
    PS2_STATUS_CHECK(wait_for_ps2_input_buffer());

    port_call(port, byte);
    return PS2_OK;
}

void read_ps2_controller_status(PS2ControllerStatusByte *statusByte)
{
    *statusByte = port_read(PS2R_PRIMARY);
}

PS2ControllerStatus read_ps2_response(bool isFromController, uint8_t *result)
{
    PS2_STATUS_CHECK(wait_for_ps2_output_buffer(isFromController));

    *result = port_read(PS2R_SECONDARY);
    return PS2_OK;
}

/// @brief Flushes the output buffer of the PS/2 until it is empty.
/// @return The PS/2 Controller status.
PS2ControllerStatus flush_ps2_output()
{
    while (true)
    {
        PS2ControllerStatusByte statusByte;
        read_ps2_controller_status(&statusByte);
        if (!bit_get(statusByte, ps2StatusByteOutputBufferFullBitmask))
        {
            return PS2_OK;
        }

        port_read(PS2R_SECONDARY);
    }
}

uint32_t offload_ps2_output(uint8_t *buffer, uint32_t max)
{
    for (uint32_t i = 0; i < max; i++)
    {
        PS2ControllerStatusByte statusByte;
        read_ps2_controller_status(&statusByte);
        if (!bit_get(statusByte, ps2StatusByteOutputBufferFullBitmask))
        {
            return i;
        }

        *buffer = port_read(PS2R_SECONDARY);
        buffer++;
    }

    return max;
}

/// @brief Gets the current PS/2 Controller configuration byte and puts it in the ps2Config variable.
/// @return The PS/2 Controller status.
PS2ControllerStatus get_config_byte()
{
    PS2_STATUS_CHECK(send_ps2_port_byte(PS2R_PRIMARY, PS2C_READ_CONFIG_BYTE));

    PS2ControllerConfiguration current;
    PS2_STATUS_CHECK(read_ps2_response(true, &current));

    ps2Config = current;
    return PS2_OK;
}

/// @brief Gets the current PS/2 Controller configuration byte and puts it in the ps2Config variable.
/// @return The PS/2 Controller status.
PS2ControllerStatus set_config_byte(PS2ControllerConfiguration config)
{
    PS2_STATUS_CHECK(send_ps2_port_byte(PS2R_PRIMARY, PS2C_WRITE_CONFIG_BYTE));
    PS2_STATUS_CHECK(send_ps2_port_byte(PS2R_SECONDARY, config));

    ps2Config = config;
    return PS2_OK;
}

/// @brief Disables both ports of the PS/2 Controller and changes their configuration byte.
/// @param changeConfigOnly Only change the configuration byte instead of disabling the ports.
/// @param keepFirstPort Keep the first port as is.
/// @param keepSecondPort Keep the second port as is.
/// @return The PS/2 Controller status.
PS2ControllerStatus disable_ps2_ports(bool changeConfigOnly, bool keepFirstPort, bool keepSecondPort)
{
    if (!changeConfigOnly)
    {
        // Disable the port devices.
        if (!keepFirstPort)
        {
            PS2_STATUS_CHECK(send_ps2_port_byte(PS2R_PRIMARY, PS2C_DISABLE_PS2_PORT_1));
        }

        if (!keepSecondPort)
        {
            PS2_STATUS_CHECK(send_ps2_port_byte(PS2R_PRIMARY, PS2C_DISABLE_PS2_PORT_2));
        }

        PS2_STATUS_CHECK(flush_ps2_output());
    }

    // Modify the PS/2 configuration byte.
    PS2_STATUS_CHECK(get_config_byte());

    // For the byte, disable interrupts, translations, and enable clock interfaces of the ports.
    if (!keepFirstPort)
    {
        bit_clear(&ps2Config, ps2ConfigFirstPS2PortInterruptBitmask);
        bit_clear(&ps2Config, ps2ConfigFirstPS2PortClockBitmask);
        bit_clear(&ps2Config, ps2ConfigFirstPS2PortTranslationBitmask);
    }

    if (!keepFirstPort)
    {
        bit_clear(&ps2Config, ps2ConfigSecondPS2PortInterruptBitmask);
        bit_clear(&ps2Config, ps2ConfigSecondPS2PortClockBitmask);
    }

    PS2_STATUS_CHECK(set_config_byte(ps2Config));

    return PS2_OK;
}

/// @brief Resets both PS/2 devices.
/// @return The PS/2 Controller status.
PS2ControllerStatus reset_ps2_devices()
{
    // Reset the first port.
    PS2_STATUS_CHECK(send_ps2_port_byte(PS2R_SECONDARY, PS2C_RESET_PS2_PORT));

    uint8_t confirmByte1, confirmByte2;
    PS2_STATUS_CHECK(read_ps2_response(true, &confirmByte1));
    PS2_STATUS_CHECK(read_ps2_response(true, &confirmByte2));
    if (!((confirmByte1 == 0xFA && confirmByte2 == 0xAA) || (confirmByte1 == 0xAA && confirmByte2 == 0xFA)))
    {
        return PS2_DEVICE_RESET_ERROR;
    }
    else
    {
        // TODO: Read device ID: https://wiki.osdev.org/I8042_PS/2_Controller#Detecting_PS/2_Device_Types
    }

    // Reset the second port.
    PS2_STATUS_CHECK(send_ps2_port_byte(PS2R_PRIMARY, PS2C_SEND_COMMAND_TO_SECOND_PORT));
    PS2_STATUS_CHECK(send_ps2_port_byte(PS2R_SECONDARY, PS2C_RESET_PS2_PORT));
    PS2_STATUS_CHECK(read_ps2_response(true, &confirmByte1));
    PS2_STATUS_CHECK(read_ps2_response(true, &confirmByte2));
    if (!((confirmByte1 == 0xFA && confirmByte2 == 0xAA) || (confirmByte1 == 0xAA && confirmByte2 == 0xFA)))
    {
        return PS2_DEVICE_RESET_ERROR;
    }
    else
    {
        // TODO: Ditto.
    }

    return PS2_OK;
}

PS2ControllerStatus init_ps2_controller()
{
    // Implementation is based on: https://wiki.osdev.org/I8042_PS/2_Controller#Initialising_the_PS/2_Controller
    PS2_STATUS_CHECK(disable_ps2_ports(false, false, false));

    // Test the PS/2 Controller.
    uint8_t pass;
    PS2_STATUS_CHECK(send_ps2_port_byte(PS2R_PRIMARY, PS2C_TEST_CONTROLLER));
    PS2_STATUS_CHECK(read_ps2_response(true, &pass));
    if (pass != 0x55)
    {
        return PS2_SELF_TEST_ERROR;
    }

    // For the byte, disable interrupts and enable clock interfaces of both ports.
    PS2_STATUS_CHECK(disable_ps2_ports(true, false, false));

    // Attempt to enable the second PS/2 port, then disable it if it exists.
    PS2_STATUS_CHECK(send_ps2_port_byte(PS2R_PRIMARY, PS2C_ENABLE_PS2_PORT_2));
    PS2_STATUS_CHECK(get_config_byte());
    secondPortExists = !bit_get(ps2Config, ps2ConfigSecondPS2PortClockBitmask);
    if (secondPortExists)
    {
        PS2_STATUS_CHECK(disable_ps2_ports(false, true, false));
    }

    // Test the first PS/2 port.
    PS2_STATUS_CHECK(send_ps2_port_byte(PS2R_PRIMARY, PS2C_TEST_PS2_PORT_1));
    PS2_STATUS_CHECK(read_ps2_response(true, &pass));
    firstPortExists = pass == 0x00;

    // Test the second PS/2 port if it exists.
    if (secondPortExists)
    {
        PS2_STATUS_CHECK(send_ps2_port_byte(PS2R_PRIMARY, PS2C_TEST_PS2_PORT_2));
        PS2_STATUS_CHECK(read_ps2_response(true, &pass));
        secondPortExists = pass == 0x00;
    }

    if (!is_ps2_usable())
    {
        return PS2_NO_PORTS_AVAILABLE_ERROR;
    }

    // Reset the devices.
    PS2_STATUS_CHECK(reset_ps2_devices());

    // Enable the devices and their interrupts.
    if (firstPortExists)
    {
        PS2_STATUS_CHECK(send_ps2_port_byte(PS2R_PRIMARY, PS2C_ENABLE_PS2_PORT_1));
    }

    if (secondPortExists)
    {
        PS2_STATUS_CHECK(send_ps2_port_byte(PS2R_PRIMARY, PS2C_ENABLE_PS2_PORT_2));
    }

    PS2_STATUS_CHECK(get_config_byte());
    bit_set(&ps2Config, firstPortExists, ps2ConfigFirstPS2PortInterruptBitmask);
    bit_set(&ps2Config, secondPortExists, ps2ConfigSecondPS2PortInterruptBitmask);
    PS2_STATUS_CHECK(set_config_byte(ps2Config));

    return PS2_OK;
}
