// CanTargetEntity: rejects self, flagged, masked, dead/spectator, or friendly entities when selecting targets.
#include "tier0/platform.h"

namespace EntCA1440
{
struct BaseEntity
{
    void** vtbl;
    byte pad08[0x22c];
    u32 m_fEffects;   // +0x234
    byte pad238[0x261];
    u8 m_bFlag499;    // +0x499
    byte pad49A[0x11a];
    u8 m_spawnflags;  // +0x5b4
    byte pad5B5[0x533];
    u64 m_uMaskAE8;   // +0xae8
};

struct Filter
{
    byte pad00[0x08];
    BaseEntity* m_pOwner; // +0x08
};

extern "C" bool IsDead_140B5A030(BaseEntity* ent, bool flag);
extern "C" bool IsSpectator_140B55BB0(BaseEntity* ent);
extern "C" s32 CheckRelation_140CDB7F0(BaseEntity* owner, BaseEntity* target);

using BoolFn = bool (*)(BaseEntity*);
} // namespace EntCA1440

// @decomp va=0x140ca1440 symbol=CanTargetEntity_140CA1440 status=cleaned name=sub_140ca1440 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CanTargetEntity_140CA1440(EntCA1440::Filter* self, EntCA1440::BaseEntity* ent)
{
    using namespace EntCA1440;
    BaseEntity* owner = self->m_pOwner;
    if (ent == owner)
        return false;
    if (ent->m_bFlag499)
        return false;
    if (!(ent->m_uMaskAE8 & owner->m_uMaskAE8))
        return false;

    if (reinterpret_cast<BoolFn>(ent->vtbl[0x2e8 / 8])(ent))
    {
        if (ent->m_fEffects & 0x8000u)
            return false;
        BaseEntity* player = reinterpret_cast<BoolFn>(ent->vtbl[0x2e8 / 8])(ent) ? ent : nullptr;
        if (IsDead_140B5A030(player, true) || IsSpectator_140B55BB0(player))
            return false;
    }
    if (ent->m_spawnflags & 1)
        return false;
    BaseEntity* owner2 = self->m_pOwner;
    if (reinterpret_cast<BoolFn>(ent->vtbl[0x230 / 8])(ent) &&
        CheckRelation_140CDB7F0(owner2, ent) != 1)
    {
        return false;
    }
    return true;
}
