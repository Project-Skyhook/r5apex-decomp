#include "tier1/utlmemory.h"
#include "tier0/pointer_bits.h"
#include "game/client/entity_root_parent.h"
#include <cstring>

namespace
{
struct PointerVector : CUtlMemory<void*>
{
    s64 m_nInitSize;
    void* storage[16];
    s64 m_Size;
};

extern "C" void Grow_1406B65D0(CUtlMemory<void*>*, s64);
}

// @decomp va=0x1408fe730 symbol=AddPointerSlot_1408FE730 status=cleaned name=AddPointerSlot subsys=client_entities
extern "C" DECOMP_NOINLINE void AddPointerSlot_1408FE730(PointerVector* self)
{
    s64 grow = self->m_Size - self->m_nAllocationCount + 1;
    if (grow > 0)
    {
        u64 selfValue;
        _addcarry_u64(0, reinterpret_cast<u64>(self), 0, &selfValue);
        self = reinterpret_cast<PointerVector*>(selfValue);
        if (self->m_nGrowSize < 0)
        {
            self->m_nGrowSize = self->m_nInitSize;
            if (self->m_nAllocationCount != 0)
            {
                size_t bytes = size_t(self->m_nAllocationCount) * sizeof(void*);
                _ReadWriteBarrier();
                void** p = static_cast<void**>(MemAlloc_Get()->AllocImpl(bytes));
                memmove(p, self->m_pMemory, bytes);
                self->m_pMemory = p;
            }
            else
            {
                self->m_pMemory = nullptr;
            }
        }
        Grow_1406B65D0(self, grow);
        ++self->m_Size;
    }
    else
    {
        ++self->m_Size;
    }
}

namespace
{
struct GroupSource
{
    byte base[0x130c];
    s32 type;
    byte pad1310[0x2508 - 0x1310];
    u32* handles;
    byte pad2510[0x58];
    s64 count;
};
struct EntityGroup
{
    void* methods;
    byte pad08[0x20];
    PointerVector members;
    byte padD0[0x18];
    s32 type;
    s32 state;
    void* context;
};
extern "C" void InitGroup_1408AE380(EntityGroup*, GroupSource*);
extern "C" void* g_GroupMethods_141457378[];
extern "C" byte g_GroupContext_1647B5080[];
}

// @decomp va=0x1408ae590 symbol=BuildEntityGroup_1408AE590 status=cleaned name=BuildEntityGroup subsys=client_entities
extern "C" DECOMP_NOINLINE EntityGroup* BuildEntityGroup_1408AE590(EntityGroup* self, GroupSource* src)
{
    InitGroup_1408AE380(self, src);
    self->methods = g_GroupMethods_141457378;
    self->type = PointerOps::ThroughCarry(src)->type;
    for (s32 i = 0; s64(i) < src->count; ++i)
    {
        void* ent = ResolveClientHandle<false>(src->handles[i]);
        if (ent)
        {
            s64 size = self->members.m_Size;
            u64 bits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(static_cast<u64>(size)));
            s64 index = static_cast<s64>(bits);
            AddPointerSlot_1408FE730(&self->members);
            self->members.m_pMemory[index] = ent;
        }
    }
    self->state = 0;
    self->context = g_GroupContext_1647B5080;
    return self;
}
