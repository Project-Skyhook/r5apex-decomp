// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include <string.h>

namespace
{
union Color
{
    u32 packed;
    byte channels[4];
};

struct Button
{
    struct Methods
    {
        void* slots[287];
        bool (*IsSelected)(Button*);
    }* methods;
    byte reserved[0x318];
    u16 flags;
    byte reserved2[0x2e];
    Color normal;
    Color background;
    Color armed;
    Color armedBackground;
    Color depressed;
    Color depressedBackground;
    Color focus;
    Color blink;
};
struct RadioButton : Button
{
    byte reserved3[0xfb];
    byte selected[4];
};

struct System
{
    struct Methods
    {
        void* slots[6];
        int (*GetTimeMillis)(System*);
    }* methods;
};
extern "C" System* g_VGuiSystem_14D40B370;
extern "C" float Sin_141203360(float);

static FORCEINLINE byte BlendChannel(byte base, byte blink, float weight, float inverse)
{
    return static_cast<byte>(static_cast<int>(blink * inverse + base * weight));
}
}

static FORCEINLINE Color* ForegroundColor(Button* button, Color* output)
{
    auto flags = button->flags;
    const auto low = static_cast<byte>(flags);
    const bool blinking = (static_cast<byte>(flags >> 9) & 1) != 0;
    if (!blinking)
    {
        if ((byte(flags >> 1) & 1) != 0)
        {
            output->packed = button->depressed.packed;
            return output;
        }
        if (low & 1)
        {
            output->packed = button->armed.packed;
            return output;
        }
        output->packed = button->normal.packed;
        return output;
    }

    u32 initial;
    if ((byte(flags >> 1) & 1) != 0)
        initial = button->depressed.packed;
    else if (low & 1)
        initial = button->armed.packed;
    else
        initial = button->normal.packed;
    Color color;
    color.packed = initial;
    auto system = g_VGuiSystem_14D40B370;
    const float phase = static_cast<float>(system->methods->GetTimeMillis(system)) * 0.01f;
    const float weight = (Sin_141203360(phase) + 1.0f) * 0.5f;
    if ((static_cast<byte>(button->flags >> 9) & 1) != 0)
    {
        const float inverse = 1.0f - weight;
        color.channels[0] = BlendChannel(byte(initial), button->blink.channels[0], weight, inverse);
        color.channels[1] = BlendChannel(color.channels[1], button->blink.channels[1], weight, inverse);
        color.channels[2] = BlendChannel(color.channels[2], button->blink.channels[2], weight, inverse);
        color.channels[3] = BlendChannel(color.channels[3], button->blink.channels[3], weight, inverse);
    }
    output->packed = color.packed;
    return output;
}


// @decomp va=0x140498250 symbol=Button_GetForegroundColor_140498250 status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Color* Button_GetForegroundColor_140498250(Button* button, Color* output)
{
    return ForegroundColor(button, output);
}

// @decomp va=0x140501a50 symbol=RadioButton_GetForegroundColor_140501a50 status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Color* RadioButton_GetForegroundColor_140501a50(RadioButton* button, Color* output)
{
    if (button->methods->IsSelected(button))
    {
        memcpy(output, button->selected, sizeof(Color));
        return output;
    }
    return ForegroundColor(button, output);
}
