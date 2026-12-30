// @decomp-flags /volatile:iso
#include "game/server/entity_slot_handle.h"

namespace BreakableDamage
{
struct CBaseEntity
{
    void** vftable;
    u32 m_hEnt;
};

struct BreakableDmgInfo
{
    u8 pad00[0x2c];
    ServerHandles::SlotHandle m_hAttacker;            // +0x2c
};

struct BreakableEnt
{
    void** vftable;             // +0x00
    u8 pad08[0x49c];
    u8 m_bFlag4a4;              // +0x4a4
    u8 pad4a5[0x03];
    u32 m_nCount4a8;            // +0x4a8
    u8 pad4ac[0x66c];
    s32 m_nStateB18;            // +0xb18
    u32 m_hAttackerB1c;         // +0xb1c
};

extern "C" void BreakableNotify_140C380A0(BreakableDmgInfo* info, BreakableEnt* self);
using FnVoid = void (*)(BreakableEnt*);

// @decomp va=0x140d4bdc0 size=141 symbol=CBreakable_vfunc_62_140D4BDC0 status=cleaned name=CBreakable::vfunc_62 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBreakable_vfunc_62_140D4BDC0(BreakableEnt* self, BreakableDmgInfo* info)
{
    CBaseEntity* attacker = reinterpret_cast<CBaseEntity*>(info->m_hAttacker.Resolve<false>());
    if (self->m_nStateB18 != 7)
    {
        u32* pH = &self->m_hAttackerB1c;
        *pH = attacker ? attacker->m_hEnt : 0xffffffffu;
        reinterpret_cast<FnVoid>(self->vftable[0x8a0 / 8])(self);
    }
    if (self->m_nCount4a8 <= 0 && self->m_bFlag4a4 != 0)
        BreakableNotify_140C380A0(info, self);
}
}
