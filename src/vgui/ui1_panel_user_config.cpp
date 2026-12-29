// Source Engine vgui: ReadChildUserConfig, WriteChildUserConfig, Panel_FindChildByName, and Panel_SetValueRecursive helpers.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[23];
        const char* (*GetName)(Panel*);
        void* slots2[73];
        void (*ReadUserConfig)(Panel*, void*);
        void (*WriteUserConfig)(Panel*, void*);
        bool (*HasUserConfig)(Panel*);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* slots[33];
        int (*GetChildCount)(PanelManager*, void*);
        void* (*GetChild)(PanelManager*, void*, int);
        void* slots2[43];
        Panel* (*Resolve)(PanelManager*, void*, const char*);
        void* slots3[4];
        void (*SetPanelValue)(PanelManager*, void*, int);
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" void* FindKey_1404744E0(void*, const char*, bool);
extern "C" int Compare_140466D30(const char*, const char*);

template<bool Write>
static FORCEINLINE void VisitUserConfig(Panel* self, void* config)
{
    for (int index = 0; ; ++index)
    {
        auto manager = g_PanelManager_14D40B358;
        int count = manager ? manager->methods->GetChildCount(manager, self->methods->Handle(self)) : 0;
        if (index >= count)
            break;
        manager = g_PanelManager_14D40B358;
        const auto methods = manager->methods;
        auto handle = methods->GetChild(manager, self->methods->Handle(self), index);
        auto child = methods->Resolve(manager, handle, g_Module_167F4FAF0);
        if (child->methods->HasUserConfig(child))
        {
            const char* name = child->methods->GetName(child);
            if (name && name[0])
            {
                auto childMethods = child->methods;
                auto childConfig = FindKey_1404744E0(config, name, true);
                if (Write)
                    childMethods->WriteUserConfig(child, childConfig);
                else
                    childMethods->ReadUserConfig(child, childConfig);
            }
        }
    }
}
}

// @decomp va=0x14049f3d0 symbol=ReadChildUserConfig_14049F3D0 status=cleaned name=ReadChildUserConfig subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ReadChildUserConfig_14049F3D0(Panel* self, void* config)
{
    VisitUserConfig<false>(self, config);
}

// @decomp va=0x14049f4c0 symbol=WriteChildUserConfig_14049F4C0 status=cleaned name=WriteChildUserConfig subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void WriteChildUserConfig_14049F4C0(Panel* self, void* config)
{
    VisitUserConfig<true>(self, config);
}



// @decomp va=0x1404c4d30 symbol=Panel_FindChildByName_1404C4D30 status=cleaned name=Panel_FindChildByName subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Panel* Panel_FindChildByName_1404C4D30(Panel* panel, const char* name, bool recurse)
{
    for (int index = 0; ; ++index)
    {
        auto manager = g_PanelManager_14D40B358;
        int count = manager ? manager->methods->GetChildCount(manager, panel->methods->Handle(panel)) : 0;
        if (index >= count)
            return nullptr;
        manager = g_PanelManager_14D40B358;
        auto methods = manager->methods;
        auto handle = methods->GetChild(manager, panel->methods->Handle(panel), index);
        auto child = methods->Resolve(manager, handle, g_Module_167F4FAF0);
        if (child)
        {
            if (!Compare_140466D30(child->methods->GetName(child), name))
                return child;
            if (recurse)
            {
                if (auto found = Panel_FindChildByName_1404C4D30(child, name, recurse))
                    return found;
            }
        }
    }
}

// @decomp va=0x1404c4b70 symbol=Panel_SetValueRecursive_1404C4B70 status=cleaned name=Panel_SetValueRecursive subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetValueRecursive_1404C4B70(Panel* panel, int value)
{
    auto manager = g_PanelManager_14D40B358;
    auto methods = manager->methods;
    methods->SetPanelValue(manager, panel->methods->Handle(panel), value);
    for (int index = 0; ; ++index)
    {
        manager = g_PanelManager_14D40B358;
        int count = manager ? manager->methods->GetChildCount(manager, panel->methods->Handle(panel)) : 0;
        if (index >= count)
            break;
        manager = g_PanelManager_14D40B358;
        methods = manager->methods;
        auto handle = methods->GetChild(manager, panel->methods->Handle(panel), index);
        auto child = methods->Resolve(manager, handle, g_Module_167F4FAF0);
        if (child)
            Panel_SetValueRecursive_1404C4B70(child, value);
    }
}
