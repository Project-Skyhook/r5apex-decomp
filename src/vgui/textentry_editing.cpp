// @decomp-flags /Od /d2EnsureCallScopeForDebugging- /fp:precise
#include "tier0/platform.h"
#include <cstdarg>

namespace
{
struct TextBuffer { u8 storage[0x18]; int count; };
struct Entry;
// Preserve inherited panel slots preceding the two ScrollBar methods.
template<int N> struct PanelSlots : PanelSlots<N - 1>
{
    virtual void reserved(PanelSlots<N>*) = 0;
};
template<> struct PanelSlots<0> {};

struct ScrollBar : PanelSlots<239>
{
    virtual void setValue(int) = 0;
    virtual int getValue() = 0;
};

struct Methods
{
    void* gap0[5];
    void (*repaint)(Entry*);
    void* gap1[9];
    void (*slot15)(Entry*, int);
    void* gap2[224];
    void (*slot240)(Entry*, void*);
    void* gap3[15];
    void (*insertChar)(Entry*, wchar_t, bool);
    void (*insertText)(Entry*, const wchar_t*);
    void* gap4[7];
    void (*slot265)(Entry*);
    void* gap5[10];
    void (*slot276)(Entry*);
    void* gap6;
    void (*slot278)(Entry*);
    void* gap7[8];
    void (*setLine)(Entry*, int, int);
    void* gap8[14];
    void (*updateScroll)(Entry*);
    void* gap9[2];
    void (*updateCursor)(Entry*);
    void* gap10[7];
    void (*coordinates)(Entry*, int, int*, int*);
    void* gap11[6];
    void (*slot320)(Entry*, int);
};

struct Entry
{
    Methods* methods;
    u8 panel[0x418];
    bool inputEnabled;
    u8 gap0[7];
    TextBuffer text;
    u8 gapText[0x44];
    int cursor;
    bool atLineStart;
    bool atLineEnd;
    u8 gap1[6];
    bool cursorVisible;
    u8 gap2[7];
    int nextBlink;
    int blinkInterval;
    u8 gap3[0x2c];
    bool notify;
    bool multiline;
    u8 gap4[6];
    ScrollBar* scroll;
    u8 gap5[0x20];
    int firstVisible;
    bool horizontalScroll;
    u8 gap6[0x13];
    double lastDeny;
    u8 gap7[0x218];
    int previousLanguage;
    u8 gap8[0x28];
    bool localize;
};

struct Localize;
struct LocalizeMethods
{
    void* reserved[11];
    const wchar_t* (*find)(Localize*, const char*);
    void* gap;
    void (*toWide)(Localize*, const char*, wchar_t*, size_t);
    void (*toAnsi)(Localize*, const wchar_t*, char*, size_t);
};
struct Localize { LocalizeMethods* methods; };
struct Clock;
struct ClockMethods
{
    void* reserved[4];
    double (*seconds)(Clock*);
    void* gap;
    int (*milliseconds)(Clock*);
};
struct Clock { ClockMethods* methods; };
struct Surface;
struct SurfaceMethods
{
    void* reserved[103];
    void (*playSound)(Surface*, const char*);
};
struct Surface { SurfaceMethods* methods; };
struct Input;
struct InputMethods
{
    void* reserved[27];
    void (*setMode)(Input*, bool);
    int (*language)(Input*);
    int (*english)(Input*);
    void* gap[5];
    void (*setLanguage)(Input*, int);
};
struct Input { InputMethods* methods; };
}

extern "C" Localize* Localize_14D40B388;
extern "C" int IsSpace_1411BBE04(wchar_t);
extern "C" int Append_1404E19A0(TextBuffer*, const wchar_t&);
extern "C" const wchar_t* Data_1404E1990(TextBuffer*);
extern "C" Clock* Clock_1401FD8F0();
extern "C" Surface* Surface_1401FD8E0();
extern "C" Input* Input_1401FD8C0();
extern "C" const char DenySound_14138E350[];
extern "C" void Notify_1404FB710(Entry*);
extern "C" bool IsLineBreak_1404F7D10(Entry*, int);
extern "C" int CurrentLine_1404F7F80(Entry*);
extern "C" bool BeyondRight_1404F8720(Entry*, int);
extern "C" void Panel_1404D3460(Entry*);
extern "C" void SetState_1404FC680(Entry*, bool);
extern "C" void Clear_1401E9D60(TextBuffer*);
extern "C" void AddMultiple_1403A6AF0(TextBuffer*, int);
extern "C" wchar_t& At_1403A6AE0(TextBuffer*, int);
extern "C" void NoOp_1401B3280();
extern "C" void Destroy_1401B3280(wchar_t*);
extern "C" int Length_1401E9530(TextBuffer*);
extern "C" size_t Format_1404370A0(char*, size_t, const char*, va_list);

// @decomp va=0x1404f7740 symbol=TextEntry_ScrollWheel status=matched name=sub_1404f7740 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_ScrollWheel(Entry* self, int delta)
{
    if (self->scroll)
    {
        int value = self->scroll->getValue();
        value -= delta * 3;
        self->scroll->setValue(value);
    }
}

// @decomp va=0x1404f77c0 symbol=TextEntry_BlinkCursor status=matched name=shared_vfunc_4f77c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_BlinkCursor(Entry* self)
{
    Clock* clock = Clock_1401FD8F0();
    int now = clock->methods->milliseconds(clock);
    if (now > self->nextBlink)
    {
        self->cursorVisible = !self->cursorVisible;
        self->nextBlink = now + self->blinkInterval;
        self->methods->repaint(self);
    }
}

// @decomp va=0x1404f8540 symbol=TextEntry_ScrollLeft status=matched name=sub_1404f8540 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_ScrollLeft(Entry* self)
{
    if (self->multiline)
        return;
    if (!self->horizontalScroll)
        return;
    if (self->cursor < self->firstVisible)
    {
        if (self->cursor < 0)
            self->cursor = 0;
        self->firstVisible = self->cursor;
    }
    self->methods->updateScroll(self);
}

// @decomp va=0x1404f7d80 symbol=TextEntry_MoveLeft status=matched name=shared_vfunc_4f7d80 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_MoveLeft(Entry* self)
{
    self->methods->slot320(self, 0);
    if (IsLineBreak_1404F7D10(self, self->cursor) && !self->atLineStart)
        self->atLineEnd = true;
    if (!self->atLineEnd && self->cursor > 0)
        self->cursor--;
    TextEntry_ScrollLeft(self);
    self->methods->updateCursor(self);
    self->methods->repaint(self);
}

// @decomp va=0x1404f8030 symbol=TextEntry_MoveUp status=matched name=shared_vfunc_4f8030 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_MoveUp(Entry* self)
{
    self->methods->slot320(self, 0);
    if (self->atLineStart)
    {
        if (CurrentLine_1404F7F80(self) - 1 == 0)
        {
            self->atLineEnd = true;
            return;
        }
        else
            self->cursor--;
    }
    int x, y;
    self->methods->coordinates(self, self->cursor, &x, &y);
    self->methods->setLine(self, CurrentLine_1404F7F80(self) - 1, x);
}

// @decomp va=0x1404f85d0 symbol=TextEntry_RevealPrevious status=matched name=sub_1404f85d0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_RevealPrevious(Entry* self)
{
    if (self->multiline)
        return;
    if (!self->horizontalScroll)
        return;
    while (self->firstVisible > 0)
    {
        self->firstVisible--;
        int previous = self->firstVisible;
        if (BeyondRight_1404F8720(self, self->cursor))
        {
            self->firstVisible++;
            break;
        }
        if (previous != self->firstVisible)
            break;
    }
    self->methods->updateScroll(self);
}

// @decomp va=0x1404f86a0 symbol=TextEntry_ScrollRight status=matched name=sub_1404f86a0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_ScrollRight(Entry* self)
{
    if (!self->horizontalScroll)
        return;
    else if (BeyondRight_1404F8720(self, self->cursor))
    {
        self->firstVisible++;
        TextEntry_ScrollRight(self);
    }
    self->methods->updateScroll(self);
}

// @decomp va=0x1404f98c0 symbol=TextEntry_InsertWideString status=matched name=shared_vfunc_4f98c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_InsertWideString(Entry* self, const wchar_t* text)
{
    self->methods->slot278(self);
    for (const wchar_t* p = text; *p; ++p)
        self->methods->insertChar(self, *p, false);
    if (self->notify)
        Notify_1404FB710(self);
}

// @decomp va=0x1404fa2f0 symbol=TextEntry_FinishEdit status=matched name=shared_vfunc_4fa2f0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_FinishEdit(Entry* self)
{
    self->methods->slot265(self);
    self->methods->slot276(self);
    self->methods->slot15(self, 0);
    if (self->notify)
        Notify_1404FB710(self);
}

// @decomp va=0x1404fb0f0 symbol=TextEntry_PlayDenySound status=matched name=shared_vfunc_4fb0f0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_PlayDenySound(Entry* self)
{
    Clock* clock = Clock_1401FD8F0();
    double now = clock->methods->seconds(clock);
    if (now != self->lastDeny)
    {
        self->lastDeny = now;
        Surface* surface = Surface_1401FD8E0();
        surface->methods->playSound(surface, DenySound_14138E350);
    }
}

// @decomp va=0x1404fb960 symbol=TextEntry_RequestRepaint status=matched name=shared_vfunc_4fb960 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_RequestRepaint(Entry* self)
{
    self->methods->repaint(self);
}

// @decomp va=0x1404fba80 symbol=TextEntry_ForwardToPanel status=matched name=shared_vfunc_4fba80 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_ForwardToPanel(Entry* self, void* message)
{
    self->methods->slot240(self, message);
}

// @decomp va=0x1404fc890 symbol=TextEntry_EnableState status=matched name=shared_vfunc_4fc890 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_EnableState(Entry* self)
{
    Panel_1404D3460(self);
    SetState_1404FC680(self, true);
}

// @decomp va=0x1404fcb00 symbol=TextEntry_SetInputMode status=matched name=sub_1404fcb00 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_SetInputMode(Entry* self, bool enabled)
{
    if (self->inputEnabled)
    {
        Input* input = Input_1401FD8C0();
        input->methods->setMode(input, enabled);
    }
}

// @decomp va=0x1404fe450 symbol=TextEntry_ResizeBuffer status=matched name=sub_1404fe450 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_ResizeBuffer(TextBuffer* buffer, int length)
{
    Clear_1401E9D60(buffer);
    AddMultiple_1403A6AF0(buffer, length);
}

// @decomp va=0x1404fe2a0 symbol=TextEntry_CopyBuffer status=matched name=sub_1404fe2a0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_CopyBuffer(TextBuffer* buffer, const wchar_t* text, int length)
{
    TextEntry_ResizeBuffer(buffer, length);
    for (int i = 0; i < length; ++i)
        At_1403A6AE0(buffer, i) = text[i];
}

// @decomp va=0x1404fe3f0 symbol=TextEntry_Format16 status=matched name=sub_1404fe3f0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE size_t TextEntry_Format16(char* output, const char* format, ...)
{
    NoOp_1401B3280();
    va_list args;
    va_start(args, format);
    size_t result = Format_1404370A0(output, 16, format, args);
    va_end(args);
    return result;
}

// @decomp va=0x1404fe310 symbol=TextEntry_FastRemoveChar status=matched name=sub_1404fe310 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_FastRemoveChar(TextBuffer* buffer, int index)
{
    Destroy_1401B3280(&At_1403A6AE0(buffer, index));
    if (buffer->count > 0)
    {
        if (index != buffer->count - 1)
            At_1403A6AE0(buffer, index) = At_1403A6AE0(buffer, buffer->count - 1);
        --buffer->count;
    }
}

// @decomp va=0x1404f7e40 symbol=TextEntry_MoveRight status=matched name=shared_vfunc_4f7e40 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_MoveRight(Entry* self)
{
    self->methods->slot320(self, 0);
    if (IsLineBreak_1404F7D10(self, self->cursor))
    {
        if (self->atLineStart)
            self->atLineEnd = false;
        else if (self->cursor < Length_1401E9530(&self->text))
            self->cursor++;
    }
    else
    {
        if (self->cursor < Length_1401E9530(&self->text))
            self->cursor++;
        if (IsLineBreak_1404F7D10(self, self->cursor) && !self->atLineStart)
            self->atLineEnd = true;
    }
    TextEntry_ScrollRight(self);
    self->methods->updateCursor(self);
    self->methods->repaint(self);
}

// @decomp va=0x1404f8100 symbol=TextEntry_MoveDown status=matched name=shared_vfunc_4f8100 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_MoveDown(Entry* self)
{
    self->methods->slot320(self, 0);
    if (self->atLineStart)
    {
        self->cursor--;
        if (self->cursor < 0)
            self->cursor = 0;
    }
    int x, y;
    self->methods->coordinates(self, self->cursor, &x, &y);
    self->methods->setLine(self, CurrentLine_1404F7F80(self) + 1, x);
    if (!self->atLineEnd && self->atLineStart)
    {
        self->cursor++;
        if (self->cursor > Length_1401E9530(&self->text))
            self->cursor = Length_1401E9530(&self->text);
    }
    self->methods->updateScroll(self);
}

// @decomp va=0x1404fd6e0 symbol=TextEntry_ToggleLanguage status=matched name=sub_1404fd6e0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_ToggleLanguage(Entry* self)
{
    Input* input = Input_1401FD8C0();
    int language = input->methods->language(input);
    Input* defaults = Input_1401FD8C0();
    int english = defaults->methods->english(defaults);
    bool restore = language == english ? true : false;
    if (restore)
    {
        Input* target = Input_1401FD8C0();
        target->methods->setLanguage(target, self->previousLanguage);
    }
    else
    {
        self->previousLanguage = language;
        Input* target = Input_1401FD8C0();
        target->methods->setLanguage(target, english);
    }
}

// @decomp va=0x1404f8790 symbol=TextEntry_NextWord status=matched name=shared_vfunc_4f8790 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_NextWord(Entry* self)
{
    self->methods->slot320(self, 0);
    while (++self->cursor < Length_1401E9530(&self->text))
    {
        if (IsSpace_1411BBE04(At_1403A6AE0(&self->text, self->cursor)))
            break;
    }
    while (++self->cursor < Length_1401E9530(&self->text))
    {
        if (!IsSpace_1411BBE04(At_1403A6AE0(&self->text, self->cursor)))
            break;
    }
    if (self->cursor > Length_1401E9530(&self->text))
        self->cursor = Length_1401E9530(&self->text);
    TextEntry_ScrollRight(self);
    self->methods->updateScroll(self);
    self->methods->updateCursor(self);
    self->methods->repaint(self);
}

// @decomp va=0x1404f8900 symbol=TextEntry_PreviousWord status=matched name=shared_vfunc_4f8900 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_PreviousWord(Entry* self)
{
    self->methods->slot320(self, 0);
    if (self->cursor < 1)
        return;
    while (--self->cursor >= 0)
    {
        if (!IsSpace_1411BBE04(At_1403A6AE0(&self->text, self->cursor)))
            break;
    }
    while (--self->cursor >= 0)
    {
        if (IsSpace_1411BBE04(At_1403A6AE0(&self->text, self->cursor)))
            break;
    }
    self->cursor++;
    TextEntry_ScrollLeft(self);
    self->methods->updateScroll(self);
    self->methods->updateCursor(self);
    self->methods->repaint(self);
}

// @decomp va=0x1404f9950 symbol=TextEntry_InsertLocalizedText status=matched name=shared_vfunc_4f9950 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_InsertLocalizedText(Entry* self, const char* text)
{
    if (text[0] == '#' && self->localize)
    {
        const wchar_t* localized = Localize_14D40B388->methods->find(Localize_14D40B388, text);
        if (localized)
        {
            self->methods->insertText(self, localized);
            return;
        }
    }
    wchar_t converted[1024];
    Localize_14D40B388->methods->toWide(Localize_14D40B388, text, converted, sizeof(converted));
    self->methods->insertText(self, converted);
}

// @decomp va=0x1404fb2b0 symbol=TextEntry_GetAnsiText status=matched name=shared_vfunc_4fb2b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_GetAnsiText(Entry* self, char* output, size_t capacity)
{
    if (Length_1401E9530(&self->text))
    {
        int end = Append_1404E19A0(&self->text, 0);
        Localize_14D40B388->methods->toAnsi(Localize_14D40B388, Data_1404E1990(&self->text), output, capacity);
        TextEntry_FastRemoveChar(&self->text, end);
    }
    else
        output[0] = 0;
}
