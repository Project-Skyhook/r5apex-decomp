// Networked entity dirty-flag setters and state helpers (batch 2).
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





