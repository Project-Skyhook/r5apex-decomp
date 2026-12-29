// Source Engine: Destroys a client vortex sphere entity and optionally frees its storage.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538;
}

extern "C" void* g_VortexTable_1414B2160[];
extern "C" void* g_VortexTable_1414AC428[];
extern "C" void* g_VortexTable_1414AC360[];
extern "C" void* g_VortexTable_1414A9890[];
extern "C" void* g_VortexTable_1414B01E8[];
extern "C" void BaseDestroy_140616890(byte*);
extern "C" void FreeSized_1401B3280(byte*, size_t);

struct Vortex
{
    byte pad[0xA38];
    Vortex* previous;
    Vortex* next;
};
extern "C" Vortex* g_VortexList_14D4E6D10;
}

// @decomp va=0x1409fb860 symbol=Vortex_Destroy_1409FB860 status=cleaned name=C_VortexSphere::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* Vortex_Destroy_1409FB860(byte* __restrict self, int flags)
{
    auto tables = reinterpret_cast<void***>(self);
    tables[0] = g_VortexTable_1414B2160;
    tables[2] = g_VortexTable_1414AC428;
    tables[3] = g_VortexTable_1414AC360;
    tables[4] = g_VortexTable_1414A9890;
    tables[5] = g_VortexTable_1414B01E8;

    auto node = reinterpret_cast<Vortex*>(self);
    if (g_VortexList_14D4E6D10 == node)
        g_VortexList_14D4E6D10 = node->next;
    if (node->previous)
        node->previous->next = node->next;
    _ReadWriteBarrier();
    if (node->next)
        node->next->previous = node->previous;

    BaseDestroy_140616890(self);
    if (flags & 1)
    {
        if (!(flags & 4))
            GetAllocator()->Free(self);
        else
            FreeSized_1401B3280(self, 0xA80);
    }
    return self;
}
