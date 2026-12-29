// Source Engine vgui: SetEnabled and SetVisible helpers.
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
        void* slots2[13];
        void (*SetVisible)(Panel*, bool);
        void* slots3[4];
        void (*PostMessage)(Panel*, Panel*, void*, float);
        void* slots4[18];
        void (*SetEnabled)(Panel*, bool);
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

// @decomp va=0x14049fbe0 symbol=SetEnabled_14049FBE0 status=cleaned name=SetEnabled subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetEnabled_14049FBE0(Panel* panel, const char* name, bool value)
{
    if (auto item = Find(panel, name))
        item->methods->SetEnabled(item, value);
}

// @decomp va=0x14049fcc0 symbol=SetVisible_14049FCC0 status=cleaned name=SetVisible subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SetVisible_14049FCC0(Panel* panel, const char* name, bool value)
{
    if (auto item = Find(panel, name))
        item->methods->SetVisible(item, value);
}

