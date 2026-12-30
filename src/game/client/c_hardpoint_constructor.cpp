#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Hardpoint
{
    void** methods;
    void* reserved;
    void** render;
    void** network;
    void** think;
    void** model;
    byte pad[0x518 - 0x30];
    const char* className;
    byte pad2[0x968 - 0x520];
    bool active;
    byte pad3[0xa00 - 0x969];
    bool initialized;
    byte pad4[0xa30 - 0xa01];
    volatile u64 handles;
};
extern "C" void ConstructBase_1406161B0(Hardpoint*);
extern "C" void* g_HardpointMethods_1413F66A0[];
extern "C" void* g_HardpointRender_1413F9A38[];
extern "C" void* g_HardpointNetwork_1413F4CE8[];
extern "C" void* g_HardpointThink_1413EB718[];
extern "C" void* g_HardpointModel_1413FFBB8[];

struct PoolNode
{
    uint16 left, right, parent, color;
    const char* text;
};

struct Pool
{
    void* less;
    PoolNode* nodes;
    s64 capacity;
    s64 growth;
    uint16 root, count, free, last;
};

extern "C" Pool g_EntityNameTree_1647CCF48;
struct EntityNamePool;
extern "C" EntityNamePool g_EntityNamePool_1647CCF48;
// The name tree is the first member of the entity string pool.
#pragma comment(linker, "/alternatename:g_EntityNameTree_1647CCF48=g_EntityNamePool_1647CCF48")
extern "C" uint16 Find_140480FF0(Pool*, const char* const&);
extern "C" PoolNode* TreeLinks_140481D30(Pool*, uint16);
extern "C" const char* Intern_14047BDA0(EntityNamePool*, const char*);
}

// @decomp va=0x1406cf960 symbol=ConstructHardpoint_1406CF960 status=cleaned name=ConstructHardpoint subsys=client_entities
extern "C" DECOMP_NOINLINE Hardpoint* ConstructHardpoint_1406CF960(Hardpoint* self)
{
    ConstructBase_1406161B0(self);
    self->methods = g_HardpointMethods_1413F66A0;
    self->render = g_HardpointRender_1413F9A38;
    self->network = g_HardpointNetwork_1413F4CE8;
    self->think = g_HardpointThink_1413EB718;
    self->model = g_HardpointModel_1413FFBB8;
    const char* const name = "info_hardpoint";
    self->handles = ~u64(0);
    Pool& pool = g_EntityNameTree_1647CCF48;
    uint16 index = Find_140480FF0(&pool, name);
    const char* interned = nullptr;
    if (index < uint16(pool.capacity) && index <= pool.last && TreeLinks_140481D30(&pool, index)->left != index)
    {
        interned = pool.nodes[index].text;
    }
    if (!interned)
    {
        interned = Intern_14047BDA0(&g_EntityNamePool_1647CCF48, "info_hardpoint");
    }

    self->className = interned;
    u64 resultAddress;
    _addcarry_u64(0, reinterpret_cast<u64>(self), 0, &resultAddress);
    Hardpoint* result = reinterpret_cast<Hardpoint*>(resultAddress);
    _WriteBarrier();
    self->initialized = false;
    self->active = true;
    return result;
}
