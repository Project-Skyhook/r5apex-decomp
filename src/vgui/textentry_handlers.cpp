// @decomp-flags /Od
// vgui::TextEntry reset, key input, and event dispatch handlers
#include "tier0/platform.h"

namespace vgui
{
struct TextEntryState;
struct TextEntryMethods
{
    void* reserved0[107];
    void (*reset)(TextEntryState*, int, int);
    void* reserved108[146];
    void (*confirm)(TextEntryState*);
};

struct TextEntryState
{
    TextEntryMethods* methods;
    byte control[0x490];
    bool enabled;
    byte gap[0x3f];
    void* delegate;
};
}

using vgui::TextEntryState;
extern "C" void Panel_Key_1401B3280(TextEntryState*, int);
extern "C" void TextEntry_1404FC680(TextEntryState*, int);
extern "C" void TextEntry_1404F7740(TextEntryState*, int);
extern "C" void Panel_1404C7250(TextEntryState*, int);

// @decomp va=0x1404f5f30 symbol=TextEntry_ResetIfEnabled status=cleaned name=TextEntry_ResetIfEnabled subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_ResetIfEnabled(TextEntryState* self)
{
    if (self->enabled)
        self->methods->reset(self, 0, 0);
}

// @decomp va=0x1404f63a0 symbol=TextEntry_OnKey status=cleaned name=TextEntry_OnKey subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_OnKey(TextEntryState* self, int key)
{
    Panel_Key_1401B3280(self, key);
    if (key == 0x6c)
    {
        self->methods->confirm(self);
        TextEntry_1404FC680(self, 0);
    }
}

// @decomp va=0x1404f7700 symbol=TextEntry_Dispatch status=cleaned name=TextEntry_Dispatch subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Dispatch(TextEntryState* self, int code)
{
    if (self->delegate)
        TextEntry_1404F7740(self, code);
    else
        Panel_1404C7250(self, code);
}
