// VGUI: updates selection state and broadcasts RadioButtonChecked for vgui::RadioButton.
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

struct VGui
{
    struct Methods
    {
        void* slots0[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* slots1[4];
        void (*PostMessage)(VGui*, void*, KeyValues*, void*, float);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);


struct Button
{
    struct Methods
    {
        void* (*Handle)(Button*);
        void* slots1[4];
        void (*Repaint)(Button*);
        void* slots2[9];
        void (*SetDefault)(Button*, bool);
        void* slots3[6];
        int (*GetTabPosition)(Button*);
        void* slots4[24];
        void* (*Parent)(Button*);
        void* slots5[8];
        void (*PostAction)(Button*, KeyValues*);
        void* slots6[6];
        bool (*IsEnabled)(Button*);
        void* slots7[8];
        void (*InvalidateLayout)(Button*, bool, bool);
        void (*SetTabPosition)(Button*, int);
    }* methods;
    byte pad[0x478];
    int tabPosition;
};
struct PanelSystem
{
    struct Methods
    {
        void* slots[33];
        int (*ChildCount)(PanelSystem*, void*);
        void* (*Child)(PanelSystem*, void*, int);
    }* methods;
};
extern "C" PanelSystem* g_Panels_14D40B358;
extern "C" KeyValues* CopyAction_140475760(KeyValues*);
extern "C" void Button_SetSelected_140497B30(Button*, bool);
}

// @decomp va=0x1404d9330 symbol=RadioButton_SetSelected_1404D9330 status=cleaned name=vgui::RadioButton::SetSelected subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RadioButton_SetSelected_1404D9330(Button* self, bool selected)
{
    if (selected == true)
    {
        if (!self->methods->IsEnabled(self))
            return;
        self->methods->SetTabPosition(self, self->tabPosition);
        auto message = new KeyValues("RadioButtonChecked");
        if (auto value = FindKey_1404744E0(message, "panel", true))
        {
            value->data = self;
            reinterpret_cast<byte*>(&value->type)[0] = 4;
        }
        int position = self->tabPosition;
        if (auto value = FindKey_1404744E0(message, "tabposition", true))
        {
            *reinterpret_cast<int*>(&value->data) = position;
            reinterpret_cast<byte*>(&value->type)[0] = 2;
        }
        if (auto parent = self->methods->Parent(self))
        {
            for (int i = 0; i < g_Panels_14D40B358->methods->ChildCount(g_Panels_14D40B358, parent); ++i)
            {
                auto child = g_Panels_14D40B358->methods->Child(g_Panels_14D40B358, parent, i);
                if (child != self->methods->Handle(self))
                {
                    auto vgui = g_VGui_14D40B3C0;
                    auto methods = vgui->methods;
                    auto sender = self->methods->Handle(self);
                    methods->PostMessage(vgui, child, CopyAction_140475760(message), sender, 0.f);
                }
            }
        }
        self->methods->SetDefault(self, false);
        self->methods->PostAction(self, message);
    }
    else
    {
        if (self->methods->GetTabPosition(self))
            self->tabPosition = self->methods->GetTabPosition(self);
        self->methods->SetTabPosition(self, 0);
    }
    self->methods->InvalidateLayout(self, false, false);
    self->methods->Repaint(self);
    Button_SetSelected_140497B30(self, selected);
}
