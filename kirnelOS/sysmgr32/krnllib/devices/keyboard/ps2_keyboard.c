#include "ps2_keyboard.h"
#include "devices/ports/ps_2/ps_2.h"
#include <stdint.h>

PS2ControllerStatus send_with_acknowledgement(PS2ControllerRegisters port, uint8_t byte)
{
    for (unsigned long i = 0; i < 100000; i++)
    {
        uint8_t pass;
        PS2_STATUS_CHECK(send_ps2_port_byte(port, byte));
        PS2_STATUS_CHECK(read_ps2_response(true, &pass));
        if (pass == 0xFA)
        {
            return PS2_OK;
        }
    }

    return PS2_DEVICE_REQUEST_EXHAUSTED_ERROR;
}

PS2ControllerStatus init_ps2_keyboard()
{
    PS2_STATUS_CHECK(send_with_acknowledgement(PS2R_KEYBOARD, 0xF4));

    return PS2_OK;
}
