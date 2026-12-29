// @decomp-flags /Od /fp:precise
// vgui::TextEntry line navigation, backspace, IME composition, and context-menu helpers
#include "tier0/platform.h"

namespace
{
struct Entry;
struct Menu;
struct Buffer { u8 data[32]; };
struct Methods
{
    void* reserved[5];
    void (*repaint)(Entry*);
    void* gap1[248];
    void (*moveEnd)(Entry*);
    void* gap2;
    void (*insertChar)(Entry*, wchar_t, bool);
    void* gap3[19];
    void (*deleteSelection)(Entry*);
    void* gap4;
    void (*saveUndo)(Entry*);
    void* gap5[7];
    bool (*editable)(Entry*);
    void* gap6[15];
    void (*updateScroll)(Entry*);
    void* gap7[2];
    void (*updateCursor)(Entry*);
    void* gap8[5];
    void (*setChar)(Entry*, wchar_t, int);
    bool (*selection)(Entry*, int*, int*);
    void* gap9[5];
    void (*nextLine)(Entry*, int*, int*);
    int (*firstY)(Entry*);
};

struct Entry
{
    Methods* methods;
    u8 panel[0x420];
    Buffer text;
    Buffer undo;
    Buffer breaks;
    int cursor;
    bool atStart;
    bool atEnd;
    u8 gap3[7];
    bool hidden;
    u8 gap4[14];
    int selection[2];
    int cursorOffset;
    int reserved;
    u32 maxChars;
    int font;
    u8 gap6[4];
    wchar_t mask;
    u8 gap7[6];
    int spacing;
    u8 gap8[4];
    bool changed;
    u8 gap9[0x2f];
    int firstVisible;
    u8 gap10[0x1c];
    Menu* menu;
    int firstDirtyLine;
    u8 padding[0x22e];
    signed char replaceStart, replaceEnd;
};

template<int N> struct MenuSlots : MenuSlots<N - 1>
{
    virtual void reserved(MenuSlots<N>*) = 0;
};
template<> struct MenuSlots<0> {};
template<> struct MenuSlots<16> : MenuSlots<15> { virtual void activate(int) = 0; };
template<> struct MenuSlots<39> : MenuSlots<38> { virtual void setVisible(bool) = 0; };
template<> struct MenuSlots<73> : MenuSlots<72> { virtual void layout(bool, bool) = 0; };
struct Menu : MenuSlots<270>
{
    virtual void enable(const char*, bool) = 0;
};

struct Input;
struct InputMethods
{
    void* gap[8];
    void (*cursor)(Input*, int*, int*);
};
struct Input { InputMethods* methods; };
struct Surface;
struct SurfaceMethods
{
    void* gap[53];
    void (*screen)(Surface*, int*, int*);
};
struct Surface { SurfaceMethods* methods; };

struct FocusTarget;
struct FocusMethods
{
    void* gap[7];
    const wchar_t* (*composition)(FocusTarget*, u32*);
};
struct FocusTarget { FocusMethods* methods; };
}

extern "C" Input* Input_1401FD8C0();
extern "C" Surface* Surface_1401FD8E0();
extern "C" const char Cut_1413866AC[];
extern "C" const char Copy_1413866A4[];
extern "C" void Size_1404C38E0(Menu*, int*, int*);
extern "C" void Position_1404C37E0(Menu*, int, int);
extern "C" FocusTarget* Focus_14039E230();
extern "C" u32 Min_1401EAF40(u32, u32);
extern "C" int Length_1401E9530(Buffer*);
extern "C" wchar_t& At_1403A6AE0(Buffer*, int);
extern "C" int& Break_1401E9520(Buffer*, int);
extern "C" void Remove_1404FE3A0(Buffer*, int);
extern "C" void Clear_1401E9D60(Buffer*);
extern "C" int AppendBreak_1401E9540(Buffer*, const int&);
extern "C" int CharWidth_1404F0A40(int, wchar_t, wchar_t, int);

// @decomp va=0x1404f82d0 symbol=TextEntry_MoveToLine status=cleaned name=shared_vfunc_4f82d0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_MoveToLine(Entry* self, int line, int desiredX)
{
    if (line < 0)
        line = 0;
    if (line >= Length_1401E9530(&self->breaks))
        line = Length_1401E9530(&self->breaks) - 1;
    int top = self->methods->firstY(self);
    int x = 3;
    int y = top;
    int current = 0;
    self->cursorOffset = 0;
    int i;
    for (i = 0; i < Length_1401E9530(&self->text); ++i)
    {
        wchar_t ch = At_1403A6AE0(&self->text, i);
        if (self->hidden)
            ch = L'*';
        if (Break_1401E9520(&self->breaks, current) == i)
        {
            if (current == line)
            {
                self->atEnd = true;
                self->cursor = i;
                break;
            }
            self->methods->nextLine(self, &x, &y);
            current++;
        }
        int width = CharWidth_1404F0A40(self->font, ch, self->mask, self->spacing);
        if (line == current && x + width / 2 > desiredX)
        {
            self->cursor = i;
            break;
        }
        x += width;
    }
    if (i == Length_1401E9530(&self->text))
        self->methods->moveEnd(self);
    self->methods->updateScroll(self);
    self->methods->updateCursor(self);
    self->methods->repaint(self);
}

// @decomp va=0x1404f9a30 symbol=TextEntry_Backspace status=cleaned name=shared_vfunc_4f9a30 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Backspace(Entry* self)
{
    if (!self->methods->editable(self))
        return;
    if (!self->cursor)
        return;
    if (!Length_1401E9530(&self->text))
        return;
    self->methods->saveUndo(self);
    for (int i = self->cursor; i < Length_1401E9530(&self->text); ++i)
        self->methods->setChar(self, At_1403A6AE0(&self->text, i), i - 1);
    Remove_1404FE3A0(&self->text, Length_1401E9530(&self->text) - 1);
    if (self->cursor == self->firstVisible)
    {
        if (self->firstVisible - 6 >= 0)
            self->firstVisible -= 6;
        else
            self->firstVisible = 0;
    }
    self->cursor--;
    self->changed = true;
    self->firstDirtyLine = 0;
    Clear_1401E9D60(&self->breaks);
    AppendBreak_1401E9540(&self->breaks, 999999);
    self->methods->updateScroll(self);
    self->methods->updateCursor(self);
    self->methods->repaint(self);
}

// @decomp va=0x1404fde60 symbol=TextEntry_UpdateComposition status=cleaned name=shared_vfunc_4fde60 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_UpdateComposition(Entry* self)
{
    FocusTarget* target = Focus_14039E230();
    if (!target)
        return;
    if (Length_1401E9530(&self->text) < self->replaceStart || Length_1401E9530(&self->text) < self->replaceEnd)
    {
        self->replaceStart = -1;
        self->replaceEnd = -1;
    }
    self->methods->saveUndo(self);
    if (self->replaceEnd > self->replaceStart)
    {
        int start, end;
        self->methods->selection(self, &start, &end);
        self->selection[0] = self->replaceStart;
        self->selection[1] = self->replaceEnd;
        self->methods->deleteSelection(self);
        self->selection[0] = -1;
        self->selection[1] = -1;
    }
    u32 count;
    const wchar_t* characters = target->methods->composition(target, &count);
    if (self->replaceStart == -1)
        self->replaceStart = self->cursor;
    for (u8 i = 0; i < count; ++i)
        self->methods->insertChar(self, characters[i], false);
    u32 limit = Min_1401EAF40(self->replaceStart + count, self->maxChars);
    self->replaceEnd = limit;
}

// @decomp va=0x1404fa050 symbol=TextEntry_OpenContextMenu status=cleaned name=shared_vfunc_4fa050 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_OpenContextMenu(Entry* self)
{
    int x, y;
    Input* input = Input_1401FD8C0();
    input->methods->cursor(input, &x, &y);
    int start, end;
    if (self->methods->selection(self, &start, &end))
    {
        self->menu->enable(Cut_1413866AC, true);
        self->menu->enable(Copy_1413866A4, true);
    }
    else
    {
        self->menu->enable(Cut_1413866AC, false);
        self->menu->enable(Copy_1413866A4, false);
    }
    self->menu->setVisible(true);
    self->menu->activate(0);
    self->menu->layout(true, false);
    int width, height;
    Size_1404C38E0(self->menu, &width, &height);
    int screenWidth, screenHeight;
    Surface* surface = Surface_1401FD8E0();
    surface->methods->screen(surface, &screenWidth, &screenHeight);
    if (screenWidth - width > x)
    {
        if (screenHeight - height > y)
            Position_1404C37E0(self->menu, x, y);
        else
            Position_1404C37E0(self->menu, x, y - height);
    }
    else if (screenHeight - height > y)
        Position_1404C37E0(self->menu, x - width, y);
    else
        Position_1404C37E0(self->menu, x - width, y - height);
    self->menu->activate(0);
}
