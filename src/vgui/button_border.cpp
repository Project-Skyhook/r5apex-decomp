#include "tier0/platform.h"

namespace
{
struct Button
{
    struct Methods
    {
        void* pad00[63];
        bool (*Enabled)(Button*);
    }* methods;
    byte pad08[0x318];
    u16 flags;
    byte pad322[0x16];
    void* normal;
    void* pressed;
    void* focus;

    FORCEINLINE bool Test(int bit) const
    {
        return (byte(flags >> bit) & 1) != 0;
    }
};
}

// @decomp va=0x140498a20 symbol=Button_SelectBorder status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Button_SelectBorder(Button* button, bool depressed, bool, bool, bool focused)
{
    if (button->Test(3))
    {
        if (depressed)
            return button->pressed;
        if (focused)
            return button->focus;
        if (button->methods->Enabled(button) && button->Test(6))
            return button->focus;
        return button->normal;
    }
    if (depressed)
        return button->pressed;
    return button->normal;
}
