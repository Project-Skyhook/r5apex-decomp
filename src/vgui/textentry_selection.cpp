// @decomp-flags /Od /fp:precise
// vgui::TextEntry selection erasure, deletion, typed-character handling, and sizing helpers
#include "tier0/platform.h"
#include <malloc.h>

namespace
{
struct Entry;
struct Popup;
struct Message;
struct Buffer { u8 data[32]; };
struct Methods
{
    void* reserved[15];
    void (*setState)(Entry*, int);
    void* gap0[40];
    void (*post)(Entry*, Message*);
    void* gap1[15];
    void (*invalidate)(Entry*, bool, bool);
    void* gap2[66];
    void (*layout)(Entry*);
    void* gap3[44];
    void* (*focus)(Entry*);
    void* gap4[54];
    void (*setText)(Entry*, const char*);
    void* slots[2];
    void (*getText)(Entry*, char*, size_t);
    int (*textLength)(Entry*);
    void* gap5[10];
    void (*slot254)(Entry*);
    void* gap6;
    void (*insertChar)(Entry*, wchar_t, bool);
    void* gap7[4];
    void (*clearSelection)(Entry*);
    void* gap8[14];
    void (*deleteSelection)(Entry*);
    void* gap9;
    void (*saveUndo)(Entry*);
    void* gap10[7];
    bool (*editable)(Entry*);
    void* gap11[15];
    void (*updateScroll)(Entry*);
    void* gap12[2];
    void (*updateCursor)(Entry*);
    void* gap13[6];
    bool (*selection)(Entry*, int*, int*);
};

struct Binding
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void setText(const char*);
};
struct Variable
{
    u8 reserved[0x58];
    const char* value;
    u8 gap[8];
    float number;
    int integer;
};
struct Delegate
{
    u8 reserved[0x38];
    int flags;
    Binding binding;
    Variable* parent;
};

struct Entry
{
    Methods* methods;
    u8 panel[0x288];
    Delegate* delegate;
    bool useNumber;
    bool useInteger;
    bool updating;
    u8 gap1[2];
    bool consume64;
    bool consume70;
    u8 gap2[0x189];
    Buffer text;
    Buffer undo;
    Buffer breaks;
    int cursor;
    bool atStart;
    bool atEnd;
    u8 gap3[7];
    bool hidden;
    u8 padding[2];
    bool pending;
    u8 gap4[11];
    int selection[2];
    u8 gap5[12];
    int font;
    u8 gap6[4];
    wchar_t mask;
    u8 gap7[6];
    int spacing;
    u8 gap8[4];
    bool changed;
    bool multiline;
    u8 gap9[0x56];
    int firstDirtyLine;
    bool selectOnFocus : 1;
    bool repeatSelect : 1;
    u8 gap10[0x203];
    Popup* popup;
    u8 gap11[0x22];
    signed char replaceStart, replaceEnd;
};

struct Surface;
struct SurfaceMethods
{
    void* reserved[88];
    int (*fontHeight)(Surface*, int);
};
struct Surface { SurfaceMethods* methods; };
}

extern "C" int Length_1401E9530(Buffer*);
extern "C" wchar_t& At_1403A6AE0(Buffer*, int);
extern "C" void Remove_1404FE3A0(Buffer*, int);
extern "C" void Clear_1401E9D60(Buffer*);
extern "C" int AppendBreak_1401E9540(Buffer*, const int&);
extern "C" void Refresh_1404F9800(Entry*);
extern "C" int IsControl_1411BBDEC(wchar_t);
extern "C" void PanelChar_1404C7820(Entry*, wchar_t);
extern "C" int CharWidth_1404F0A40(int, wchar_t, wchar_t, int);
extern "C" Surface* Surface_1401FD8E0();
extern "C" void SetSize_1404C3890(Entry*, int, int);
extern "C" void* Allocate_140477E70(size_t);
extern "C" Message* Construct_140472D40(void*, const char*);
extern "C" const char Keyboard_14138E338[];
extern "C" const char Changed_141326958[];
extern "C" void PanelKey_1404C72B0(Entry*, int);
extern "C" void DelegateUpdate_140496E30(Entry*, int);

namespace
{
struct InputTable;
struct Input
{
    InputTable* methods;
};
struct InputTable
{
    void* gap[18];
    bool (*pressed)(Input*, int);
    void* gap2;
    bool (*down)(Input*, int);
};
struct FocusTarget;
struct FocusMethods
{
    void* gap[8];
    const wchar_t* (*characters)(FocusTarget*, u32*);
    void (*finish)(FocusTarget*);
    void* gap2[6];
    void (*focus)(FocusTarget*);
};
struct FocusTarget { FocusMethods* methods; };
}

extern "C" Input* Input_1401FD8C0();
extern "C" FocusTarget* Focus_14039E230();
extern "C" void PanelFocus_1404C9540(Entry*);

namespace
{
struct Clipboard;
struct ClipboardMethods
{
    void* gap[8];
    void (*set)(Clipboard*, const wchar_t*, size_t);
};
struct Clipboard { ClipboardMethods* methods; };
}

extern "C" Clipboard* Clipboard_1401FD8F0();
extern "C" void Initialize_1403A6A70(Buffer*, int, int);
extern "C" void Destroy_1401E93D0(Buffer*);
extern "C" int Append_1404E19A0(Buffer*, const wchar_t&);
extern "C" const wchar_t* Data_1404E1990(Buffer*);
extern "C" void TextEntry_Notify_1404FB710(Entry*);
extern "C" const char NoString_141326338[];
extern "C" const char Empty_141324120[];
extern "C" const char Decimal_14132635C[];
extern "C" const char Float_14138E35C[];
extern "C" size_t Format_1404FE3F0(char*, const char*, ...);
extern "C" void NoOp_1401B3280(Entry*, Message*);
extern "C" void Copy_14047CA90(char*, const char*, size_t);
extern "C" const char TextKey_1413350C4[];
extern "C" void SetField_1404750C0(Message*, const char*, const char*);

namespace
{
template<int N> struct PopupSlots : PopupSlots<N - 1>
{
    virtual void reserved(PopupSlots<N>*) = 0;
};
template<> struct PopupSlots<0> {};
struct Popup : PopupSlots<37>
{
    virtual ~Popup();
    virtual void setVisible(bool);
};
}

// @decomp va=0x1404f9c40 symbol=TextEntry_EraseSelection status=cleaned name=shared_vfunc_4f9c40 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_EraseSelection(Entry* self)
{
    if (!self->methods->editable(self))
        return;
    if (!Length_1401E9530(&self->text))
        return;
    int start, end;
    if (!self->methods->selection(self, &start, &end))
        return;
    self->methods->saveUndo(self);
    int count = end - start;
    for (int i = 0; i < count; ++i)
        Remove_1404FE3A0(&self->text, start);
    self->methods->clearSelection(self);
    self->methods->updateCursor(self);
    self->cursor = start;
    self->changed = true;
    self->firstDirtyLine = 0;
    Clear_1401E9D60(&self->breaks);
    AppendBreak_1401E9540(&self->breaks, 999999);
    Refresh_1404F9800(self);
    self->methods->updateScroll(self);
}

// @decomp va=0x1404f9db0 symbol=TextEntry_DeleteForward status=cleaned name=shared_vfunc_4f9db0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_DeleteForward(Entry* self)
{
    if (!self->methods->editable(self))
        return;
    if (!Length_1401E9530(&self->text))
        return;
    int start, end;
    if (!self->methods->selection(self, &start, &end))
    {
        start = self->cursor;
        end = start + 1;
        if (self->cursor >= Length_1401E9530(&self->text))
            return;
    }
    self->methods->saveUndo(self);
    int count = end - start;
    for (int i = 0; i < count; ++i)
        Remove_1404FE3A0(&self->text, start);
    self->methods->updateCursor(self);
    self->methods->clearSelection(self);
    self->cursor = start;
    self->changed = true;
    self->firstDirtyLine = 0;
    Clear_1401E9D60(&self->breaks);
    AppendBreak_1401E9540(&self->breaks, 999999);
    Refresh_1404F9800(self);
    self->methods->updateScroll(self);
}

// @decomp va=0x1404f75d0 symbol=TextEntry_HandleTypedChar status=cleaned name=shared_vfunc_4f75d0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_HandleTypedChar(Entry* self, wchar_t ch)
{
    if (!self->font)
        return;
    self->atStart = self->atEnd;
    self->atEnd = false;
    if (IsControl_1411BBDEC(ch) || ch == 9)
        return;
    if (!self->methods->editable(self))
    {
        PanelChar_1404C7820(self, ch);
        return;
    }
    if (ch)
    {
        self->methods->deleteSelection(self);
        self->methods->saveUndo(self);
        self->methods->insertChar(self, ch, false);
    }
    self->selection[1] = self->cursor;
    if (self->changed && !self->delegate)
        TextEntry_Notify_1404FB710(self);
}

// @decomp va=0x1404fc770 symbol=TextEntry_SizeToText status=cleaned name=TextEntry_SizeToText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_SizeToText(Entry* self)
{
    if (self->multiline)
        return;
    self->methods->layout(self);
    int width = 6;
    for (int i = 0; i < Length_1401E9530(&self->text); ++i)
        width += CharWidth_1404F0A40(self->font, At_1403A6AE0(&self->text, i), self->mask, self->spacing);
    Surface* surface = Surface_1401FD8E0();
    int height = surface->methods->fontHeight(surface, self->font) + 4;
    SetSize_1404C3890(self, width, height);
    self->methods->layout(self);
}

// @decomp va=0x1404f74e0 symbol=TextEntry_ConsoleKey status=cleaned name=shared_vfunc_4f74e0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_ConsoleKey(Entry* self, int key)
{
    switch (key)
    {
    case 0x73:
    {
        void* memory = Allocate_140477E70(0x50);
        self->methods->post(self, memory ? Construct_140472D40(memory, Keyboard_14138E338) : nullptr);
        break;
    }
    case 0x46:
        if (self->consume70 && self->methods->focus(self))
            return;
        break;
    case 0x40:
        if (self->consume64 && self->methods->focus(self))
            return;
        break;
    }
    PanelKey_1404C72B0(self, key);
}

// @decomp va=0x1404fb710 symbol=TextEntry_Notify_1404FB710 status=cleaned name=TextEntry_Notify_1404FB710 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_Notify_1404FB710(Entry* self)
{
    void* memory = Allocate_140477E70(0x50);
    self->methods->post(self, memory ? Construct_140472D40(memory, Changed_141326958) : nullptr);
    self->changed = false;
    self->pending = false;
    self->methods->invalidate(self, false, false);
    if (self->delegate && !self->updating)
    {
        self->updating = true;
        int bytes = self->methods->textLength(self) + 1;
        char* text = static_cast<char*>(_alloca((size_t(bytes) + 15) & ~size_t(15)));
        self->methods->getText(self, text, bytes);
        self->delegate->binding.setText(text);
        self->updating = false;
    }
    DelegateUpdate_140496E30(self, 3);
}

// @decomp va=0x1404fc8c0 symbol=TextEntry_OnFocusReceived status=cleaned name=shared_vfunc_4fc8c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_OnFocusReceived(Entry* self)
{
    if (self->selectOnFocus)
    {
        self->selection[1] = Length_1401E9530(&self->text);
        self->selection[0] = self->selection[1] > 0 ? 0 : -1;
        self->cursor = self->selection[1];
        if (!self->repeatSelect)
            self->selectOnFocus = false;
    }
    else
    {
        Input* second;
        Input* keyboard = Input_1401FD8C0();
        if (keyboard->methods->pressed(keyboard, 0x43) || ((second = Input_1401FD8C0()), second->methods->down(second, 0x43)))
        {
            self->methods->slot254(self);
            self->methods->clearSelection(self);
        }
    }
    FocusTarget* target = Focus_14039E230();
    if (target)
        target->methods->focus(target);
    PanelFocus_1404C9540(self);
}

// @decomp va=0x1404fa350 symbol=TextEntry_CopySelection status=cleaned name=shared_vfunc_4fa350 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_CopySelection(Entry* self)
{
    if (self->hidden)
        return;
    int start, end;
    if (self->methods->selection(self, &start, &end))
    {
        Buffer text;
        Initialize_1403A6A70(&text, 0, 0);
        for (int i = start; i < end; ++i)
        {
            if (At_1403A6AE0(&self->text, i) == 10)
                Append_1404E19A0(&text, 13);
            Append_1404E19A0(&text, At_1403A6AE0(&self->text, i));
        }
        Append_1404E19A0(&text, 0);
        Clipboard* clipboard = Clipboard_1401FD8F0();
        clipboard->methods->set(clipboard, Data_1404E1990(&text), end - start);
        Destroy_1401E93D0(&text);
    }
    self->methods->setState(self, 0);
    if (self->changed)
        TextEntry_Notify_1404FB710(self);
}

// @decomp va=0x1404fbb00 symbol=TextEntry_VariableChanged status=cleaned name=TextEntry_VariableChanged subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_VariableChanged(void*, const char*, float, void* context)
{
    Entry* self = static_cast<Entry*>(context);
    if (!self->updating)
    {
        self->updating = true;
        Delegate* variable = self->delegate;
        const char* text;
        if (variable->flags & 0x1000)
            text = NoString_141326338;
        else
        {
            const char* value = variable->parent->value;
            text = value ? value : Empty_141324120;
        }
        if (self->useNumber || self->useInteger)
        {
            char buffer[16];
            if (self->useInteger)
            {
                int number = self->delegate->parent->integer;
                Format_1404FE3F0(buffer, Decimal_14132635C, number);
            }
            else
            {
                float number = self->delegate->parent->number;
                Format_1404FE3F0(buffer, Float_14138E35C, number);
            }
            self->methods->setText(self, buffer);
        }
        else
            self->methods->setText(self, text);
        self->updating = false;
    }
}

// @decomp va=0x1404fe080 symbol=TextEntry_CommitInput status=cleaned name=shared_vfunc_4fe080 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_CommitInput(Entry* self)
{
    FocusTarget* target = Focus_14039E230();
    if (!target)
        return;
    if (Length_1401E9530(&self->text) < self->replaceStart || Length_1401E9530(&self->text) < self->replaceEnd)
    {
        self->replaceStart = -1;
        self->replaceEnd = -1;
    }
    u32 count = 0;
    const wchar_t* characters = target->methods->characters(target, &count);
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
    for (u8 i = 0; i < count; ++i)
        self->methods->insertChar(self, characters[i], false);
    self->replaceStart = -1;
    self->replaceEnd = -1;
    target->methods->finish(target);
}

// @decomp va=0x1404fd310 symbol=TextEntry_ReleasePopup status=cleaned name=shared_vfunc_4fd310 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_ReleasePopup(Entry* self)
{
    if (self->popup)
        self->popup->setVisible(false);
    delete self->popup;
    self->popup = nullptr;
}

// @decomp va=0x1404f7950 symbol=TextEntry_PopulateSelection status=cleaned name=shared_vfunc_4f7950 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_PopulateSelection(Entry* self, Message* message)
{
    NoOp_1401B3280(self, message);
    char text[2048];
    self->methods->getText(self, text, sizeof(text));
    int start, end;
    if (self->methods->selection(self, &start, &end) && start != end)
    {
        int length = end - start;
        if (length > 0 && start < 1024)
        {
            // Preserve the original fixed-size selection buffer and length check.
            char selection[512];
            Copy_14047CA90(selection, text + start, length + 1);
            selection[length] = 0;
            SetField_1404750C0(message, TextKey_1413350C4, selection);
        }
    }
}
