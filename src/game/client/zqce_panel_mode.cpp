// Client UI: updates the active BaseModPanel mode by panel name.
#include "tier0/platform.h"

namespace ClientPanelMode
{
struct Panel
{
    struct Table
    {
        void* (*GetVPanel)(Panel*);
        void* pad[23];
        const char* (*GetName)(Panel*);
        void* more[167];
        bool (*IsActive)(Panel*);
    }* methods;
    byte pad08[0x330 - 8];
    int modeBySlot[58];
    int mode, slot;
    bool enabled;
};

struct PanelSystem
{
    struct Table
    {
        void* pad[33];
        int (*GetChildCount)(PanelSystem*, void*);
        void* (*GetChild)(PanelSystem*, void*, int);
        void* pad2[43];
        Panel* (*GetPanel)(PanelSystem*, void*, const char*);
    }* methods;
};

extern "C" PanelSystem* g_PanelSystem_14D40B358;
extern "C" char g_ModuleName_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);


static FORCEINLINE Panel* FindChild(Panel* panel, const char* name)
{

    for (int index = 0; ; ++index)
    {
        PanelSystem* system = g_PanelSystem_14D40B358;
        int count = system ? system->methods->GetChildCount(system, panel->methods->GetVPanel(panel)) : 0;
        if (index >= count)
            break;
        system = g_PanelSystem_14D40B358;
        auto* methods = system->methods;
        auto child = methods->GetChild(system, panel->methods->GetVPanel(panel), index);
        Panel* item = methods->GetPanel(system, child, g_ModuleName_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->GetName(item), name))
        {
            return item;
        }
    }
    return nullptr;
}


// @decomp va=0x14092c540 symbol=UpdatePanelMode_14092C540 status=cleaned name=BaseModUI::CBaseModPanel::vfunc_190 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdatePanelMode_14092C540(Panel* self, const char* name)
{
    Panel* child = FindChild(self, name);
    if (child->methods->IsActive(child) && child->enabled)
        self->modeBySlot[child->slot] = child->mode;
}
}
