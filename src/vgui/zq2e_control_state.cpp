#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct KeyValues;
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* slots[13];
        bool (*RequestInfo)(Panel*, KeyValues*);
        void* reserved[9];
        const char* (*Name)(Panel*);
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
        KeyValues* (*Allocate)(KeySystem*, size_t);
        void (*Free)(KeySystem*, KeyValues*);
        void* reserved[7];
        int (*Symbol)(KeySystem*, int&, const char*, bool);
    }* methods;
};

extern "C" Manager* g_Manager_14D40B358;
extern "C" KeySystem g_System_141F105C0;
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

struct KeyValues
{
    unsigned name : 24;
    unsigned nameLow : 8;
    void* text;
    void* wide;
    void* value;
    void* reserved;
    union
    {
        unsigned flags;
        struct { u16 type; u16 nameHigh; };
    };
    KeyValues *peer, *child, *chain;
    void* extra;
};
extern "C" void Destroy_140473210(KeyValues*);
extern "C" int GetInt_1404748F0(KeyValues*, const char*, int);

static FORCEINLINE KeyValues* Create(const char* name)
{
    auto kv = g_System_141F105C0.methods->Allocate(&g_System_141F105C0, 0x50);
    if (kv)
    {
        kv->name = 0;
        kv->nameLow = 0;
        kv->flags = 0;
        kv->child = nullptr;
        kv->peer = nullptr;
        kv->chain = nullptr;
        kv->text = nullptr;
        kv->wide = nullptr;
        kv->value = nullptr;
        int symbol = -1;
        int index = g_System_141F105C0.methods->Symbol(&g_System_141F105C0, symbol, name, true);
        kv->name = symbol;
        kv->nameLow = index;
        kv->nameHigh = index >> 8;
    }
    else
        kv = nullptr;
    return kv;
}

static FORCEINLINE void Release(KeyValues* kv)
{
    if (kv)
    {
        Destroy_140473210(kv);
        g_System_141F105C0.methods->Free(&g_System_141F105C0, kv);
    }
}
}

// @decomp va=0x1404a0190 symbol=GetState_1404A0190 status=cleaned name=vgui::EditablePanel::GetControlState subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int GetState_1404A0190(Panel* panel, const char* name, int fallback)
{
    u64 address;
    _addcarry_u64(0, 0, u64(name), &address);
    auto item = Find(panel, reinterpret_cast<const char*>(address));
    if (!item)
        return fallback;
    auto kv = Create("GetState");
    if (!item->methods->RequestInfo(item, kv))
        return fallback;
    fallback = GetInt_1404748F0(kv, "state", fallback);
    Release(kv);
    return fallback;
}
