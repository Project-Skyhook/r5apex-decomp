// Squirrel object, vector, and struct-instance refcount helpers.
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

struct IMemAllocSQC {
    virtual void v0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void v4() = 0;
    virtual void Free(void*) = 0;
};

struct SQRefObjSQC {
    void** vtable;
    u32    m_nRefCount;
};

struct SQObjectSQC {
    u32 type;
    u32 pad04;
    union {
        s32          nInt;
        f32          flVal;
        SQRefObjSQC* pRef;
        u64          uVal;
    };
}; // size 0x10

struct SQVecItemSQC {
    SQObjectSQC val;
    u8          pad10[0x18];
}; // size 0x28

struct SQSharedStateSQC {
    u8  pad00[0x4258];
    void* m_pMgr;      // +0x4258
    u8  pad4260[0x4388 - 0x4260];
    typedef void (*FnPrint)(void*, const char*, ...);
    FnPrint m_pPrint;  // +0x4388
    typedef s32 (*FnTop)(void*);
    FnTop   m_pTop;    // +0x4390
    u8  pad4398[0x4430 - 0x4398];
    s32 m_nBucket;     // +0x4430
};

struct SQVM_SQC {
    u8                pad00[0x58];
    SQObjectSQC*      m_pStackBase;
    SQSharedStateSQC* m_pSS;
    u8                pad68[0x78 - 0x68];
    s32               m_nTop;
    u8                pad7C[0x88 - 0x7C];
    SQObjectSQC*      m_pStack;
};

struct SQArraySQC {
    u8           pad00[0x48];
    SQObjectSQC* m_pValues;
    s32          m_nSize;
};

struct SQVecSQC {
    s32          m_nBucket;
    u32          m_nPad04;
    SQObjectSQC* m_pVals;
    u32          m_nSize;
    u32          m_nAllocated;
};

struct SQVec28SQC {
    s32           m_nBucket;
    u32           m_nPad04;
    SQVecItemSQC* m_pVals;
    u32           m_nSize;
    u32           m_nAllocated;
};

extern "C" {
    extern IMemAllocSQC* g_pMemAllocSQC;
    extern IMemAllocSQC* CreateGlobalMemAllocSQC();
    extern u64 g_nMemTotalSQC;
    extern u64 g_nMemByBucketSQC[];
    extern const char g_szErrOOBSQC[];
    extern const char g_szErrEmptySQC[];
    extern const char g_szErrFmt1SQC[];
    extern const char g_szErrFmt2SQC[];
    extern const char g_szEmptyStrSQC[];
    extern const char g_szPrintFmtSQC[];

    extern void* SQReallocSQC(void* pOld, u32 nOldBytes, u32 nNewBytes, s32 nBucket);
    extern s32   SQThrowSQC(SQVM_SQC* vm, const char* fmt, ...);
    extern void* SQTableCreateSQC();
    extern void* SQTableInitSQC(void* pTbl, u32 nFlags);
    extern void  SQStructInstDtorSQC(void* pInst);
    extern void* SQArrayCreateSQC(void* pSS, s32 nSize);
    extern void* SQStrLookupSQC(s32 nId);
    extern void* SQStrTableAddSQC(void* pTbl, void* pStr, s32 nHash);
    extern s32   SQCheckFuncSQC();
    extern void  SQToStringSQC(SQVM_SQC* vm, SQObjectSQC* pSrc, SQObjectSQC* pDst);
    extern void  SQWarnCastSQC(SQVM_SQC* vm, const char* pszFmt, const char* pszArg, const char* pszStr);
    extern void  SQMgrDoASQC(void* pMgr, const char* pszStr);
    extern void  SQMgrDoBSQC(void* pMgr, const char* pszStr);
    extern s32   SQCheckArgsSQC(SQVM_SQC* vm, s32 nCount);
}

static __forceinline IMemAllocSQC* GetAllocSQC() {
    IMemAllocSQC* a = g_pMemAllocSQC;
    if (!a) {
        a = CreateGlobalMemAllocSQC();
        g_pMemAllocSQC = a;
    }
    return a;
}

static __forceinline void SQReleaseRefSQC(SQRefObjSQC* pRef) {
    if (--pRef->m_nRefCount == 0) {
        typedef void (*FnRelease)(SQRefObjSQC*);
        reinterpret_cast<FnRelease>(pRef->vtable[1])(pRef);
    }
}

static __forceinline void SQAssignSQC(SQObjectSQC* dst, const SQObjectSQC& src) {
    if (src.type & 0x08000000u) {
        ++src.pRef->m_nRefCount;
    }
    if (dst->type & 0x08000000u) {
        SQRefObjSQC* pOld = dst->pRef;
        *dst = src;
        SQReleaseRefSQC(pOld);
    } else {
        *dst = src;
    }
}

static __forceinline void SQAssignNoIncSQC(SQObjectSQC* dst, const SQObjectSQC& src) {
    if (dst->type & 0x08000000u) {
        SQRefObjSQC* pOld = dst->pRef;
        *dst = src;
        SQReleaseRefSQC(pOld);
    } else {
        *dst = src;
    }
}


struct SQStructDefSQC {
    u8          pad00[0x60];
    s32         m_nCount;
    u32         m_nPad64;
    SQObjectSQC m_Obj;
};




// @decomp va=0x140b2d6c0 symbol=SQWeakRefSQC_Release status=cleaned name=SQWeakRefSQC_Release subsys=particles
struct SQWeakRefSQC {
    void**      vtable;
    u8          pad08[0x18 - 0x08];
    s32         m_nBucket;
    u8          pad1C[0x28 - 0x1C];
    SQObjectSQC m_Obj;
};

extern "C" void SQWeakRefSQC_Release(SQWeakRefSQC* pWeak) {
    if (pWeak->m_Obj.type & 0x08000000u) {
        u8* pTarget = reinterpret_cast<u8*>(pWeak->m_Obj.pRef);
        *reinterpret_cast<void**>(pTarget + 0x10) = nullptr;
    }
    typedef void (*FnDtor)(SQWeakRefSQC*, s32);
    reinterpret_cast<FnDtor>(pWeak->vtable[0])(pWeak, 0);
    s32 nBucket = pWeak->m_nBucket;
    g_nMemByBucketSQC[nBucket] -= 0x38;
    g_nMemTotalSQC -= 0x38;
    GetAllocSQC()->Free(pWeak);
}

struct SQStructInstSQC {
    u8                pad00[0x38];
    SQSharedStateSQC* m_pSS;
    s32               m_nFieldCount;
    u32               m_nPad44;
    SQObjectSQC       m_Fields[1];
};












