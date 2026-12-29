// Source Engine filesystem: TranslateExtendedKey implementation.
#include "tier0/platform.h"

namespace
{
enum ButtonCode
{
    KEY_PAD_0 = 37, KEY_PAD_1, KEY_PAD_2, KEY_PAD_3, KEY_PAD_4, KEY_PAD_5,
    KEY_PAD_6, KEY_PAD_7, KEY_PAD_8, KEY_PAD_9, KEY_PAD_DIVIDE,
    KEY_PAD_PLUS = 50, KEY_PAD_ENTER, KEY_PAD_DECIMAL,
    KEY_SLASH = 60, KEY_ENTER = 64, KEY_CAPSLOCK = 68,
    KEY_INSERT = 72, KEY_DELETE, KEY_HOME, KEY_END, KEY_PAGEUP, KEY_PAGEDOWN,
    KEY_LALT = 81, KEY_RALT, KEY_LCONTROL, KEY_RCONTROL,
    KEY_UP = 88, KEY_LEFT, KEY_DOWN, KEY_RIGHT
};
}

// @decomp va=0x1403a1b60 symbol=TranslateExtendedKey_1403A1B60 status=cleaned name=TranslateExtendedKey subsys=files_and_rpak
extern "C" DECOMP_NOINLINE ButtonCode TranslateExtendedKey_1403A1B60(ButtonCode code, bool extended)
{
    if (!extended)
    {
        switch (code)
        {
        case KEY_HOME:     return KEY_PAD_7;
        case KEY_UP:       return KEY_PAD_8;
        case KEY_PAGEUP:   return KEY_PAD_9;
        case KEY_LEFT:     return KEY_PAD_4;
        case KEY_RIGHT:    return KEY_PAD_6;
        case KEY_END:      return KEY_PAD_1;
        case KEY_DOWN:     return KEY_PAD_2;
        case KEY_PAGEDOWN: return KEY_PAD_3;
        case KEY_INSERT:   return KEY_PAD_0;
        case KEY_DELETE:   return KEY_PAD_DECIMAL;
        }
    }
    else
    {
        switch (code)
        {
        case KEY_ENTER:    return KEY_PAD_ENTER;
        case KEY_LALT:     return KEY_RALT;
        case KEY_LCONTROL: return KEY_RCONTROL;
        case KEY_SLASH:    return KEY_PAD_DIVIDE;
        case KEY_CAPSLOCK: return KEY_PAD_PLUS;
        }
    }
    return code;
}
