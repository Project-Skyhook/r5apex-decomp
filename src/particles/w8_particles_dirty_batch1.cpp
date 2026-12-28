// Networked entity field setters and dirty-flag helpers.
// @decomp-flags /fp:precise

#include <stdint.h>
#include <stddef.h>
#include <intrin.h>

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
    extern void WarnDB1(const char* fmt, ...);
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
        WarnDB1(g_pszWarnA1);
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
        WarnDB1(g_pszWarnA2);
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
        WarnDB1(g_pszWarnA3);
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
        WarnDB1(g_pszWarnC1, static_cast<double>(val));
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
        WarnDB1(g_pszWarnB1);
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
        WarnDB1(g_pszWarnIdxDB1, nIdx);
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
        WarnDB1(g_pszWarnIdxDB1, nIdx);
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
        WarnDB1(g_pszStateErr0, g_pszStateNamesDB1[nState]);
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
        WarnDB1(g_pszStateErr1, g_pszStateNamesDB1[nState]);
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
        WarnDB1(g_pszStateErr2, g_pszStateNamesDB1[nState]);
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
        WarnDB1(g_pszStateErr3, g_pszStateNamesDB1[nState]);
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
        WarnDB1(g_pszWarnB2);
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
