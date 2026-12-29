// @decomp-flags /Od /fp:precise
// vgui::TextEntry character insertion helper
#include "tier0/platform.h"

namespace
{
struct Entry;
struct Buffer { u8 data[32]; };
struct Methods
{
    void* reserved[5];
    void (*repaint)(Entry*);
    void* gap1[11];
    void (*advance)(Entry*, int);
    void* gap2[245];
    bool (*allowed)(Entry*, wchar_t);
    void* gap3[37];
    void (*layout)(Entry*);
    void (*updateScroll)(Entry*);
    void* gap4[2];
    void (*updateCursor)(Entry*);
    void* gap5[5];
    void (*setChar)(Entry*, wchar_t, int);
    void* gap6[12];
    void (*deny)(Entry*);
};

struct Entry
{
    Methods* methods;
    u8 panel[0x294];
    bool special;
    u8 gap0[0x183];
    bool unicode;
    u8 gap1[7];
    Buffer text;
    Buffer undo;
    Buffer breaks;
    int cursor;
    u8 gap2[0x18];
    int selection[2];
    u8 gap3[8];
    int maxChars;
    u8 gap4[0x18];
    bool changed;
    bool multiline;
    u8 gap5[0x39];
    bool appendOnly;
    u8 gap6[0x1c];
    int firstDirtyLine;
    u8 flags;
    bool numeric;
    bool chain;
};
}

extern "C" int Length_1401E9530(Buffer*);
extern "C" wchar_t& At_1403A6AE0(Buffer*, int);
extern "C" int& Break_1401E9520(Buffer*, int);
extern "C" void Remove_1404E1A90(Buffer*, int, int);
extern "C" bool Special_1404F05E0(wchar_t);
extern "C" int IsDigit_1411BBDF8(wchar_t);
extern "C" void ScrollRight_1404F86A0(Entry*);
extern "C" void Refresh_1404F9800(Entry*);

// @decomp va=0x1404f8eb0 symbol=TextEntry_InsertCharacter status=cleaned name=shared_vfunc_4f8eb0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_InsertCharacter(Entry* self, wchar_t first, wchar_t second)
{
    if (first == 13)
        return;
    if (!self->multiline && first == 10)
        return;
    if (!self->special && Special_1404F05E0(first))
        return;
    if (!self->methods->allowed(self, first))
        return;
    if (first == 9)
        return;

    if (self->numeric)
    {
        bool canNegate = self->cursor == 0 &&
            ((Length_1401E9530(&self->text) > 0 && At_1403A6AE0(&self->text, 0) != L'-') ||
              Length_1401E9530(&self->text) == 0);
        if (!IsDigit_1411BBDF8(first) && char(first) != '.' && !(canNegate && first == L'-'))
        {
            self->methods->deny(self);
            return;
        }
    }
    if (!self->unicode && first > 127)
        return;
    int units = second == 0 ? 1 : 2;
    if (self->maxChars > -1 && Length_1401E9530(&self->text) >= self->maxChars)
    {
        if (self->maxChars > 0 && self->multiline && self->appendOnly)
        {
            while (Length_1401E9530(&self->text) > self->maxChars)
            {
                if (self->firstDirtyLine == 0)
                    self->methods->layout(self);
                if (Break_1401E9520(&self->breaks, 0) > Length_1401E9530(&self->text))
                {
                    self->firstDirtyLine = -1;
                    self->methods->layout(self);
                }
                if (Break_1401E9520(&self->breaks, 0) + 1 < Length_1401E9530(&self->text))
                {
                    Remove_1404E1A90(&self->text, 0, Break_1401E9520(&self->breaks, 0));
                    if (self->cursor > Length_1401E9530(&self->text))
                        self->cursor = Length_1401E9530(&self->text);
                    else
                    {
                        self->cursor -= Break_1401E9520(&self->breaks, 0) + 1;
                        if (self->cursor < 0)
                            self->cursor = 0;
                    }

                    if (self->selection[0] > -1)
                    {
                        self->selection[0] = self->selection[0] - (Break_1401E9520(&self->breaks, 0) + 1);
                        if (self->selection[0] <= 0)
                            self->selection[0] = -1;
                        self->selection[1] = self->selection[1] - (Break_1401E9520(&self->breaks, 0) + 1);
                        if (self->selection[1] <= 0)
                            self->selection[1] = -1;
                    }
                    for (int i = Length_1401E9530(&self->text) - 1; i >= 0; --i)
                        self->methods->setChar(self, At_1403A6AE0(&self->text, i), i + 1);
                    self->firstDirtyLine = -1;
                    self->methods->layout(self);
                }
            }
        }
        else
        {
            self->methods->deny(self);
            return;
        }
    }

    if (self->appendOnly)
    {
        self->methods->setChar(self, first, Length_1401E9530(&self->text));
        if (units == 2)
            self->methods->setChar(self, second, Length_1401E9530(&self->text));
        self->cursor = Length_1401E9530(&self->text);
    }
    else
    {
        for (int i = Length_1401E9530(&self->text) - 1; i >= self->cursor; --i)
            self->methods->setChar(self, At_1403A6AE0(&self->text, i), i + units);
        self->methods->setChar(self, first, self->cursor);
        if (units == 2)
            self->methods->setChar(self, second, self->cursor + 1);
        self->cursor += units;
    }
    if (first == 10)
        self->methods->layout(self);
    if (self->chain && Length_1401E9530(&self->text) == self->maxChars)
        self->methods->advance(self, 0);
    ScrollRight_1404F86A0(self);
    self->changed = true;
    Refresh_1404F9800(self);
    self->methods->updateScroll(self);
    self->methods->updateCursor(self);
    self->methods->repaint(self);
}
