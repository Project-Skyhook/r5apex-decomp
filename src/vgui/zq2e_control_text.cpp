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
}

namespace
{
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
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);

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

// @decomp va=0x1404a0370 symbol=GetText_1404A0370 status=cleaned name=vgui::EditablePanel::GetControlText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void GetText_1404A0370(Panel* panel, const char* name, char* output, int size, const char* fallback)
{
    auto item = Find(panel, name);
    auto kv = Create("GetText");
    const s64 capacity = size;
    u64 length;
    if (item && item->methods->RequestInfo(item, kv))
    {
        length = _mm_cvtsi128_si64(_mm_cvtsi64_si128(capacity));
        Copy_1411BD6D0(output, GetString_140474AE0(kv, "text", fallback), length);
        if (int(capacity) > 0)
            output[capacity - 1] = 0;
    }
    else
    {
        length = _mm_cvtsi128_si64(_mm_cvtsi64_si128(capacity));
        Copy_1411BD6D0(output, fallback, length);
        if (int(capacity) > 0)
            output[capacity - 1] = 0;
    }
    // The caller supplies space for at least the terminator.
    output[length - 1] = 0;
    Release(kv);
}
