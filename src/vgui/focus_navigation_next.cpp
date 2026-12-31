#include "tier0/pointer_bits.h"
#include "vgui/panel_dispatch.h"
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, void*);
        void* slots[7];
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

struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[14];
        void (*RequestFocus)(Panel*, int);
        void* slots16[6];
        int (*TabPosition)(Panel*);
        void* slots23[16];
        bool (*Visible)(Panel*);
        void* slots40[7];
        void* (*Parent)(Panel*);
        void* slots48[15];
        bool (*Enabled)(Panel*);
    }* methods;
};
struct PanelSystem
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(PanelSystem*, void*);
        void* (*Child)(PanelSystem*, void*, int);
        void* slots35[35];
        bool (*RequestInfo)(PanelSystem*, void*, KeyValues*);
        void* slot71;
        bool (*Previous)(PanelSystem*, void*, void*);
        bool (*Next)(PanelSystem*, void*, void*);
        void* slot74;
        int (*TabPosition)(PanelSystem*, void*);
        void* slots76[2];
        Panel* (*Lookup)(PanelSystem*, void*, const char*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots[9];
        void* (*Root)(Surface*);
    }* methods;
};
struct VGui
{
    struct Methods
    {
        void* slots[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* (*Resolve)(VGui*, s64);
        void* slots20[3];
        void (*Post)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" Surface* surface_14D40B3B0;
extern "C" VGui* vgui_14D40B3C0;
extern "C" const char module_167F4FAF0[];
extern "C" int depth_1696CC760;

static FORCEINLINE int Count(Panel* owner)
{
    auto panels = panels_14D40B358;
    return panels ? panels->methods->Count(panels, owner->methods->Handle(owner)) : 0;
}
static FORCEINLINE bool IsRoot(Panel* owner)
{
    return owner->methods->Parent(owner) == surface_14D40B3B0->methods->Root(surface_14D40B3B0);
}
static FORCEINLINE bool Previous(Panel* owner)
{
    auto* parent = PanelDispatch::Receiver(owner);
    auto panels = panels_14D40B358;

    return panels->methods->Previous(panels, parent->methods->Parent(parent), owner->methods->Handle(owner));
}
static FORCEINLINE bool Next(Panel* owner)
{
    auto* parent = PanelDispatch::Receiver(owner);
    auto panels = panels_14D40B358;

    return panels->methods->Next(panels, parent->methods->Parent(parent), owner->methods->Handle(owner));
}
static FORCEINLINE Panel* Child(Panel* owner, int i)
{
    auto panels = panels_14D40B358;
    return panels->methods->Lookup(panels, panels->methods->Child(panels, owner->methods->Handle(owner), i), module_167F4FAF0);
}
struct Focus
{
    struct Methods
    {
        void* slots[11];
        void (*SetDefault)(Focus*, void*, bool);
    }* methods;
    s64 defaultPanel;
    s64 current;
    s64 selected;
    Panel* owner;
    bool wrap;

    FORCEINLINE void* Default()
    {
        if (defaultPanel != -1 && vgui_14D40B3C0)
            return vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, defaultPanel);
        return nullptr;
    }
};

extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ReadWideInt_1411ADD54(const void*);
extern "C" int ReadInt_1411ADD80(const void*);
extern "C" void DestroyKeyValues_140473210(KeyValues*);

static FORCEINLINE int ReadResult(KeyValues* message)
{
    KeyValues* field = FindKey_1404744E0(message, "result", false);
    if (!field)
        return 0;
    switch (static_cast<s8>(field->type))
    {
    case 1: return ReadInt_1411ADD80(field->narrowValue);
    case 3: return int(*reinterpret_cast<float*>(&field->data));
    case 5: return ReadWideInt_1411ADD54(field->wideValue);
    case 7: return 0;
    default: return *reinterpret_cast<int*>(&field->data);
    }
}

// @decomp va=0x1404a20c0 symbol=IsDefault_1404A20C0 status=cleaned linkage=internal name=vgui::FocusNavGroup::CanBeDefaultButton subsys=vgui_and_input
static DECOMP_NOINLINE bool IsDefault_1404A20C0(Focus*, void* handle)
{
    if (!handle)
        return false;
    KeyValues* messageInput = new KeyValues("CanBeDefaultButton");
    u64 messageBits;
    _addcarry_u64(0, reinterpret_cast<u64>(messageInput), 0, &messageBits);
    KeyValues* message = reinterpret_cast<KeyValues*>(messageBits);
    bool ok = false;
    auto panels = panels_14D40B358;
    if (panels->methods->RequestInfo(panels, handle, message))
        ok = ReadResult(message) == 1;
    if (message)
    {
        DestroyKeyValues_140473210(message);
        g_KeySystem_141F105C0.methods->Free(&g_KeySystem_141F105C0, message);
    }
    return ok;
}
}

// @decomp va=0x1404a1570 symbol=Focus_Next_1404A1570 status=cleaned name=vgui::FocusNavGroup::RequestFocusNext subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Focus_Next_1404A1570(Focus* self, void* current)
{
    ++depth_1696CC760;
    int tab = 0;
    if (current)
        tab = panels_14D40B358->methods->TabPosition(panels_14D40B358, current);
    bool result = false;
    Panel* found = nullptr;
    bool first = true;
    for (;;)
    {
        ++tab;
        int best = 999999;
        for (int i = 0; i < Count(self->owner); ++i)
        {
            Panel* panel = Child(self->owner, i);
            if (!panel || !panel->methods->Visible(panel) || !panel->methods->Enabled(panel) || !panel->methods->TabPosition(panel))
                continue;
            int pos = panel->methods->TabPosition(panel);
            if (pos == tab)
            {
                found = panel;
                break;
            }
            if (pos > tab && pos < best)
            {
                best = pos;
                found = panel;
            }
        }
        if (!first || found)
            break;
        if (!self->wrap && self->owner->methods->Parent(self->owner) &&
            !IsRoot(self->owner) &&
            depth_1696CC760 < 15 &&
            Next(self->owner))
        {
            result = true;
            self->methods->SetDefault(self, nullptr, true);
            break;
        }
        tab = 0;
        first = false;
    }
    if (found)
    {
        auto handle = found->methods->Handle(found);
        self->selected = handle ? vgui_14D40B3C0->methods->MakeHandle(vgui_14D40B3C0, handle) : -1;
        found->methods->RequestFocus(found, 1);
        result = true;
        if (!IsDefault_1404A20C0(self, found->methods->Handle(found)))
        {
            if (self->Default())
                self->methods->SetDefault(self, self->Default(), true);
            else
            {
                self->methods->SetDefault(self, nullptr, true);
                if (self->owner->methods->Parent(self->owner))
                {
                    auto message = new KeyValues("FindDefaultButton");
                    auto vgui = vgui_14D40B3C0;
                    vgui->methods->Post(vgui, self->owner->methods->Parent(self->owner), message, nullptr, 0.0f);
                }
            }
        }
        else
            self->methods->SetDefault(self, found->methods->Handle(found), true);
    }
    --depth_1696CC760;
    return result;
}

// @decomp va=0x1404a11a0 symbol=Focus_Previous_1404A11A0 status=cleaned name=vgui::FocusNavGroup::RequestFocusPrevious subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Focus_Previous_1404A11A0(Focus* self, void* current)
{
    if (!current)
        return false;
    int tab = panels_14D40B358->methods->TabPosition(panels_14D40B358, current);
    bool result = false;
    Panel* found = nullptr;
    bool first = true;
    for (;;)
    {
        if (--tab > 0)
        {
            int best = 0;
            for (int i = 0; i < Count(self->owner); ++i)
            {
                Panel* panel = Child(self->owner, i);
                if (!panel || !panel->methods->Visible(panel) || !panel->methods->Enabled(panel) || !panel->methods->TabPosition(panel))
                    continue;
                int pos = panel->methods->TabPosition(panel);
                if (pos == tab)
                {
                    found = panel;
                    break;
                }
                if (pos < tab && pos > best)
                {
                    best = pos;
                    found = panel;
                }
            }

            if (!first)
                break;
            if (found)
                goto select;
        }
        if (!self->wrap && self->owner->methods->Parent(self->owner) &&
            !IsRoot(self->owner) &&
            Previous(self->owner))
        {
            result = true;
            self->methods->SetDefault(self, nullptr, result);
            break;
        }
        tab = 9999999;
        first = false;
    }
select:
    if (found)
    {
        auto handle = found->methods->Handle(found);
        self->selected = handle ? vgui_14D40B3C0->methods->MakeHandle(vgui_14D40B3C0, handle) : -1;
        found->methods->RequestFocus(found, -1);
        result = true;
        if (!IsDefault_1404A20C0(self, found->methods->Handle(found)))
        {
            if (self->Default())
                self->methods->SetDefault(self, self->Default(), true);
            else
            {
                self->methods->SetDefault(self, nullptr, true);
                if (self->owner->methods->Parent(self->owner))
                {
                    auto message = new KeyValues("FindDefaultButton");
                    auto vgui = vgui_14D40B3C0;
                    vgui->methods->Post(vgui, self->owner->methods->Parent(self->owner), message, nullptr, 0.0f);
                }
            }
        }
        else
            self->methods->SetDefault(self, found->methods->Handle(found), true);
    }
    return result;
}

// @decomp va=0x1404a2000 symbol=FocusNavGroup_RedirectFocus_1404A2000 status=cleaned name=vgui::FocusNavGroup::RedirectFocus subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* FocusNavGroup_RedirectFocus_1404A2000(Focus* group, void* panel, void* target)
{
    group->selected = panel ? vgui_14D40B3C0->methods->MakeHandle(vgui_14D40B3C0, panel) : -1;
    if (!target)
    {
        if (IsDefault_1404A20C0(group, panel))
            target = panel;
        else if (group->Default())
            target = group->Default();
    }
    group->methods->SetDefault(group, target, true);
    return target;
}
