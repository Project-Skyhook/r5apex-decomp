// Consolidated Source Engine decompilation unit.
#include "tier1/utl_buffer_purge.h"
#include "tier0/platform.h"

// --- Merged from zqce_destroy_91d450.cpp ---
namespace src_m0 {
// Source Engine vgui: vgui::ClientPanel91D450::DeleteClientPanel91D450 implementation.

namespace
{
struct PanelVector
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Clear()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};
struct ClientPanel91D450
{
    const void* methods;
    byte reserved[0x270];
    PanelVector items;
};
extern "C" char g_ClientPanel91D450Methods_14147B718[];
extern "C" void DestroyPanel_1404C3050(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x14091d450 symbol=DeleteClientPanel91D450_14091D450 status=cleaned name=sub_14091d450 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientPanel91D450* DeleteClientPanel91D450_14091D450(ClientPanel91D450* menu, unsigned flags)
{
    menu->methods = g_ClientPanel91D450Methods_14147B718;
    menu->items.Clear();
    DestroyPanel_1404C3050(menu);
    if (flags & 1)
        Delete_14117FCF0(menu, sizeof(*menu));
    return menu;
}
} // namespace src_m0

// --- Merged from zqce_destroy_92f6e0.cpp ---
namespace src_m1 {
// Source Engine vgui: CClientPanel92F6E0::DeleteClientPanel92F6E0 implementation.

namespace
{
struct PanelVector
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Clear()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};

struct ClientPanel92F6E0
{
    byte panel[0x2d8];
    PanelVector items;
    byte tail[0x60];
};
static_assert(sizeof(ClientPanel92F6E0) == 0x358, "ClientPanel92F6E0 size");

extern "C" void DestroyPanel_14049E930(void*);
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x14092f6e0 symbol=DeleteClientPanel92F6E0_14092F6E0 status=cleaned name=sub_14092f6e0 subsys=client_entities
extern "C" DECOMP_NOINLINE ClientPanel92F6E0* DeleteClientPanel92F6E0_14092F6E0(ClientPanel92F6E0* panel, unsigned flags)
{
    panel->items.Clear();
    DestroyPanel_14049E930(panel);
    if (flags & 1)
        Delete_14117FCF0(panel, sizeof(*panel));
    return panel;
}
} // namespace src_m1

// --- Merged from zqce_destroy_entity_data_instantiator_8eb350.cpp ---
namespace src_m2 {
// Client entities: destroys an entity data instantiator and clears its nested vector.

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
} // namespace src_m2
