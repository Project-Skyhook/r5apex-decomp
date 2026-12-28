// Repetitive small accessor and mutator clusters.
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

struct CNotifyFloatES {
    u8  pad00[0x5A90];
    void** vtable; // +0x5A90
    u8  pad5A98[0x30];
    f32 m_flA;     // +0x5AC8
    f32 m_flB;     // +0x5ACC
    f32 m_flC;     // +0x5AD0
};

struct CFieldEntryES {
    u8  pad00[0x5C];
    u32 m_nVal5C;
    u32 m_nVal60;
};

struct CFieldWrapES {
    CFieldEntryES* m_pEntry;
};

extern "C" {
    extern s32 g_nArrCountES;
    extern u8** g_ppArrES;
    extern const char g_pszErrArrES[];
    extern const char g_pszErrNullES[];
    extern u8 g_FieldDictES[];

    extern void WarnES(const char* fmt, ...);
    extern CFieldWrapES* LookupFieldES(void* pDict, const char* pszKey, void* pDict2);
    extern void UpdateBoundsES(u8* pObj);
    extern void UpdateAltES(u8* pObj);
}

static __forceinline void NotifyES(CNotifyFloatES* pObj, f32* pField) {
    typedef void (*FnNotify)(void*, void*);
    FnNotify fn = reinterpret_cast<FnNotify>(pObj->vtable[0]);
    fn(&pObj->vtable, pField);
}

static __forceinline bool TickFloatES(f32* pField, f32 dt, s32 nOff) {
    f32 flOld = *pField;
    f32 flNew = flOld - dt;
    if (flOld != flNew) {
        u8* pSub = reinterpret_cast<u8*>(pField) - nOff;
        typedef void (*FnNotify)(void*, void*);
        FnNotify fn = **reinterpret_cast<FnNotify**>(pSub);
        fn(pSub, pField);
        *pField = flNew;
        flOld = flNew;
    }
    if (flOld < 0.0f) {
        u8* pSub = reinterpret_cast<u8*>(pField) - nOff;
        typedef void (*FnNotify)(void*, void*);
        FnNotify fn = **reinterpret_cast<FnNotify**>(pSub);
        fn(pSub, pField);
        *pField = 0.0f;
        return false;
    }
    return true;
}

// @decomp va=0x140be8f50 symbol=EntES_TickFloat5AC8 status=cleaned name=EntES_TickFloat5AC8 subsys=particles
extern "C" bool EntES_TickFloat5AC8(CNotifyFloatES* pObj, f32 dt) {
    return TickFloatES(&pObj->m_flA, dt, 0x38);
}

// @decomp va=0x140be8fc0 symbol=EntES_TickFloat5ACC status=cleaned name=EntES_TickFloat5ACC subsys=particles
extern "C" bool EntES_TickFloat5ACC(CNotifyFloatES* pObj, f32 dt) {
    return TickFloatES(&pObj->m_flB, dt, 0x3C);
}

// @decomp va=0x140be9030 symbol=EntES_TickFloat5AD0 status=cleaned name=EntES_TickFloat5AD0 subsys=particles
extern "C" bool EntES_TickFloat5AD0(CNotifyFloatES* pObj, f32 dt) {
    return TickFloatES(&pObj->m_flC, dt, 0x40);
}

// @decomp va=0x140bb56e0 symbol=TableES_GetC64 status=cleaned name=TableES_GetC64 subsys=particles
extern "C" s32 TableES_GetC64(s32 nIdx) {
    if (nIdx >= 0 && nIdx < g_nArrCountES) {
        return *reinterpret_cast<s32*>(g_ppArrES[nIdx] + 0xC64);
    }
    WarnES(g_pszErrArrES, nIdx);
    return 0;
}

// @decomp va=0x140bb5720 symbol=TableES_GetC68 status=cleaned name=TableES_GetC68 subsys=particles
extern "C" s32 TableES_GetC68(s32 nIdx) {
    if (nIdx >= 0 && nIdx < g_nArrCountES) {
        return *reinterpret_cast<s32*>(g_ppArrES[nIdx] + 0xC68);
    }
    WarnES(g_pszErrArrES, nIdx);
    return 0;
}

// @decomp va=0x140bb5760 symbol=TableES_GetC6C status=cleaned name=TableES_GetC6C subsys=particles
extern "C" s32 TableES_GetC6C(s32 nIdx) {
    if (nIdx >= 0 && nIdx < g_nArrCountES) {
        return *reinterpret_cast<s32*>(g_ppArrES[nIdx] + 0xC6C);
    }
    WarnES(g_pszErrArrES, nIdx);
    return 0;
}

// @decomp va=0x140bb57a0 symbol=TableES_GetC70 status=cleaned name=TableES_GetC70 subsys=particles
extern "C" s32 TableES_GetC70(s32 nIdx) {
    if (nIdx >= 0 && nIdx < g_nArrCountES) {
        return *reinterpret_cast<s32*>(g_ppArrES[nIdx] + 0xC70);
    }
    WarnES(g_pszErrArrES, nIdx);
    return 0;
}






