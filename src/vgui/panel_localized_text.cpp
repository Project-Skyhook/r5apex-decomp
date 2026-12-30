#include "vgui/panel_dispatch.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[23];
        const char* (*Name)(Panel*);
        void* slots2[18];
        void (*PostMessage)(Panel*, Panel*, void*, float);
    }* methods;
};

struct Manager
{
    struct Methods
    {
        void* slots[33];
        int (*Count)(Manager*, void*);
        void* (*Child)(Manager*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(Manager*, void*, const char*);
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

extern "C" Manager* g_PanelManager_14D40B358;
extern "C" KeySystem g_KeyValuesSystem_141F105C0;
extern "C" char g_Module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void* SetWide_140472E70(void*, const char*, const char*, const wchar_t*);

struct Localize
{
    struct Methods
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
extern "C" void* SetString_140472DC0(void*, const char*, const char*, const char*);

static FORCEINLINE Panel* Find(Panel* panel, const char* name)
{
    for (int i = 0; ; ++i)
    {
        auto manager = g_PanelManager_14D40B358;
        int count = manager ? manager->methods->Count(manager, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            return nullptr;
        manager = g_PanelManager_14D40B358;
        auto methods = manager->methods;
        auto child = methods->Child(manager, panel->methods->Handle(panel), i);
        auto item = methods->Resolve(manager, child, g_Module_167F4FAF0);
        if (item && !Compare_140466D30(PanelDispatch::Receiver(item)->methods->Name(item), name))
            return item;
    }
}
}

// @decomp va=0x14049fda0 symbol=SetLocalizedText_14049FDA0 status=cleaned name=Panel::SetLocalizedText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetLocalizedText_14049FDA0(Panel* panel, const char* name, const char* value)
{
    Panel* item = Find(panel, name);
    if (!item)
        return;
    void* message = nullptr;
    if (*value == '#')
    {
        const wchar_t* localized = g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, value);
        if (!localized)
            return;
        auto memory = g_KeyValuesSystem_141F105C0.methods->Allocate(&g_KeyValuesSystem_141F105C0, 0x50);
        if (memory)
            message = SetWide_140472E70(memory, "SetText", "text", localized);
    }
    else
    {
        auto memory = g_KeyValuesSystem_141F105C0.methods->Allocate(&g_KeyValuesSystem_141F105C0, 0x50);
        if (memory)
            message = SetString_140472DC0(memory, "SetText", "text", value);
    }
    panel->methods->PostMessage(panel, item, message, 0.0f);
}
