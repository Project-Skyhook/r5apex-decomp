// @decomp-flags /Od /d2EnsureCallScopeForDebugging-
#include "tier0/platform.h"

namespace TextControl
{
struct TextEntry;
struct Methods
{
    void* (*handle)(TextEntry*);
    void* pad0[4];
    void (*refresh)(TextEntry*);
    void* gapFocus[9];
    void (*focus)(TextEntry*, int);
    void* pad1[40];
    void (*signal)(TextEntry*, void*);
    void* gap1[15];
    void (*invalidate)(TextEntry*, bool, bool);
    void* rest[86];
    void (*setState)(TextEntry*, bool, float);
    void* pad2[101];
    void (*finish)(TextEntry*);
    void (*showMenu)(TextEntry*);
    void* gap2[11];
    void (*resetComposition)(TextEntry*);
    void* gap3[26];
    void (*reset)(TextEntry*);
    void (*update)(TextEntry*);
    void* beforeSelect[2];
    void (*select)(TextEntry*);
    void* pad3[6];
    bool (*range)(TextEntry*, int*, int*);
    void* pad4;
    int (*position)(TextEntry*, int, int);
    void* extra[5];
    bool (*begin)(TextEntry*, bool);
};
// Preserve inherited virtual slots for the deleting destructor and child methods.
template<int N> struct PanelSlots : PanelSlots<N - 1>
{
    virtual void Reserved(PanelSlots<N>*) = 0;
};
template<> struct PanelSlots<0> {};

struct Panel : PanelSlots<37>
{
    virtual ~Panel();
    virtual void SetVisible(bool) = 0;
};
template<int N> struct ChildSlots : ChildSlots<N - 1>
{
    virtual void ReservedChild(ChildSlots<N>*) = 0;
};
template<> struct ChildSlots<0> : Panel {};
struct ScrollBar : ChildSlots<15>
{
    virtual void AddActionSignalTarget(TextEntry*) = 0;
    u8 reserved[0x2c0];
};

struct TextEntry
{
    Methods* methods;
    u8 pad0[0x288];
    void* listener;
    u8 flags[3];
    bool allowMenu;
    u8 gap0[0x18c];
    u8 characters[32];
    u8 undo[32];
    u8 breaks[32];
    int cursor;
    bool wasTrailing, trailing;
    u8 gap[8];
    bool active;
    bool selecting;
    u8 pad1[12];
    int selection[2];
    u8 pad2[0x24];
    bool dirty, multiline;
    bool scrollEnabled;
    u8 pad3[5];
    ScrollBar* scrollBar;
    u8 reserved2[8];
    u32 first, second;
    u8 pad4[0x10];
    int limit;
    u8 gap2[0x1c];
    Panel* menu;
    u8 gap3[8];
    u16 composition[256];
    Panel* candidates;
};
struct Input;
struct InputMethods
{
    void* pad[2];
    void (*capture)(Input*, void*);
    void* reserved[5];
    void (*cursor)(Input*, int*, int*);
    void* gap[2];
    bool (*down)(Input*, int);
    void* slot12;
    bool (*pressed)(Input*, int);
    void* gap2[2];
    bool (*released)(Input*, int);
};
struct Input { InputMethods* methods; };
}
using namespace TextControl;

extern "C" void Assign_1401E0850(u32*, const u32*);
extern "C" void PanelReset_1404C91E0(TextEntry*);
extern "C" void PanelState_1404C3F70(TextEntry*, bool);
extern "C" Input* GetInput_1401FD8C0();

// @decomp va=0x1404f0120 symbol=TextEntry_SetFirst status=matched name=shared_vfunc_4f0120 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_SetFirst(TextEntry* self, u32 value)
{
    Assign_1401E0850(&self->first, &value);
}

// @decomp va=0x1404f0150 symbol=TextEntry_SetSecond status=matched name=shared_vfunc_4f0150 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_SetSecond(TextEntry* self, u32 value)
{
    Assign_1401E0850(&self->second, &value);
}

// @decomp va=0x1404f4680 symbol=TextEntry_ResetPanel status=matched name=shared_vfunc_4f4680 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_ResetPanel(TextEntry* self)
{
    PanelReset_1404C91E0(self);
    self->methods->reset(self);
    if (self->scrollEnabled)
        self->methods->update(self);
    self->methods->refresh(self);
}

// @decomp va=0x1404f4f40 symbol=TextEntry_SetPanelState status=matched name=shared_vfunc_4f4f40 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_SetPanelState(TextEntry* self, bool state)
{
    PanelState_1404C3F70(self, state);
    self->methods->refresh(self);
}

// @decomp va=0x1404f5150 symbol=TextEntry_SetActiveState status=matched name=shared_vfunc_4f5150 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_SetActiveState(TextEntry* self, bool active)
{
    if (active)
        self->methods->setState(self, true, 1.0f);
    else
        self->methods->setState(self, false, 0.0f);
    self->active = active;
}

// @decomp va=0x1404f6310 symbol=TextEntry_EndSelection status=matched name=shared_vfunc_4f6310 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_EndSelection(TextEntry* self, int)
{
    self->selecting = false;
    Input* input = GetInput_1401FD8C0();
    input->methods->capture(input, 0);
    int start, end;
    if (self->methods->range(self, &start, &end) && end - start == 0)
        self->selection[0] = -1;
}

extern "C" void ScreenToLocal_1404C8270(TextEntry*, int*, int*);
extern "C" void ScrollCursor_1404F8540(TextEntry*);

// @decomp va=0x1404f5fc0 symbol=TextEntry_DragSelection status=matched name=shared_vfunc_4f5fc0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_DragSelection(TextEntry* self, int, int)
{
    if (self->selecting)
    {
        int x, y;
        Input* input = GetInput_1401FD8C0();
        input->methods->cursor(input, &x, &y);
        ScreenToLocal_1404C8270(self, &x, &y);
        self->cursor = self->methods->position(self, x, y);
        if (self->cursor == 0)
            self->trailing = false;
        if (self->cursor == self->limit)
        {
            if (self->cursor > 0)
                --self->cursor;
            ScrollCursor_1404F8540(self);
            self->cursor = self->limit;
        }
        if (self->cursor != self->selection[1])
        {
            self->selection[1] = self->cursor;
            self->methods->refresh(self);
        }
    }
}

extern "C" void* Allocate_1401B31C0(size_t);
extern "C" const char ScrollName_141386688[];
extern "C" ScrollBar* InitScrollBar_1404E39A0(void*, TextEntry*, const char*, bool);

// @decomp va=0x1404f5020 symbol=TextEntry_SetVerticalScrollbar status=matched name=shared_vfunc_4f5020 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_SetVerticalScrollbar(TextEntry* self, bool state)
{
    self->scrollEnabled = state;
    if (self->scrollEnabled)
    {
        if (!self->scrollBar)
        {
            void* memory = Allocate_1401B31C0(sizeof(ScrollBar));
            self->scrollBar = memory ? InitScrollBar_1404E39A0(memory, self, ScrollName_141386688, true) : nullptr;
            self->scrollBar->AddActionSignalTarget(self);
        }
        self->scrollBar->SetVisible(true);
    }
    else if (self->scrollBar)
    {
        self->scrollBar->SetVisible(false);
    }
    self->methods->invalidate(self, false, false);
}

extern "C" Methods VTable_14138E728;
extern "C" void Callback_1404FBB00();
extern "C" void RemoveCallback_14046FE00(void*, void (*)(), TextEntry*);
extern "C" void Purge_1401E93D0(void*);
extern "C" void DestroyObject_1404C3050(void*);

// @decomp va=0x1404ef9c0 symbol=DestroyObject_1404EF9C0 status=matched name=sub_1404ef9c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyObject_1404EF9C0(TextEntry* self)
{
    self->methods = &VTable_14138E728;
    Panel* menu = self->menu;
    delete menu;
    Panel* candidates = self->candidates;
    delete candidates;
    if (self->listener)
        RemoveCallback_14046FE00(self->listener, Callback_1404FBB00, self);
    Purge_1401E93D0(self->breaks);
    Purge_1401E93D0(self->undo);
    Purge_1401E93D0(self->characters);
    DestroyObject_1404C3050(self);
}

namespace TextControl
{
struct Context;
struct ContextMethods
{
    void* pad[17];
    void (*finish)(Context*);
};
struct Context { ContextMethods* methods; };
struct FocusState
{
    bool down, pressed, released;
    int y, x;
    Context* context;
    Input *downInput, *releaseInput, *pressInput, *cursor;
    void *memory, *signal;
};
}

extern "C" void UpdateText_1404FB710(TextEntry*);
extern "C" bool Contains_1404C7F00(TextEntry*, int, int);
extern "C" void* AllocateSignal_140477E70(size_t);
extern "C" const char TextKillFocus_14136E298[];
extern "C" void* InitSignal_140472D40(void*, const char*);
extern "C" Context* GetContext_14039E230();
extern "C" void PanelKillFocus_1404C9540(TextEntry*);

// @decomp va=0x1404f0180 symbol=TextEntry_KillFocus status=matched name=shared_vfunc_4f0180 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_KillFocus(TextEntry* self)
{
    self->composition[0] = 0;
    self->methods->resetComposition(self);
    if (self->dirty)
    {
        UpdateText_1404FB710(self);
        self->dirty = false;
    }

    FocusState f;
    f.downInput = GetInput_1401FD8C0();
    f.down = f.downInput->methods->down(f.downInput, 0x6d);
    f.releaseInput = GetInput_1401FD8C0();
    f.released = f.releaseInput->methods->released(f.releaseInput, 0x6d);
    f.pressInput = GetInput_1401FD8C0();
    f.pressed = f.pressInput->methods->pressed(f.pressInput, 0x6d);
    if (f.down || f.pressed || f.released)
    {
        f.cursor = GetInput_1401FD8C0();
        f.cursor->methods->cursor(f.cursor, &f.x, &f.y);
        if (Contains_1404C7F00(self, f.x, f.y))
            return;
    }

    self->methods->finish(self);
    f.memory = AllocateSignal_140477E70(0x50);
    if (f.memory)
        f.signal = InitSignal_140472D40(f.memory, TextKillFocus_14136E298);
    else
        f.signal = nullptr;
    self->methods->signal(self, f.signal);
    f.context = GetContext_14039E230();
    if (f.context)
        f.context->methods->finish(f.context);
    PanelKillFocus_1404C9540(self);
}

extern "C" void PanelPressed_1401B3280(TextEntry*, int);
extern "C" void CreateEditMenu_1404F5280(TextEntry*);

// @decomp va=0x1404f6120 symbol=TextEntry_MousePressed status=matched name=shared_vfunc_4f6120 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextEntry_MousePressed(TextEntry* self, int button)
{
    if (button == 0x6c)
    {
        bool accepted = self->methods->begin(self, true);
        if (!accepted)
        {
            PanelPressed_1401B3280(self, button);
            return;
        }
        int x, y;
        Input* input = GetInput_1401FD8C0();
        input->methods->cursor(input, &x, &y);
        ScreenToLocal_1404C8270(self, &x, &y);
        self->wasTrailing = self->trailing;
        self->cursor = self->methods->position(self, x, y);
        if (!self->cursor)
            self->trailing = false;
        Input* capture = GetInput_1401FD8C0();
        capture->methods->capture(capture, self->methods->handle(self));
        self->selecting = true;
        if (self->selection[0] < 0)
            self->selection[0] = self->cursor;
        self->selection[1] = self->cursor;
        self->methods->select(self);
        self->methods->focus(self, 0);
        self->methods->refresh(self);
    }
    else if (button == 0x6d && self->allowMenu)
    {
        CreateEditMenu_1404F5280(self);
        self->methods->showMenu(self);
    }
}
