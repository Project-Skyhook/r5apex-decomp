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

struct Panel
{
    struct Methods {
        void* (*Handle)(Panel*);
        void* slots1[37];
        void (*SetVisible)(Panel*, bool);
        void* slots39[7];
        Panel* (*Parent)(Panel*);
        void* (*ParentHandle)(Panel*);
        void* slots48[8];
        void (*PostActionSignal)(Panel*, KeyValues*);
        void* slots57[8];
        void (*MoveToFront)(Panel*);
        void* slots66[79];
        bool (*CanClose)(Panel*);
    }* methods;
    byte pad[0x354];
    int mode;
};
struct Input {
    struct Methods {
        void* slots[4];
        void* (*GetFocus)(Input*);
    }* methods;
};
struct System {
    struct Methods {
        void* slots[42];
        bool (*HasParent)(System*, void*, void*);
    }* methods;
};
extern "C" System* panels_14D40B358;
extern "C" Input* input_14D40B3B8;
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, void*, void*, int);
extern "C" byte g_PanelType_1428825B0;
extern "C" byte g_MenuItemType_142886D98;
}

// @decomp va=0x14050f8c0 symbol=Menu_Close_14050F8C0 status=cleaned name=vgui::Menu::OnKillFocus subsys=vgui_and_input
extern "C" void Menu_Close_14050F8C0(Panel* self)
{
    if (input_14D40B3B8->methods->GetFocus(input_14D40B3B8))
    {
        auto system = panels_14D40B358;
        auto methods = system->methods;
        auto input = input_14D40B3B8;
        if (methods->HasParent(system, input->methods->GetFocus(input), self->methods->Handle(self)))
            return;
    }
    if (!self->methods->CanClose(self) && !input_14D40B3B8->methods->GetFocus(input_14D40B3B8))
        return;
    auto item = DynamicCast_14119FA5C(self->methods->Parent(self), 0, &g_PanelType_1428825B0, &g_MenuItemType_142886D98, 0);
    if (item)
    {
        auto focus = input_14D40B3B8->methods->GetFocus(input_14D40B3B8);
        if (focus == item->methods->ParentHandle(item) && !self->mode)
        {
            self->methods->MoveToFront(self);
            return;
        }
    }
    auto message = new KeyValues("MenuClose");
    self->methods->PostActionSignal(self, message);
    self->methods->SetVisible(self, false);
}
