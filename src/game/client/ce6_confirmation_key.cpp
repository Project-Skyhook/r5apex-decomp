#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModUI::GenericConfirmation::vfunc_128 (Confirmation_OnKeyCode).
// ---------------------------------------------------------------------------

namespace {
struct Confirmation;
struct Surface;
struct GameUI {
    byte pad000[0x34c];
    int inputSlot;
};
struct SurfaceMethods {
    void* pad00[0x338 / 8];
    void (*PlaySound)(Surface*, const char*);
};
struct ConfirmationMethods {
    void* pad00[0x860 / 8];
    void (*Close)(Confirmation*);
    void* pad868[(0x9b0 - 0x868) / 8];
    void* (*GetCloseOverride)(Confirmation*);
};
struct Surface { SurfaceMethods* methods; };
struct Confirmation {
    ConfirmationMethods* methods;
    byte pad008[0x3c9 - 8];
    bool canAccept;
    bool canCancel;
    byte pad3cb[0x748 - 0x3cb];
    void (*accept)();
    byte pad750[0x760 - 0x750];
    void (*cancel)();
};

extern "C" GameUI* g_pGameUI_14D4DCFE8;
extern "C" Surface* g_PanelSurface_14D40B3B0;
extern "C" void BaseModFrame_OnKeyCode_140927BE0(Confirmation*, int);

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

// @decomp va=0x14093fe40 symbol=Confirmation_OnKeyCode status=cleaned name=BaseModUI::GenericConfirmation::vfunc_128 subsys=client_entities
extern "C" void Confirmation_OnKeyCode(Confirmation* panel, int code) {
    const int joystick = code - 115;
    const int inputSlot = InputSlot(code, joystick);
    const int baseCode = BaseKeyCode(code, joystick);
    g_pGameUI_14D4DCFE8->inputSlot = inputSlot;
    switch (baseCode) {
    case 70:
    case 116:
        if (panel->canCancel) {
            g_PanelSurface_14D40B3B0->methods->PlaySound(g_PanelSurface_14D40B3B0, "UI_Menu_Back");
            if (!panel->methods->GetCloseOverride(panel)) {
                panel->methods->Close(panel);
            }
            if (panel->cancel) {
                panel->cancel();
            }
            return;
        }
        // Fall through to the accept action.
    case 115:
        if (panel->canAccept) {
            g_PanelSurface_14D40B3B0->methods->PlaySound(g_PanelSurface_14D40B3B0, "UI_Menu_Accept");
            if (!panel->methods->GetCloseOverride(panel)) {
                panel->methods->Close(panel);
            }
            if (panel->accept) {
                panel->accept();
            }
        }
        break;
    default:
        BaseModFrame_OnKeyCode_140927BE0(panel, code);
        break;
    }
}
