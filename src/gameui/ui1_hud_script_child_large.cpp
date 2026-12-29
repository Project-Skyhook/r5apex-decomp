// Source Engine gameui: ScriptHasChild implementation.
#include "tier0/platform.h"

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
    byte pad[0x148];
    void* elements[4];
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

extern "C" Manager* g_Manager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);

static FORCEINLINE Panel* Find(Panel* panel, const char* name)
{
    for (int i = 0; ; ++i)
    {
        auto manager = g_Manager_14D40B358;
        int count = manager ? manager->methods->Count(manager, panel->methods->Handle(panel)) : 0;
        if (i >= count)
            return nullptr;
        manager = g_Manager_14D40B358;
        auto methods = manager->methods;
        auto child = methods->Child(manager, panel->methods->Handle(panel), i);
        auto item = methods->Resolve(manager, child, g_Module_167F4FAF0);
        if (item && !Compare_140466D30(item->methods->Name(item), name))
            return item;
    }
}
}

namespace
{
struct ScriptHud
{
    Panel* root;
    byte reserved[0xfa20];
    int index;
};
struct HudElement
{
    byte reserved[0x28];
    Panel* panel;
    void* script;
};
struct HudRoot
{
    byte reserved[0x50];
    Panel panel;
};
extern "C" HudRoot* g_Root_1693C2A98;
extern "C" void Report_1408DDB70(const char*, ...);
extern "C" HudElement* CreateHudElement_14098DBA0(ScriptHud*, Panel*);
}

extern "C" byte g_HudType_142337A70;
extern "C" HudElement* GetNative_141056980(void*, void*, void*);

// @decomp va=0x14098dea0 symbol=ScriptHasChild_14098DEA0 status=cleaned name=ScriptHasChild subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool ScriptHasChild_14098DEA0(void* object, const char* name)
{
    auto element = object ? GetNative_141056980(object, object, &g_HudType_142337A70) : nullptr;
    if (!element)
    {
        Report_1408DDB70("First parameter is not a hud element");
        return false;
    }
    return Find(element->panel, name) != nullptr;
}
