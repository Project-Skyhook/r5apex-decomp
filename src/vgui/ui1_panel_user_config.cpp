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
    }* methods;
};
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" void* FindKey_1404744E0(void*, const char*, bool);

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

// @decomp va=0x14049f3d0 symbol=ReadChildUserConfig_14049F3D0 status=matched name=shared_vfunc_49f3d0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ReadChildUserConfig_14049F3D0(Panel* self, void* config)
{
    VisitUserConfig<false>(self, config);
}

// @decomp va=0x14049f4c0 symbol=WriteChildUserConfig_14049F4C0 status=matched name=shared_vfunc_49f4c0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void WriteChildUserConfig_14049F4C0(Panel* self, void* config)
{
    VisitUserConfig<true>(self, config);
}

