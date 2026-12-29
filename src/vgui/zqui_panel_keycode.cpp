// VGUI: posts a KeyCodeTyped message for internal key input on vgui::Panel.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[82];
        bool (*BuildMode)(Panel*);
        void* slots2[38];
        bool (*Binding)(Panel*, int, int);
        void* slots3[6];
        void (*OnKeyCodeTyped)(Panel*, int);
        void* slots4[15];
        bool (*KeyboardEnabled)(Panel*);
    }* methods;
    byte pad[0xe0];
    unsigned group;
};
struct Group
{
    struct Methods
    {
        void* slots[21];
        void (*OnKeyCodeTyped)(Group*, int, Panel*);
    }* methods;
};
struct Entry
{
    int serial;
    Group* value;
};
extern "C" Entry* g_Entries_1641E4F28;
extern "C" unsigned g_Count_1641E4F40;
struct Surface
{
    struct Methods
    {
        void* slots[9];
        void* (*Root)(Surface*);
        void* slots2[57];
        void (*SetCursor)(Surface*, int);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
struct Input
{
    struct Methods
    {
        void* slots[18];
        bool (*Down)(Input*, int);
        void* slots2[42];
        void (*Unhandled)(Input*, int);
    }* methods;
};
extern "C" Input* g_Input_14D40B3B8;
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
    }* methods;
};
static bool g_Dispatch_14D410871;
extern "C" KeySystem g_KeySystem_141F105C0;
struct KeyValues
{
    byte reserved[0x50];
    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }
    KeyValues(const char*, const char*, int); // 0x140472fb0
};
extern "C" void PostPanelMessage_1404C4FB0(Panel*, void*);
extern "C" bool CheckPanel_1404C5740(void*);
static FORCEINLINE bool Down(int key)
{
    return g_Input_14D40B3B8->methods->Down(g_Input_14D40B3B8, key);
}
static FORCEINLINE Group* Resolve(unsigned id)
{
    if (id != ~0u)
    {
        unsigned index = id & 0xfffff;
        if (index < g_Count_1641E4F40)
        {
            auto& entry = g_Entries_1641E4F28[index];
            if ((entry.serial & 0x7fffffff) == (id >> 20) && entry.serial >= 0)
                return entry.value;
        }
    }
    return nullptr;
}
}

// @decomp va=0x1404c6350 symbol=Panel_KeyCodeTyped_1404C6350 status=cleaned name=vgui::Panel::InternalKeyCodeTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_KeyCodeTyped_1404C6350(Panel* self, int code)
{
    if (!CheckPanel_1404C5740(self->methods->Handle(self)))
    {
        g_Input_14D40B3B8->methods->Unhandled(g_Input_14D40B3B8, code);
        return;
    }
    if (self->methods->KeyboardEnabled(self))
    {
        bool shift = Down(79) || Down(80);
        bool control = Down(83) || Down(84);
        bool alt = Down(81) || Down(82);
        int modifiers = 0;
        if (shift) modifiers |= 1;
        if (control) modifiers |= 2;
        if (alt) modifiers |= 4;
        if (self->methods->BuildMode(self))
        {
            auto group = Resolve(self->group);
            group->methods->OnKeyCodeTyped(group, code, self);
            return;
        }
        if (!g_Dispatch_14D410871 && self->methods->Binding(self, code, modifiers))
            return;
        bool previous = g_Dispatch_14D410871;
        g_Dispatch_14D410871 = true;
        self->methods->OnKeyCodeTyped(self, code);
        g_Dispatch_14D410871 = previous;
    }
    else
    {
        auto root = g_Surface_14D40B3B0->methods->Root(g_Surface_14D40B3B0);
        if (self->methods->Handle(self) == root)
            g_Input_14D40B3B8->methods->Unhandled(g_Input_14D40B3B8, code);
        auto message = new KeyValues("KeyCodeTyped", "code", code);
        PostPanelMessage_1404C4FB0(self, message);
    }
}
