// @decomp-flags /Od /fp:precise /Ob2
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <xmmintrin.h>

// --- Merged from zqui_cursor_pos.cpp ---
namespace src_m0 {
// VGUI: computes pixel coordinates for a cursor index in vgui::TextEntry.

namespace
{
static FORCEINLINE float Multiply(float x, float y) { return x * static_cast<float>(y) / 1080.0f; }
static FORCEINLINE void SetInitial(int& x, int& y, int firstY) { x = 3; y = firstY; }
struct TextEntry
{
    struct Methods
    {
        void* slots[309];
        void (*Measure)(TextEntry*, int, int, u16, int, int*, int*);
        void* reserved[5];
        int (*LineStart)(TextEntry*, int);
        int (*LineWidth)(TextEntry*, int, wchar_t*);
        void (*AdjustBounds)(TextEntry*, int, int*, int*, int*, int*);
        void (*NextLine)(TextEntry*, int*, int*);
        int (*FirstY)(TextEntry*);
        void* unused[3];
        int (*Start)(TextEntry*, int*);
    }* methods;
    byte reserved[0x420];
    byte text[0x40];
    byte breaks[0x2d];
    bool hidden;
    byte gap[0x16];
    int cursorOffset;
    byte gap2[8];
    int font;
    byte pad[4];
    u16 ruiFont;
    byte pad2[6];
    int fontHeight, minHeight;
    byte pad3[0x26c];
    bool indent;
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
struct CommandLine;
struct CommandMethods
{
    void* gap[11];
    int (*find)(CommandLine*, const char*);
};
struct CommandLine { CommandMethods* methods; };
struct Variable
{
    u8 gap[0x48];
    Variable* parent;
    u8 gap2[0x1c];
    int value;
    FORCEINLINE void read(int& output) const { output = parent->value; }
};

extern "C" CommandLine* CommandLine_14045D320();
extern "C" Variable Variable_141F0A8D0;
extern "C" wchar_t& At_1403A6AE0(void*, int);
extern "C" int& Break_1401E9520(void*, int);
extern "C" int CharWidth_1404F0A40(int, wchar_t, wchar_t, int);
extern "C" int Length_1401E9530(void*);
extern "C" int Width_1404C8C90(void*);
extern "C" int Copy_1411C31F0(wchar_t*, size_t, const wchar_t*, size_t);
extern "C" wchar_t* Copy_1411BC214(wchar_t*, const wchar_t*, size_t);
extern "C" int Max_1401F8FA0(int, int);
}


// @decomp va=0x1404f1150 symbol=TextEntry_CursorPos_1404F1150 status=cleaned name=TextEntry_CursorPos subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_CursorPos_1404F1150(TextEntry* self, int cursor, int* outX, int* outY)
{
    int x, y;
    SetInitial(x, y, !self->font ? 0 : self->methods->FirstY(self));
    self->cursorOffset = 0;
    int line = 0;
    if (cursor <= 0)
    {
        *outX = x + (self->indent ? self->offset : 0);
        *outY = y;
        return;
    }
    auto* command = CommandLine_14045D320();
    int setting;
    if (!command->methods->find(command, "-tools") &&
        (Variable_141F0A8D0.read(setting), static_cast<byte>(setting ? 1 : 0)))
    {
        x = 0;
        y = 0;
        *outX = 3;
        *outY = self->methods->FirstY(self);
        self->methods->AdjustBounds(self, cursor, &x, &y, outX, outY);
        return;
    }
    Surface* screen = Surface_1401FD8E0();
    int width, height;
    screen->methods->ScreenSize(screen, &width, &height);
    alignas(8) float scaled = Multiply(self->fontHeight, height);

    int rounded = _mm_cvtss_si32(_mm_set_ss(scaled));
    int fontSize = Max_1401F8FA0(rounded, self->minHeight);
    int start = self->methods->Start(self, &line);
    for (int i = start; i < Length_1401E9530(self->text); ++i)
    {
        wchar_t ch = At_1403A6AE0(self->text, i);
        if (self->hidden)
            ch = '*';
        if (cursor == i)
            break;
        if (Length_1401E9530(self->breaks) && line < Length_1401E9530(self->breaks) &&
            Break_1401E9520(self->breaks, line) == i)
        {
            self->methods->NextLine(self, &x, &y);
            ++line;
        }
        x += CharWidth_1404F0A40(self->font, ch, self->ruiFont, fontSize);
    }
    if (self->indent)
        x += self->offset;
    *outX = x;
    *outY = y;
}
} // namespace src_m0

// --- Merged from zqui_line_width.cpp ---
namespace src_m1 {
// VGUI: measures rendered line width for a cursor position in vgui::TextEntry.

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
} // namespace src_m1

// --- Merged from zqui_text_bounds.cpp ---
namespace src_m2 {
// VGUI: computes character bounding box coordinates for a cursor index in vgui::TextEntry.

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
} // namespace src_m2
