#include "game/client/entity_handle_lookup.h"

namespace
{
struct OwnerHandle
{
    u32 m_Index;
    bool IsValid() const { return m_Index != 0xFFFFFFFFu; }
    u16 GetEntryIndex() const { return static_cast<u16>(m_Index); }
    u32 GetSerialNumber() const { return m_Index >> 16; }
};

static FORCEINLINE void* GetOwner(OwnerHandle h)
{
    if (!h.IsValid())
        return nullptr;
    const auto* info = &ClientHandles::g_ClientEntList_141F33F58[h.GetEntryIndex()];
    if (info->serial == h.GetSerialNumber())
        return info->entity;
    return nullptr;
}

struct Entity
{
    u8 pad00[0x38];
    s32 m_nIndex;
    u8 pad3C[0x688];
    OwnerHandle m_hOwner;
};
}

// @decomp va=0x140932cc0 size=166 status=cleaned symbol=CompareOwnerIndex_932cc0 name=CompareOwnerIndex subsys=client_entities
extern "C" DECOMP_NOINLINE s32 CompareOwnerIndex_932cc0(Entity** ppA, Entity** ppB)
{
    Entity* a = *ppA;
    Entity* b = *ppB;
    s32 idxB = 999;
    s32 idxA = 999;
    if (GetOwner(a->m_hOwner))
        idxA = static_cast<Entity*>(GetOwner(a->m_hOwner))->m_nIndex;
    if (GetOwner(b->m_hOwner))
        idxB = static_cast<Entity*>(GetOwner(b->m_hOwner))->m_nIndex;
    if (idxA == idxB)
        return 0;
    return (idxA < idxB) ? -1 : 1;
}
