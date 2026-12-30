#include "tier0/platform.h"

namespace
{
struct BuildGroup
{
    struct Methods
    {
        void* reserved[2];
        bool (*IsEnabled)(BuildGroup*);
    }* methods;
};

struct GroupEntry
{
    int serial;
    BuildGroup* value;
};

extern "C" GroupEntry* g_Entries_1641E4F28;
extern "C" unsigned g_Count_1641E4F40;

struct Panel
{
    struct Methods
    {
        void* reserved[46];
        Panel* (*GetParent)(Panel*);
        void* pad178[36];
        bool (*IsBuildModeActive)(Panel*);
    }* methods;
    byte pad08[0xe0];
    u32 handle;
};

static FORCEINLINE bool Valid(u32 handle)
{
    if (handle != ~0u)
    {
        unsigned index = handle & 0xfffff;
        if (index < g_Count_1641E4F40)
        {
            auto& entry = g_Entries_1641E4F28[index];
            int serial = entry.serial;
            if ((serial & 0x7fffffff) == (handle >> 20) && serial >= 0)
                return true;
        }
    }
    return false;
}

static FORCEINLINE BuildGroup* FindGroup(u32 handle)
{
    if (handle != ~0u)
    {
        unsigned index = handle & 0xfffff;
        if (index < g_Count_1641E4F40)
        {
            volatile auto& entry = g_Entries_1641E4F28[index];
            int serial = entry.serial;
            if ((serial & 0x7fffffff) == (handle >> 20) && serial >= 0)
                return entry.value;
        }
    }
    return nullptr;
}
}

static FORCEINLINE bool BuildMode(Panel* parent)
{
    return parent->methods->IsBuildModeActive(parent);
}

// @decomp va=0x1404c90c0 symbol=Panel_IsBuildModeActive status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool Panel_IsBuildModeActive(Panel* panel)
{
    if (!Valid(panel->handle))
        return false;
    BuildGroup* group = FindGroup(panel->handle);
    bool active = group->methods->IsEnabled(group);
    if (active)
        return active;
    return panel->methods->GetParent(panel) && BuildMode(panel->methods->GetParent(panel));
}
