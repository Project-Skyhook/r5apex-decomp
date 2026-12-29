// Source Engine vgui: vgui::FrameSystemButton::OnMouseDoublePressed implementation.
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
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots0[23];
        const char* (*Name)(Panel*);
        void* slots1[19];
        void (*PostMessage)(Panel*, void*, KeyValues*, float);
        void* slots2[2];
        void* (*Parent)(Panel*);
    }* methods;
};

struct FrameSystemButton : Panel
{
    byte reserved[0x468];
    Panel* menu;
    byte reserved2[0x40];
    bool ready;
};

struct PanelManager
{
    struct Methods
    {
        void* slots0[33];
        int (*GetChildCount)(PanelManager*, void*);
        void* (*GetChild)(PanelManager*, void*, int);
        void* slots1[43];
        Panel* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};

extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" int CompareNames_140466D30(const char*, const char*);
}

// @decomp va=0x1404a38b0 symbol=FrameSystemButton_OnMouseDoublePressed_1404A38B0 status=cleaned name=vgui::FrameSystemButton::OnMouseDoublePressed subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void FrameSystemButton_OnMouseDoublePressed_1404A38B0(FrameSystemButton* button, int code)
{
    if (!button->ready || code != 0x6c)
        return;
    auto menu = button->menu;
    if (menu)
    {
        for (int index = 0; ; ++index)
        {
            auto manager = g_PanelManager_14D40B358;
            int count;
            if (manager)
            {
                auto methods = manager->methods;
                count = methods->GetChildCount(manager, menu->methods->Handle(menu));
                manager = g_PanelManager_14D40B358;
            }
            else
                count = 0;
            if (index >= count)
                break;
            auto methods = manager->methods;
            auto handle = methods->GetChild(manager, menu->methods->Handle(menu), index);
            auto item = methods->Resolve(manager, handle, g_Module_167F4FAF0);
            if (item && CompareNames_140466D30(item->methods->Name(item), "Close") == 0)
            {
                auto message = new KeyValues("CloseFrameButtonPressed");
                auto buttonMethods = button->methods;
                buttonMethods->PostMessage(button, buttonMethods->Parent(button), message, 0.0f);
                break;
            }
        }
    }
}

