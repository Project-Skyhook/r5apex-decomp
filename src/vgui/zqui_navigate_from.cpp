// VGUI: posts an OnNavigateFrom message for focus navigation in vgui::Panel.
#include "tier0/platform.h"

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);
struct KeyValues
{
    unsigned keyName : 24;
    unsigned symbolLow : 8;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    byte type, flags;
    u16 symbolHigh;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name, const char* key, const char* text)
    {
        keyName = 0;
        symbolLow = 0;
        type = flags = 0;
        symbolHigh = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = foldedSymbol;
        symbolLow = static_cast<byte>(symbol);
        symbolHigh = static_cast<u16>(symbol >> 8);
        if (auto value = FindKey_1404744E0(this, key, true))
            SetString_140474FD0(value, text);
    }
};

struct Tooltip
{
    struct Methods
    {
        void* slots[4];
        void (*Hide)(Tooltip*);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
        void* slots2[163];
        void (*NavigateFrom)(Panel*);
    }* methods;
    byte pad[0x10];
    int state;
    byte pad2[0x24];
    Tooltip* tooltip;
};
extern "C" void PostMessage_1404C4FB0(Panel*, KeyValues*);
struct Panels
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(Panels*, void*);
        void* (*Child)(Panels*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(Panels*, void*, const char*);
    }* methods;
};
extern "C" Panels* g_Panels_14D40B358;
extern "C" char g_Module_167F4FAF0[];
static FORCEINLINE int ChildCount(Panel* parent)
{
    auto panels = g_Panels_14D40B358;
    if (panels)
    {
        auto methods = panels->methods;
        return methods->Count(panels, parent->methods->Handle(parent));
    }
    return 0;
}
}

// @decomp va=0x1404d34d0 symbol=Panel_NavigateFrom_1404D34D0 status=cleaned name=vgui::Panel::NavigateFrom subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_NavigateFrom_1404D34D0(Panel* self)
{
    for (int i = 0; i < ChildCount(self); ++i)
    {
        auto panels = g_Panels_14D40B358;
        auto methods = panels->methods;
        auto handle = methods->Child(panels, self->methods->Handle(self), i);
        if (auto child = methods->Resolve(panels, handle, g_Module_167F4FAF0))
            child->methods->NavigateFrom(child);
    }
    PostMessage_1404C4FB0(self, new KeyValues("OnNavigateFrom", "panelName", self->methods->Name(self)));
    if (self->tooltip)
        self->tooltip->methods->Hide(self->tooltip);
    self->state = 5;
}
