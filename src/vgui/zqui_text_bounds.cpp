// VGUI: computes character bounding box coordinates for a cursor index in vgui::TextEntry.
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
        int (*LineWidth)(TextEntry*, int, wchar_t*);
    }* methods;
    byte reserved[0x420];
    byte text[0x90];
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
        void* pad2[6];
        void (*Measure)(Surface*, u16, wchar_t*, int, bool, int*, int*);
        void* pad3[62];
        void (*Convert)(Surface*, const wchar_t*, wchar_t*, int);
        void* pad4[3];
        u16 (*RuiFont)(Surface*, int);
    }* methods;
};
extern "C" Surface* Surface_1401FD8E0();
extern "C" wchar_t* Data_1404E1990(void*);
extern "C" int Length_1401E9530(void*);
extern "C" int Width_1404C8C90(void*);
extern "C" int Copy_1411C31F0(wchar_t*, size_t, const wchar_t*, size_t);
extern "C" wchar_t* Copy_1411BC214(wchar_t*, const wchar_t*, size_t);
extern "C" int Max_1401F8FA0(int, int);
}

// @decomp va=0x1404f0d60 symbol=TextEntry_AdjustBounds_1404F0D60 status=cleaned name=TextEntry_AdjustBounds subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_AdjustBounds_1404F0D60(TextEntry* self, int cursor, int* left, int* top, int* right, int* bottom)
{
    if (!Data_1404E1990(self->text))
        return;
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
    wchar_t converted[1024], original[1024], prefix[1024];
    if (Copy_1411C31F0(original, 1024, Data_1404E1990(self->text), Length_1401E9530(self->text)))
        return;
    original[Length_1401E9530(self->text)] = 0;
    Surface* conversion = Surface_1401FD8E0();
    conversion->methods->Convert(conversion, original, converted, 1024);
    Surface* measure = Surface_1401FD8E0();
    int tw, th;
    measure->methods->Measure(measure, self->ruiFont, converted, fontSize, false, &tw, &th);
    *right += self->methods->LineWidth(self, cursor, converted);
    int available = Width_1404C8C90(self) - 4;
    int start = self->methods->LineStart(self, cursor);
    if (start > 0)
    {
        Copy_1411BC214(prefix, converted, start - 1);
        Surface* previous = Surface_1401FD8E0();
        int pw, ph;
        previous->methods->Measure(previous, self->ruiFont, prefix, fontSize, false, &pw, &ph);
        *top += ph;
        *bottom += ph;
    }
    if (*right <= available)
        return;
    *left = available - (*right + 3);
    *right = available;
}
