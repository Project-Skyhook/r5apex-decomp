// @decomp-ltcg
#include "tier0/platform.h"
#include "../engine/button_code_remap.h"

namespace
{
struct Button
{
    struct Methods
    {
        void* reserved[112];
        void (*KeyPressed)(Button*, int);
        void* pad388[168];
        void (*SetArmed)(Button*, bool);
        void* pad8D0[13];
        void (*Click)(Button*);
    }* methods;
    u8 pad08[0x100];
    u8 flags;
    u8 pad109[0x217];
    u16 state;
    u8 pad322[14];
    int activation;
};

static DECOMP_NOINLINE int ButtonCode_RemapJoystick(int code)
{
    return ButtonCode::RemapJoystick(code);
}
}

extern "C" void Panel_OnKeyCodeReleasedVgui(void*, int);

// @decomp va=0x140499fa0 symbol=Button_OnKeyCodeReleased status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Button_OnKeyCodeReleased(Button* button, int key)
{
    int mapped = ButtonCode_RemapJoystick(key);
    u8 armed = button->state >> 5;
    if ((armed & 1) && mapped == 0x73)
    {
        button->methods->SetArmed(button, true);
        if (button->activation != 1)
            button->methods->Click(button);
    }
    else if ((armed & 1) && (mapped == 0x40 || mapped == 0x41))
    {
        button->methods->SetArmed(button, true);
        button->methods->KeyPressed(button, 0x6c);
    }
    else
        Panel_OnKeyCodeReleasedVgui(button, key);
    button->state &= ~0x20;
    if (!(button->flags & 8))
        button->methods->SetArmed(button, false);
}
