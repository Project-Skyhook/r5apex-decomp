#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include <intrin.h>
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
struct KeyValues
{
    u32 keyName : 24;
    u32 symbolLow : 8;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    union { void* data; int integer; };
    u64 reserved2;
    byte type, flags;
    u16 symbolHigh;
    u32 reserved3;
    KeyValues* sibling;
    KeyValues* child;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name, int wide, int tall)
    {
        keyName = 0;
        symbolLow = 0;
        type = flags = 0;
        symbolHigh = 0;
        child = nullptr;
        sibling = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = foldedSymbol & 0xffffff;
        symbolLow = static_cast<byte>(symbol);
        symbolHigh = static_cast<u16>(symbol >> 8);
        if (auto key = FindKey_1404744E0(this, "oldwide", true))
        {
            key->integer = wide;
            key->type = 2;
        }
        if (auto key = FindKey_1404744E0(this, "oldtall", true))
        {
            key->integer = tall;
            key->type = 2;
        }
    }
};

static_assert(sizeof(KeyValues) == 0x50, "Screen change message");

struct Panel {
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[43];
        void (*PostMessage)(Panel*, void*, KeyValues*, float);
        void* slots45[27];
        void (*InvalidateLayout)(Panel*, bool, bool);
    }* methods;
    byte pad[0x90];
    int flags;
    byte pad2[0x5e];
    byte pin;
    byte pad3[5];
    byte resize;
};
static_assert(offsetof(Panel, pin) == 0xfa && offsetof(Panel, resize) == 0x100, "Pin and resize flags");
struct Surface {
    struct Methods {
        void* slots[53];
        void (*GetScreenSize)(Surface*, int&, int&);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[3];
        void (*GetPos)(PanelSystem*, void*, int&, int&);
        void* slots4[8];
        void (*GetSize)(PanelSystem*, void*, int&, int&);
        void* slots13[20];
        int (*GetChildCount)(PanelSystem*, void*);
        void* (*GetChild)(PanelSystem*, void*, int);
    }* methods;
};
struct ConVar {
    byte pad[0x6c];
    int value;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" Surface* surface_14D40B3B0;
extern "C" ConVar* scale_141F0A6D8;
extern "C" void SetBounds_1404C3930(Panel*, int, int, int, int);

static FORCEINLINE int ChildCount(Panel* self)
{
    auto system = panels_14D40B358;
    return system->methods->GetChildCount(system, self->methods->Handle(self));
}
}

// @decomp va=0x1404c3ae0 symbol=Panel_ScreenChanged_1404C3AE0 status=cleaned name=vgui::Panel::OnScreenSizeChanged subsys=vgui_and_input
extern "C" void Panel_ScreenChanged_1404C3AE0(Panel* self, int oldWide, int oldTall)
{
    for (int i = 0; i < ChildCount(self); ++i)
    {
        auto system = panels_14D40B358;
        auto child = system->methods->GetChild(system, self->methods->Handle(self), i);
        auto message = new KeyValues("OnScreenSizeChanged", oldWide, oldTall);
        self->methods->PostMessage(self, child, message, 0.0f);
    }
    int x, y;
    int wide, tall;
    auto system = panels_14D40B358;
    system->methods->GetPos(system, self->methods->Handle(self), x, y);
    system = panels_14D40B358;
    system->methods->GetSize(system, self->methods->Handle(self), wide, tall);
    int newWide, newTall;
    surface_14D40B3B0->methods->GetScreenSize(surface_14D40B3B0, newWide, newTall);
    const int panelTall = IndexOps::ThroughCarry(tall);
    const int panelWide = IndexOps::ThroughCarry(wide);
    if (x == 0 && y == 0 && oldWide == panelWide && panelTall == oldTall)
    {
        surface_14D40B3B0->methods->GetScreenSize(surface_14D40B3B0, wide, tall);
        SetBounds_1404C3930(self, 0, 0, wide, tall);
    }
    else if (scale_141F0A6D8->value && !(self->resize & 15) && (self->pin & 15) == 10)
    {
        float sx = float(newWide) / oldWide;
        float sy = float(newTall) / oldTall;
        SetBounds_1404C3930(self, int(x * sx), int(y * sy), int(panelWide * sx), int(panelTall * sy));
    }
    PointerOps::ThroughCarry(self)->flags |= 0x100;
    self->methods->InvalidateLayout(self, false, false);
}
