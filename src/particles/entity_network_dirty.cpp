// Networked entity field setters, quantization helpers, and dirty-flag mutators.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <math.h>

// --- particles_dirty_batch1 ---
namespace detail_particles_dirty_batch1
{
// Networked entity field setters and dirty-flag helpers.


typedef int8_t   s8;
typedef uint8_t  u8;
typedef int16_t  s16;
typedef uint16_t u16;
typedef int32_t  s32;
typedef uint32_t u32;
typedef int64_t  s64;
typedef uint64_t u64;
typedef float    f32;

struct CDirtyFlagTableDB1 {
    u8  pad00[0x40];
    s16 m_Flags[1];
};

struct CNetGlobalsDB1 {
    u8                  pad00[0x40];
    s32                 m_nTickCount;
    u8                  pad44[0x78 - 0x44];
    CDirtyFlagTableDB1* m_pDirtyTbl;
};

struct CNetBaseDB1 {
    u8  pad00[0x58];
    s16 m_nNetIndex;
};

struct CEntInfoDB1 {
    void* pEntity;
    s32   nSerial;
    s32   nPad0C;
    void* pPrev;
    void* pNext;
    u8    pad20[0x10];
}; // size 0x30

struct CEntityHandleDB1 {
    u32 m_Index;
    __forceinline bool IsValid() const { return m_Index != 0xFFFFFFFFu; }
    __forceinline void* Get() const;
};

extern "C" {
    extern CNetGlobalsDB1* g_pNetGlobalsDB1;
    extern CEntInfoDB1 g_EntityListDB1[];
    extern s32 g_nTableCountDB1;
    extern u8** g_ppTableEntriesDB1;
    extern const char g_pszWarnUnkDB1[];
    extern const char g_pszWarnIdxDB1[];
    extern const char g_pszWarnA1[];
    extern const char g_pszWarnA2[];
    extern const char g_pszWarnA3[];
    extern const char g_pszWarnB1[];
    extern const char g_pszWarnB2[];
    extern const char g_pszWarnB3[];
    extern const char g_pszWarnC1[];
    extern const char g_pszWarnD1[];
    extern const char* g_pszStateNamesDB1[];
    extern const char g_pszStateErr0[];
    extern const char g_pszStateErr1[];
    extern const char g_pszStateErr2[];
    extern const char g_pszStateErr3[];

    extern bool CheckFlagDB1(void* pObj);
    extern void ApplyVecXDB1(void* pObj, void* p0, void* p1, void* p2, f32 val);
    extern void ApplyVecYDB1(void* pObj, void* p0, void* p1, void* p2, f32 val);
    extern bool CheckStateDB1(void* pObj);
    extern void PreUpdateDB1(void* pObj);
    extern void PostUpdateDB1(void* pObj);
    extern void AfterFlagDB1(void* pObj);
    extern void PreDestroyDB1(void* pObj);
    extern void SetFlagSubDB1(void* pSub, s32 val);
    extern void UpdateChildDB1(void* pObj, s32 flag);
    extern void ClearSlotDB1(void* pSlot);
    extern void OnFieldDirtyDB1(void* pObj, s32 flag);
    extern void AfterHandleDB1(void* pObj);
    extern void CalcUpdateDB1(void* pObj);
    extern void PostCalcDB1(void* pObj);
    extern void OnTimerDB1(void* pObj);
    extern void MarkBitDB1(void* pSub, u32 bits);
    extern void SyncSub1DB1(void* pSub);
    extern void SyncSub2DB1(void* pSub);
    extern void CopySlotDataDB1(void* pSlot, void* pSrc);
    extern void SetBitFlagDB1(void* pObj, s32 bit);
}

__forceinline void* CEntityHandleDB1::Get() const {
    if (m_Index == 0xFFFFFFFFu) {
        return nullptr;
    }
    const CEntInfoDB1* pInfo = &g_EntityListDB1[m_Index & 0xFFFFu];
    if (pInfo->nSerial != static_cast<s32>(m_Index >> 16)) {
        return nullptr;
    }
    return pInfo->pEntity;
}

static __forceinline void MarkDirtyDB1(void* pObj, s16 bit = 0x200) {
    CNetBaseDB1* pBase = static_cast<CNetBaseDB1*>(pObj);
    if (pBase->m_nNetIndex != -1) {
        _InterlockedOr16(&g_pNetGlobalsDB1->m_pDirtyTbl->m_Flags[pBase->m_nNetIndex], bit);
    }
}

static __forceinline void MarkDirtyUncheckedDB1(void* pObj, s16 bit) {
    CNetBaseDB1* pBase = static_cast<CNetBaseDB1*>(pObj);
    _InterlockedOr16(&g_pNetGlobalsDB1->m_pDirtyTbl->m_Flags[pBase->m_nNetIndex], bit);
}





// @decomp va=0x140bf4450 symbol=EntDB1_SetFloat6F40 status=cleaned name=EntDB1_SetFloat6F40 subsys=particles
extern "C" void EntDB1_SetFloat6F40(u8* pObj, f32 val) {
    if (!CheckStateDB1(pObj)) {
        DevWarning_8ddb70(g_pszWarnA1);
        return;
    }
    f32* pField = reinterpret_cast<f32*>(pObj + 0x6F40);
    if (*pField != val) {
        MarkDirtyDB1(pObj);
        *pField = val;
    }
}

// @decomp va=0x140bf44d0 symbol=EntDB1_SetFloat6F44 status=cleaned name=EntDB1_SetFloat6F44 subsys=particles
extern "C" void EntDB1_SetFloat6F44(u8* pObj, f32 val) {
    if (!CheckStateDB1(pObj)) {
        DevWarning_8ddb70(g_pszWarnA2);
        return;
    }
    f32* pField = reinterpret_cast<f32*>(pObj + 0x6F44);
    if (*pField != val) {
        MarkDirtyDB1(pObj);
        *pField = val;
    }
}

// @decomp va=0x140bf4550 symbol=EntDB1_SetFloat6F48 status=cleaned name=EntDB1_SetFloat6F48 subsys=particles
extern "C" void EntDB1_SetFloat6F48(u8* pObj, f32 val) {
    if (!CheckStateDB1(pObj)) {
        DevWarning_8ddb70(g_pszWarnA3);
        return;
    }
    f32* pField = reinterpret_cast<f32*>(pObj + 0x6F48);
    if (*pField != val) {
        MarkDirtyDB1(pObj);
        *pField = val;
    }
}

// @decomp va=0x140b594a0 symbol=EntDB1_MarkDirty2 status=cleaned name=EntDB1_MarkDirty2 subsys=particles
extern "C" void EntDB1_MarkDirty2(u8* pObj) {
    PreUpdateDB1(pObj);
    MarkDirtyUncheckedDB1(pObj, 2);
}

// @decomp va=0x140b38d30 symbol=EntDB1_MarkDirty4AndPost status=cleaned name=EntDB1_MarkDirty4AndPost subsys=particles
extern "C" void EntDB1_MarkDirty4AndPost(u8* pObj) {
    PreUpdateDB1(pObj);
    MarkDirtyUncheckedDB1(pObj, 4);
    PostUpdateDB1(pObj);
}


// @decomp va=0x140b7e6a0 symbol=EntDB1_SetByte1374 status=cleaned name=EntDB1_SetByte1374 subsys=particles
extern "C" void EntDB1_SetByte1374(u8* pObj, u8 val) {
    if (pObj[0x1374] != val) {
        MarkDirtyDB1(pObj);
        pObj[0x1374] = val;
    }
    AfterFlagDB1(pObj);
}

// @decomp va=0x140b6cdc0 symbol=EntDB1_ClearSubAndDirty4 status=cleaned name=EntDB1_ClearSubAndDirty4 subsys=particles
extern "C" void EntDB1_ClearSubAndDirty4(u8* pObj) {
    PreDestroyDB1(pObj);
    SetFlagSubDB1(pObj + 0x328, 0);
    MarkDirtyUncheckedDB1(pObj, 4);
    PostUpdateDB1(pObj);
}



// @decomp va=0x140b59c70 symbol=EntDB1_SetBit11_D8 status=cleaned name=EntDB1_SetBit11_D8 subsys=particles
extern "C" void EntDB1_SetBit11_D8(u8* pObj, bool bSet) {
    u32* pFlags = reinterpret_cast<u32*>(pObj + 0xD8);
    u32 nOld = *pFlags;
    u32 nNew = bSet ? (nOld | 0x800u) : (nOld & ~0x800u);
    if (nOld != nNew) {
        MarkDirtyDB1(pObj);
        *pFlags = nNew;
    }
}


// @decomp va=0x140beef30 symbol=EntDB1_AdvanceRing8 status=cleaned name=EntDB1_AdvanceRing8 subsys=particles
extern "C" void EntDB1_AdvanceRing8(u8* pObj) {
    s32* pField = reinterpret_cast<s32*>(pObj + 0x6D40);
    s32 nOld = *pField;
    s32 nNew = (nOld + 1) % 8;
    if (nOld != nNew) {
        MarkDirtyDB1(pObj);
        *pField = nNew;
    }
}


// @decomp va=0x140b4ddc0 symbol=EntDB1_SetFloatFF4 status=cleaned name=EntDB1_SetFloatFF4 subsys=particles
extern "C" void EntDB1_SetFloatFF4(u8* pObj, f32 val) {
    f32* pField = reinterpret_cast<f32*>(pObj + 0xFF4);
    if (*pField != val) {
        MarkDirtyDB1(pObj);
        *pField = val;
    }
    CalcUpdateDB1(pObj);
    PostCalcDB1(pObj);
}

// @decomp va=0x140bbef90 symbol=EntDB1_ResetSubAndSync status=cleaned name=EntDB1_ResetSubAndSync subsys=particles
extern "C" void EntDB1_ResetSubAndSync(u8* pObj) {
    PreDestroyDB1(pObj);
    MarkDirtyUncheckedDB1(pObj, 4);
    PostUpdateDB1(pObj);
    u8* pSub = pObj + 0x328;
    MarkBitDB1(pSub, *reinterpret_cast<u32*>(pSub + 0x28) | 0x4000u);
    SyncSub1DB1(pSub);
    SyncSub2DB1(pSub);
}

// @decomp va=0x140b59180 symbol=EntDB1_SetFloat15EC status=cleaned name=EntDB1_SetFloat15EC subsys=particles
extern "C" void EntDB1_SetFloat15EC(u8* pObj, f32 val) {
    if (val < 0.0f) {
        DevWarning_8ddb70(g_pszWarnC1, static_cast<double>(val));
        return;
    }
    f32* pField = reinterpret_cast<f32*>(pObj + 0x15EC);
    if (*pField != val) {
        MarkDirtyDB1(pObj);
        *pField = val;
    }
}

// @decomp va=0x140bf4380 symbol=EntDB1_SetByte6F38 status=cleaned name=EntDB1_SetByte6F38 subsys=particles
extern "C" void EntDB1_SetByte6F38(u8* pObj) {
    if (!CheckStateDB1(pObj)) {
        DevWarning_8ddb70(g_pszWarnB1);
        return;
    }
    if (pObj[0x6F38] != 1) {
        MarkDirtyDB1(pObj);
        pObj[0x6F38] = 1;
    }
}



// @decomp va=0x140bb5200 symbol=TableDB1_SetC64 status=cleaned name=TableDB1_SetC64 subsys=particles
extern "C" void TableDB1_SetC64(s32 nIdx, s32 val) {
    if (nIdx < 0 || nIdx >= g_nTableCountDB1) {
        DevWarning_8ddb70(g_pszWarnIdxDB1, nIdx);
        return;
    }
    u8* pEnt = g_ppTableEntriesDB1[nIdx];
    s32* pField = reinterpret_cast<s32*>(pEnt + 0xC64);
    if (*pField != val) {
        MarkDirtyDB1(pEnt);
        *pField = val;
    }
}

// @decomp va=0x140bb5270 symbol=TableDB1_SetC68 status=cleaned name=TableDB1_SetC68 subsys=particles
extern "C" void TableDB1_SetC68(s32 nIdx, s32 val) {
    if (nIdx < 0 || nIdx >= g_nTableCountDB1) {
        DevWarning_8ddb70(g_pszWarnIdxDB1, nIdx);
        return;
    }
    u8* pEnt = g_ppTableEntriesDB1[nIdx];
    s32* pField = reinterpret_cast<s32*>(pEnt + 0xC68);
    if (*pField != val) {
        MarkDirtyDB1(pEnt);
        *pField = val;
    }
}


struct SlotRefDB1 {
    u8  pad00[0x08];
    s32 m_nIdx;
    u8  pad0C[0x28 - 0x0C];
    u8* m_pOwner;
};



// @decomp va=0x140b55ec0 symbol=EntDB1_State0To2 status=cleaned name=EntDB1_State0To2 subsys=particles
extern "C" bool EntDB1_State0To2(u8* pObj) {
    s32* pState = reinterpret_cast<s32*>(pObj + 0x17FC);
    s32 nState = *pState;
    if (nState != 0) {
        DevWarning_8ddb70(g_pszStateErr0, g_pszStateNamesDB1[nState]);
        return false;
    }
    MarkDirtyDB1(pObj);
    *pState = 2;
    return true;
}

// @decomp va=0x140b55f30 symbol=EntDB1_State0To3 status=cleaned name=EntDB1_State0To3 subsys=particles
extern "C" bool EntDB1_State0To3(u8* pObj) {
    s32* pState = reinterpret_cast<s32*>(pObj + 0x17FC);
    s32 nState = *pState;
    if (nState != 0) {
        DevWarning_8ddb70(g_pszStateErr1, g_pszStateNamesDB1[nState]);
        return false;
    }
    MarkDirtyDB1(pObj);
    *pState = 3;
    return true;
}

// @decomp va=0x140b55fa0 symbol=EntDB1_State2To0 status=cleaned name=EntDB1_State2To0 subsys=particles
extern "C" bool EntDB1_State2To0(u8* pObj) {
    s32* pState = reinterpret_cast<s32*>(pObj + 0x17FC);
    s32 nState = *pState;
    if (nState != 2) {
        DevWarning_8ddb70(g_pszStateErr2, g_pszStateNamesDB1[nState]);
        return false;
    }
    MarkDirtyDB1(pObj);
    *pState = 0;
    return true;
}

// @decomp va=0x140b56010 symbol=EntDB1_State3To0 status=cleaned name=EntDB1_State3To0 subsys=particles
extern "C" bool EntDB1_State3To0(u8* pObj) {
    s32* pState = reinterpret_cast<s32*>(pObj + 0x17FC);
    s32 nState = *pState;
    if (nState != 3) {
        DevWarning_8ddb70(g_pszStateErr3, g_pszStateNamesDB1[nState]);
        return false;
    }
    MarkDirtyDB1(pObj);
    *pState = 0;
    return true;
}

extern "C" void SlotDB1_SetFloat1498(SlotRefDB1* pSlot, f32 val);
extern "C" void SlotDB1_SetFloat1504(SlotRefDB1* pSlot, f32 val);
extern "C" void SlotDB1_SetFloat1528(SlotRefDB1* pSlot, f32 val);

// @decomp va=0x140b43ad0 symbol=EntDB1_ForwardFloat1498 status=cleaned name=EntDB1_ForwardFloat1498 subsys=particles
extern "C" void EntDB1_ForwardFloat1498(u8* pObj, s32 nIdx, f32 val) {
    s32 nSafe = (nIdx != -1) ? nIdx : 0;
    s64 nOff = static_cast<s64>(nSafe) * 0x30;
    s32 nSub = *reinterpret_cast<s32*>(pObj + nOff + 0x1200);
    u8* pOwner = *reinterpret_cast<u8**>(pObj + nOff + 0x1220);
    if (*reinterpret_cast<f32*>(pOwner + static_cast<s64>(nSub) * 4 + 0x1498) != val) {
        MarkDirtyDB1(pObj);
        SlotDB1_SetFloat1498(reinterpret_cast<SlotRefDB1*>(pObj + 0x11F8 + nOff), val);
    }
}

// @decomp va=0x140b43dc0 symbol=EntDB1_ForwardFloat1504 status=cleaned name=EntDB1_ForwardFloat1504 subsys=particles
extern "C" void EntDB1_ForwardFloat1504(u8* pObj, s32 nIdx, f32 val) {
    s32 nSafe = (nIdx != -1) ? nIdx : 0;
    s64 nOff = static_cast<s64>(nSafe) * 0x30;
    s32 nSub = *reinterpret_cast<s32*>(pObj + nOff + 0x1200);
    u8* pOwner = *reinterpret_cast<u8**>(pObj + nOff + 0x1220);
    if (*reinterpret_cast<f32*>(pOwner + static_cast<s64>(nSub) * 4 + 0x1504) != val) {
        MarkDirtyDB1(pObj);
        SlotDB1_SetFloat1504(reinterpret_cast<SlotRefDB1*>(pObj + 0x11F8 + nOff), val);
    }
}

// @decomp va=0x140b43e30 symbol=EntDB1_ForwardFloat1528 status=cleaned name=EntDB1_ForwardFloat1528 subsys=particles
extern "C" void EntDB1_ForwardFloat1528(u8* pObj, s32 nIdx, f32 val) {
    s32 nSafe = (nIdx != -1) ? nIdx : 0;
    s64 nOff = static_cast<s64>(nSafe) * 0x30;
    s32 nSub = *reinterpret_cast<s32*>(pObj + nOff + 0x1200);
    u8* pOwner = *reinterpret_cast<u8**>(pObj + nOff + 0x1220);
    if (*reinterpret_cast<f32*>(pOwner + static_cast<s64>(nSub) * 4 + 0x1528) != val) {
        MarkDirtyDB1(pObj);
        SlotDB1_SetFloat1528(reinterpret_cast<SlotRefDB1*>(pObj + 0x11F8 + nOff), val);
    }
}

// @decomp va=0x140bf43e0 symbol=EntDB1_SetByte6F39 status=cleaned name=EntDB1_SetByte6F39 subsys=particles
extern "C" void EntDB1_SetByte6F39(u8* pObj, u8 val) {
    if (!CheckStateDB1(pObj)) {
        DevWarning_8ddb70(g_pszWarnB2);
        return;
    }
    if (pObj[0x6F39] != val) {
        MarkDirtyDB1(pObj);
        pObj[0x6F39] = val;
    }
}

// @decomp va=0x140b5f030 symbol=EntDB1_SetAC8AndACC status=cleaned name=EntDB1_SetAC8AndACC subsys=particles
extern "C" void EntDB1_SetAC8AndACC(u8* pObj, f32 val) {
    if (pObj[0xAC8] != 1) {
        MarkDirtyDB1(pObj);
        pObj[0xAC8] = 1;
    }
    f32* pField = reinterpret_cast<f32*>(pObj + 0xACC);
    if (*pField != val) {
        MarkDirtyDB1(pObj);
        *pField = val;
    }
}

// @decomp va=0x140b7a5b0 symbol=EntDB1_ClearHandle13C8 status=cleaned name=EntDB1_ClearHandle13C8 subsys=particles
extern "C" void EntDB1_ClearHandle13C8(u8* pObj) {
    CEntityHandleDB1* pHandle = reinterpret_cast<CEntityHandleDB1*>(pObj + 0x13C8);
    if (pHandle->Get()) {
        MarkDirtyDB1(pObj);
        pHandle->m_Index = 0xFFFFFFFFu;
    }
    *reinterpret_cast<s32*>(pObj + 0x13D8) = g_pNetGlobalsDB1->m_nTickCount;
}
} // namespace detail_particles_dirty_batch1

// --- particles_dirty_batch2 ---
namespace detail_particles_dirty_batch2
{
// Networked entity dirty-flag setters and state helpers.


typedef int8_t   s8;
typedef uint8_t  u8;
typedef int16_t  s16;
typedef uint16_t u16;
typedef int32_t  s32;
typedef uint32_t u32;
typedef int64_t  s64;
typedef uint64_t u64;
typedef float    f32;

struct CDirtyFlagTableDB2 {
    u8  pad00[0x40];
    s16 m_Flags[1];
};

struct CNetGlobalsDB2 {
    u8                  pad00[0x10];
    f32                 m_flCurTime;
    u8                  pad14[0x28 - 0x14];
    f32                 m_flFrameTime;
    u8                  pad2C[0x40 - 0x2C];
    s32                 m_nTickCount;
    u8                  pad44[0x78 - 0x44];
    CDirtyFlagTableDB2* m_pDirtyTbl;
};

struct CNetBaseDB2 {
    u8  pad00[0x58];
    s16 m_nNetIndex;
};

extern "C" {
    extern CNetGlobalsDB2* g_pNetGlobalsDB2;
    extern const char g_szWarnNoTickDB2[];
    extern const char g_szWarnBadSlotDB2[];
    extern const f32  g_flBiasDB2;
    extern u8         g_VtblSubDB2[];
    extern u8         g_ZeroVecDB2[];

    extern void WarnDB2(const char* fmt, ...);
    extern void BeamBaseDB2(u8* pObj, s32 a, s32 b);
    extern void SetFlagSubDB2(u8* pSub, s32 val);
    extern void EnableBitDB2(u8* pObj, s32 bit);
    extern void ClearSlotTimeDB2(u8* pObj, s32 slot);
    extern void PostUpdateDB2(u8* pObj);
    extern void OnFieldDirtyDB2(u8* pObj, s32 flag);
    extern void UpdateBoundsDB2(u8* pObj);
    extern bool CheckFlagDB2(u8* pObj);
    extern void RebuildSlotsDB2(u8* pObj);
    extern void CopyVecDB2(u8* pObj, void* pSrc);
    extern void SetTimeDB2(u8* pObj, f32 flTime, s32 a);
}

static __forceinline void MarkDirtyDB2(void* pObj, s16 bit = 0x200) {
    CNetBaseDB2* pBase = static_cast<CNetBaseDB2*>(pObj);
    if (pBase->m_nNetIndex != -1) {
        _InterlockedOr16(&g_pNetGlobalsDB2->m_pDirtyTbl->m_Flags[pBase->m_nNetIndex], bit);
    }
}

static __forceinline void ClearDirtyUncheckedDB2(void* pObj, s16 mask) {
    CNetBaseDB2* pBase = static_cast<CNetBaseDB2*>(pObj);
    _InterlockedAnd16(&g_pNetGlobalsDB2->m_pDirtyTbl->m_Flags[pBase->m_nNetIndex], mask);
}


// @decomp va=0x140b6e640 symbol=BeamDB2_OnInit status=cleaned name=BeamDB2_OnInit subsys=particles
extern "C" void BeamDB2_OnInit(u8* pObj) {
    BeamBaseDB2(pObj, 0, 0);
    SetFlagSubDB2(pObj + 0x328, 0);
    if (pObj[0xDD] != 2) {
        MarkDirtyDB2(pObj);
        pObj[0xDD] = 2;
    }
    EnableBitDB2(pObj, 0x50);
    typedef void (*FnPost)(void*);
    FnPost fn = *reinterpret_cast<FnPost*>(*reinterpret_cast<u8**>(pObj) + 0xC0);
    fn(pObj);
}




// @decomp va=0x140b55b30 symbol=EntDB2_ClearTimerPair status=cleaned name=EntDB2_ClearTimerPair subsys=particles
extern "C" void EntDB2_ClearTimerPair(u8* pObj) {
    f32* pA = reinterpret_cast<f32*>(pObj + 0x15B4);
    f32* pB = reinterpret_cast<f32*>(pObj + 0x15B8);
    if (*pA != 0.0f) {
        MarkDirtyDB2(pObj);
        *pA = 0.0f;
    }
    if (*pB != 0.0f) {
        MarkDirtyDB2(pObj);
        *pB = 0.0f;
    }
}
} // namespace detail_particles_dirty_batch2

// --- particles_dirty_batch3 ---
namespace detail_particles_dirty_batch3
{
// Networked entity dirty-flag setters and state mutators.


typedef int8_t   s8;
typedef uint8_t  u8;
typedef int16_t  s16;
typedef uint16_t u16;
typedef int32_t  s32;
typedef uint32_t u32;
typedef int64_t  s64;
typedef uint64_t u64;
typedef float    f32;

struct CDirtyFlagTableDB3 {
    u8  pad00[0x40];
    s16 m_Flags[1];
};

struct CNetGlobalsDB3 {
    u8                  pad00[0x10];
    f32                 m_flCurTime;
    u8                  pad14[0x28 - 0x14];
    f32                 m_flFrameTime;
    u8                  pad2C[0x40 - 0x2C];
    s32                 m_nTickCount;
    u8                  pad44[0x78 - 0x44];
    CDirtyFlagTableDB3* m_pDirtyTbl;
};

struct CNetBaseDB3 {
    u8  pad00[0x58];
    s16 m_nNetIndex;
};

struct CEntInfoDB3 {
    void* pEntity;
    s32   nSerial;
    s32   nPad0C;
    void* pPrev;
    void* pNext;
    u8    pad20[0x10];
}; // size 0x30

struct CEntityHandleDB3 {
    u32 m_Index;
    __forceinline void* Get() const;
};

struct CEventFieldDB3 {
    u32 m_nType;
    u32 m_nPad04;
    union {
        const char* m_pszStr;
        u64         m_uVal;
    };
};

struct CEventFieldStrDB3 {
    const void* m_pStr;
    u32         m_nPad08;
    u32         m_nType;
};

struct CUtlVecU16DB3 {
    u16* m_pData;
    s64  m_nAlloc;
    s64  m_nGrow;
    s32  m_nCount;
};

struct CColorParsedDB3 {
    u32 r, g, b;
};

struct CTraceFilterDB3 {
    u8 pad00[0x48];
};

struct Vec3DB3 {
    f32 x, y, z;
};

extern "C" {
    extern CNetGlobalsDB3* g_pNetGlobalsDB3;
    extern CEntInfoDB3 g_EntityListDB3[];
    extern void* g_pModelInfoDB3;
    extern void* g_pEventMgrDB3;
    extern void* g_pGameEventA_DB3;
    extern void* g_pGameEventB_DB3;
    extern void* g_pGameEventC_DB3;
    extern void* g_pScriptMgrDB3;
    extern const char g_szWarnNoStateDB3[];
    extern const char g_szWarnStateErrDB3[];
    extern const char g_szWarnBadEntDB3[];
    extern const char g_szWarnNullEntDB3[];
    extern const char g_szWarnNotPlayerDB3[];
    extern const char g_szWarnNegTimeDB3[];
    extern const char g_szKeyColorDB3[];
    extern const char* g_pszStateNamesDB3[];
    extern const f32 g_flNegOneDB3;
    extern const f32 g_flOneDB3;
    extern u8 g_BeamVtblDB3[];
    extern u8 g_AnimEventA_DB3[];
    extern u8 g_AnimEventB_DB3[];
    extern u8 g_EntDelayDB3[];
    extern volatile s32 g_nWalkCountDB3;
    extern CUtlVecU16DB3 g_DirtyVecDB3;
    extern void* g_pGlobalObjDB3;

    extern void WarnDB3(const char* fmt, ...);
    extern void AfterHandleDB3(u8* pObj);
    extern Vec3DB3* GetOriginDB3(u8* pObj);
    extern void OnStopDB3(u8* pObj);
    extern void OnClearOwnerDB3(u8* pObj);
    extern void LoadModelHdrDB3(u8* pObj);
    extern void SetAttachDB3(u8* pObj, u8* pParent);
    extern void NotifyOwnerDB3(u8* pObj, u8* pSelf);
    extern const char* GetEntNameDB3(u8* pObj);
    extern void FireEventDB3(void* pMgr, void* pEv, CEventFieldStrDB3* pFields, s32 nCount, u64 z1, u64 z2);
    extern void GrowVecU16DB3(CUtlVecU16DB3* pVec);
    extern void AdvanceRing8DB3(u8* pObj);
    extern void BeamBaseCtorDB3(u8* pObj, s32 a);
    extern bool ValidateModelDB3(const char* pszModel);
    extern void SetModelDB3(u8* pObj, const char* pszModel);
    extern void OnModelLoadedDB3(void* pSub);
    extern void OnPlayerModelDB3(u8* pObj);
    extern void CallStateB_DB3(u8* pObj);
    extern void CallStateA_DB3(u8* pObj);
    extern void SetStateB_DB3(u8* pObj);
    extern s32  FillHandlesDB3(void* pTarget, void* pOut);
    extern void ApplyHandlesDB3(u8* pObj, void* pArr, s32 nCount);
    extern void SetParentDB3(u8* pObj, u8* pParent, s32 a, s32 b);
    extern void TriggerA_DB3(u8* pObj, void* pName);
    extern void TriggerB_DB3(u8* pObj, void* pName);
    extern void OnTimeClearedDB3(u8* pObj, s32 a);
    extern s32  StrICmpDB3(const char* a, const char* b);
    extern void ParseColorDB3(CColorParsedDB3* pOut, const char* pszVal);
    extern bool FallbackKeyValueDB3(u8* pObj, const char* pszKey, const char* pszVal);
    extern void NotifyScriptDB3(void* pMgr, void* pCtx, s32 nCode);
    extern void InitObjA260_DB3(u8* pObj);
}

__forceinline void* CEntityHandleDB3::Get() const {
    if (m_Index == 0xFFFFFFFFu) {
        return nullptr;
    }
    const CEntInfoDB3* pInfo = &g_EntityListDB3[m_Index & 0xFFFFu];
    if (pInfo->nSerial != static_cast<s32>(m_Index >> 16)) {
        return nullptr;
    }
    return pInfo->pEntity;
}

static __forceinline void MarkDirtyDB3(void* pObj, s16 bit = 0x200) {
    CNetBaseDB3* pBase = static_cast<CNetBaseDB3*>(pObj);
    if (pBase->m_nNetIndex != -1) {
        _InterlockedOr16(&g_pNetGlobalsDB3->m_pDirtyTbl->m_Flags[pBase->m_nNetIndex], bit);
    }
}

// @decomp va=0x140b58f10 symbol=EntDB3_SubAmmoAndStamp status=cleaned name=EntDB3_SubAmmoAndStamp subsys=particles
extern "C" void EntDB3_SubAmmoAndStamp(u8* pObj, s32 nSub) {
    s32* pAmmo = reinterpret_cast<s32*>(pObj + 0x15D8);
    s32 nOld = *pAmmo;
    s32 nDiff = nOld - nSub;
    s32 nNew = (nDiff >= 0) ? nDiff : 0;
    if (nOld != nNew) {
        MarkDirtyDB3(pObj);
        *pAmmo = nNew;
    }
    f32 flVal = g_pNetGlobalsDB3->m_flFrameTime;
    f32* pTime = reinterpret_cast<f32*>(pObj + 0x15F0);
    if (*pTime != flVal) {
        MarkDirtyDB3(pObj);
        *pTime = flVal;
    }
}

// @decomp va=0x140bf3400 symbol=EntDB3_SetVec6F24 status=cleaned name=EntDB3_SetVec6F24 subsys=particles
extern "C" void EntDB3_SetVec6F24(u8* pObj, const Vec3DB3* pVec) {
    Vec3DB3 v = *pVec;
    Vec3DB3* pDst = reinterpret_cast<Vec3DB3*>(pObj + 0x6F24);
    if (v.x != pDst->x || v.y != pDst->y || v.z != pDst->z) {
        MarkDirtyDB3(pObj);
        pDst->x = v.x;
        pDst->y = v.y;
        pDst->z = v.z;
    }
}




// @decomp va=0x140bfe220 symbol=EntDB3_SetActiveOrigin status=cleaned name=EntDB3_SetActiveOrigin subsys=particles
extern "C" void EntDB3_SetActiveOrigin(u8* pObj, bool bActive) {
    if (pObj[0x7B88] == static_cast<u8>(bActive)) {
        return;
    }
    if (bActive) {
        MarkDirtyDB3(pObj);
        pObj[0x7B88] = 1;
        _ReadWriteBarrier();
        MarkDirtyDB3(pObj);
        Vec3DB3* pPos = GetOriginDB3(pObj);
        *reinterpret_cast<f32*>(pObj + 0x7B8C) = pPos->x;
        *reinterpret_cast<f32*>(pObj + 0x7B90) = pPos->y;
        *reinterpret_cast<f32*>(pObj + 0x7B94) = pPos->z;
    } else {
        MarkDirtyDB3(pObj);
        pObj[0x7B88] = 0;
    }
}
} // namespace detail_particles_dirty_batch3

// --- particles_dirty_w8b ---
namespace detail_particles_dirty_w8b
{
// Entity/particle MarkDirty setters and helpers.


extern "C" void SetColorDWB(void* pEnt, s32 r, s32 g, s32 b);
extern "C" s32 Q_stricmpDWB(const char* a, const char* b);
extern "C" void SetEntPosDWB(void* pEnt, const f32* pPos);
extern "C" void SetEntAngDWB(void* pEnt, const f32* pAng);
extern "C" void ErrorDWB(const char* fmt, ...);
extern "C" void SendEvtDWB(const char* pszName, const void* pEvt);
extern "C" void FreeSizedDWB(void* pMem, size_t nBytes);
extern "C" void MemSetDWB(void* dst, s32 val, size_t n);
extern "C" void SprintfDWB(char* dst, const char* fmt, ...);
extern "C" void AddSub1DWB(void* pEnt, const char* pszName, s32 nFlag);
extern "C" void AddSub2DWB(void* pEnt, void* pData, s32 nFlag);

struct GlobalsDWB
{
    u8 _pad00[0x78];
    u8* m_pSlots;           // +0x78
};

struct EntInfoDWB
{
    void* m_pEntity;
    u32 m_nSerial;
    u8 _pad0c[0x24];
}; // 0x30

struct EntDWB
{
    struct {
        u8 _pad00[0xf8];
        void (*SetOwner)(void* pSelf, void* pOwner, s32 nArg);
    }* vftable;             // +0x00
    u8 _pad08[0x50];
    s16 m_nEdictIdx;        // +0x58
    u8 _pad5a[0x1e];
    const char* m_pszClass; // +0x78
    u8 _pad80[0x60];
    u8 m_r;                 // +0xe0
    u8 m_g;                 // +0xe1
    u8 m_b;                 // +0xe2
    u8 _padE3[0xa7d];
    f32 m_vVecB60[12];      // +0xb60
    u8 _padB90[0x04];
    f32 m_flB94;            // +0xb94
    s32 m_nB98[5];          // +0xb98
    s32 m_nBAC[5];          // +0xbac
    u8 _padBC0[0x03];
    u8 m_bBC3[5];           // +0xbc3
    u8 _padBC8[0x04];
    s32 m_nBCC;             // +0xbcc
    u8 _padBD0[0x59e0];
    f32 m_fl65B0;           // +0x65b0
};

struct LightEntDWB
{
    u8 _pad00[0x58];
    s16 m_nEdictIdx;        // +0x58
    u8 _pad5a[0xb2a];
    f32 m_flB84;            // +0xb84
    f32 m_flB88;            // +0xb88
    u8 _padB8C[0x08];
    f32 m_flB94;            // +0xb94
};

struct VariantDWB
{
    u8 _pad00[0x10];
    f32 m_flVal;            // +0x10
    u8 _pad14[0x10];
    s32 m_nType;            // +0x24
};

extern GlobalsDWB* g_pGlobalsDWB;
extern EntInfoDWB g_EntListDWB[];
extern const char g_szEmptyDWB[];
extern const char g_szTargetClassDWB[];
extern f32 g_vZeroPosDWB[3];
extern f32 g_vZeroAngDWB[3];
extern f32 g_flMaxLightDWB;
extern f32 g_flMaxByteDWB;

__forceinline void MarkDirtyDWB(void* pEnt)
{
    s16 nIdx = *(s16*)((u8*)pEnt + 0x58);
    if (nIdx != -1)
    {
        _InterlockedOr16((volatile s16*)(g_pGlobalsDWB->m_pSlots + 0x40) + nIdx, 0x200);
    }
}

extern "C" {

// ---------------------------------------------------------------------------
// 0x140b6f7f0 (177B) / 0x140b6f8b0 (61B) / 0x140b6f8f0 (61B) / 0x140b6f930 (61B) / 0x140b6f970 (82B)
// ---------------------------------------------------------------------------

__forceinline s32 ClampColorDWB(const VariantDWB* pVar)
{
    f32 v = (pVar->m_nType == 1) ? pVar->m_flVal : 0.0f;
    if (v < 0.0f)
        return 0;
    f32 mx = g_flMaxByteDWB;
    return (s32)fminf(mx, v);
}




// @decomp va=0x140b6f970 symbol=LightEnt_SetB94DWB status=cleaned name=LightEnt_SetB94DWB subsys=particles
void LightEnt_SetB94DWB(LightEntDWB* pEnt, const VariantDWB* pVar)
{
    f32 v = (pVar->m_nType == 1) ? pVar->m_flVal : 0.0f;
    if (pEnt->m_flB94 != v)
    {
        MarkDirtyDWB(pEnt);
        pEnt->m_flB94 = v;
    }
}

// ---------------------------------------------------------------------------
// 0x140b82bf0 (469B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b6c780 (482B) CBaseViewModel::vfunc_302
// ---------------------------------------------------------------------------
struct ViewModelDWB
{
    u8 _pad00[0x58];
    s16 m_nEdictIdx;        // +0x58
    u8 _pad5a[0xfa6];
    void* m_pSub1000[8];    // +0x1000
    s32 m_nCount1040;       // +0x1040
    u8 _pad1044[0x04];
    void* m_pFree1048[16];  // +0x1048
    s32 m_nFreeCount10C8;   // +0x10c8
    u8 _pad10CC[0x04];
    u8* m_pSub10D0[8];      // +0x10d0
    s32 m_nCount1110;       // +0x1110
    u8 _pad1114[0x04];
    void* m_pFree1118[16];  // +0x1118
    s32 m_nFreeCount1198;   // +0x1198
    u8 _pad119C[0x419];
    u8 m_bDirty15B5;        // +0x15b5
};

// @decomp va=0x140b6c780 symbol=ViewModel_ResetSubDWB status=cleaned name=ViewModel_ResetSubDWB subsys=particles
void ViewModel_ResetSubDWB(ViewModelDWB* pVM, bool bClearFirst)
{
    if (bClearFirst)
    {
        for (s32 i = pVM->m_nFreeCount1198 - 1; i >= 0; --i)
        {
            FreeSizedDWB(pVM->m_pFree1118[i], 0x31c);
            pVM->m_pFree1118[i] = pVM->m_pFree1118[--pVM->m_nFreeCount1198];
            pVM->m_pFree1118[pVM->m_nFreeCount1198] = nullptr;
        }
    }
    for (s32 i = 0; i < pVM->m_nCount1110; ++i)
    {
        u8* pItem = pVM->m_pSub10D0[i];
        char szBuf[0x100];
        MemSetDWB(szBuf, 0, sizeof(szBuf));
        SprintfDWB(szBuf, "%s %s %s", pItem + 0x140, pItem, pItem + 0x40);
        AddSub1DWB(pVM, szBuf, 0);
    }
    for (s32 i = pVM->m_nFreeCount10C8 - 1; i >= 0; --i)
    {
        FreeSizedDWB(pVM->m_pFree1048[i], 0x31c);
        pVM->m_pFree1048[i] = pVM->m_pFree1048[--pVM->m_nFreeCount10C8];
        pVM->m_pFree1048[pVM->m_nFreeCount10C8] = nullptr;
    }
    for (s32 i = 0; i < pVM->m_nCount1040; ++i)
    {
        AddSub2DWB(pVM, pVM->m_pSub1000[i], 0);
    }
    MarkDirtyDWB(pVM);
    pVM->m_bDirty15B5 = 0;
}

} // extern "C"
} // namespace detail_particles_dirty_w8b

// --- particles_dirty_w8c ---
namespace detail_particles_dirty_w8c
{
// Entity/particle MarkDirty setters and helpers.


extern "C" __declspec(dllimport) void EnterCriticalSection(void* pCrit);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* pCrit);
extern "C" void CopyStrNDWC(char* dst, const char* src, size_t n);
extern "C" void* GetFactoryDWC();
extern "C" void RegisterEntDWC(void* pEnt, void* pEnt2);
extern "C" void InitPropDWC(void* pArg1, void* pDst, void* pArg2, const char* pszDef, s32 a, s32 b);
extern "C" void PostPropInitDWC(void* pArg, void* pEnt);
extern "C" void* GetStudioPtrDWC(void* pEnt);
extern "C" s32 LookupSeqDWC(void* pEnt, const char* pszSeq);
extern "C" void SetSeqDWC(void* pEnt, s32 nSeq, f32 flUnused, bool bReset);
extern "C" void NotifyPropStateDWC(void* pEnt, s32 nFlag, s32 nVal);
extern "C" void ErrorDWC(const char* fmt, ...);
extern "C" void ClearSubDWC(void* pSub);
extern "C" void SetSeq0DWC(void* pEnt, s32 nSeq);
extern "C" void ClearSlotIdxDWC(void* pObj, s32 nIdx);
extern "C" void ReleaseHandleDWC(void* pMgr, void* pHandle);
extern "C" void NotifyDirtyDWC(void* pEnt, s32 nFlags);

struct GlobalsDWC
{
    u8 _pad00[0x34];
    s32 maxClients;         // +0x34
    u8 _pad38[0x34];
    s32 m_bFlag6c;          // +0x6c
    u8 _pad70[0x08];
    u8* m_pSlots;           // +0x78
};

struct PrecacheVtblDWC
{
    u8 _pad00[0x40];
    s32 (*Precache)(void* pSelf, bool bFlag, const char* pszName, s32 nArg, void* pNull);
};

struct SlotObjVtblDWC
{
    u8 _pad00[0x188];
    s32* (*GetEntry)(void* pSelf);
};

struct SlotObjDWC
{
    SlotObjVtblDWC* vftable;
};

struct IMemAllocDWC
{
    void* (*Realloc)(void* pSelf, size_t nBytes);
    void (*Free)(void* pSelf, void* pMem);
};

struct UtlVecIntDWC
{
    s32* m_pMemory;         // +0x00
    s32 m_nAllocationCount; // +0x04
    s32 m_nGrowSize;        // +0x08
    s32 m_Size;             // +0x0c
    IMemAllocDWC* m_pAlloc; // +0x10
};

struct EntDWC
{
    struct {
        u8 _pad00[0x48];
        void (*V48)(void* pSelf);
        u8 _pad50[0x68];
        void (*PostSpawn)(void* pSelf);
        u8 _padC0[0xd8];
        void* (*GetSub198)(void* pSelf);
        u8 _pad1A0[0x3c8];
        void (*V568)(void* pSelf, bool bFlag);
        void (*V570)(void* pSelf);
        u8 _pad578[0x3d0];
        void (*V948)(void* pSelf);
    }* vftable;             // +0x00
    u8 _pad08[0x50];
    s16 m_nEdictIdx;        // +0x58
    u8 _pad5a[0x0e];
    const char* m_pszName;  // +0x68
    u8 _pad70[0x1d0];
    s32 m_n240;             // +0x240
    u8 _pad244[0x04];
    char m_szStr248[0x40];  // +0x248
    u8 _pad288[0x130];
    void* m_p3B8;           // +0x3b8
    u8 _pad3C0[0x1fc];
    f32 m_fl5BC;            // +0x5bc
    u8 _pad5C0[0x04];
    f32 m_fl5C4;            // +0x5c4
    u8 _pad5C8[0x598];
    u8 m_SubB60[0x24c];     // +0xb60
    s32 m_nDAC;             // +0xdac
    void* m_pDB0;           // +0xdb0
    u8 _padDB8[0x04];
    u32 m_fFlagsDBC;        // +0xdbc
    u8 _padDC0[0x16c];
    s32 m_nF2C;             // +0xf2c
    s32 m_nF30;             // +0xf30
    s32 m_nF34;             // +0xf34
    u8 _padF38[0xa8];
    s32 m_nSequence;        // +0xfe0
    u8 _padFE4[0x20c];
    s32 m_n11F0;            // +0x11f0
    u32 m_f11F4;            // +0x11f4
};

struct StudioHdrDWC
{
    u8 _pad00[0x0c];
    s32 m_nNameOfs;         // +0x0c
    u8 _pad10[0xb0];
    s32 m_nSeqCount;        // +0xc0
    u8 _padC4[0xa8];
    f32 m_fl16C;            // +0x16c
};

struct DynSeqDWC
{
    u8 _pad00[0x08];
    struct {
        u8 _pad00[0x08];
        void* pSeq;
        u8 _pad10[0x08];
    }* m_pEntries;          // +0x08
    u8 _pad10[0x10];
    s32 m_nCount;           // +0x20
};

struct StudioPtrDWC
{
    u8 _pad00[0x08];
    StudioHdrDWC* m_pHdr;   // +0x08
    DynSeqDWC* m_pDyn;      // +0x10
};

extern GlobalsDWC* g_pGlobalsDWC;
extern GlobalsDWC* g_pServerDWC;
extern GlobalsDWC* g_pModeDWC;
extern PrecacheVtblDWC** g_ppPrecacheDWC;
extern u8 g_CritDWC;
extern u8 g_bSkipListDWC;
extern EntDWC* g_pEntListDWC[];
extern s64 g_nEntListCountDWC;
extern UtlVecIntDWC g_VecDWC;
extern u8 g_MgrADWC[0x100];
extern u8 g_MgrBDWC[0x100];
extern const char g_szPropClassDWC[];
extern const char g_szEmptyDefDWC[];

__forceinline void MarkDirtyDWC(EntDWC* pEnt)
{
    if (pEnt->m_nEdictIdx != -1)
    {
        _InterlockedOr16((volatile s16*)(g_pGlobalsDWC->m_pSlots + 0x40) + pEnt->m_nEdictIdx, 0x200);
    }
}

extern "C" {

// ---------------------------------------------------------------------------
// 0x140b61030 (420B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140bd6950 (451B)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140b4efa0 (453B)
// ---------------------------------------------------------------------------
__forceinline bool IsValidSeqDWC(StudioPtrDWC* pStudio, s32 nSeq)
{
    if (!pStudio || nSeq < 0)
        return false;
    if (!pStudio->m_pDyn)
        return nSeq < pStudio->m_pHdr->m_nSeqCount;
    if (nSeq >= pStudio->m_pDyn->m_nCount)
        return false;
    return pStudio->m_pDyn->m_pEntries[nSeq].pSeq != nullptr;
}

// @decomp va=0x140b4efa0 symbol=Ent_OnModelChangedDWC status=cleaned name=Ent_OnModelChangedDWC subsys=particles
void Ent_OnModelChangedDWC(void* /*pUnused*/, EntDWC* pEnt)
{
    if (pEnt->m_p3B8)
    {
        pEnt->vftable->V570(pEnt);
        pEnt->vftable->V568(pEnt, true);
    }
    s32 nSeq = pEnt->m_nSequence;
    StudioPtrDWC* pStudio = (StudioPtrDWC*)GetStudioPtrDWC(pEnt);
    if (!IsValidSeqDWC(pStudio, nSeq))
        SetSeq0DWC(pEnt, 0);

    ClearSubDWC(pEnt->m_SubB60);
    void* pSub = pEnt->vftable->GetSub198(pEnt);
    if (pSub)
    {
        for (s32 i = 0; i < 4; ++i)
            ClearSlotIdxDWC(pSub, i);
    }

    void* pHandle = pEnt->m_pDB0;
    pEnt->m_nF2C = -1;
    pEnt->m_nF30 = -1;
    pEnt->m_nF34 = -1;
    u8* pMgr = g_pModeDWC->m_bFlag6c ? g_MgrADWC : g_MgrBDWC;
    EnterCriticalSection(pMgr + 0x80);
    ReleaseHandleDWC(pMgr, pHandle);
    LeaveCriticalSection(pMgr + 0x80);
    pEnt->m_pDB0 = nullptr;

    pEnt->vftable->V948(pEnt);
    if (pEnt->m_fl5BC <= 0.0f)
    {
        StudioPtrDWC* pS = (StudioPtrDWC*)GetStudioPtrDWC(pEnt);
        f32 flNew = pS->m_pHdr->m_fl16C;
        if (pEnt->m_fl5C4 != flNew)
        {
            MarkDirtyDWC(pEnt);
            pEnt->m_fl5C4 = flNew;
        }
    }
    pEnt->vftable->V48(pEnt);
    NotifyDirtyDWC(pEnt, 0x38);
}

// ---------------------------------------------------------------------------
// 0x140b46ae0 (451B)
// ---------------------------------------------------------------------------

} // extern "C"
} // namespace detail_particles_dirty_w8c

// --- particles_netdirty ---
namespace detail_particles_netdirty
{
// Networked entity dirty-flag setters and bitfield mutators.


struct CDirtyFlagTableND
{
    u8 _pad00[0x40];
    s16 m_Flags[1]; // +0x40
};

struct CNetGlobalsND
{
    u8 _pad00[0x78];
    CDirtyFlagTableND* m_pDirtyTbl; // +0x78
};

struct CNetBaseND
{
    u8 _pad00[0x58];
    s16 m_nNetIndex; // +0x58
};

extern "C" {
extern CNetGlobalsND* g_pNetGlobals_14d4ec368;
void OnFieldDirty_140b5dfd0(void* pObj, s32 nFlag);
}

static FORCEINLINE void MarkDirtyND(CNetBaseND* pObj)
{
    if (pObj->m_nNetIndex != -1)
    {
        _InterlockedOr16(&g_pNetGlobals_14d4ec368->m_pDirtyTbl->m_Flags[pObj->m_nNetIndex], 0x200);
    }
}

struct CNetVecPairND
{
    u8 _pad00[0x58];
    s16 m_nNetIndex; // +0x58
    u8 _pad5a[0x1a6];
    s32 m_v0[2];     // +0x200, +0x204
    s32 m_v1[2];     // +0x208, +0x20c
    s32 m_v2[2];     // +0x210, +0x214
};


struct CNetQuadND
{
    u8 _pad00[0x58];
    s16 m_nNetIndex; // +0x58
    u8 _pad5a[0x29e];
    s32 m_arr[4];    // +0x2f8..+0x304
};

// @decomp va=0x140b608b0 symbol=ResetNetQuadND status=cleaned name=sub_140b608b0 subsys=particles
extern "C" DECOMP_NOINLINE void ResetNetQuadND(CNetQuadND* pObj)
{
    if (pObj->m_arr[0] != 0) { MarkDirtyND(reinterpret_cast<CNetBaseND*>(pObj)); pObj->m_arr[0] = 0; }
    if (pObj->m_arr[1] != 0) { MarkDirtyND(reinterpret_cast<CNetBaseND*>(pObj)); pObj->m_arr[1] = 0; }
    if (pObj->m_arr[2] != 0) { MarkDirtyND(reinterpret_cast<CNetBaseND*>(pObj)); pObj->m_arr[2] = 0; }
    if (pObj->m_arr[3] != 0) { MarkDirtyND(reinterpret_cast<CNetBaseND*>(pObj)); pObj->m_arr[3] = 0; }
}

struct CNetBitfieldND
{
    u8 _pad00[0x58];
    s16 m_nNetIndex; // +0x58
    u8 _pad5a[0x446];
    u32 m_nFlags;    // +0x4a0
};


struct CNetChildND
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;    // +0x58
    u8 _pad5a[0xca3];
    u8 m_bFlagCFD;      // +0xcfd
    u8 _padcfe[0x7e2];
    f32 m_flValues[1];  // +0x14e0
};

struct CNetSlotND
{
    s32 m_nValueIndex;     // +0x00
    u8 _pad04[0x1c];
    CNetChildND* m_pChild; // +0x20
    u8 _pad28[0x08];
}; // size 0x30

struct CNetOwnerND
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;       // +0x58
    u8 _pad5a[0x11a6];
    CNetSlotND m_Slots[1]; // +0x1200
};
} // namespace detail_particles_netdirty

// --- particles_netvars1 ---
namespace detail_particles_netvars1
{
// Networked entity variable setters and quantization helpers.


struct CDirtyFlagTableNV
{
    u8 _pad00[0x40];
    s16 m_Flags[1]; // +0x40
};

struct CNetGlobalsNV
{
    u8 _pad00[0x10];
    f32 m_flCurTime;                // +0x10
    u8 _pad14[0x64];
    CDirtyFlagTableNV* m_pDirtyTbl; // +0x78
};

struct CNetCfgNV
{
    u8 _pad00[0x68];
    f32 m_flEps; // +0x68
};

extern "C" {
extern CNetGlobalsNV* g_pNetGlobals_14d4ec368;
extern CNetCfgNV* g_pNetCfg_142348c78;
void OnChildDirty_140b5dfd0(void* pObj, s32 nFlag);
void SetChildFloatSub_140b42670(void* pSlot, f32 flVal);
f32 FloorF_141201848(f32 x);
}

static FORCEINLINE void MarkDirtyNV(void* pObj)
{
    s16 nIdx = *reinterpret_cast<s16*>(reinterpret_cast<u8*>(pObj) + 0x58);
    if (nIdx != -1)
    {
        _InterlockedOr16(&g_pNetGlobals_14d4ec368->m_pDirtyTbl->m_Flags[nIdx], 0x200);
    }
}

struct CNetChildNV
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;       // +0x58
    u8 _pad5a[0x84];
    s16 m_nDefaultVal;     // +0xde
    u8 _pade0[0xc1d];
    u8 m_bSuppressNotify;  // +0xcfd
    u8 _padcfe[0x6b7];
    u8 m_bByteArr[0x0b];   // +0x13b5
    s32 m_nArr13C0[9];     // +0x13c0
    s32 m_nArr13E4[9];     // +0x13e4
    f32 m_flArr1408[9];    // +0x1408
    f32 m_flArr142C[9];    // +0x142c
    f32 m_flArr1450[9];    // +0x1450
    f32 m_flArr1474[9];    // +0x1474
    u8 _pad1498[0x24];
    s32 m_nArr14BC[9];     // +0x14bc
};

struct CNetSlotNV
{
    u8 m_bFlag0;           // +0x00
    u8 _pad01[0x03];
    s32 m_nField04;        // +0x04
    s32 m_nIndex;          // +0x08
    u8 _pad0c[0x04];
    f32 m_flVal10;         // +0x10
    s32 m_nField14;        // +0x14
    s32 m_nHandle18;       // +0x18
    u32 m_nField1C;        // +0x1c
    u32 m_nField20;        // +0x20
    u32 m_nField24;        // +0x24
    CNetChildNV* m_pChild; // +0x28
}; // size 0x30

struct CNetOwnerNV
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;       // +0x58
    u8 _pad5a[0x119e];
    CNetSlotNV m_Slots[9]; // +0x11f8
};

static FORCEINLINE void SetChildIntInnerNV(CNetSlotNV* pSlot, s32 nVal)
{
    CNetChildNV* pChild = pSlot->m_pChild;
    s32 nElem = pSlot->m_nIndex;
    if (pChild->m_nArr14BC[nElem] != nVal)
    {
        MarkDirtyNV(pChild);
        pChild->m_nArr14BC[nElem] = nVal;
    }
}






struct CNetQuantObjNV
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;  // +0x58
    u8 _pad5a[0xf8a];
    f32 m_flRaw;      // +0xfe4
    u8 _padfe8[0x04];
    f32 m_flTime;     // +0xfec
    f32 m_flQuant;    // +0xff0
};


struct CNetRGBNV
{
    u8 _pad00[0x58];
    s16 m_nNetIndex; // +0x58
    u8 _pad5a[0x86];
    u8 m_r;          // +0xe0
    u8 m_g;          // +0xe1
    u8 m_b;          // +0xe2
};

// @decomp va=0x140b6cc20 symbol=SetNetRGBNV status=cleaned name=sub_140b6cc20 subsys=particles
extern "C" DECOMP_NOINLINE void SetNetRGBNV(CNetRGBNV* pObj, s32 r, s32 g, s32 b)
{
    if (pObj->m_r != static_cast<u8>(r)) { MarkDirtyNV(pObj); pObj->m_r = static_cast<u8>(r); }
    if (pObj->m_g != static_cast<u8>(g)) { MarkDirtyNV(pObj); pObj->m_g = static_cast<u8>(g); }
    if (pObj->m_b != static_cast<u8>(b)) { MarkDirtyNV(pObj); pObj->m_b = static_cast<u8>(b); }
}
} // namespace detail_particles_netvars1

