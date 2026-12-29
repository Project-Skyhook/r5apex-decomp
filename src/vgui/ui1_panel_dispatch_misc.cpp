// Source Engine vgui: Panel_GetParent, Panel_PostKeyTyped, vgui::MenuItem::CenterImage, and 2 more helpers.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots0[11];
        void (*SetSize)(PanelManager*, void*, int, int);
        void* slotsA[27];
        void* (*GetParent)(PanelManager*, void*);
        void* slots1[38];
        Panel* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
    }* methods;
};
struct Image
{
    struct Methods
    {
        void* slots[2];
        void (*GetContentSize)(Image*, int*, int*);
        void (*GetSize)(Image*, int*, int*);
    }* methods;
};
struct MenuItem
{
    byte reserved[0x280];
    int alignment;
};
struct VGui
{
    struct Methods
    {
        void* slots[23];
        void (*PostMessage)(VGui*, void*, void*, void*, float);
    }* methods;
};
struct Label
{
    struct Methods
    {
        void* (*Handle)(Label*);
        void* slots[240];
        void (*GetContentSize)(Label*, int*, int*);
    }* methods;
};
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" KeySystem g_KeySystem_141F105C0;
extern "C" void* SetInt_140472FB0(void*, const char*, const char*, int);
extern "C" void PostPanelMessage_1404C4FB0(Panel*, void*);
}

// @decomp va=0x1404c3a80 symbol=Panel_GetParent_1404C3A80 status=cleaned name=Panel_GetParent subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* Panel_GetParent_1404C3A80(Panel* panel)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    auto handle = methods->GetParent(manager, panel->methods->Handle(panel));
    if (handle)
        return g_PanelManager_14D40B358->methods->Resolve(g_PanelManager_14D40B358, handle, g_Module_167F4FAF0);
    return nullptr;
}

// @decomp va=0x1404c7820 symbol=Panel_PostKeyTyped_1404C7820 status=cleaned name=Panel_PostKeyTyped subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_PostKeyTyped_1404C7820(Panel* panel, u16 character)
{
    auto message = g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, 0x50);
    if (message)
        message = SetInt_140472FB0(message, "KeyTyped", "unichar", character);
    PostPanelMessage_1404C4FB0(panel, message);
}

// @decomp va=0x1404bdb50 symbol=MenuItem_CenterImage_1404BDB50 status=cleaned name=vgui::MenuItem::CenterImage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuItem_CenterImage_1404BDB50(MenuItem* item, int* x, int*, Image* image)
{
    if (item->alignment == 4)
    {
        int width, height, contentWidth, contentHeight;
        image->methods->GetSize(image, &width, &height);
        image->methods->GetContentSize(image, &contentWidth, &contentHeight);
        if (contentWidth < width)
            *x += (width - contentWidth) / 2;
    }
}



// @decomp va=0x1404cdaf0 symbol=Panel_PostMessage_1404CDAF0 status=cleaned name=Panel_PostMessage subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_PostMessage_1404CDAF0(Panel* panel, void* target, void* message, float delay)
{
    auto vgui = g_VGui_14D40B3C0;
    auto methods = vgui->methods;
    methods->PostMessage(vgui, target, message, panel->methods->Handle(panel), delay);
}

// @decomp va=0x1404ac280 symbol=Label_SizeToContents_1404AC280 status=cleaned name=Label_SizeToContents subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Label_SizeToContents_1404AC280(Label* label)
{
    int height, width;
    label->methods->GetContentSize(label, &width, &height);
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    int requestedHeight = height;
    int requestedWidth = width;
    methods->SetSize(manager, label->methods->Handle(label), requestedWidth, requestedHeight);
}

