// Exact-template particle, entity, tree, and Squirrel object release helpers.
// @decomp-flags /fp:precise

#include <stdint.h>
#include <stddef.h>

typedef int8_t   s8;
typedef uint8_t  u8;
typedef int16_t  s16;
typedef uint16_t u16;
typedef int32_t  s32;
typedef uint32_t u32;
typedef int64_t  s64;
typedef uint64_t u64;
typedef float    f32;

struct IMemAllocCV2 {
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;
};

struct CEntInfoCV2 {
    void* pEntity;
    s32   nSerial;
    s32   nPad0C;
    void* pPrev;
    void* pNext;
    u8    pad20[0x10];
}; // size 0x30

struct CEntityHandleCV2 {
    u32 m_Index;
    __forceinline void* Get() const;
};

struct Vec3CV2 {
    f32 x, y, z;
};

struct TreeNodeCV2 {
    u16 m_nLeft;    // +0x00
    u16 m_nRight;   // +0x02
    u16 m_nParent;  // +0x04
    u8  pad06[0x32];
}; // size 0x38

struct SQSharedStateCV2 {
    u8  pad00[0x4430];
    s32 m_nBucket;
};

struct SQObjBaseCV2 {
    void**            vtable;     // +0x00
    u8                pad08[0x10];
    s32               m_nBucket;  // +0x18
    u8                pad1C[0x1C];
    SQSharedStateCV2* m_pSS;      // +0x38
};

struct EffectDescCV2 {
    u32 m_n00;
    u32 m_n04;
    u32 m_n08;
    u32 m_n0C;
    u32 m_n10;
    u32 m_n14;
    u32 m_n18;
    u32 m_n1C;
};

extern "C" {
    extern CEntInfoCV2 g_EntityListCV2[];
    extern IMemAllocCV2* g_pMemAllocCV2;
    extern u64 g_nMemTotalCV2;
    extern u64 g_nMemByBucketCV2[];
    extern TreeNodeCV2* g_pTreeNodesCV2;
    extern u16 g_wTreeRootCV2;
    extern u8 g_bFlagCV2;
    extern const char g_szWarnFlagCV2[];
    extern const char g_szWarnA_CV2[];
    extern const char g_szWarnB_CV2[];
    extern const char g_szWarnNullCV2[];
    extern u8 g_TypeCV2[];
    extern Vec3CV2 g_VecZeroCV2;
    extern s32 g_nOffBaseCV2;
    extern s32 g_nOffStrideCV2;
    extern s32 g_nOffFieldA_CV2;
    extern s32 g_nOffFieldB_CV2;
    extern s32 g_nOffMinsCV2;
    extern s32 g_nOffMaxsCV2;
    extern s32 g_nOffExtCV2;

    extern IMemAllocCV2* CreateMemAllocCV2();
    extern void UpdateBoundsCV2(u8* pEnt);
    extern TreeNodeCV2* GetTreeNodeCV2(void* pTree, u16 nIdx);
    extern bool IsBoxRotatedCV2(u8* pCol);
    extern void TransformAABBCV2(const u8* pMat, const Vec3CV2* pMins, const Vec3CV2* pMaxs, Vec3CV2* pOutMins, Vec3CV2* pOutMaxs);
    extern void CopyStrBufCV2(u8* pDst, const char* pszSrc, size_t nLen);
    extern void WarnCV2(const char* fmt, ...);
    extern s32  CheckSlotCV2(s32 nSlot);
    extern s32  ReleaseSlotCV2(s32 nSlot);
    extern void* GetObjCheckedCV2(void* pVM, void* pArg, void* pType);
    extern void EmitEffectCV2(u8* pSlot, const Vec3CV2* pDesc, u64 a, u64 b, f32 flScale);
}

__forceinline void* CEntityHandleCV2::Get() const {
    if (m_Index == 0xFFFFFFFFu) {
        return nullptr;
    }
    const CEntInfoCV2* pInfo = &g_EntityListCV2[m_Index & 0xFFFFu];
    if (pInfo->nSerial != static_cast<s32>(m_Index >> 16)) {
        return nullptr;
    }
    return pInfo->pEntity;
}

static __forceinline void ReleaseSQSharedCV2(SQObjBaseCV2* pObj, size_t nSize) {
    typedef void (*FnDtor)(void*, s32);
    reinterpret_cast<FnDtor>(pObj->vtable[0])(pObj, 0);
    SQSharedStateCV2* pSS = pObj->m_pSS;
    g_nMemTotalCV2 -= nSize;
    g_nMemByBucketCV2[pSS->m_nBucket] -= nSize;
    IMemAllocCV2* a = g_pMemAllocCV2;
    if (!a) {
        a = CreateMemAllocCV2();
        g_pMemAllocCV2 = a;
    }
    a->Free(pObj);
}

static __forceinline void ReleaseSQDirectCV2(SQObjBaseCV2* pObj, size_t nSize) {
    typedef void (*FnDtor)(void*, s32);
    reinterpret_cast<FnDtor>(pObj->vtable[0])(pObj, 0);
    u64* pBucket = &g_nMemByBucketCV2[pObj->m_nBucket];
    g_nMemTotalCV2 -= nSize;
    *pBucket -= nSize;
    IMemAllocCV2* a = g_pMemAllocCV2;
    if (!a) {
        a = CreateMemAllocCV2();
        g_pMemAllocCV2 = a;
    }
    a->Free(pObj);
}

// @decomp va=0x140b1d9c0 symbol=SQArray_ReleaseCV2 status=cleaned name=SQArray::Release subsys=particles
extern "C" void SQArray_ReleaseCV2(SQObjBaseCV2* pObj) {
    ReleaseSQSharedCV2(pObj, 0x58);
}

// @decomp va=0x140b35c50 symbol=SQStructDef_ReleaseCV2 status=cleaned name=SQStructDef::Release subsys=particles
extern "C" void SQStructDef_ReleaseCV2(SQObjBaseCV2* pObj) {
    ReleaseSQSharedCV2(pObj, 0xA0);
}

// @decomp va=0x140b36ac0 symbol=SQTable_ReleaseCV2 status=cleaned name=SQTable::Release subsys=particles
extern "C" void SQTable_ReleaseCV2(SQObjBaseCV2* pObj) {
    ReleaseSQSharedCV2(pObj, 0x68);
}

// @decomp va=0x140b2bb10 symbol=SQClosure_ReleaseCV2 status=cleaned name=SQClosure::Release subsys=particles
extern "C" void SQClosure_ReleaseCV2(SQObjBaseCV2* pObj) {
    ReleaseSQDirectCV2(pObj, 0x78);
}

// @decomp va=0x140b2ed90 symbol=SQNativeClosure_ReleaseCV2 status=cleaned name=SQNativeClosure::Release subsys=particles
extern "C" void SQNativeClosure_ReleaseCV2(SQObjBaseCV2* pObj) {
    ReleaseSQDirectCV2(pObj, 0xA0);
}







static __forceinline size_t StrLenPlusOneCV2(const char* s) {
    if (!s) {
        return 0;
    }
    size_t n = 0;
    while (s[n] != 0) {
        ++n;
    }
    return n + 1;
}




// @decomp va=0x140b61590 symbol=EntCV2_ReleaseSlotAC0 status=cleaned name=EntCV2_ReleaseSlotAC0 subsys=particles
extern "C" s32 EntCV2_ReleaseSlotAC0(u8* pSelf) {
    if (g_bFlagCV2) {
        WarnCV2(g_szWarnFlagCV2);
        return 0;
    }
    s32 nSlot = *reinterpret_cast<s32*>(pSelf + 0xAC0);
    if (nSlot == 0x3FFF) {
        return 0;
    }
    if (CheckSlotCV2(nSlot) != 0x3FFF) {
        WarnCV2(g_szWarnA_CV2);
    }
    return ReleaseSlotCV2(nSlot);
}

// @decomp va=0x140b61600 symbol=EntCV2_ReleaseSlotAC4 status=cleaned name=EntCV2_ReleaseSlotAC4 subsys=particles
extern "C" s32 EntCV2_ReleaseSlotAC4(u8* pSelf) {
    if (g_bFlagCV2) {
        WarnCV2(g_szWarnFlagCV2);
        return 0;
    }
    s32 nSlot = *reinterpret_cast<s32*>(pSelf + 0xAC4);
    if (nSlot == 0x3FFF) {
        return 0;
    }
    if (CheckSlotCV2(nSlot) != 0x3FFF) {
        WarnCV2(g_szWarnB_CV2);
    }
    return ReleaseSlotCV2(nSlot);
}










