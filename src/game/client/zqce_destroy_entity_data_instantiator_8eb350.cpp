// Client entities: destroys an entity data instantiator and clears its nested vector.
#include "tier0/platform.h"

struct IMemAlloc_EntityData
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_EntityData* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc_EntityData* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc_EntityData* GetMemAlloc_EntityData()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct UtlMem_EntityData
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc_EntityData()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct UtlVec32_EntityData
{
    UtlMem_EntityData m_Memory; // +0x00
    s32        m_Size;   // +0x18
    u32        m_pad1C;  // +0x1C
};

struct EntityDataInstantiator
{
    void* table;
    UtlVec32_EntityData entries;
    byte reserved[0x18];
};

extern "C" void OuterVec_ClearPurge_1401D1990(UtlVec32_EntityData*);
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void* g_table_141450728;

// @decomp va=0x1408eb350 symbol=DestroyEntityDataInstantiator_1408EB350 status=cleaned name=DestroyEntityDataInstantiator subsys=client_entities
extern "C" DECOMP_NOINLINE EntityDataInstantiator* DestroyEntityDataInstantiator_1408EB350(
    EntityDataInstantiator* inst, unsigned flags)
{
    auto self = &inst->entries;
    s64 count = self->m_Size;
    for (s64 i = 0; i < count; ++i)
    {
        UtlVec32_EntityData* element = static_cast<UtlVec32_EntityData*>(self->m_Memory.m_pMemory) + i;
        element->m_Size = 0;
        element->m_Memory.Purge();
    }
    OuterVec_ClearPurge_1401D1990(self);
    self->m_Memory.Purge();
    self->m_Memory.Purge();
    inst->table = &g_table_141450728;
    if (flags & 1)
        Delete_14117FCF0(inst, sizeof(*inst));
    return inst;
}
