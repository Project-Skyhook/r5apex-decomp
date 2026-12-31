#include "game/client/entity_handle_lookup.h"
#include "tier0/index_bits.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* reserved[0x2c0 / 8];
        s32 (*GetTeam)(Entity*);
    }* methods;
    u8 pad08[0x11C];
    u32 m_hOwner;     // +0x124
    u8 pad128[0x2C8];
    s32 m_iTeam;      // +0x3F0
    u8 pad3F4[0x564];
    u32 m_fFlags958;  // +0x958
    u8 pad95C[0x2848];
    u32 m_hTarget;    // +0x31A4
};

extern "C" bool IsEnemyTeam_14082D8A0(s32, s32);
extern "C" bool IsFriendlyTeam_Client(s32, s32);

static FORCEINLINE Entity* ResolveHandle(const u32& h)
{
    if (h == ~0u)
        return nullptr;
    const auto& slot = ClientHandles::g_ClientEntList_141F33F58[u16(h)];
    return slot.serial == (IndexOps::ThroughCarry(h) >> 16) ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
}
}

// @decomp va=0x14096ccd0 symbol=ShouldDisplayEntity_14096CCD0 status=cleaned name=ShouldDisplayEntity subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool ShouldDisplayEntity_14096CCD0(Entity* self, Entity* other)
{
    if (other == ResolveHandle(self->m_hTarget))
        return true;
    if (ResolveHandle(other->m_hOwner) == self)
        return (other->m_fFlags958 & 1) != 0;

    const s32 myTeam = self->m_iTeam;
    const s32 otherTeam = other->methods->GetTeam(other);
    const u32 flags = other->m_fFlags958;
    if ((flags & 4) && IsEnemyTeam_14082D8A0(myTeam, otherTeam))
        return true;
    if ((flags & 2) && IsFriendlyTeam_Client(myTeam, otherTeam))
        return true;
    return (flags & 8) && static_cast<u32>(otherTeam) <= 1;
}
