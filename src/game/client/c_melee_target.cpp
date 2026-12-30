#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct CMeleeEnt;

struct CEntInfo
{
    CMeleeEnt* m_pEntity;
    s32 m_nSerial;
    u32 pad0C;
    u8 pad10[0x10];
};

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;
};

struct CMeleeEnt
{
    u8 pad00[0x08];
    u32 m_hSelf;
    u8 pad0C[0x2c];
    s32 m_nFlag38;
    u8 pad3C[0x9ac];
    u64 m_nTeamMask;
    u8 pad9F0[0x228c];
    u8 m_bInMeleeAttack;
    u8 pad2C7D[0x07];
    u32 m_hHitEnt;
    float m_flHitTime;
    float m_flSpecialHitTime;
    u8 pad2C90[0x2c0];
    void* m_pMoveCtx;
};

extern "C"
{
    extern CEntInfo g_EntInfoTable_141F33F58[];
    extern CGlobalVarsBase* g_pGlobals_14171F448;
    void ScriptError_1408DDB70(const char* msg);
}

static FORCEINLINE CMeleeEnt* ResolveMeleeTarget(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    CEntInfo* info = &g_EntInfoTable_141F33F58[static_cast<u16>(h)];
    if (info->m_nSerial == static_cast<s32>(h >> 16))
        return info->m_pEntity;
    return nullptr;
}
}

// @decomp va=0x140868630 symbol=CPlayer_MeleeSetAttackHitEnt_868630 status=cleaned name=CPlayer::PlayerMelee_SetAttackHitEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void CPlayer_MeleeSetAttackHitEnt_868630(CMeleeEnt* self, CMeleeEnt* hitEnt)
{
    if (!self->m_pMoveCtx)
    {
        ScriptError_1408DDB70("Should only be called while running the player's move\n");
        return;
    }
    if (!self->m_bInMeleeAttack)
    {
        ScriptError_1408DDB70("CPlayer::PlayerMelee_SetAttackHitEntity: Called while not in a melee attack");
        return;
    }
    if (!hitEnt)
    {
        ScriptError_1408DDB70("null entity");
        return;
    }
    const u64 hitMask = hitEnt->m_nTeamMask;
    _ReadBarrier();
    if ((hitMask & self->m_nTeamMask) && ResolveMeleeTarget(self->m_hHitEnt) != hitEnt)
    {
        self->m_hHitEnt = hitEnt->m_hSelf;
        float cur = g_pGlobals_14171F448->m_flCurTime;
        self->m_flHitTime = cur;
        if (hitEnt->m_nFlag38)
            self->m_flSpecialHitTime = cur;
    }
}
