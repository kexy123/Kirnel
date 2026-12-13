#include "keyboard.h"
#include "devices/keyboard/ps2_keyboard.h"

void keyboard_handle(InterruptCPUState *state)
{
    KeyCode keycode = read_sent_keycode();
}
