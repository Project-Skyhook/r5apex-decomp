// Server entity and world management helpers: index lookup, origin/angle
// snapping and syncing, entity flag toggles, trigger ignore flags, physics
// disablement, sky camera spawn/restore, team/message/pushable/sound entities.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgS2CEntityAndWorld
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
extern "C" u8* g_pEngineServer_14D4EC388;
extern "C" u32 g_hActiveSkyCamera_141F071EC;
extern "C" const char g_EmptyStr_141324120[];

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" void CalcAbsPos_140D00790(u8* self);
extern "C" s32 Stricmp_140466D30(const char* a, const char* b);
extern "C" float FloorOrRound_141201848(float x);
extern "C" bool ParseEntityAndVec_140D05180(u8* vm, u8** outEnt, Vec3* outVec, s32 a4);
extern "C" void SetEFlags_140B59DB0(u8* self, u32 bits);
extern "C" u8* FindTeamEntity_140D37240(void* unused, u8* start, const void* name, s32 a4, u8* other, void* a6);
extern "C" bool TeamCanAcceptPlayer_140D69590(u8* self, u8* player);
extern "C" void UTIL_Remove_140E37010(u8* networkable);
extern "C" void SetNextThink_140B5CEC0(u8* self, float time, const char* ctx);
extern "C" void PhysSetFlags_140B72A90(u8* phys, u32 flags);
extern "C" void PostDisablePhys_140BCCB00(u8* self);
extern "C" void EnablePhys_140D6AD00(u8* self);
extern "C" void CBreakable_Spawn_140D4B3D0(u8* self);
extern "C" void SetSolidType_140B72690(u8* phys, s32 solid);
extern "C" void SetMoveType_140CFA4A0(u8* self, s32 moveType, s32 moveCollide);
extern "C" void SetModelName_140B61AB0(u8* self, const char* model);
extern "C" s32 SkyRestore_140CF99B0(u8* self, u8* restore);
extern "C" void ImportantSoundBaseSpawn_140CFAA40(u8* self);
extern "C" void RelinkEntity_140D649B0(u8* self);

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

FORCEINLINE void EdictAndFlag(u8* ent, s16 mask)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    short* flags = reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 2 + 0x40);
    _InterlockedAnd16(flags, mask);
}

FORCEINLINE void EdictOrFlag(u8* ent, s16 mask)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    short* flags = reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 2 + 0x40);
    _InterlockedOr16(flags, mask);
}
} // namespace AgS2CEntityAndWorld

// @decomp va=0x140c45af0 symbol=GetEntityByIndexChecked_140C45AF0 status=cleaned name=sub_140c45af0 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8* GetEntityByIndexChecked_140C45AF0(s32 idx)
{
    if (idx < 0)
    {
        AgS2CEntityAndWorld::Warning_1408DDB70("Index must be greater than or equal to 0.\n");
        return nullptr;
    }
    if (idx >= 0x10000)
    {
        AgS2CEntityAndWorld::Warning_1408DDB70("Index must be less than %i.\n", 0x10000);
        return nullptr;
    }
    AgS2CEntityAndWorld::CEntInfo* info = &AgS2CEntityAndWorld::g_EntInfoList_14241F1A8[idx];
    if (!info || !info->m_pEntity)
        return nullptr;
    return info->m_pEntity;
}

// @decomp va=0x140d043b0 symbol=SnapVectorToGrid_140D043B0 status=cleaned name=sub_140d043b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SnapVectorToGrid_140D043B0(u8* self, AgS2CEntityAndWorld::Vec3* v)
{
    float invScale, scale;
    if ((*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0x2e8))(self))
    {
        invScale = 0.125f;
        scale = 8.0f;
    }
    else
    {
        invScale = 0.03125f;
        scale = 32.0f;
    }
    v->x = static_cast<float>(static_cast<s32>(AgS2CEntityAndWorld::FloorOrRound_141201848(scale * v->x))) * invScale;
    v->y = static_cast<float>(static_cast<s32>(AgS2CEntityAndWorld::FloorOrRound_141201848(scale * v->y))) * invScale;
    v->z = static_cast<float>(static_cast<s32>(AgS2CEntityAndWorld::FloorOrRound_141201848(scale * v->z))) * invScale;
}

// @decomp va=0x140d04610 symbol=SetIgnoreTriggerFlags_140D04610 status=cleaned name=sub_140d04610 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetIgnoreTriggerFlags_140D04610(u8* self, u32 flags)
{
    if (flags != 0 && (flags & 7u) == 0)
    {
        const char* name = *reinterpret_cast<const char**>(self + 0x78);
        AgS2CEntityAndWorld::Warning_1408DDB70("Can't ignore triggers of type %i on ent %s\n", flags, name ? name : AgS2CEntityAndWorld::g_EmptyStr_141324120);
        return;
    }
    if (*reinterpret_cast<u32*>(self + 0x5a4) != flags)
    {
        AgS2CEntityAndWorld::NetworkStateChanged_0200(self);
        *reinterpret_cast<u32*>(self + 0x5a4) = flags;
    }
}

// @decomp va=0x140d05690 symbol=ScriptApplyVec_140D05690 status=cleaned name=sub_140d05690 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ScriptApplyVec_140D05690(u8* vm)
{
    if (*reinterpret_cast<s32*>(vm + 4) < 2)
        return;
    u8* ent;
    AgS2CEntityAndWorld::Vec3 v;
    if (AgS2CEntityAndWorld::ParseEntityAndVec_140D05180(vm, &ent, &v, 0))
    {
        auto fn = *reinterpret_cast<void (**)(u8*, AgS2CEntityAndWorld::Vec3*, s32, s32, bool, bool, bool, bool)>(*reinterpret_cast<u8**>(ent) + 0x438);
        fn(ent, &v, 0, 0, true, true, false, true);
    }
}

// @decomp va=0x140d05e90 symbol=SyncAbsAngles_140D05E90 status=cleaned name=sub_140d05e90 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SyncAbsAngles_140D05E90(u8* self, const void* a2)
{
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        AgS2CEntityAndWorld::CalcAbsPos_140D00790(self);
    AgS2CEntityAndWorld::Vec3 ang = *reinterpret_cast<AgS2CEntityAndWorld::Vec3*>(self + 0x45c);
    auto fn = *reinterpret_cast<void (**)(u8*, const void*, AgS2CEntityAndWorld::Vec3*, s32, bool, bool, bool, bool)>(*reinterpret_cast<u8**>(self) + 0x438);
    fn(self, a2, &ang, 0, true, false, false, true);
    AgS2CEntityAndWorld::SetEFlags_140B59DB0(self, 0x8000u);
}

// @decomp va=0x140d4d4c0 symbol=CPushable_Spawn_140D4D4C0 status=cleaned name=CPushable::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPushable_Spawn_140D4D4C0(u8* self)
{
    if (u8(*reinterpret_cast<u32*>(self + 0x5b4) >> 7) & 1)
    {
        AgS2CEntityAndWorld::CBreakable_Spawn_140D4B3D0(self);
        return;
    }
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0xc0))(self);
    AgS2CEntityAndWorld::SetSolidType_140B72690(self + 0x328, 6);
    AgS2CEntityAndWorld::SetMoveType_140CFA4A0(self, 8, 0);
    const char* mdl = *reinterpret_cast<const char**>(self + 0x68);
    AgS2CEntityAndWorld::SetModelName_140B61AB0(self, mdl ? mdl : AgS2CEntityAndWorld::g_EmptyStr_141324120);
    (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(self) + 0x568))(self, 0);
}

// @decomp va=0x140d69a10 symbol=CGamePlayerTeam_Use_140D69A10 status=cleaned name=CGamePlayerTeam::vfunc_128 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CGamePlayerTeam_Use_140D69A10(u8* self, u8* activator, u8* caller, s32 useType, s32 flags)
{
    (void)caller;
    (void)useType;
    if ((flags & 1) != 0 && AgS2CEntityAndWorld::TeamCanAcceptPlayer_140D69590(self, activator) && (*reinterpret_cast<u32*>(self + 0x5b4) & 1u) != 0)
        AgS2CEntityAndWorld::UTIL_Remove_140E37010(self + 0x40);
}

// @decomp va=0x140d69a60 symbol=CMessageEntity_Spawn_140D69A60 status=cleaned name=CMessageEntity::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CMessageEntity_Spawn_140D69A60(u8* self)
{
    AgS2CEntityAndWorld::SetNextThink_140B5CEC0(self, AgS2CEntityAndWorld::gpGlobals_14D4EC368->m_flCurTime + 0.1f, nullptr);
    u8 val = static_cast<u8>((*reinterpret_cast<u8*>(self + 0x5b4) & 1u) == 0);
    self[0xb20] = 0;
    self[0xb21] = 0;
    self[0xb22] = val;
}

// @decomp va=0x140d6ab80 symbol=DisablePhysicsToggle_140D6AB80 status=cleaned name=sub_140d6ab80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DisablePhysicsToggle_140D6AB80(u8* self)
{
    if (static_cast<u8>(~(*reinterpret_cast<u32*>(self + 0xc8) >> 5)) & 1)
    {
        if (*reinterpret_cast<s32*>(self + 0xb10) != 2)
        {
            u8* phys = self + 0x328;
            AgS2CEntityAndWorld::PhysSetFlags_140B72A90(phys, *reinterpret_cast<u32*>(phys + 0x28) | 4u);
        }
        AgS2CEntityAndWorld::SetEFlags_140B59DB0(self, 0x20u);
        u8* sub = *reinterpret_cast<u8**>(self + 0x3b8);
        if (sub)
        {
            (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(sub) + 0xb8))(sub);
            (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(sub) + 0x48))(sub, 0);
        }
        AgS2CEntityAndWorld::PostDisablePhys_140BCCB00(self);
        *reinterpret_cast<s32*>(self + 0xb14) = 1;
        return;
    }
    AgS2CEntityAndWorld::EnablePhys_140D6AD00(self);
}

// @decomp va=0x140d6ac70 symbol=DisablePhysicsIfEnabled_140D6AC70 status=cleaned name=sub_140d6ac70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DisablePhysicsIfEnabled_140D6AC70(u8* self)
{
    if (static_cast<u8>(~(*reinterpret_cast<u32*>(self + 0xc8) >> 5)) & 1)
    {
        if (*reinterpret_cast<s32*>(self + 0xb10) != 2)
        {
            u8* phys = self + 0x328;
            AgS2CEntityAndWorld::PhysSetFlags_140B72A90(phys, *reinterpret_cast<u32*>(phys + 0x28) | 4u);
        }
        AgS2CEntityAndWorld::SetEFlags_140B59DB0(self, 0x20u);
        u8* sub = *reinterpret_cast<u8**>(self + 0x3b8);
        if (sub)
        {
            (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(sub) + 0xb8))(sub);
            (*reinterpret_cast<void (**)(u8*, s32)>(*reinterpret_cast<u8**>(sub) + 0x48))(sub, 0);
        }
        AgS2CEntityAndWorld::PostDisablePhys_140BCCB00(self);
        *reinterpret_cast<s32*>(self + 0xb14) = 1;
    }
}

// @decomp va=0x140d6adf0 symbol=ClearEntityFlag20_140D6ADF0 status=cleaned name=sub_140d6adf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearEntityFlag20_140D6ADF0(u8* self)
{
    u32* pFlags = reinterpret_cast<u32*>(self + 0x234);
    u32 next = *pFlags & ~(1u << 20);
    if (*pFlags != next)
    {
        u8* ent = reinterpret_cast<u8*>(pFlags) - 0x234;
        auto fn = *reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(ent) + 0x6f8);
        fn(ent, pFlags);
        *pFlags = next;
    }
}

// @decomp va=0x140d6ae30 symbol=SetEntityFlag20_140D6AE30 status=cleaned name=sub_140d6ae30 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetEntityFlag20_140D6AE30(u8* self)
{
    u32* pFlags = reinterpret_cast<u32*>(self + 0x234);
    u32 next = *pFlags | (1u << 20);
    if (*pFlags != next)
    {
        u8* ent = reinterpret_cast<u8*>(pFlags) - 0x234;
        auto fn = *reinterpret_cast<void (**)(u8*, u32*)>(*reinterpret_cast<u8**>(ent) + 0x6f8);
        fn(ent, pFlags);
        *pFlags = next;
    }
}

// @decomp va=0x140d6b530 symbol=ShouldPushEntity_140D6B530 status=cleaned name=sub_140d6b530 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool ShouldPushEntity_140D6B530(void* unused, u8* ent, u32 flags)
{
    (void)unused;
    if (flags != 0)
    {
        if ((flags & 1u) != 0 && (*reinterpret_cast<bool (**)(u8*)>(*reinterpret_cast<u8**>(ent) + 0x2e8))(ent))
            return false;
        if ((flags & 2u) != 0 && *reinterpret_cast<s16*>(ent + 0x58) != 0 && (*reinterpret_cast<u32*>(ent + 0x234) & 0x2000u) != 0)
            return false;
        if ((flags & 4u) != 0)
        {
            const char* name = *reinterpret_cast<const char**>(ent + 0x78);
            if (AgS2CEntityAndWorld::Stricmp_140466D30(name ? name : AgS2CEntityAndWorld::g_EmptyStr_141324120, "func_pushable") == 0)
                return false;
        }
    }
    return true;
}

// @decomp va=0x140e06540 symbol=CSkyCamera_Spawn_140E06540 status=cleaned name=CSkyCamera::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CSkyCamera_Spawn_140E06540(u8* self)
{
    if (u8(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        AgS2CEntityAndWorld::CalcAbsPos_140D00790(self);
    s32 area = (*reinterpret_cast<s32 (**)(u8*, void*)>(*reinterpret_cast<u8**>(AgS2CEntityAndWorld::g_pEngineServer_14D4EC388) + 0x258))(
        AgS2CEntityAndWorld::g_pEngineServer_14D4EC388, self + 0x450);
    if (*reinterpret_cast<s32*>(self + 0xb1c) != area)
    {
        (*reinterpret_cast<void (**)(u8*, s32*)>(*reinterpret_cast<u8**>(self + 0xb10)))(self + 0xb10, reinterpret_cast<s32*>(self + 0xb1c));
        *reinterpret_cast<s32*>(self + 0xb1c) = area;
    }
    (*reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(self) + 0xc0))(self);
}

// @decomp va=0x140e06730 symbol=CSkyCamera_Restore_140E06730 status=cleaned name=CSkyCamera::vfunc_37 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CSkyCamera_Restore_140E06730(u8* self, u8* restore)
{
    s32 res = AgS2CEntityAndWorld::SkyRestore_140CF99B0(self, restore);
    bool isActive = false;
    auto startBlock = *reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(restore) + 0x28);
    startBlock(restore);
    auto readData = *reinterpret_cast<void (**)(u8*, bool*, s32, s32)>(*reinterpret_cast<u8**>(restore) + 0x80);
    readData(restore, &isActive, 1, 0);
    auto endBlock = *reinterpret_cast<void (**)(u8*)>(*reinterpret_cast<u8**>(restore) + 0x40);
    endBlock(restore);
    if (isActive)
    {
        if (self)
            AgS2CEntityAndWorld::g_hActiveSkyCamera_141F071EC = *reinterpret_cast<u32*>(self + 8);
        else
            AgS2CEntityAndWorld::g_hActiveSkyCamera_141F071EC = 0xffffffffu;
    }
    return res;
}

// @decomp va=0x140e067c0 symbol=GetTargetOriginA_140E067C0 status=cleaned name=sub_140e067c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* GetTargetOriginA_140E067C0(u8* self)
{
    if (*reinterpret_cast<s32*>(self + 0x14) < 0)
    {
        u8* ent = reinterpret_cast<AgS2CEntityAndWorld::CHandle*>(self)->Get();
        if (ent)
        {
            if (u8(*reinterpret_cast<u32*>(ent + 0x230) >> 11) & 1)
                AgS2CEntityAndWorld::CalcAbsPos_140D00790(ent);
            return ent + 0x450;
        }
    }
    return self + 0x18;
}

// @decomp va=0x140e06830 symbol=GetTargetOriginB_140E06830 status=cleaned name=sub_140e06830 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* GetTargetOriginB_140E06830(u8* self)
{
    if (*reinterpret_cast<s32*>(self + 0x14) == 8)
    {
        u8* ent = reinterpret_cast<AgS2CEntityAndWorld::CHandle*>(self)->Get();
        if (ent)
        {
            if (u8(*reinterpret_cast<u32*>(ent + 0x230) >> 11) & 1)
                AgS2CEntityAndWorld::CalcAbsPos_140D00790(ent);
            return ent + 0x450;
        }
    }
    return GetTargetOriginA_140E067C0(self);
}

// @decomp va=0x140e0af30 symbol=CImportantOnEntSound_Spawn_140E0AF30 status=cleaned name=CImportantOnEntSound::vfunc_21 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CImportantOnEntSound_Spawn_140E0AF30(u8* self)
{
    AgS2CEntityAndWorld::ImportantSoundBaseSpawn_140CFAA40(self);
    AgS2CEntityAndWorld::EdictAndFlag(self, ~0x10);
    AgS2CEntityAndWorld::RelinkEntity_140D649B0(self);
    AgS2CEntityAndWorld::EdictAndFlag(self, ~0x20);
    AgS2CEntityAndWorld::RelinkEntity_140D649B0(self);
    AgS2CEntityAndWorld::EdictOrFlag(self, 2);
}
