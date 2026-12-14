#include "keyboard.h"
#include "devices/keyboard/ps2_keyboard.h"
#include "devices/ports/ps_2/ps_2.h"
#include <stdbool.h>

PS2KeyboardOutput keyboard_ps2_output = PS2KEYO_NONE;

void keyboard_handle(InterruptCPUState *state)
{
    uint8_t data;
    PS2ControllerStatus status = read_ps2_response(true, &data);
    if (status != PS2_OK)
    {
        return;
    }
    
    if (data == PS2KEYO_ACKNOWLEDGED || data == PS2KEYO_RESEND)
    {
        keyboard_ps2_output = (PS2KeyboardOutput)data;
        return;
    }
    else
    {
        keyboard_ps2_output = PS2KEYO_KEYCODE;
    }

    KeyCode keycode = read_sent_keycode(data);
}
