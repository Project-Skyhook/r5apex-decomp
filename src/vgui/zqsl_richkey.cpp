#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template<unsigned offset, typename Result = void, typename... Args>
static FORCEINLINE Result Call(void* object, Args... args)
{
    auto table = *reinterpret_cast<void***>(object);
    return reinterpret_cast<Result (*)(void*, Args...)>(table[offset / 8])(object, args...);
}
extern "C" void* g_Input_14D40B3B8;
static FORCEINLINE bool Down(int key)
{
    return Call<0x90, bool>(g_Input_14D40B3B8, key);
}
struct RichText
{
    byte reserved[0x2fc];
    int cursor;
    byte reserved2[8];
    int previous;
};
extern "C" void KeyTyped_1404C76A0(RichText*, int);
}

// @decomp va=0x1404ddf10 symbol=RichTextKeyTyped_1404DDF10 status=cleaned name=vgui__RichTextCommon__OnKeyCodeTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextKeyTyped_1404DDF10(RichText* self, int key)
{
    bool shift = Down(79) || Down(80);
    bool ctrl = Down(83) || Down(84);
    bool alt = Down(81) || Down(82);
    bool win = Down(85) || Down(86);
    bool pass = false;
    if (ctrl)
    {
        switch (key)
        {
        case 13: case 34: case 72:
            Call<0x808>(self);
            break;
        case 74: case 76:
            Call<0x828>(self);
            break;
        case 75: case 77:
            Call<0x830>(self);
            break;
        default:
            pass = true;
            break;
        }
    }
    else if (alt)
        pass = true;
    else
    {
        switch (key)
        {
        case 64: case 67: case 70: case 79: case 80:
            pass = true;
            break;
        case 73:
            if (shift)
                Call<0x808>(self);
            break;
        case 74:
            Call<0x828>(self);
            break;
        case 75:
            Call<0x830>(self);
            break;
        case 76:
            Call<0x838>(self);
            break;
        case 77:
            Call<0x840>(self);
            break;
        default:
            return;
        }
    }
    self->previous = self->cursor;
    if (pass)
        KeyTyped_1404C76A0(self, key);
}
