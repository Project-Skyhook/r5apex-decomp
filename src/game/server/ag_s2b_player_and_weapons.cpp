// Server player, team, weapon, and animation helpers: weapon removal by entity,
// stat clamping, team membership, client flags, touch checks, post-think sync,
// client stat replication, settings asset updates, and animation playback guards.
#include "tier0/platform.h"
#include <intrin.h>

namespace AgS2BPlayerWeapons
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
    u8 pad00[0x34];
    s32 m_nMaxClients; // +0x34
    u8 pad38[0x40];
    u8* m_pEdicts;     // +0x78
};

struct CNetworkVarBase
{
    virtual void NetworkStateChanged(void* var) = 0;
};

struct CBaseEntity
{
    void** vtbl;
};

struct CUtlVecPtr
{
    u8** m_pMemory;    // +0x00
    s64 m_nCap;        // +0x08
    u64 pad10;
    s32 m_nCount;      // +0x18
};

struct CRecordingFlag
{
    u8 pad00[0x18];
    u8 m_bActive;
};

extern "C" CEntInfo g_EntInfoList_14241F1A8[];
extern "C" CGlobalVarsBase* gpGlobals_14D4EC368;
extern "C" CRecordingFlag* g_pRecFlag_141724338;
extern "C" const char* g_statNames_14131B100[];

extern "C" void Warning_1408DDB70(const char* fmt, ...);
extern "C" s32 FindWeaponSlot_140B54740(CBaseEntity* player, CBaseEntity* weapon);
extern "C" const char* GetWeaponName_140B61E30(CBaseEntity* weapon);
extern "C" void TakeWeaponBySlot_140DC5C90(CBaseEntity* player, s32 a2, s32 slot, bool flag);
extern "C" void GrowPtrVec_1401EE690(CUtlVecPtr* vec, s32 grow);
extern "C" bool PlayerCheck_140CC9310(u8* player);
extern "C" void PlayerAction_140CFA4A0(u8* player, s32 mode, s32 arg);
extern "C" void PlayerPost_140CC8FC0(u8* player);
extern "C" s32 QueryPlayerScore_140C61620(s32 clientIdx);
extern "C" u8 QueryPlayerFlag_140C616D0(s32 clientIdx);
extern "C" bool SettingsChanged_140BE20E0(u8* self, s32 flag);
extern "C" void PlayFirstPersonAnimImpl_140DDB4C0(u8* player, const char* anim);
extern "C" void UpdatePlayerSlot_140DE21F0(u8* player);

static FORCEINLINE u8* ResolveHandle(u32 handle)
{
    if (handle != 0xffffffffu)
    {
        const u32 value = handle;
        if (g_EntInfoList_14241F1A8[static_cast<u16>(value)].m_SerialNumber == (value >> 16))
            return g_EntInfoList_14241F1A8[static_cast<u16>(value)].m_pEntity;
    }
    return nullptr;
}

static FORCEINLINE u8* GetPlayerByIndex(s32 idx)
{
    if (idx > 0 && idx <= gpGlobals_14D4EC368->m_nMaxClients && static_cast<s16>(idx) != -1)
    {
        u8* player = reinterpret_cast<u8**>(gpGlobals_14D4EC368->m_pEdicts + 0x3c040)[static_cast<s16>(idx)];
        if (player && *reinterpret_cast<s32*>(player + 0x6300) != 2)
            return player;
    }
    return nullptr;
}

static FORCEINLINE void NetworkStateChanged_0200(u8* ent)
{
    s16 edict = *reinterpret_cast<s16*>(ent + 0x58);
    if (edict != -1)
    {
        short* flags = reinterpret_cast<short*>(gpGlobals_14D4EC368->m_pEdicts + static_cast<s64>(edict) * 2 + 0x40);
        _InterlockedOr16(flags, 0x0200);
    }
}
} // namespace AgS2BPlayerWeapons

// @decomp va=0x140dc5ff0 symbol=CPlayer_TakeWeaponByEntA_140DC5FF0 status=cleaned name=CPlayer::vfunc_336 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_TakeWeaponByEntA_140DC5FF0(AgS2BPlayerWeapons::CBaseEntity* self, AgS2BPlayerWeapons::CBaseEntity* ent)
{
    using namespace AgS2BPlayerWeapons;
    CBaseEntity* weapon;
    if (!ent || !(weapon = reinterpret_cast<CBaseEntity* (*)(CBaseEntity*)>(ent->vtbl[0x250 / 8])(ent)))
    {
        Warning_1408DDB70("No weapon passed into TakeWeaponByEnt\n");
        return;
    }
    s32 slot = FindWeaponSlot_140B54740(self, weapon);
    if (slot < 0)
    {
        Warning_1408DDB70("This player is not holding weapon %s\n", GetWeaponName_140B61E30(weapon));
        return;
    }
    TakeWeaponBySlot_140DC5C90(self, 0, slot, false);
}

// @decomp va=0x140dc6080 symbol=CPlayer_TakeWeaponByEntB_140DC6080 status=cleaned name=CPlayer::vfunc_337 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_TakeWeaponByEntB_140DC6080(AgS2BPlayerWeapons::CBaseEntity* self, AgS2BPlayerWeapons::CBaseEntity* ent)
{
    using namespace AgS2BPlayerWeapons;
    CBaseEntity* weapon;
    if (!ent || !(weapon = reinterpret_cast<CBaseEntity* (*)(CBaseEntity*)>(ent->vtbl[0x250 / 8])(ent)))
    {
        Warning_1408DDB70("No weapon passed into TakeWeaponByEnt\n");
        return;
    }
    s32 slot = FindWeaponSlot_140B54740(self, weapon);
    if (slot < 0)
    {
        Warning_1408DDB70("This player is not holding weapon %s\n", GetWeaponName_140B61E30(weapon));
        return;
    }
    TakeWeaponBySlot_140DC5C90(self, 0, slot, true);
}

// @decomp va=0x140dd5200 symbol=SetPlayerStat_140DD5200 status=cleaned name=sub_140dd5200 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetPlayerStat_140DD5200(u8* player, s32 index, s32 value)
{
    using namespace AgS2BPlayerWeapons;
    if (index < 0)
    {
        Warning_1408DDB70("Stat index %i is invalid", index);
        return;
    }
    if (index < 12)
    {
        if (index >= 1 && index < 7)
        {
            if (value > 0x7ff)
                value = 0x7ff;
        }
        else if (index >= 7)
        {
            if (value > 0x7ffff)
                value = 0x7ffff;
        }
        *reinterpret_cast<s32*>(player + 0x6308 + static_cast<s64>(index) * 4) = value;
        return;
    }
    if (index < 14)
    {
        Warning_1408DDB70("Stat %i (%s) is read-only", index, g_statNames_14131B100[index]);
        return;
    }
    Warning_1408DDB70("Stat index %i is invalid", index);
}

// @decomp va=0x140e13aa0 symbol=CTeam_AddPlayer_140E13AA0 status=cleaned name=CTeam::vfunc_283 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CTeam_AddPlayer_140E13AA0(u8* self, u8* player)
{
    using namespace AgS2BPlayerWeapons;
    CUtlVecPtr* vec = reinterpret_cast<CUtlVecPtr*>(self + 0xb30);
    const s32 idx = vec->m_nCount;
    GrowPtrVec_1401EE690(vec, 1);
    vec->m_pMemory[idx] = player;
    NetworkStateChanged_0200(self);
    if (g_pRecFlag_141724338->m_bActive)
        ++*reinterpret_cast<s32*>(self + 0xc90);
}

// @decomp va=0x140d570a0 symbol=GetPlayerFlags4_140D570A0 status=cleaned name=CServerGameDLL::vfunc_39 subsys=server_and_world
extern "C" DECOMP_NOINLINE void GetPlayerFlags4_140D570A0(
    void* self,
    s16 edict,
    u8* out0,
    u8* out1,
    u8* out2,
    u8* out3)
{
    using namespace AgS2BPlayerWeapons;
    *out0 = 0;
    *out1 = 0;
    *out2 = 0;
    *out3 = 0;
    if (edict == -1)
        return;

    u8** edicts = reinterpret_cast<u8**>(gpGlobals_14D4EC368->m_pEdicts + 0x3c040);
    u8* player = edicts[edict];
    if (!player)
        return;

    void** vtbl = *reinterpret_cast<void***>(player);
    if (!reinterpret_cast<bool (*)(u8*)>(vtbl[0x2e8 / 8])(player))
        return;

    *out0 = player[0x612c];
    *out1 = player[0x612d];
    *out2 = player[0x612e];
    *out3 = player[0x612f];
}

// @decomp va=0x140dbfd30 symbol=CPlayer_OnTouchCheck_140DBFD30 status=cleaned name=CPlayer::vfunc_130 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_OnTouchCheck_140DBFD30(u8* self, u8* other)
{
    using namespace AgS2BPlayerWeapons;
    if (other == ResolveHandle(*reinterpret_cast<u32*>(self + 0x3c4)))
        return;
    if (other[0x308] != 7 || other[0x354] != 6 || (other[0x350] & 8) != 0)
        return;
    u8* obj = *reinterpret_cast<u8**>(other + 0x3b8);
    if (!obj)
        return;
    void** vtbl = *reinterpret_cast<void***>(obj);
    if (reinterpret_cast<bool (*)(u8*)>(vtbl[0x38 / 8])(obj))
        self[0x62f8] = 1;
}

// @decomp va=0x140dbf660 symbol=CPlayer_PostThinkSync_140DBF660 status=cleaned name=CPlayer::vfunc_294 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPlayer_PostThinkSync_140DBF660(u8* self)
{
    using namespace AgS2BPlayerWeapons;
    if (PlayerCheck_140CC9310(self))
        PlayerAction_140CFA4A0(self, 2, 0);
    if ((u8(*reinterpret_cast<u32*>(self + 0xdbc) >> 4) & 1) && !self[0x6d54])
    {
        if (self[0x6d44])
        {
            NetworkStateChanged_0200(self);
            self[0x6d44] = 0;
        }
        if (self[0x6d45])
        {
            NetworkStateChanged_0200(self);
            self[0x6d45] = 0;
        }
    }
    PlayerPost_140CC8FC0(self);
}

// @decomp va=0x140dd7970 symbol=UpdatePlayerClientStats_140DD7970 status=cleaned name=sub_140dd7970 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdatePlayerClientStats_140DD7970(u8* self)
{
    using namespace AgS2BPlayerWeapons;
    s32 score = QueryPlayerScore_140C61620(*reinterpret_cast<s16*>(self + 0x58) - 1);
    if (*reinterpret_cast<s32*>(self + 0x6354) != score)
    {
        NetworkStateChanged_0200(self);
        *reinterpret_cast<s32*>(self + 0x6354) = score;
    }
    u8 flag = QueryPlayerFlag_140C616D0(*reinterpret_cast<s16*>(self + 0x58) - 1);
    if (self[0x635c] != flag)
    {
        NetworkStateChanged_0200(self);
        self[0x635c] = flag;
    }
    s32 seq = (*reinterpret_cast<s32*>(self + 0x6358) + 1) % 256;
    if (*reinterpret_cast<s32*>(self + 0x6358) != seq)
    {
        NetworkStateChanged_0200(self);
        *reinterpret_cast<s32*>(self + 0x6358) = seq;
    }
}

// @decomp va=0x140dd6d40 symbol=ApplyPlayerSettingsAsset_140DD6D40 status=cleaned name=sub_140dd6d40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ApplyPlayerSettingsAsset_140DD6D40(u8* self, void* asset, void* sub)
{
    using namespace AgS2BPlayerWeapons;
    if (*reinterpret_cast<void**>(self + 0x5df0) != asset)
    {
        reinterpret_cast<CNetworkVarBase*>(self + 0x5de0)->NetworkStateChanged(self + 0x5df0);
        *reinterpret_cast<void**>(self + 0x5df0) = asset;
    }
    if (*reinterpret_cast<void**>(self + 0x5ef8) != sub)
    {
        NetworkStateChanged_0200(self);
        *reinterpret_cast<void**>(self + 0x5ef8) = sub;
    }
    if (SettingsChanged_140BE20E0(self, 0))
    {
        *reinterpret_cast<u64*>(self + 0x163c) = 0;
        *reinterpret_cast<u32*>(self + 0x1638) = 0;
    }
    *reinterpret_cast<u32*>(self + 0x1634) = *reinterpret_cast<u32*>(self + 0x48c);
}

// @decomp va=0x140ddb740 symbol=PlayFirstPersonAnimation_140DDB740 status=cleaned name=sub_140ddb740 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PlayFirstPersonAnimation_140DDB740(u8* player, const char* anim)
{
    using namespace AgS2BPlayerWeapons;
    if (!player || !reinterpret_cast<bool (*)(u8*)>((*reinterpret_cast<void***>(player))[0x2e8 / 8])(player))
    {
        Warning_1408DDB70("PlayFirstPersonAnimation(): Given entity is not a player\n");
        return;
    }
    if (!anim || !*anim)
    {
        Warning_1408DDB70("PlayFirstPersonAnimation(): No animation given\n");
        return;
    }
    PlayFirstPersonAnimImpl_140DDB4C0(player, anim);
}

// @decomp va=0x140de2590 symbol=UpdateAllPlayerSlots_140DE2590 status=cleaned name=sub_140de2590 subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateAllPlayerSlots_140DE2590()
{
    using namespace AgS2BPlayerWeapons;
    for (s32 i = 1; i <= gpGlobals_14D4EC368->m_nMaxClients; ++i)
    {
        u8* player = GetPlayerByIndex(i);
        if (player)
            UpdatePlayerSlot_140DE21F0(player);
    }
}
