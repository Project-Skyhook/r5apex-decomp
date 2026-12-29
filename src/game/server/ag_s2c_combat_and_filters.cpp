// Server trace filters, combat character and NPC helpers, helicopter think
// routines, vehicle eye position, studio header refresh, movie display
// precaching, and sub-object allocation helpers.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgS2CCombatAndFilters
{
struct CEntInfo
{
    u8* m_pEntity;      // +0x00
    u32 m_SerialNumber; // +0x08
    u8 reserved[0x24];
};
static_assert(sizeof(CEntInfo) == 0x30, "CEntInfo stride");

struct CGlobalVarsBase
{
    u8 pad00[0x10];
    float m_flCurTime;  // +0x10
    u8 pad14[0x64];
    u8* m_pEdicts;      // +0x78
};

struct Vec3
{
    float x, y, z;
};

struct CHandle
{
    u32 m_Index;

    FORCEINLINE u8* Get() const;
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" u8* g_pMovieScreenTable_14D4ECC10;
extern "C" u8* g_pMovieTable_14D4ECAF8;
extern "C" u8 g_bIsClient_14D4E6F1B;
extern "C" u8* g_pHostState_14231B898;
extern "C" u8* g_pNPCTypeTable_165E4B850;
extern "C" u8* g_pModelInfo_14D4EC360;
extern "C" u8* g_pDebugOverlay_14D4ECC50;
extern "C" u8* g_pMemAlloc_14D40B538;
extern "C" const char g_EmptyStr_141324120[];

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void CalcAbsPos_140D00790(u8* self);
extern "C" bool ShouldHitBase_140C41160(u8* ent, s32 mask);
extern "C" bool IsChildOf_140C410E0(u8* ent, u8* other);
extern "C" bool ShouldHitGroup_140C41260(u8* ent, u8* skip, s32 mask, s32 group);
extern "C" Vec3* BaseGetEyePos_140B59A00(u8* self, Vec3* out);
extern "C" void ReleaseStudioHdr_140B468C0(u8* self);
extern "C" void DestroyStudioHdr_1405EBE90(u8* hdr);
extern "C" void LockStudioHdr_140B4F170(u8* self);
extern "C" void WeaponEvent_140FFCD40(u8* target, s32 id, float arg);
extern "C" void CombatCharThink_140CC8F20(u8* self);
extern "C" void CombatCharCleanup_140CC8FC0(u8* self);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void SetAbsVelocity_140D026B0(u8* self, const Vec3* vel);
extern "C" void BaseHeliThink_140E9EE40(u8* self);
extern "C" u8* CreateGlobalMemAlloc_140462930();
extern "C" void MemSet_14119FFD0(void* dst, s32 val, size_t n);
extern "C" u8* ConstructSubObj_140F0D520(u8* mem, u8* owner);
extern "C" void GoliathPost_140E99090(u8* self, bool on);
extern "C" void SetModelName_140B61AB0(u8* self, const char* model);
extern "C" void CAI_Combatant_Spawn_140EF3030(u8* self);

FORCEINLINE u8* CHandle::Get() const
{
    if (m_Index != 0xffffffffu)
    {
        const u32 idx = m_Index;
        CEntInfo* info = &g_EntInfoList_14241F1A8[static_cast<u16>(idx)];
        if (info->m_SerialNumber == (idx >> 16) && info->m_pEntity != nullptr)
            return info->m_pEntity;
    }
    return nullptr;
}

FORCEINLINE void NetworkStateChanged_0200(u8* ent)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    if (edict != -1)
    {
        short* flags = reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 2 + 0x40);
        _InterlockedOr16(flags, 0x0200);
    }
}
} // namespace AgS2CCombatAndFilters

// @decomp va=0x140c412d0 symbol=BaseTraceShouldHit_140C412D0 status=cleaned name=sub_140c412d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool BaseTraceShouldHit_140C412D0(u8* ent, u8* skip, u8* owner, s32 mask, s32 group)
{
    if (!AgS2CCombatAndFilters::ShouldHitBase_140C41160(ent, mask))
        return false;
    if (owner && (*reinterpret_cast<u64*>(ent + 0xae8) & *reinterpret_cast<u64*>(owner + 0xae8)) == 0)
        return false;
    if (skip && AgS2CCombatAndFilters::IsChildOf_140C410E0(ent, skip))
        return false;
    return AgS2CCombatAndFilters::ShouldHitGroup_140C41260(ent, owner, mask, group);
}

// @decomp va=0x140c41400 symbol=CTraceFilterOnlyNPCsAndPlayer_ShouldHitEntity_140C41400 status=cleaned name=CTraceFilterOnlyNPCsAndPlayer::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterOnlyNPCsAndPlayer_ShouldHitEntity_140C41400(u8* self, u8* ent, s32 mask)
{
    if (!ent)
        return false;
    if (!(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x230))(ent) &&
        !(*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
        return false;
    return BaseTraceShouldHit_140C412D0(ent, *reinterpret_cast<u8**>(self + 0x10), *reinterpret_cast<u8**>(self + 0x18), mask, *reinterpret_cast<s32*>(self + 0x20));
}

// @decomp va=0x140c41480 symbol=CTraceFilterNoCombatCharacters_ShouldHitEntity_140C41480 status=cleaned name=CTraceFilterNoCombatCharacters::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CTraceFilterNoCombatCharacters_ShouldHitEntity_140C41480(u8* self, u8* ent, s32 mask)
{
    if (BaseTraceShouldHit_140C412D0(ent, *reinterpret_cast<u8**>(self + 0x10), *reinterpret_cast<u8**>(self + 0x18), mask, *reinterpret_cast<s32*>(self + 0x20)) &&
        ent &&
        (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x240))(ent) == nullptr &&
        (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x250))(ent) == nullptr)
    {
        if (!self[0x28] || (static_cast<u8>(~(*reinterpret_cast<u32*>(ent + 0x230) >> 25)) & 1) != 0)
            return true;
    }
    return false;
}

// @decomp va=0x140c44ae0 symbol=CPlayerVehicle_GetEyePos_140C44AE0 status=cleaned name=CPlayerVehicle::vfunc_149 subsys=server_and_world
extern "C" DECOMP_NOINLINE AgS2CCombatAndFilters::Vec3* CPlayerVehicle_GetEyePos_140C44AE0(u8* self, AgS2CCombatAndFilters::Vec3* out)
{
    if (*reinterpret_cast<s32*>(self + 0x1214) == 2)
    {
        if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
            AgS2CCombatAndFilters::CalcAbsPos_140D00790(self);
        AgS2CCombatAndFilters::Vec3 pos = *reinterpret_cast<AgS2CCombatAndFilters::Vec3*>(self + 0x450);
        pos.z += 13.0f;
        *out = pos;
        return out;
    }
    AgS2CCombatAndFilters::BaseGetEyePos_140B59A00(self, out);
    return out;
}

// @decomp va=0x140cc9710 symbol=RefreshStudioHdr_140CC9710 status=cleaned name=shared_vfunc_cc9710 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RefreshStudioHdr_140CC9710(u8* self)
{
    if (self[0xdc0] != 0)
        AgS2CCombatAndFilters::ReleaseStudioHdr_140B468C0(self);
    u8* hdr = *reinterpret_cast<u8**>(self + 0xfd8);
    if (hdr)
    {
        AgS2CCombatAndFilters::DestroyStudioHdr_1405EBE90(hdr);
        *reinterpret_cast<u8**>(self + 0xfd8) = nullptr;
    }
    if ((*reinterpret_cast<u8* (**)(u8*, s32)>(*reinterpret_cast<u8**>(AgS2CCombatAndFilters::g_pModelInfo_14D4EC360) + 8))(
            AgS2CCombatAndFilters::g_pModelInfo_14D4EC360, *reinterpret_cast<s16*>(self + 0xde)))
        AgS2CCombatAndFilters::LockStudioHdr_140B4F170(self);
    hdr = *reinterpret_cast<u8**>(self + 0xfd8);
    if (hdr && *reinterpret_cast<u8**>(hdr + 8) != nullptr)
        (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x948))(self);
}

// @decomp va=0x140cdb6d0 symbol=CBaseCombatCharacter_TakeDamageShield_140CDB6D0 status=cleaned name=CBaseCombatCharacter::vfunc_354 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CBaseCombatCharacter_TakeDamageShield_140CDB6D0(u8* self, u8* dmgInfo)
{
    if (*reinterpret_cast<u32*>(self + 0x4a8) <= 0u && self[0x4a4] == 1)
        return 1;
    s32 dmg = static_cast<s32>(*reinterpret_cast<float*>(dmgInfo + 0x38));
    s32* pHealth = reinterpret_cast<s32*>(self + 0x48c);
    s32 next = *pHealth - dmg;
    if (*pHealth != next)
    {
        u8* ent = reinterpret_cast<u8*>(pHealth) - 0x48c;
        (*reinterpret_cast<void (**)(u8*, s32*)>(*reinterpret_cast<u8**>(ent) + 0x7b8))(ent, pHealth);
        *pHealth = next;
    }
    if (*pHealth < 0)
    {
        u8* ent = reinterpret_cast<u8*>(pHealth) - 0x48c;
        (*reinterpret_cast<void (**)(u8*, s32*)>(*reinterpret_cast<u8**>(ent) + 0x7b8))(ent, pHealth);
        *pHealth = 0;
    }
    return 1;
}

// @decomp va=0x140cdf510 symbol=CBaseCombatCharacter_Update_140CDF510 status=cleaned name=CBaseCombatCharacter::vfunc_294 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseCombatCharacter_Update_140CDF510(u8* self)
{
    u8* obj = (*reinterpret_cast<u8* (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0xa58))(self);
    u8* target = reinterpret_cast<AgS2CCombatAndFilters::CHandle*>(obj + 0x44)->Get();
    if (target)
        AgS2CCombatAndFilters::WeaponEvent_140FFCD40(target, 0x1d4, 0.0f);
    if (*reinterpret_cast<void (**)(u8*)>(self + 0x38) == AgS2CCombatAndFilters::CombatCharThink_140CC8F20)
    {
        *reinterpret_cast<void (**)(u8*)>(self + 0x38) = nullptr;
        AgS2CCombatAndFilters::SetNextThink_140B5CEC0(self, -1.0f, nullptr);
    }
    AgS2CCombatAndFilters::CombatCharCleanup_140CC8FC0(self);
}

// @decomp va=0x140d2f060 symbol=CBaseHelicopter_DecayThink_140D2F060 status=cleaned name=CBaseHelicopter::vfunc_489 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseHelicopter_DecayThink_140D2F060(u8* self)
{
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x8a8))(self);
    AgS2CCombatAndFilters::SetNextThink_140B5CEC0(self, AgS2CCombatAndFilters::gpGlobals_14D4EC368->m_flCurTime + 0.1f, nullptr);
    AgS2CCombatAndFilters::Vec3 vel;
    vel.x = *reinterpret_cast<float*>(self + 0x3e8) * 1.02f;
    vel.y = *reinterpret_cast<float*>(self + 0x3ec) * 1.02f;
    vel.z = *reinterpret_cast<float*>(self + 0x3f0) * 1.02f;
    AgS2CCombatAndFilters::SetAbsVelocity_140D026B0(self, &vel);
}

// @decomp va=0x140d2f0f0 symbol=CBaseHelicopter_DrawDebug_140D2F0F0 status=cleaned name=CBaseHelicopter::vfunc_34 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CBaseHelicopter_DrawDebug_140D2F0F0(u8* self)
{
    if (*reinterpret_cast<void**>(self + 0x38) != nullptr && (*reinterpret_cast<u32*>(self + 0x5e0) & 0x4000u) != 0)
    {
        if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
            AgS2CCombatAndFilters::CalcAbsPos_140D00790(self);
        if (AgS2CCombatAndFilters::g_pDebugOverlay_14D4ECC50)
        {
            (*reinterpret_cast<void (**)(u8*, void*, void*, s32, s32, s32, bool, float)>(*reinterpret_cast<u8**>(AgS2CCombatAndFilters::g_pDebugOverlay_14D4ECC50) + 0x28))(
                AgS2CCombatAndFilters::g_pDebugOverlay_14D4ECC50, self + 0x450, self + 0x6650, 0, 0, 0xff, true, 0.0f);
        }
    }
    AgS2CCombatAndFilters::BaseHeliThink_140E9EE40(self);
}

// @decomp va=0x140d540d0 symbol=CloneSubObj_140D540D0 status=cleaned name=shared_vfunc_d540d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* CloneSubObj_140D540D0(u8* self)
{
    if (!AgS2CCombatAndFilters::g_pMemAlloc_14D40B538)
        AgS2CCombatAndFilters::g_pMemAlloc_14D40B538 = AgS2CCombatAndFilters::CreateGlobalMemAlloc_140462930();
    u8* mem = (*reinterpret_cast<u8* (**)(u8*, s32)>(*reinterpret_cast<u8**>(AgS2CCombatAndFilters::g_pMemAlloc_14D40B538) + 8))(
        AgS2CCombatAndFilters::g_pMemAlloc_14D40B538, 0x160);
    AgS2CCombatAndFilters::MemSet_14119FFD0(mem, 0, 0x160);
    u8* obj = mem ? AgS2CCombatAndFilters::ConstructSubObj_140F0D520(mem, self) : nullptr;
    obj[0xbc] = 0;
    return obj;
}

// @decomp va=0x140d6dea0 symbol=CMovieDisplay_Precache_140D6DEA0 status=cleaned name=CMovieDisplay::vfunc_24 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CMovieDisplay_Precache_140D6DEA0(u8* self)
{
    (*reinterpret_cast<void (**)(u8*, bool, const char*, s32, u64)>(*reinterpret_cast<u8**>(AgS2CCombatAndFilters::g_pMovieScreenTable_14D4ECC10) + 0x40))(
        AgS2CCombatAndFilters::g_pMovieScreenTable_14D4ECC10, true, "movie_display_screen", -1, 0);
    if (self[0xb17] != 0)
    {
        if (!AgS2CCombatAndFilters::g_bIsClient_14D4E6F1B && *reinterpret_cast<s32*>(AgS2CCombatAndFilters::g_pHostState_14231B898 + 0x6c) != 0)
            AgS2CCombatAndFilters::Warning_1408DDB70("Attempted to use \"%s\" which has not been precached", reinterpret_cast<const char*>(self + 0xbac));
        (*reinterpret_cast<void (**)(u8*, bool, const char*, s32, u64)>(*reinterpret_cast<u8**>(AgS2CCombatAndFilters::g_pMovieTable_14D4ECAF8) + 0x40))(
            AgS2CCombatAndFilters::g_pMovieTable_14D4ECAF8, true, reinterpret_cast<const char*>(self + 0xbac), -1, 0);
    }
}

// @decomp va=0x140d70f20 symbol=CNPC_Goliath_SetState_140D70F20 status=cleaned name=CNPC_Goliath::vfunc_448 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_Goliath_SetState_140D70F20(u8* self, bool on)
{
    if (on)
    {
        u8* p = *reinterpret_cast<u8**>(self + 0x5dd0);
        AgS2CCombatAndFilters::CGlobalVarsBase* gv = AgS2CCombatAndFilters::gpGlobals_14D4EC368;
        if (p && *reinterpret_cast<s32*>(p + 0x50) > 1)
        {
            s64 idx = *reinterpret_cast<s32*>(self + 0x5b40);
            struct NPCRow
            {
                u8 pad[0xbd4];
                float a;
                float b;
                u8 tail[0x1e10 - 0xbdc];
            };
            NPCRow* rows = reinterpret_cast<NPCRow*>(AgS2CCombatAndFilters::g_pNPCTypeTable_165E4B850);
            *reinterpret_cast<float*>(self + 0x5d14) = rows[idx].a + gv->m_flCurTime;
            rows = reinterpret_cast<NPCRow*>(AgS2CCombatAndFilters::g_pNPCTypeTable_165E4B850);
            *reinterpret_cast<float*>(self + 0x5d18) = rows[idx].b + gv->m_flCurTime;
        }
        *reinterpret_cast<float*>(self + 0x5d14) = gv->m_flCurTime + 2.5f;
    }
    AgS2CCombatAndFilters::GoliathPost_140E99090(self, on);
}

// @decomp va=0x140d72030 symbol=CNPC_SuperSpectre_Spawn_140D72030 status=cleaned name=CNPC_SuperSpectre::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CNPC_SuperSpectre_Spawn_140D72030(u8* self)
{
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0xc0))(self);
    const char* mdl = *reinterpret_cast<const char**>(self + 0x68);
    AgS2CCombatAndFilters::SetModelName_140B61AB0(self, mdl ? mdl : AgS2CCombatAndFilters::g_EmptyStr_141324120);
    *reinterpret_cast<u32*>(self + 0x5bf8) |= 0x5460u;
    if (*reinterpret_cast<s32*>(self + 0x3a4) != 0xb)
    {
        AgS2CCombatAndFilters::NetworkStateChanged_0200(self);
        *reinterpret_cast<s32*>(self + 0x3a4) = 0xb;
    }
    *reinterpret_cast<s32*>(self + 0x5f20) = 0xc;
    AgS2CCombatAndFilters::CAI_Combatant_Spawn_140EF3030(self);
}
