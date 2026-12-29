// Source Engine gameui: HudElement_GetTextBuffer implementation.
#include "tier0/platform.h"

namespace
{
struct TextBuffer
{
    char* data;
    volatile s64 capacity;
    s64 growSize;
    s64 size;
};

struct HudPanel
{
    byte reserved[0x258];
    TextBuffer text;
};

struct HudElement
{
    byte reserved[0x28];
    HudPanel* panel;
};

extern "C" void UtlBuffer_Grow_1401C8320(TextBuffer*, s64);
}

// @decomp va=0x14097e0b0 symbol=HudElement_GetTextBuffer_14097E0B0 status=cleaned name=HudElement_GetTextBuffer subsys=hud_and_rui
extern "C" DECOMP_NOINLINE const char* HudElement_GetTextBuffer_14097E0B0(HudElement* element)
{
    auto& text = element->panel->text;
    if (text.size == 0)
    {
        static_cast<volatile TextBuffer&>(text).size = 1;
        auto capacity = text.capacity;
        if (capacity < 1)
        {
            UtlBuffer_Grow_1401C8320(&text, 1 - capacity);
            capacity = text.capacity;
            if (capacity < 1)
                text.size = capacity;
        }
        text.data[0] = '\0';
    }
    return text.data;
}


