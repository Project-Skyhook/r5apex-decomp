// Source Engine vgui: SetText and SetState helpers.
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

extern "C" Manager* g_Manager_14D40B358;
extern "C" KeySystem g_System_141F105C0;
extern "C" char g_Module_167F4FAF0[];
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void* SetString_140472E70(void*, const char*, const char*, const char*);
extern "C" void* SetInt_140472FB0(void*, const char*, const char*, int);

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

// @decomp va=0x14049ff30 symbol=SetText_14049FF30 status=cleaned name=SetText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetText_14049FF30(Panel* panel, const char* name, const char* value)
{
    Panel* item = Find(panel, name);
    if (!item)
        return;
    auto memory = g_System_141F105C0.methods->Allocate(&g_System_141F105C0, 0x50);
    auto message = memory ? SetString_140472E70(memory, "SetText", "text", value) : nullptr;
    panel->methods->PostMessage(panel, item, message, 0.0f);
}

// @decomp va=0x1404a0060 symbol=SetState_1404A0060 status=cleaned name=SetState subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetState_1404A0060(Panel* panel, const char* name, int value)
{
    Panel* item = Find(panel, name);
    if (!item)
        return;
    auto memory = g_System_141F105C0.methods->Allocate(&g_System_141F105C0, 0x50);
    auto message = memory ? SetInt_140472FB0(memory, "SetState", "state", value) : nullptr;
    panel->methods->PostMessage(panel, item, message, 0.0f);
}

