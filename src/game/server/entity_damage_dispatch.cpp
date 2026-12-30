// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "tier0/platform.h"

namespace TakeDamageDispatch
{
struct DamageInfo
{
    byte pad00[0x36];
    u8 m_bForce;   // +0x36
    byte pad37[0x29];
    u32 m_iToken;  // +0x60
};

struct PhysicsObj
{
    void** vtbl;
};

struct BaseEntity
{
    void** vtbl;
    byte pad08[0x3b0];
    PhysicsObj* m_pPhys; // +0x3b8
    byte pad3C0[0xcc];
    s32 m_iHealth;       // +0x48c
    byte pad490[0x09];
    s8 m_lifeState;      // +0x499
    byte pad49A[0x0a];
    u8 m_bFlag4A4;       // +0x4a4
    byte pad4A5[0x03];
    u32 m_iState4A8;     // +0x4a8
};

extern "C" u32 g_iToken_14D4E9D44;

using DmgFn = s32 (*)(BaseEntity*, DamageInfo*);
using PhysFn = void (*)(PhysicsObj*, u32);
using KilledFn = void (*)(BaseEntity*, DamageInfo*);
using NotifyFn = void (*)(BaseEntity*);
} // namespace TakeDamageDispatch

// @decomp va=0x140cdb180 size=213 symbol=TakeDamage_Dispatch_140CDB180 status=cleaned name=shared_vfunc_cdb180 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 TakeDamage_Dispatch_140CDB180(TakeDamageDispatch::BaseEntity* self, TakeDamageDispatch::DamageInfo* info)
{
    using namespace TakeDamageDispatch;
    if (!info->m_bForce && info->m_iToken != g_iToken_14D4E9D44)
    {
        if (self->m_iState4A8 > 0 || !self->m_bFlag4A4)
            return 0;
    }

    void** methods = self->vtbl;
    switch (self->m_lifeState)
    {
    case 0:
        break;
    case 1:
        return reinterpret_cast<DmgFn>(methods[0xb08 / 8])(self, info);
    default:
        return reinterpret_cast<DmgFn>(methods[0xb10 / 8])(self, info);
    }
    s32 dealt = reinterpret_cast<DmgFn>(methods[0xb00 / 8])(self, info);
    if (self->m_iHealth <= 0)
    {
        if (self->m_pPhys)
            reinterpret_cast<PhysFn>(self->m_pPhys->vtbl[0x48 / 8])(self->m_pPhys, 0);
        reinterpret_cast<KilledFn>(self->vtbl[0x210 / 8])(self, info);
        reinterpret_cast<NotifyFn>(self->vtbl[0xb28 / 8])(self);
    }
    return dealt;
}
