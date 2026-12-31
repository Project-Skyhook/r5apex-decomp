#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[40];
        bool (*Visible)(Panel*);
    }* methods;
};

struct VGui
{
    struct Methods
    {
        void* slots[19];
        void* (*Resolve)(VGui*, u64);
    }* methods;
};

struct Manager
{
    struct Methods
    {
        void* slots[78];
        Panel* (*GetPanel)(Manager*, void*, const char*);
    }* methods;
};

struct FocusGroup
{
    struct Methods
    {
        void* slots[7];
        void (*ResetDefault)(FocusGroup*, Panel*);
    }* methods;
    byte pad[16];
    u64 defaultHandle;
};

extern "C" VGui* g_VGui_14D40B3C0;
extern "C" Manager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];

static FORCEINLINE void* Resolve(u64 handle)
{
    if (handle == u64(-1) || !g_VGui_14D40B3C0)
        return nullptr;
    return g_VGui_14D40B3C0->methods->Resolve(g_VGui_14D40B3C0, handle);
}

static FORCEINLINE Panel* GetDefault(FocusGroup* group)
{
    auto* manager = g_PanelManager_14D40B358;
    return manager->methods->GetPanel(manager, Resolve(group->defaultHandle), g_Module_167F4FAF0);
}
}

// @decomp va=0x1404a1ea0 symbol=FocusGroup_GetDefault status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* FocusGroup_GetDefault(FocusGroup* group)
{
    Panel* panel = Resolve(group->defaultHandle) ? GetDefault(group) : nullptr;
    if (panel && !panel->methods->Visible(panel))
    {
        static_cast<volatile u64&>(group->defaultHandle) = u64(-1);
        auto* methods = static_cast<FocusGroup::Methods* volatile&>(group->methods);
        methods->ResetDefault(group, nullptr);
        if (Resolve(group->defaultHandle))
            panel = GetDefault(group);
        else
            panel = nullptr;
    }
    return panel;
}
