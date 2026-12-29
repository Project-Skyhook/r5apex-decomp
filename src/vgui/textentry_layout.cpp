// @decomp-flags /Od /GA
// vgui::TextEntry resize handling, character write, and punctuation check helpers
#include "tier0/platform.h"

namespace TextLayout
{
struct TextEntry;
struct Methods
{
    void* pad[72];
    void (*invalidate)(TextEntry*, bool, bool);
};
struct Storage { u8 bytes[0x20]; };
struct TextEntry
{
    Methods* methods;
    u8 reserved[0x420];
    Storage characters;
    Storage undo;
    Storage lineBreaks;
    u8 gap[0x48];
    bool dirty;
    u8 pad[0x3f];
    int width;
    u8 pad2[0x14];
    int line;
};
}
using namespace TextLayout;

extern "C" void PanelSize_1404A93C0(TextEntry*, int, int);
extern "C" void Clear_1401E9D60(Storage*);
extern "C" void Append_1401E9540(Storage*, const int*);
extern "C" int Count_1401E9530(Storage*);
extern "C" void Grow_1403A6AF0(Storage*, int);
extern "C" u16* At_1403A6AE0(Storage*, int);
extern "C" void Recalculate_1404F85D0(TextEntry*);
extern "C" const u16 Punctuation_14171D100[];
extern "C" int Length_14047C3B0(const u16*);

// @decomp va=0x1404f0360 symbol=TextEntry_OnResize status=cleaned name=shared_vfunc_4f0360 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_OnResize(TextEntry* self, int width, int height)
{
    PanelSize_1404A93C0(self, width, height);
    self->line = 0;
    Clear_1401E9D60(&self->lineBreaks);
    int sentinel = 999999;
    Append_1401E9540(&self->lineBreaks, &sentinel);
    if (width > self->width)
        Recalculate_1404F85D0(self);
    self->width = width;
    self->methods->invalidate(self, false, false);
}

// @decomp va=0x1404f08c0 symbol=TextEntry_WriteCharacter status=cleaned name=shared_vfunc_4f08c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_WriteCharacter(TextEntry* self, u16 ch, int index)
{
    if (ch == '\n' || ch == 0)
    {
        self->line = 0;
        Clear_1401E9D60(&self->lineBreaks);
        int sentinel = 999999;
        Append_1401E9540(&self->lineBreaks, &sentinel);
    }
    if (index < 0)
        return;
    if (index >= Count_1401E9530(&self->characters))
        Grow_1403A6AF0(&self->characters, index - Count_1401E9530(&self->characters) + 1);
    *At_1403A6AE0(&self->characters, index) = ch;
    self->dirty = true;
}

// @decomp va=0x1404f05e0 symbol=TextEntry_IsPunctuation status=cleaned name=TextEntry_IsPunctuation subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool TextEntry_IsPunctuation(u16 ch)
{
    static int count = Length_14047C3B0(Punctuation_14171D100);
    for (int i = 0; i < count; ++i)
    {
        if (Punctuation_14171D100[i] == ch)
            return true;
    }
    return false;
}
