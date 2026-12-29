// VGUI: measures rendered line width for a cursor position in vgui::TextEntry.
// @decomp-flags /Od /fp:precise /Ob2
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
static FORCEINLINE float Multiply(float x, float y) { return x * static_cast<float>(y) / 1080.0f; }
struct TextEntry
{
    struct Methods
    {
        void* slots[309];
        void (*Measure)(TextEntry*, int, int, u16, int, int*, int*);
        void* reserved[5];
        int (*LineStart)(TextEntry*, int);
    }* methods;
    byte reserved[0x4b0];
    int font;
    byte pad[4];
    u16 ruiFont;
    byte pad2[6];
    int fontHeight, minHeight;
    byte pad3[0x270];
    int offset;
};
struct Surface
{
    struct Methods
    {
        void* slots[54];
        void (*ScreenSize)(Surface*, int*, int*);
        void* pad[33];
        int (*Height)(Surface*, int);
        void* pad2[73];
        u16 (*RuiFont)(Surface*, int);
    }* methods;
};
extern "C" Surface* Surface_1401FD8E0();
extern "C" int Max_1401F8FA0(int, int);
}

// @decomp va=0x1404f0b80 symbol=TextEntry_LineWidth_1404F0B80 status=cleaned name=TextEntry_LineWidth subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int TextEntry_LineWidth_1404F0B80(TextEntry* self, int cursor, void*)
{
    int start = self->methods->LineStart(self, cursor);
    if (start == cursor)
        return 0;
    if (!self->ruiFont)
    {
        Surface* surface = Surface_1401FD8E0();
        self->ruiFont = surface->methods->RuiFont(surface, self->font);
        Surface* metrics = Surface_1401FD8E0();
        self->fontHeight = metrics->methods->Height(metrics, self->font);
    }
    Surface* screen = Surface_1401FD8E0();
    int width, height;
    screen->methods->ScreenSize(screen, &width, &height);
    alignas(8) float scaled = Multiply(self->fontHeight, height);

    int rounded = _mm_cvtss_si32(_mm_set_ss(scaled));
    int fontSize = Max_1401F8FA0(rounded, self->minHeight);
    int textWidth, textHeight;
    self->methods->Measure(self, start, cursor, self->ruiFont, fontSize, &textWidth, &textHeight);
    return textWidth + self->offset;
}
