#include <intrin.h>
#include <string.h>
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

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};


extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" KeyValues* CreateText_140472DC0(void*, const char*, const char*, const char*);
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
        void* slots2[14];
        bool (*Visible)(Panel*);
        void* slots3[6];
        Panel* (*Parent)(Panel*);
        void* slots4[195];
        void (*AddItem)(Panel*, const char*, KeyValues*, Panel*, KeyValues*);
        void* reserved;
        void* (*BuildGroup)(Panel*);
    }* methods;
    byte pad[0x78b];
    bool parents;
    s64 target;
};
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
struct VGui
{
    struct Methods
    {
        void* slots[19];
        void* (*FromHandle)(VGui*, s64);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
static FORCEINLINE Panel* Resolve(s64 id)
{
    if (id != -1)
    {
        auto handle = g_VGui_14D40B3C0->methods->FromHandle(g_VGui_14D40B3C0, id);
        if (handle)
            return g_Panels_14D40B358->methods->Resolve(g_Panels_14D40B358, handle, g_Module_167F4FAF0);
    }
    return nullptr;
}
extern "C" byte panelType_1428825B0[], editableType_1428825D8[];
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, void*, void*, int);
extern "C" void Clear_14050CB80(Panel*);
static FORCEINLINE Panel* Editable(Panel* panel)
{
    return DynamicCast_14119FA5C(panel, 0, panelType_1428825B0, editableType_1428825D8, false);
}
static FORCEINLINE void Add(Panel* self, Panel* menu, Panel* panel, Panel* ptr)
{
    auto item = new KeyValues("Panel");
    if (auto key = FindKey_1404744E0(item, "ptr", true))
    {
        key->data = ptr;
        reinterpret_cast<byte*>(&key->type)[0] = 4;
    }
    const char* name = panel->methods->Name(panel) ? panel->methods->Name(panel) : "unnamed";
    auto mem = KeyValues::operator new(sizeof(KeyValues));
    auto message = mem ? CreateText_140472DC0(mem, "SetText", "text", name) : nullptr;
    menu->methods->AddItem(menu, name, message, self->methods->Parent(self), item);
}
}

// @decomp va=0x1404913A0 symbol=Build_Menu_1404913A0 status=cleaned name=vgui::BuildDialog::PopulatePanelMenu subsys=vgui_and_input
extern "C" void Build_Menu_1404913A0(Panel* self, Panel* menu)
{
    Clear_14050CB80(menu);
    if (!Resolve(self->target))
        return;
    if (self->parents)
    {
        Panel* target = Resolve(self->target);
        for (Panel* parent = target->methods->Parent(target); parent; parent = parent->methods->Parent(parent))
        {
            auto panel = Editable(parent);
            if (panel && panel->methods->BuildGroup(panel))
                Add(self, menu, panel, parent);
        }
    }
    else
    {
        int count = ChildCount(Resolve(self->target));
        for (int i = 0; i < count; ++i)
        {
            auto target = Resolve(self->target);
            auto panels = g_Panels_14D40B358;
            auto methods = panels->methods;
            auto handle = methods->Child(panels, target->methods->Handle(target), i);
            auto panel = Editable(methods->Resolve(panels, handle, g_Module_167F4FAF0));
            if (panel && panel->methods->Visible(panel) && panel->methods->BuildGroup(panel))
                Add(self, menu, panel, panel);
        }
    }
}
