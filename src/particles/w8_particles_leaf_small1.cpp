// Small leaf and trivial accessor functions in particles and shared code.
// @decomp-flags /fp:precise

#include <stdint.h>
#include <stddef.h>
#include <math.h>

typedef int8_t   s8;
typedef uint8_t  u8;
typedef int16_t  s16;
typedef uint16_t u16;
typedef int32_t  s32;
typedef uint32_t u32;
typedef int64_t  s64;
typedef uint64_t u64;
typedef float    f32;

struct CEntInfoLS1 {
    void* pEntity;
    s32   nSerial;
    s32   nPad0C;
    void* pPrev;
    void* pNext;
    u8    pad20[0x10];
}; // size 0x30

struct CEntityHandleLS1 {
    u32 m_Index;
    __forceinline void* Get() const;
};

struct CGameVarsLS1 {
    u8  pad00[0x10];
    f32 m_flCurTime;
    u8  pad14[0x30 - 0x14];
    f32 m_flRealTime;
    u8  pad34[0x3C - 0x34];
    s32 m_nMode;
};

struct CConVarLS1 {
    u8  pad00[0x6C];
    s32 m_nValue;
};

extern "C" {
    extern CEntInfoLS1 g_EntityListLS1[];
    extern CGameVarsLS1* g_pGlobalsLS1;
    extern void* g_pCVarLS1;
    extern u8* g_pTableBaseLS1;
    extern u8 g_VtblLS1[];
    extern const f32 g_flMaxAttrLS1;
    extern const f32 g_flScaleLenLS1;
    extern const f32 g_flOneLS1;
    extern const char g_szFlagNameLS1[];
    extern const char g_szStateErrLS1[];
    extern const char* g_pszStateNamesLS1[];
    extern u8 g_bAltTimeLS1;
    extern u8 g_bFlagLS1;
    extern s32 g_nOffA1LS1;
    extern s32 g_nOffB1LS1;
    extern s32 g_nOffA2LS1;
    extern s32 g_nOffB2LS1;
    extern s32 g_nOffPL1LS1;
    extern s32 g_nOffPL2LS1;
    extern u16 g_wMatchLS1;
    extern const char g_szBlockNameLS1[];
    extern CConVarLS1* g_pCvarALS1;
    extern CConVarLS1* g_pCvarBLS1;
    extern void* g_pAttrMgrLS1;

    extern s32 CheckGrenadeLS1(u8* pObj, u8* pOther);
    extern void ApplyFlagLS1(u8* pObj, s32 a, s32 b, s32 val);
    extern void WarnLS1(const char* fmt, ...);
}

__forceinline void* CEntityHandleLS1::Get() const {
    if (m_Index == 0xFFFFFFFFu) {
        return nullptr;
    }
    const CEntInfoLS1* pInfo = &g_EntityListLS1[m_Index & 0xFFFFu];
    if (pInfo->nSerial != static_cast<s32>(m_Index >> 16)) {
        return nullptr;
    }
    return pInfo->pEntity;
}


// @decomp va=0x140b68d50 symbol=GrenadeLS1_CanHit status=cleaned name=GrenadeLS1_CanHit subsys=particles
extern "C" s32 GrenadeLS1_CanHit(u8* pObj, u8* pOther) {
    if (pObj[0x2554]) {
        return 0;
    }
    if (!pObj[0x23E5] && !(pOther[0x4C] & 0x28)) {
        return 0;
    }
    return CheckGrenadeLS1(pObj, pOther);
}



// @decomp va=0x140b60980 symbol=EntLS1_SetMode status=cleaned name=EntLS1_SetMode subsys=particles
extern "C" void EntLS1_SetMode(u8* pObj, s32 a, s32 val) {
    if (val < 0) {
        val = 0;
        if (*reinterpret_cast<s32*>(pObj + 0x2F8) == 0) {
            val = *reinterpret_cast<s32*>(pObj + 0x2FC);
        }
    }
    ApplyFlagLS1(pObj, a, 0, val);
}












// @decomp va=0x140b19a40 symbol=PartQueryLS1_ZeroArrays status=cleaned name=PartQueryLS1_ZeroArrays subsys=particles
extern "C" void PartQueryLS1_ZeroArrays(void* pSelf, s32 a1, s32 a2, s32 nCount,
                                        void* pUnused1, void* pUnused2, f32* pVec3, u32* pInts) {
    for (s32 i = 0; i < nCount; ++i) {
        if (pInts) {
            pInts[i] = 0;
        }
        if (pVec3) {
            pVec3[i * 3 + 0] = 0.0f;
            pVec3[i * 3 + 1] = 0.0f;
            pVec3[i * 3 + 2] = 0.0f;
        }
    }
}


// @decomp va=0x140f44ca0 symbol=HashMapLS1_FindKey3 status=cleaned name=HashMapLS1_FindKey3 subsys=particles
extern "C" u8* HashMapLS1_FindKey3(u8* pMap, u32 k0, u32 k1, u32 k2) {
    u32 h = static_cast<u32>(k0 * 0x8DA6B343u - k1 * 0x27E9C7BFu);
    s64 nIdx = static_cast<s64>(static_cast<s32>(h)) & static_cast<s64>(*reinterpret_cast<s32*>(pMap + 0x7C));
    u8** ppBuckets = *reinterpret_cast<u8***>(pMap);
    u8* pNode = ppBuckets[nIdx];
    while (pNode) {
        u8* pKey = *reinterpret_cast<u8**>(pNode + 8);
        if (pKey &&
            *reinterpret_cast<u32*>(pKey + 0x08) == k0 &&
            *reinterpret_cast<u32*>(pKey + 0x0C) == k1 &&
            *reinterpret_cast<u32*>(pKey + 0x10) == k2) {
            return pNode;
        }
        pNode = *reinterpret_cast<u8**>(pNode + 0x70);
    }
    return nullptr;
}



