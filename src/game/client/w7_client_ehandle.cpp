// Client entity handle lookup and helper routines.
#include "tier0/platform.h"

namespace
{

struct CEntInfoW7
{
    void* m_pEntity;
    u32   m_SerialNumber;
    s32   m_Pad;
    void* m_pPrev;
    void* m_pNext;
};

struct CBaseHandleW7
{
    u32 m_Index;
};

extern CEntInfoW7 g_EntityListW7[];

inline void* ResolveHandle(u32 idx)
{
    if (idx != 0xffffffffu)
    {
        CEntInfoW7* info = &g_EntityListW7[static_cast<u16>(idx)];
        if (info->m_SerialNumber == (idx >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

inline void* ResolveHandleCheck(u32 idx)
{
    CEntInfoW7* info = &g_EntityListW7[static_cast<u16>(idx)];
    if (info->m_SerialNumber == (idx >> 16))
        return info->m_pEntity;
    return nullptr;
}

#define RESOLVE_DOUBLE(h, var) \
    (ResolveHandle(h) != nullptr) ? (var = ResolveHandleCheck(h), true) : false

struct CPredictionW7
{
    u8  pad0[0x8];
    s32 m_nNonWorldTimeEntityCount;
    u8  pad_c[0x4];
    u32 m_NonWorldTimeEntities[0x2b][2];
};

struct CBaseEntityRef
{
    void** vftable;
    u8  pad_8[0x30];
    s32 m_iEntIndex;
    u8  pad_3c[0x7c0];
    u8  m_bFlag7fc;
    u8  pad_7fd[0x231];
    u8  m_bFlagA2e;
    u8  pad_a2f[0x8cf];
    u32 m_hEntity1300;
    u32 m_hEntity1304;
    u8  pad_1308[0x798];
    float m_flVal1aa0;
    u8  pad_1aa4[0x440];
    float m_flMin1ee4;
    u8  pad_1ee8[0x4];
    float m_flMax1eec;
    u8  pad_1ef0[0x330];
    void* m_pData2220;
    u8  pad_2228[0x610];
    const char* m_pszName2838;
};

struct CEntityWith2c7c
{
    u8  pad0[0x1720];
    u32 m_hTarget1720;
    u8  pad_1724[0xb1c];
    float* m_pFloats2240;
    u8  pad_2248[0xa34];
    u8  m_bFlag2c7c;
    u8  pad_2c7d[0x7];
    u32 m_hEntity2c84;
    u8  pad_2c88[0x8];
    s32 m_nCount2c90;
};

struct CEntityWith2854
{
    u8  pad0[0x2854];
    u32 m_hChild2854;
};

struct CPlayerW7
{
    u8  pad0[0xa2e];
    u8  m_bFlagA2e;
    u8  pad_a2f[0xcc5];
    u32 m_hEntity16f4;
    u8  pad_16f8[0x1354];
    s32 m_nMode2a4c;
    u8  pad_2a50[0x6e8];
    u32 m_hOther3138;
};

struct CEntityPairHandle
{
    u8  pad0[0x2860];
    u32 m_hFirst;
    u8  pad_2864[0x8];
    u8  m_bFirst;
    u8  pad_286d[0x2b];
    u32 m_hSecond;
    u8  pad_289c[0xc];
    u8  m_bSecond;
};

struct CEntityWith2998
{
    u8  pad0[0x2998];
    u32 m_hTarget;
    u8  pad_299c[0xc];
    s32 m_nState;
};

struct CStatusEffectPluginW7
{
    u8  pad0[0x424];
    u32 m_hOwner;
};

struct CBaseViewModelW7
{
    u8  pad0[0x4c34];
    u32 m_hOwner;
};

struct CEntityWith124
{
    u8  pad0[0x124];
    u32 m_hTarget;
};

struct CEntityWith3140
{
    u8  pad0[0x2800];
    u8  m_bEnabled;
    u8  pad_2801[0x93f];
    u32 m_hOuter;
};

struct CAmbientGenericW7
{
    u8  pad0[0x38c];
    u8  m_bFlag38c;
    u8  pad_38d[0x3];
    s32 m_nValue390;
    u8  pad_394[0x694];
    u32 m_hSoundEnt;
};

struct CBoneFollowerW7
{
    u8  pad0[0x424];
    u32 m_hOwner;
};

struct CEntityWith2898
{
    u8  pad0[0x3e8];
    s32 m_nField3e8;
    u8  pad_3ec[0x24ac];
    u32 m_hTarget;
    u8  pad_289c[0x2c];
    s32 m_nCount28c8;
};

struct CEntityWith43c
{
    u8  pad0[0x43c];
    u32 m_hTarget;
    u8  pad_440[0x5f4];
    u32 m_nFlags;
};

struct CEntityWith1444
{
    u8  pad0[0x1444];
    s32 m_nMode;
    u8  pad_1448[0x50];
    u32 m_hMode4;
    u8  pad_149c[0x10];
    u32 m_hDefault;
};

struct CEntityWith1788
{
    u8  pad0[0x1788];
    u32 m_hTarget;
};

struct CPlayerListItemW7
{
    u8  pad0[0x6c4];
    u32 m_hPlayer;
    u8  pad_6c8[0x1];
    u8  m_bDisabled;
};

struct CEntityWithA08
{
    void** vftable;
    u8  pad_8[0xa00];
    u32 m_hSlots[8];
};

struct CWeaponArrayHolder
{
    u8  pad0[0x44];
    u32 m_hWeapons[3];
};

struct CHashMapW7
{
    u8  pad0[0x8];
    void* m_pBuckets;
};

extern void WarnInvalidHandle_W7(const char* fmt, ...);
extern void CleanupChild_W7(void* pChild);
extern void* GetActiveWeapon_W7(void* pPlayer);
extern s32 FindHashKey_W7(void* pMap, const void* pKey);
extern void* GetSubObj_W7(void* pEnt);
extern void NotifyStatusEffect_W7(void* pEnt);
extern void UpdateStatusEffect_W7(void* pEnt, bool bFlag, s32 nZero);
extern void PreUpdateVM_W7(void* pVM);
extern void* LookupByIndex_W7(s32 idx);
extern void PostUpdateBone_W7(void* pObj, s32 nArg);
extern void InitBoneFollower_W7(void* pObj);
extern void SetBoneOwner_W7(void* pObj, void* pOwner);
extern s32 GetState_W7(void* pObj, s32 arg);
extern float GetBlendFrac_W7(void* pEnt);
extern void PostThink_W7(void* pObj);
extern void MarkEntityDirty_W7(const u32* pHandle, s32 flags);
extern u8 GetRoleByte_W7(void* pPlayer);
extern const char* GetModeName_W7(void* pObj);
extern void OnListItemSelect_W7(s32 entIdxMinusOne);
extern void OnListItemDefault_W7();

extern u32 g_hLocalPlayerW7;
extern void* g_pTableW7;
extern const char g_szEmptyW7[];
extern u32 g_nGlobalOffW7;
extern s32 g_nModeFlagW7;
extern void** g_pUIManagerW7;

} // namespace

// @decomp va=0x14071b650 symbol=CPrediction_IsNonWorldTimeEntity status=cleaned name=CPrediction::IsNonWorldTimeEntity subsys=client_entities
extern "C" bool CPrediction_IsNonWorldTimeEntity(CPredictionW7* pThis, s32 entIndex)
{
    s64 count = pThis->m_nNonWorldTimeEntityCount;
    if (count > 0)
    {
        for (s64 i = 0; i < count; ++i)
        {
            CBaseEntityRef* ent = static_cast<CBaseEntityRef*>(ResolveHandle(pThis->m_NonWorldTimeEntities[i][0]));
            if (ent && ent->m_iEntIndex == entIndex)
                return true;
        }
    }
    return false;
}

// @decomp va=0x1408686f0 symbol=CEntity_GetTarget2c84 status=cleaned name=CEntity_GetTarget2c84 subsys=client_entities
extern "C" void* CEntity_GetTarget2c84(CEntityWith2c7c* pThis)
{
    if (!pThis->m_bFlag2c7c && pThis->m_nCount2c90 <= 0)
    {
        WarnInvalidHandle_W7("CPlayer::PlayerMelee_GetAttackHitEntity: Called while not in a melee attack");
        return nullptr;
    }
    return ResolveHandle(pThis->m_hEntity2c84);
}

// @decomp va=0x140681590 symbol=CEntity_ClearChild2854 status=cleaned name=CEntity_ClearChild2854 subsys=client_entities
extern "C" void CEntity_ClearChild2854(CEntityWith2854* pThis)
{
    if (ResolveHandle(pThis->m_hChild2854))
    {
        CleanupChild_W7(ResolveHandleCheck(pThis->m_hChild2854));
        pThis->m_hChild2854 = 0xffffffffu;
    }
}

// @decomp va=0x140869e40 symbol=CEntity_CheckTarget2998State status=cleaned name=CEntity_CheckTarget2998State subsys=client_entities
extern "C" bool CEntity_CheckTarget2998State(CEntityWith2998* pThis)
{
    void* ent = ResolveHandle(pThis->m_hTarget);
    if (ent && GetSubObj_W7(ent))
        return pThis->m_nState == 2;
    return false;
}

// @decomp va=0x140627640 symbol=CBaseViewModel_DispatchOwner328 status=cleaned name=C_BaseViewModel::vfunc_101 subsys=client_entities
extern "C" void CBaseViewModel_DispatchOwner328(CBaseViewModelW7* pThis)
{
    PreUpdateVM_W7(pThis);
    if (ResolveHandle(pThis->m_hOwner))
    {
        void* owner = ResolveHandleCheck(pThis->m_hOwner);
        void** vt = *reinterpret_cast<void***>(owner);
        reinterpret_cast<void(*)(void*)>(vt[0x328 / 8])(owner);
    }
}

// @decomp va=0x1405e2c30 symbol=CAmbientGeneric_GetSoundParam status=cleaned name=C_AmbientGeneric::vfunc_69 subsys=client_entities
extern "C" bool CAmbientGeneric_GetSoundParam(CAmbientGenericW7* pThis, s32* pOut)
{
    *pOut = pThis->m_nValue390;
    if (pThis->m_bFlag38c)
        return true;
    if (ResolveHandle(pThis->m_hSoundEnt))
    {
        void* ent = ResolveHandleCheck(pThis->m_hSoundEnt);
        void** vt = *reinterpret_cast<void***>(ent);
        return reinterpret_cast<bool(*)(void*, s32*)>(vt[0x228 / 8])(ent, pOut);
    }
    *pOut = 0;
    return false;
}

// @decomp va=0x140868820 symbol=CEntity_GetTargetFloat1aa0 status=cleaned name=CEntity_GetTargetFloat1aa0 subsys=client_entities
extern "C" float CEntity_GetTargetFloat1aa0(CEntityWith2c7c* pThis)
{
    if (pThis->m_bFlag2c7c && ResolveHandle(pThis->m_hTarget1720))
    {
        CBaseEntityRef* ent = static_cast<CBaseEntityRef*>(ResolveHandleCheck(pThis->m_hTarget1720));
        return ent->m_flVal1aa0;
    }
    return *reinterpret_cast<float*>(reinterpret_cast<u8*>(pThis->m_pFloats2240) + static_cast<u64>(g_nGlobalOffW7));
}

// @decomp va=0x140932b00 symbol=PlayerListItem_UpdateAvatar status=cleaned name=PlayerListItem::vfunc_295 subsys=hud_and_rui
extern "C" void PlayerListItem_UpdateAvatar(CPlayerListItemW7* pThis)
{
    if (pThis->m_bDisabled)
        return;
    CBaseEntityRef* ent = static_cast<CBaseEntityRef*>(ResolveHandle(pThis->m_hPlayer));
    if (!ent)
        return;
    CBaseEntityRef* sub = reinterpret_cast<CBaseEntityRef*(*)(CBaseEntityRef*)>(ent->vftable[0x550 / 8])(ent);
    if (!sub)
        return;
    void** ui = g_pUIManagerW7;
    reinterpret_cast<void(*)(void**, void*)>((*reinterpret_cast<void***>(ui))[0x5e8 / 8])(ui, sub->m_pData2220);
}

