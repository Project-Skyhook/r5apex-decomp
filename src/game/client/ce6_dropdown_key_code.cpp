#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModUI::DropDownMenu::vfunc_128 (Dropdown_OnKeyCode).
// ---------------------------------------------------------------------------

namespace {
struct GameUI {
    byte pad000[0x34c];
    int inputSlot;
};
struct Dropdown {
    byte pad000[0x3f4];
    bool expanded;
};
extern "C" GameUI* g_pGameUI_14D4DCFE8;
extern "C" void SelectAdjacent_14093AC20(Dropdown*, int);
extern "C" void Panel_OnKeyCode_1404C72B0(Dropdown*, int);

static FORCEINLINE int InputSlot(int code, int joystick) {
    if (static_cast<unsigned int>(joystick) > 193)
        return 0;
    if (static_cast<unsigned int>(joystick) <= 127)
        return joystick / 32;
    const int direction = code - 243;
    if (static_cast<unsigned int>(direction) <= 15)
        return direction / 4;
    const int axis = code - 259;
    if (static_cast<unsigned int>(axis) <= 47)
        return axis / 12;
    return 0;
}

static FORCEINLINE int BaseKeyCode(int code, int joystick) {
    if (static_cast<unsigned int>(joystick) <= 127)
        return joystick % 32 + 115;
    const int direction = code - 243;
    if (static_cast<unsigned int>(direction) <= 15)
        return direction % 4 + 243;
    const int axis = code - 259;
    if (static_cast<unsigned int>(axis) <= 47)
        return axis % 12 + 259;
    return code;
}
}

// @decomp va=0x14093b3c0 symbol=Dropdown_OnKeyCode status=cleaned name=BaseModUI::DropDownMenu::vfunc_128 subsys=client_entities
extern "C" void Dropdown_OnKeyCode(Dropdown* panel, int code) {
    const int joystick = code - 115;
    const int inputSlot = InputSlot(code, joystick);
    const int baseCode = BaseKeyCode(code, joystick);
    if (inputSlot != g_pGameUI_14D4DCFE8->inputSlot || inputSlot < 0)
        return;
    switch (baseCode) {
    case 0x5b:
    case 0x78:
    case 0xf4:
    case 0x103:
    case 0x109:
        if (panel->expanded)
            return SelectAdjacent_14093AC20(panel, 0);
        break;
    case 0x59:
    case 0x77:
    case 0xf6:
    case 0x104:
    case 0x10a:
        if (panel->expanded)
            return SelectAdjacent_14093AC20(panel, 1);
        break;
    }
    Panel_OnKeyCode_1404C72B0(panel, code);
}
