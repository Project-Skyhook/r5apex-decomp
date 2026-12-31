// @decomp-ltcg
#include "game/server/entity_slot_handle.h"
#include "tier1/stricmp.h"

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

struct SlotHandleArrays
{
    u8 pad_00[0x08];
    u32 m_Primary[9];       // +0x08
    u32 m_Secondary[6];     // +0x2c
};

static FORCEINLINE u8* ResolveEnt(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    const auto* slot = &ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(handle)];
    if (slot->serial != (handle >> 16))
        return nullptr;
    return slot->entity;
}

template<size_t Count>
static FORCEINLINE u8* EntityAt(const u32 (&slots)[Count], s32 index)
{
    if (static_cast<u32>(index) >= Count)
        return nullptr;
    return ResolveEnt(slots[index]);
}

static_assert(offsetof(SlotHandleArrays, m_Primary) == 0x08, "Primary handle offset");
static_assert(offsetof(SlotHandleArrays, m_Secondary) == 0x2c, "Secondary handle offset");
}

// @decomp va=0x140b544e0 symbol=Entity_FindByNameInSlots_140B544E0 status=cleaned name=Entity_FindByNameInSlots subsys=particles
extern "C" DECOMP_NOINLINE u8* Entity_FindByNameInSlots_140B544E0(SlotHandleArrays* self, const char* name)
{
    for (s32 i = 0; i < 9; ++i)
    {
        u8* ent = EntityAt(self->m_Primary, i);
        if (ent && Compare_140466D30(reinterpret_cast<const char*>(ent + 0x15b0), name) == 0)
            return ent;
    }
    for (s32 i = 0; i < 6; ++i)
    {
        u8* ent = EntityAt(self->m_Secondary, i);
        if (ent && Compare_140466D30(reinterpret_cast<const char*>(ent + 0x15b0), name) == 0)
            return ent;
    }
    return nullptr;
}
