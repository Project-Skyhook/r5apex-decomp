// C_CombatWeaponClone::vfunc_16 forwards event and optionally notifies owner player.
#include "tier0/platform.h"

namespace WeaponClone16Impl
{
struct CEntInfo
{
    void* m_pEntity;     // +0x00
    s32 m_nSerialNumber; // +0x08
    u8 m_pad0C[0x14];
};

struct C_BasePlayer
{
    u8 m_pad00[0x10];
    u8 m_BaseSub[0xED8]; // +0x10
    u8 m_bFlagEE8;       // +0xEE8
};

struct C_BaseEntityVtbl
{
    u8 m_pad00[0x550];
    C_BasePlayer* (*ToPlayer)(void* self);
};

struct C_BaseEntity
{
    C_BaseEntityVtbl* vtbl;
};

struct C_WeaponInner
{
    u8 m_pad00[0x1300];
    u32 m_hOwner; // +0x1300
};

struct C_CombatWeaponClone
{
    u8 m_pad00[0x1328];
    C_WeaponInner* m_pInner; // +0x1328
};

extern "C" CEntInfo g_EntInfo_141F33F58[];
extern "C" void Entity_DispatchEvent_1405EFEC0(void* self, void* arg1, s32 arg2, u32 flags, float arg4);

static DECOMP_FORCEINLINE C_BaseEntity* ResolveHandle(const u32& handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    CEntInfo* info = &g_EntInfo_141F33F58[handle & 0xFFFFu];
    if (info->m_nSerialNumber != static_cast<s32>(handle >> 16))
        return nullptr;
    return reinterpret_cast<C_BaseEntity*>(info->m_pEntity);
}
} // namespace WeaponClone16Impl

using namespace WeaponClone16Impl;

// @decomp va=0x14062d560 symbol=CombatWeaponClone_Vfunc16_14062D560 status=cleaned name=C_CombatWeaponClone::vfunc_16 subsys=client_entities
// @decomp-ltcg
extern "C" DECOMP_NOINLINE void CombatWeaponClone_Vfunc16_14062D560(
    C_CombatWeaponClone* self, void* arg1, s32 arg2, u32 flags, float arg4)
{
    C_BaseEntity* ownerEnt = ResolveHandle(self->m_pInner->m_hOwner);
    if (ownerEnt)
    {
        C_BasePlayer* player = ownerEnt->vtbl->ToPlayer(ownerEnt);
        if (player && !player->m_bFlagEE8)
            Entity_DispatchEvent_1405EFEC0(player->m_BaseSub, nullptr, -1, 0x40000u, 0.0f);
    }

    Entity_DispatchEvent_1405EFEC0(self, arg1, arg2, flags, arg4);
}
