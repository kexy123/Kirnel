#include "ps2_keyboard.h"
#include "devices/ports/ps_2/ps_2.h"
#include "keycodes.h"
#include <stdint.h>

/// @brief The assorted keys of the PS/2 keybaord for scan code set 2.
static const uint16_t ps2_scan_code_set_2[256] = {
    // clang-format off
    // Basic keys (136 elements)
    0,                      KEY_F9,                 0,                  KEY_F5,                     KEY_F3,                     KEY_F1,                 KEY_F2,             KEY_F12,
    0,                      KEY_F10,                KEY_F8,             KEY_F6,                     KEY_F4,                     KEY_TAB,                KEY_GRAVE_ACCENT,   0,
    0,                      KEY_LEFT_ALT,           KEY_LEFT_SHIFT,     0,                          KEY_LEFT_CONTROL,           KEY_Q,                  KEY_ONE,            0,
    0,                      0,                      KEY_Z,              KEY_S,                      KEY_A,                      KEY_W,                  KEY_TWO,            0,
    0,                      KEY_C,                  KEY_X,              KEY_D,                      KEY_E,                      KEY_FOUR,               KEY_THREE,          0,
    0,                      KEY_SPACE,              KEY_V,              KEY_F,                      KEY_T,                      KEY_R,                  KEY_FIVE,           0,
    0,                      KEY_N,                  KEY_B,              KEY_H,                      KEY_G,                      KEY_Y,                  KEY_SIX,            0,
    0,                      0,                      KEY_M,              KEY_J,                      KEY_U,                      KEY_SEVEN,              KEY_EIGHT,          0,
    0,                      KEY_COMMA,              KEY_K,              KEY_I,                      KEY_O,                      KEY_ZERO,               KEY_NINE,           0,
    0,                      KEY_FULLSTOP,           KEY_SOLIDUS,        KEY_L,                      KEY_SEMICOLON,              KEY_P,                  KEY_MINUS_SIGN,     0,
    0,                      0,                      KEY_APOSTROPHE,     0,                          KEY_LEFT_SQUARE_BRACKET,    KEY_EQUAL_SIGN,         0,                  0,
    KEY_CAPS_LOCK,          KEY_RIGHT_SHIFT,        KEY_ENTER,          KEY_RIGHT_SQUARE_BRACKET,   0,                          KEY_BACKSLASH,          0,                  0,
    0,                      0,                      0,                  0,                          0,                          0,                      KEY_BACKSPACE,      0,
    0,                      KEY_KEYPAD_ONE,         0,                  KEY_KEYPAD_FOUR,            KEY_KEYPAD_SEVEN,           0,                      0,                  0,
    KEY_KEYPAD_ZERO,        KEY_KEYPAD_PERIOD,      KEY_KEYPAD_TWO,     KEY_KEYPAD_FIVE,            KEY_KEYPAD_SIX,             KEY_KEYPAD_EIGHT,       KEY_ESCAPE,         KEY_NUMBERLOCK,
    KEY_F11,                KEY_KEYPAD_PLUS,        KEY_KEYPAD_THREE,   KEY_KEYPAD_MINUS,           KEY_KEYPAD_MULTIPLY,        KEY_KEYPAD_NINE,        KEY_SCROLL_LOCK,    0,
    0,                      0,                      0,                  KEY_F7,                     0,                          0,                      0,                  0,

    // Extended keys at offset -0x10 (E0 prefix) (112 elements).
    KEY_WWW_SEARCH,         KEY_RIGHT_ALT,          0,                  0,                          KEY_RIGHT_CONTROL,          KEY_WWW_PREVIOUS_TRACK, 0,                  0,
    KEY_WWW_FAVORITES,      0,                      0,                  0,                          0,                          0,                      0,                  KEY_LEFT_GUI,
    KEY_WWW_REFRESH,        KEY_WWW_VOLUME_DOWN,    0,                  KEY_WWW_MUTE,               0,                          0,                      0,                  KEY_RIGHT_GUI,
    KEY_WWW_STOP,           0,                      0,                  KEY_WWW_CALCULATOR,         0,                          0,                      0,                  KEY_APPS,
    KEY_WWW_FORWARD,        0,                      KEY_WWW_VOLUME_UP,  0,                          KEY_WWW_PLAY_PAUSE,         0,                      0,                  KEY_ACPI_POWER,
    KEY_WWW_BACK,           0,                      KEY_WWW_HOME,       KEY_STOP,                   0,                          0,                      0,                  KEY_ACPI_SLEEP,
    KEY_MY_COMPUTER,        0,                      0,                  0,                          0,                          0,                      0,                  0,
    KEY_EMAIL,              0,                      KEY_KEYPAD_DIVIDE,  0,                          0,                          KEY_WWW_NEXT_TRACK,     0,                  0,
    KEY_WWW_MEDIA_SELECT,   0,                      0,                  0,                          0,                          0,                      0,                  0,  
    0,                      0,                      KEY_KEYPAD_ENTER,   0,                          0,                          0,                      KEY_ACPI_WAKE,      0,
    0,                      0,                      0,                  0,                          0,                          0,                      0,                  0,
    0,                      KEY_END,                0,                  KEY_CURSOR_LEFT,            KEY_HOME,                   0,                      0,                  0,
    KEY_INSERT,             KEY_DELETE,             KEY_CURSOR_DOWN,    0,                          KEY_CURSOR_RIGHT,           KEY_CURSOR_UP,          0,                  0,
    0,                      0,                      KEY_PAGE_DOWN,      0,                          0,                          KEY_PAGE_UP,            0,                  0,

    // Special extended keys.
    KEY_PRINT_SCREEN,       KEY_PAUSE,
    // clang-format on
};

/// @brief Attempts to send data to the keyboard port and waits until the device acknowledged it. If requires a resend, tries it again until it exhausts.
/// @param port The port to send the byteto.
/// @param byte The byte to send.
/// @return The PS/2 Controller status.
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

/// @brief Returns a KeyCode corresponding to the scan code given by the PS/2 keyboard.
/// @param scanCode The location of where the scan code is in memory.
/// @param scanCodeLength The length of the scan code in bytes.
/// @return The corresponding KeyCode.
KeyCode read_keycode_set_2(uint8_t *scanCode, uint8_t scanCodeLength)
{
    bool isExtended = false, isReleased = false;
    uint16_t code;

    switch (scanCodeLength)
    {
    case 1:
    byteRead:
        // Basic keys of scan code set 2.
        uint8_t lastByte = scanCode[scanCodeLength - 1];
        if (isExtended)
        {
            code = ps2_scan_code_set_2[lastByte - 0x10 + 136];
        }
        else
        {
            code = ps2_scan_code_set_2[lastByte];
        }

        break;
    case 2:
        // Could either be an extension key or key released prefix.
        uint8_t prefixByte = scanCode[0];
        if (prefixByte == 0xF0)
        {
            isReleased = true;
        }
        else
        {
            isExtended = true;
        }

        goto byteRead;
    case 3:
        // Is both an extension key and the key was released as it contains both prefixes.
        isReleased = true;
        isExtended = true;
        goto byteRead;
    case 4:
        // Special case; the KEY_PRINT_SCREEN button is pressed.
        code = KEY_PRINT_SCREEN;
        break;
    case 6:
        // Special case; the KEY_PRINT_SCREEN button is released.
        isReleased = true;
        code = KEY_PRINT_SCREEN;
        break;
    case 8:
        // Special case; the KEY_PAUSE button is released. Note that it does not have a pressed counterpart.
        code = KEY_PAUSE;
    default:
        // Unsupported key.
        // print(scanCodeLength);
        code = KEY_NONE;
        break;
    }

    return (KeyCode){
        .Pressed = !isReleased,
        .KeyCode = code,
    };
}

KeyCode read_sent_keycode()
{
    static uint8_t scanCode[8];
    uint8_t scanCodeLength = offload_ps2_output(scanCode, 8);

    return read_keycode_set_2(scanCode, scanCodeLength);
}
