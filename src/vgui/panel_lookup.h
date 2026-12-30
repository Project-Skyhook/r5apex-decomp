#pragma once

#include "tier0/platform.h"

namespace PanelLookup
{
struct Panel
{
    struct Table
    {
        void* (*GetVPanel)(Panel*);
        void* pad[23];
        const char* (*GetName)(Panel*);
        void* more[13];
        void (*SetVisible)(Panel*, bool);
    }* methods;
    byte pad[0xe0 - 8];
    int color;
    byte reserved[0x204 - 0xe4];
    float alpha;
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
extern "C" byte g_PanelType_1428825B0;
extern "C" byte g_LabelType_142883478;
extern "C" byte g_ImageType_142886C50;
extern "C" Panel* DynamicCast_14119FA5C(Panel*, int, const void*, const void*, int);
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

static FORCEINLINE Panel* FindControl(Panel* panel, const char* name, const void* type)
{
    return DynamicCast_14119FA5C(FindChild(panel, name), 0, &g_PanelType_1428825B0, type, 0);
}
}
