// @decomp-flags /Od
// vgui::TextEntry word-wrap and line-break recalculation
#include "tier0/platform.h"

namespace TextWrap
{
struct Entry;
struct Methods
{
    void* reserved[302];
    void (*update)(Entry*);
    void* other[15];
    void (*newLine)(Entry*, int*, int*);
};
struct Entry
{
    Methods* methods;
    u8 reserved[0x420];
    u8 text[32];
    u8 undo[32];
    u8 breaks[32];
    u8 gap[13];
    bool hidden;
    u8 pad[26];
    int last;
    int reserved2;
    int font;
    int reserved3;
    u16 symbol;
    u8 gap2[6];
    int mode;
    int reserved4;
    bool dirty;
    bool multiline;
    u8 gap3[6];
    void* scrollbar;
    u8 gap4[72];
    int line;
};

struct Layout
{
    bool inWord, lineEmpty;
    u16 pad;
    u16 ch;
    u16 pad2;
    bool firstWord;
    int pos, start, remove, x, wordWidth, width, wordStart, advance, font, y, sentinel;
};
}
using namespace TextWrap;

extern "C" int Width_1404C8C90(void*);
extern "C" int Count_1401E9530(void*);
extern "C" void Clear_1401E9D60(void*);
extern "C" void Remove_140222970(void*, int);
extern "C" void Append_1401E9540(void*, const int*);
extern "C" int* Index_1401E9520(void*, int);
extern "C" u16* At_1403A6AE0(void*, int);
extern "C" int Advance_1404F0A40(int, u16, u16, int);
extern "C" int IsSpace_1411BBE04(u16);
extern "C" int IsControl_1411BBDEC(u16);

// @decomp va=0x1404f4750 symbol=TextEntry_RecalculateLineBreaks status=cleaned name=shared_vfunc_4f4750 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_RecalculateLineBreaks(Entry* self)
{
    if (!self->multiline || self->hidden)
        return;
    if (Count_1401E9530(self->text) < 1)
        return;

    Layout l;
    l.font = self->font;
    l.width = Width_1404C8C90(self) - 2;
    if (self->scrollbar)
        l.width -= Width_1404C8C90(self->scrollbar);
    l.x = 3;
    l.y = 1;
    l.wordStart = 0;
    l.wordWidth = 0;
    l.inWord = false;
    l.lineEmpty = true;
    l.firstWord = true;
    if (self->line <= 0)
    {
        Clear_1401E9D60(self->breaks);
        l.start = 0;
    }
    else
    {
        for (l.remove = self->line + 1; l.remove < Count_1401E9530(self->breaks); ++l.remove)
        {
            Remove_140222970(self->breaks, l.remove);
            --l.remove;
        }
        l.start = *Index_1401E9520(self->breaks, self->line);
    }
    if ((*At_1403A6AE0(self->text, l.start) == '\r' || *At_1403A6AE0(self->text, l.start) == '\n') && l.start > 0)
        ++l.start;

    for (l.pos = l.start; l.pos < Count_1401E9530(self->text); ++l.pos)
    {
        l.ch = *At_1403A6AE0(self->text, l.pos);
        if (!IsSpace_1411BBE04(l.ch))
        {
            if (l.inWord)
            {
                // Continue measuring the current word.
            }
            else
            {
                l.wordStart = l.pos;
                l.inWord = true;
                l.firstWord = l.lineEmpty;
                l.wordWidth = 0;
            }
        }
        else
            l.inWord = false;

        l.advance = Advance_1404F0A40(l.font, l.ch, self->symbol, self->mode);
        if (!IsControl_1411BBDEC(l.ch))
            l.lineEmpty = false;
        if (l.x + l.advance >= l.width || l.ch == '\r' || l.ch == '\n')
        {
            self->methods->newLine(self, &l.x, &l.y);
            l.lineEmpty = true;
            l.inWord = false;
            if (l.ch == '\r' || l.ch == '\n')
                Append_1401E9540(self->breaks, &l.pos);
            else if (l.firstWord)
                Append_1401E9540(self->breaks, &l.pos);
            else
            {
                Append_1401E9540(self->breaks, &l.wordStart);
                l.pos = l.wordStart;
            }
            l.wordWidth = 0;
        }
        l.x += l.advance;
        l.wordWidth += l.advance;
    }
    self->last = l.pos - 1;
    l.sentinel = 999999;
    Append_1401E9540(self->breaks, &l.sentinel);
    self->methods->update(self);
}
