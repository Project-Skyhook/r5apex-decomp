// VGui: panel string, notification, setting, caption grip, parent, and menu bar helpers.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slot1;
        void (*Notify)(Panel*, void*);
        void* slots0[96];
        void (*Apply)(Panel*, void*);
        void* slots1[197];
        void (*Release)(Panel*);
    }* methods;
};

struct System
{
    struct Methods
    {
        void* slots0[6];
        int (*Time)(System*);
        void* slots1[9];
        void* (*Lookup)(System*, void*, int);
    }* methods;
};
extern "C" System* g_System_14D40B370;

struct PanelManager
{
    struct Methods
    {
        void* slots0[12];
        void (*GetSize)(PanelManager*, void*, int&, int&);
        void* slots1[29];
        bool (*HasParent)(PanelManager*, void*, void*);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;

struct StringBuffer
{
    char* data;
    volatile s64 capacity;
    s64 growSize;
    s64 length;
};
extern "C" void UtlMem1_Grow(StringBuffer*, s64);

struct Tooltip
{
    byte pad[0x30];
    int deadline, delay;
    byte flags;
};
struct CaptionGrip
{
    byte pad0[0x40];
    Tooltip* tooltip;
    byte pad1[0x230];
    Panel* parent;
    byte pad2[8];
    bool dragging;
};
struct MenuBar : Panel
{
    byte pad[0x298];
    int width;
};
struct Editable : Panel
{
    byte pad[0x2b8];
    void* key;
    int index;
};
}

// @decomp va=0x1404c3750 symbol=Panel_GetString_1404C3750 status=cleaned name=Panel_GetString subsys=vgui_and_input
extern "C" DECOMP_NOINLINE char* Panel_GetString_1404C3750(byte* panel)
{
    auto text = reinterpret_cast<StringBuffer*>(panel + 0x70);
    if (!text->length)
    {
        static_cast<volatile s64&>(text->length) = 1;
        const s64 capacity = text->capacity;
        if (capacity < 1)
        {
            UtlMem1_Grow(text, 1 - capacity);
            const s64 size = text->capacity;
            if (size < 1)
                text->length = size;
        }
        text->data[0] = 0;
    }
    return text->data;
}

// @decomp va=0x1404cc640 symbol=Panel_NotifyPair_1404CC640 status=cleaned name=Panel_NotifyPair subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_NotifyPair_1404CC640(byte* self, void* event)
{
    auto current = reinterpret_cast<Panel**>(self + 0x150);
    for (size_t i = 0; i < 2; ++i, ++current)
        if (*current)
            (*current)->methods->Notify(*current, event);
}

// @decomp va=0x14049f320 symbol=Panel_ApplySetting_14049F320 status=cleaned name=Panel_ApplySetting subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_ApplySetting_14049F320(Editable* panel)
{
    if (panel->key)
    {
        auto system = g_System_14D40B370;
        if (auto value = system->methods->Lookup(system, panel->key, panel->index))
            panel->methods->Apply(panel, value);
    }
}

// @decomp va=0x1404a2920 symbol=CaptionGrip_Release_1404A2920 status=cleaned name=CaptionGrip_Release subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CaptionGrip_Release_1404A2920(CaptionGrip* grip)
{
    if (grip->tooltip)
    {
        auto system = g_System_14D40B370;
        auto tip = grip->tooltip;
        tip->flags |= 4;
        tip->deadline = system->methods->Time(system) + tip->delay;
    }
    grip->dragging = false;
    grip->parent->methods->Release(grip->parent);
}

// @decomp va=0x1404c4cd0 symbol=Panel_HasParent_1404C4CD0 status=cleaned name=Panel_HasParent subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Panel_HasParent_1404C4CD0(Panel* panel, void* parent)
{
    if (!parent)
        return false;
    auto manager = g_PanelManager_14D40B358;
    return manager->methods->HasParent(manager, panel->methods->Handle(panel), parent);
}

// @decomp va=0x1404bb310 symbol=MenuBar_GetContentSize_1404BB310 status=cleaned name=MenuBar_GetContentSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MenuBar_GetContentSize_1404BB310(MenuBar* bar, int& __restrict width, int& height)
{
    int w, h;
    width = bar->width + 2;
    auto manager = g_PanelManager_14D40B358;
    manager->methods->GetSize(manager, bar->methods->Handle(bar), w, h);
    height = h;
}





