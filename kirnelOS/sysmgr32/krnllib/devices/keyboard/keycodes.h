#pragma once

#include "utils/bitfield.h"
#include <stdint.h>

/// @brief Keys that don't have a standard character form.
typedef enum : uint16_t
{
    KEY_NONE = 0x0000, // Key does not exist or is unsupported.

    KEY_F1 = 0x0100,
    KEY_F2,
    KEY_F3,
    KEY_F4,
    KEY_F5,
    KEY_F6,
    KEY_F7,
    KEY_F8,
    KEY_F9,
    KEY_F10,
    KEY_F11,
    KEY_F12,

    KEY_LEFT_ALT,
    KEY_RIGHT_ALT,
    KEY_LEFT_SHIFT,
    KEY_RIGHT_SHIFT,
    KEY_LEFT_CONTROL,
    KEY_RIGHT_CONTROL,

    KEY_ENTER,
    KEY_ESCAPE,
    KEY_TAB,
    KEY_INSERT,
    KEY_BACKSPACE,
    KEY_DELETE,

    KEY_UP,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_HOME,
    KEY_END,
    KEY_PAGE_UP,
    KEY_PAGE_DOWN,
    KEY_WWW_BACK,
    KEY_WWW_FORWARD,
    KEY_WWW_HOME,

    KEY_CURSOR_UP,    // Arrow key up.
    KEY_CURSOR_DOWN,  // Arrow key down.
    KEY_CURSOR_LEFT,  // Arrow key left.
    KEY_CURSOR_RIGHT, // Arrow key right.

    KEY_CAPS_LOCK,

    KEY_KEYPAD_ONE,
    KEY_KEYPAD_TWO,
    KEY_KEYPAD_THREE,
    KEY_KEYPAD_FOUR,
    KEY_KEYPAD_FIVE,
    KEY_KEYPAD_SIX,
    KEY_KEYPAD_SEVEN,
    KEY_KEYPAD_EIGHT,
    KEY_KEYPAD_NINE,
    KEY_KEYPAD_ZERO,

    KEY_KEYPAD_PERIOD,
    KEY_KEYPAD_PLUS,
    KEY_KEYPAD_MINUS,
    KEY_KEYPAD_MULTIPLY,
    KEY_KEYPAD_DIVIDE,
    KEY_KEYPAD_ENTER,

    KEY_SCROLL_LOCK,
    KEY_NUMBER_LOCK,
    KEY_PRINT_SCREEN,

    KEY_LEFT_GUI,
    KEY_RIGHT_GUI,
    KEY_APPS,

    KEY_WWW_SEARCH,
    KEY_WWW_REFRESH,
    KEY_WWW_PREVIOUS_TRACK,
    KEY_WWW_NEXT_TRACK,
    KEY_WWW_MEDIA_SELECT,
    KEY_WWW_FAVORITES,
    KEY_WWW_VOLUME_DOWN,
    KEY_WWW_VOLUME_UP,
    KEY_WWW_MUTE,
    KEY_WWW_STOP,
    KEY_WWW_PLAY_PAUSE,
    KEY_WWW_CALCULATOR,

    KEY_ACPI_POWER,
    KEY_ACPI_SLEEP,
    KEY_ACPI_WAKE,

    KEY_PAUSE,
    KEY_STOP,
    KEY_MY_COMPUTER,
    KEY_EMAIL,
} KeyCodeEvents;

/// @brief Keys that have a character form and are part of the Unicode Basic Latin script.
typedef enum : uint16_t
{
    KEY_SPACE = ' ',
    KEY_EXCLAMATION_MARK = '!',
    KEY_QUOTATION_MARK = '"',
    KEY_HASH = '#',
    KEY_DOLLAR_SIGN = '$',
    KEY_PERCENT_SIGN = '%',
    KEY_AMPERSAND = '&',
    KEY_APOSTROPHE = '\'',
    KEY_LEFT_PARENTHESIS = '(',
    KEY_RIGHT_PARENTHESIS = ')',
    KEY_ASTERISK = '*',
    KEY_PLUS_SIGN = '+',
    KEY_COMMA = ',',
    KEY_MINUS_SIGN = '-',
    KEY_FULLSTOP = '.',
    KEY_SOLIDUS = '/',

    KEY_ONE = '1',
    KEY_TWO = '2',
    KEY_THREE = '3',
    KEY_FOUR = '4',
    KEY_FIVE = '5',
    KEY_SIX = '6',
    KEY_SEVEN = '7',
    KEY_EIGHT = '8',
    KEY_NINE = '9',
    KEY_ZERO = '0',

    KEY_COLON = ':',
    KEY_SEMICOLON = ';',
    KEY_LESS_THAN_SIGN = '<',
    KEY_EQUAL_SIGN = '=',
    KEY_GREATER_THAN_SIGN = '>',
    KEY_QUESTION_MARK = '?',
    KEY_AT_SIGN = '@',

    KEY_A = 'A',
    KEY_B = 'B',
    KEY_C = 'C',
    KEY_D = 'D',
    KEY_E = 'E',
    KEY_F = 'F',
    KEY_G = 'G',
    KEY_H = 'H',
    KEY_I = 'I',
    KEY_J = 'J',
    KEY_K = 'K',
    KEY_L = 'L',
    KEY_M = 'M',
    KEY_N = 'N',
    KEY_O = 'O',
    KEY_P = 'P',
    KEY_Q = 'Q',
    KEY_R = 'R',
    KEY_S = 'S',
    KEY_T = 'T',
    KEY_U = 'U',
    KEY_V = 'V',
    KEY_W = 'W',
    KEY_X = 'X',
    KEY_Y = 'Y',
    KEY_Z = 'Z',

    KEY_LEFT_SQUARE_BRACKET = '[',
    KEY_BACKSLASH = '\\',
    KEY_RIGHT_SQUARE_BRACKET = ']',
    KEY_CIRCUMFLEX_ACCENT = '^',
    KEY_LOW_LINE = '_',
    KEY_GRAVE_ACCENT = '`',

    KEY_LEFT_CURLY_BRACKET = '{',
    KEY_VERTICAL_BAR = '|',
    KEY_RIGHT_CURLY_BRACKET = '}',
    KEY_TILDE = '~',
} KeyCodeBasicLatin;

/// @brief True if the key was released; otherwise false.
BITFIELD_DEFINE(keyStateReleased);

/// @brief True if SHIFT was held during the key; otherwise false.
BITFIELD_DEFINE(keyStateShiftHeld);

/// @brief True if CTRL was held during the key; otherwise false.
BITFIELD_DEFINE(keyStateControlHeld);

/// @brief True if ALT was held during the key; otherwise false.
BITFIELD_DEFINE(keyStateAltHeld);

/// @brief True if Caps Lock was on during the key; otherwise false.
BITFIELD_DEFINE(keyStateCapsLockOn);

/// @brief True if Scroll Lock was on during the key; otherwise false.
BITFIELD_DEFINE(keyStateScrollLockOn);

/// @brief True if Number Lock was on during the key; otherwise false.
BITFIELD_DEFINE(keyStateNumberLockOn);

/// @brief True if a super key was on during the key; otherwise false.
BITFIELD_DEFINE(keyStateSuperKeyHeld); // Won't be used in this project's lifetime.

/// @brief The state of the KeyCode.
typedef uint8_t KeyCodeState;

/// @brief A key code from keyboard input.
typedef struct
{
    /// @brief The state of the KeyCode object.
    KeyCodeState State;

    /// @brief The key code or key event.
    uint16_t KeyCode;
} KeyCode;
