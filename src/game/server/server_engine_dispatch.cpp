#include "tier0/platform.h"

namespace
{
struct Engine
{
    void** methods;
};

struct Entity
{
    byte pad[0x58];
    u16 index;
};

extern "C" Engine* g_engine_14D4EC388;
extern "C" int g_entryCount_165C56478;
extern "C" void** g_entries_165C56460;
}

// @decomp va=0x140dd7810 size=43 symbol=SetLinkedEntity_140DD7810 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetLinkedEntity_140DD7810(Entity* self, Entity* other)
{
    using Method = void (*)(Engine*, int, int);
    reinterpret_cast<Method>(g_engine_14D4EC388->methods[0x120 / sizeof(void*)])(g_engine_14D4EC388, self->index, other ? other->index : -1);
}

// @decomp va=0x140e48140 size=26 symbol=DispatchByIndex_140E48140 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchByIndex_140E48140(int index, void* data)
{
    using Method = void (*)(Engine*, int, void*);
    Engine* engine = g_engine_14D4EC388;
    reinterpret_cast<Method>(engine->methods[0x488 / sizeof(void*)])(engine, index, data);
}

// @decomp va=0x140e49250 size=29 symbol=DispatchEngineRequest_140E49250 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void DispatchEngineRequest_140E49250(void* context, void* data, void* out)
{
    using Method = void (*)(Engine*, void*, void*, void*);
    Engine* engine = g_engine_14D4EC388;
    reinterpret_cast<Method>(engine->methods[0x6f8 / sizeof(void*)])(engine, context, data, out);
}

// @decomp va=0x140e49270 size=29 symbol=ForwardEngineRequest_140E49270 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ForwardEngineRequest_140E49270(void* context, void* data, void* out)
{
    using Method = void (*)(Engine*, void*, void*, void*);
    Engine* engine = g_engine_14D4EC388;
    reinterpret_cast<Method>(engine->methods[0x240 / sizeof(void*)])(engine, context, data, out);
}

// @decomp va=0x140e488a0 size=30 symbol=EntryByIndex_140E488A0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void* EntryByIndex_140E488A0(int index)
{
    if (index < 0 || index >= g_entryCount_165C56478)
        return nullptr;
    return g_entries_165C56460[index];
}
