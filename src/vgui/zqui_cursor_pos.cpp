// VGUI: computes pixel coordinates for a cursor index in vgui::TextEntry.
// @decomp-flags /Od /fp:precise /Ob2
#include "tier0/platform.h"
#include <xmmintrin.h>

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


