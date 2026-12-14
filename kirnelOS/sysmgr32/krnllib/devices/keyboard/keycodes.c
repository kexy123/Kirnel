#include "keycodes.h"
#include "utils/bitfield.h"

BITFIELD(keyStateReleased, 0, 1);
BITFIELD(keyStateShiftHeld, 1, 1);
BITFIELD(keyStateControlHeld, 2, 1);
BITFIELD(keyStateAltHeld, 3, 1);
BITFIELD(keyStateCapsLockOn, 4, 1);
BITFIELD(keyStateScrollLockHeld, 5, 1);
BITFIELD(keyStateNumberLockHeld, 6, 1);
BITFIELD(keyStateSuperKeyHeld, 7, 1);
