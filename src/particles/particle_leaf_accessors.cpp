#include "game/shared/collision_transform.h"
// Pure-leaf particle, physics, bounds, math, and accessor helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "vscript/script_diagnostics.h"
#include <stdint.h>
#include <stddef.h>
#include <math.h>
#include <intrin.h>

// --- particles_exact_small ---
namespace detail_particles_exact_small
{
// Repetitive small accessor and mutator clusters.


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
    DevWarning_8ddb70(g_pszErrArrES, nIdx);
    return 0;
}

// @decomp va=0x140bb5720 symbol=TableES_GetC68 status=cleaned name=TableES_GetC68 subsys=particles
extern "C" s32 TableES_GetC68(s32 nIdx) {
    if (nIdx >= 0 && nIdx < g_nArrCountES) {
        return *reinterpret_cast<s32*>(g_ppArrES[nIdx] + 0xC68);
    }
    DevWarning_8ddb70(g_pszErrArrES, nIdx);
    return 0;
}

// @decomp va=0x140bb5760 symbol=TableES_GetC6C status=cleaned name=TableES_GetC6C subsys=particles
extern "C" s32 TableES_GetC6C(s32 nIdx) {
    if (nIdx >= 0 && nIdx < g_nArrCountES) {
        return *reinterpret_cast<s32*>(g_ppArrES[nIdx] + 0xC6C);
    }
    DevWarning_8ddb70(g_pszErrArrES, nIdx);
    return 0;
}

// @decomp va=0x140bb57a0 symbol=TableES_GetC70 status=cleaned name=TableES_GetC70 subsys=particles
extern "C" s32 TableES_GetC70(s32 nIdx) {
    if (nIdx >= 0 && nIdx < g_nArrCountES) {
        return *reinterpret_cast<s32*>(g_ppArrES[nIdx] + 0xC70);
    }
    DevWarning_8ddb70(g_pszErrArrES, nIdx);
    return 0;
}
} // namespace detail_particles_exact_small

// --- particles_gold_leaves1 ---
namespace detail_particles_gold_leaves1
{
// Pure-leaf particle, physics, bounds, handle-list, and math helper functions.


struct Vec3GL1
{
    f32 x, y, z;
};

struct EntInfoGL1
{
    void* m_pEntity;
    u32 m_nSerial;
    u8 _pad0c[0x24];
}; // size 0x30

struct Mat3x4GL1
{
    f32 m[3][4];
};

struct CGlobalVarsGL1
{
    u8 _pad00[0x10];
    f32 curtime;      // +0x10
    u8 _pad14[0x14];
    f32 fl28;         // +0x28
    u8 _pad2c[0x04];
    f32 fl30;         // +0x30
    u8 _pad34[0x10];
    f32 fl44;         // +0x44
};

struct CCollisionSweepGL1
{
    f32 pos[3];       // +0x00
    f32 radius;       // +0x0c
};

struct CBoxOutGL1
{
    f32 mins[3];      // +0x00
    f32 maxs[3];      // +0x0c
};

struct CCapsuleGL1
{
    f32 origin[3];    // +0x00
    f32 radius;       // +0x0c
    f32 dirScaled[3]; // +0x10
    f32 halfHeight;   // +0x1c
    f32 dir[3];       // +0x20
    f32 rSq;          // +0x2c
    f32 col0[3];      // +0x30
    f32 col1[3];      // +0x3c
};

struct CStdStringGL1
{
    union {
        char buf[16];
        const char* ptr;
    } u;              // +0x00
    size_t len;       // +0x10
    size_t cap;       // +0x18

    __forceinline const char* c_str() const
    {
        return (cap < 16) ? u.buf : u.ptr;
    }
};

struct CStrMapNodeGL1
{
    CStrMapNodeGL1* left;   // +0x00
    CStrMapNodeGL1* parent; // +0x08
    CStrMapNodeGL1* right;  // +0x10
    u8 color;               // +0x18
    u8 isNil;               // +0x19
    u8 _pad1a[6];
    CStdStringGL1 key;      // +0x20
};

struct CStrMapGL1
{
    CStrMapNodeGL1* head;
};

struct CFreeNodeGL1
{
    u32 handle;         // +0x00
    u32 _pad04;
    CFreeNodeGL1* next; // +0x08
};

struct CFreeListGL1
{
    s32 count;          // +0x00
    u32 _pad04;
    CFreeNodeGL1* head; // +0x08
};

struct CEntLinkGL1
{
    void* pEnt;         // +0x00
    u32 serial;         // +0x08
    u32 _pad0c;
    CEntLinkGL1* next;  // +0x10
    CEntLinkGL1* prev;  // +0x18
    u8 _pad20[0x10];
}; // size 0x30

struct CPartLinkGL1
{
    CPartLinkGL1* pEnt; // +0x00
    u8 _pad08[0x08];
    CPartLinkGL1* next; // +0x10
};

struct CPartOwnerGL1
{
    u8 _pad00[0x48];
    CPartLinkGL1* head; // +0x48
};

struct CPartNodeGL1
{
    u8 _pad00[0x40];
    CPartOwnerGL1* a;   // +0x40
    void* pa;           // +0x48
    u8 _pad50[0x08];
    CPartOwnerGL1* b;   // +0x58
    void* pb;           // +0x60
};

struct CShortNodeGL1
{
    u8 _pad00[0x08];
    u16 prev;           // +0x08
    u16 next;           // +0x0a
    u8 _pad0c[0x04];
}; // size 0x10

struct CPhysPairGL1
{
    u8 _pad00[0x98];
    Vec3GL1 a;          // +0x98
    Vec3GL1 b;          // +0xa4
};

struct CMoveEntLinkGL1
{
    u8 _pad00[0xa0];
    CMoveEntLinkGL1* next; // +0xa0
    CMoveEntLinkGL1* prev; // +0xa8
    s16 bucket;            // +0xb0
};

struct CBucketGL1
{
    u8 _pad00[0x20];
    CMoveEntLinkGL1* head; // +0x20
    u8 _pad28[0x08];
}; // size 0x28

struct CIntHandlePairGL1
{
    s32 key;
    u32 handle;
};

struct CControlPointGL1
{
    Vec3GL1 pos;        // +0x00
    Vec3GL1 prevPos;    // +0x0c
    u8 _pad18[0x58];
}; // size 0x70

struct CPartCollGL1
{
    u8 _pad00[0x6c];
    f32 dt;             // +0x6c
    u8 _pad70[0xdc];
    s32 highestCP;      // +0x14c
    CControlPointGL1* cps; // +0x150
};

struct CAttachNodeGL1
{
    void* _p0;
    u8* raw;            // +0x08
    u8 _pad10[0x08];
}; // size 0x18

struct CAttachHolderGL1
{
    u8 _pad00[0x08];
    CAttachNodeGL1* nodes; // +0x08
    u8 _pad10[0x10];
    s32 count;             // +0x20
};

extern "C" {
extern EntInfoGL1 g_EntList_14241f1a8[];
extern CGlobalVarsGL1* g_pGlobals_14d4ec368;
extern const f32 g_flOne_1415bb7f0;
extern const f32 g_flHalf_1415bb59c;
extern const f32 g_flPad_1415bb3c0;
extern const f32 g_flEps_1415bb2a0;
extern const f32 g_flTwo_1415bbcb8;
extern const f32 g_flEps2_1415bb238;
extern const f32 g_flPointTwoFive_1415bc4b8;
extern const f64 g_dSignMask_1415bdce0;
extern CFreeListGL1* g_pFreeList_14d4ecbc0;
extern s32 g_nFreeCount_1423a218c;
extern CEntLinkGL1* g_pFreeHead_1423a21a0;
extern CEntLinkGL1* g_pActiveTail_14271f1a8;
extern CEntLinkGL1* g_pActiveHead_14271f1b0;
extern void* g_pEntMgr_14241f1a0;
extern u8* g_pEntMgrInst_14241f1a0_ptr;
extern u32 g_nOffBase_1423864ac;
extern u32 g_nOffA_142387e38;
extern u32 g_nOffB_142387d60;
extern u16 g_nMaxShort_14236f1b8;
extern u16 g_nCurShort_14236f1cc;
extern CShortNodeGL1* g_pShortNodes_14236f1b0;
extern u16 g_nShortHead_14236f1c8;
extern u16 g_nShortTail_14236f1ca;
extern u16 g_nShortCount_14236f1d0;
extern CBucketGL1* g_pBuckets_149587418;
extern const f32 g_flZeroVec_1427715060;
extern u8 g_bInit_142a30b7e8;
extern const char g_szClass_14143f318[];
extern const char g_szName_14143f328[];
extern u8 g_RegObj_142348d70[];
extern void RegInit_1410987f0(void*, void*);
extern void Msg_1408ddb70(const char*, ...);
extern void* g_pUnk1_14234a6c8;
extern const char g_szLog1_14143d770[];
extern const char* g_pszNames_14131af90[];
extern u8 g_FlagObj_141433428[];
extern void DirtyCall_140d36a30(void*);
extern void LeafCall_140cccca0(void*);
}

static __forceinline void* ResolveEntGL1(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntInfoGL1* p = &g_EntList_14241f1a8[h & 0xffffu];
    return (p->m_nSerial == (h >> 16)) ? p->m_pEntity : nullptr;
}












// @decomp va=0x140f6e480 symbol=PartNode_UnlinkBothGL1 status=cleaned name=sub_140f6e480 subsys=particles
extern "C" void PartNode_UnlinkBothGL1(CPartNodeGL1* pNode)
{
    if (pNode->a)
    {
        CPartLinkGL1* pPrev = nullptr;
        for (CPartLinkGL1* pCur = pNode->a->head; pCur; pCur = pCur->next)
        {
            if (pCur->pEnt == reinterpret_cast<CPartLinkGL1*>(pNode))
            {
                if (pPrev)
                    pPrev->next = pCur->next;
                else
                    pNode->a->head = pCur->next;
                break;
            }
            pPrev = pCur;
        }
    }
    if (pNode->b)
    {
        CPartLinkGL1* pPrev = nullptr;
        for (CPartLinkGL1* pCur = pNode->b->head; pCur; pCur = pCur->next)
        {
            if (pCur->pEnt == reinterpret_cast<CPartLinkGL1*>(pNode))
            {
                if (pPrev)
                    pPrev->next = pCur->next;
                else
                    pNode->b->head = pCur->next;
                break;
            }
            pPrev = pCur;
        }
    }
    pNode->a = nullptr;
    pNode->pa = nullptr;
    pNode->b = nullptr;
    pNode->pb = nullptr;
}




// @decomp va=0x140f779f0 symbol=PhysPair_SetType1GL1 status=cleaned name=sub_140f779f0 subsys=particles
extern "C" void PhysPair_SetType1GL1(void* pUnused, u64* pOut)
{
    (void)pUnused;
    *pOut = 1;
}


// @decomp va=0x140f77a40 symbol=PhysPair_SetType3GL1 status=cleaned name=sub_140f77a40 subsys=particles
extern "C" void PhysPair_SetType3GL1(void* pUnused, u64* pOut)
{
    (void)pUnused;
    *pOut = 3;
}











// @decomp va=0x140b48720 symbol=CallMode1GL1 status=cleaned name=sub_140b48720 subsys=particles
extern "C" void CallMode1GL1(void* pSelf, void* pArg)
{
    extern void ModeCall_140b48690(void*, void*, s32);
    ModeCall_140b48690(pSelf, pArg, 1);
}

// @decomp va=0x140b48730 symbol=CallMode2GL1 status=cleaned name=sub_140b48730 subsys=particles
extern "C" void CallMode2GL1(void* pSelf, void* pArg)
{
    extern void ModeCall_140b48690(void*, void*, s32);
    ModeCall_140b48690(pSelf, pArg, 2);
}

static __forceinline s32 StrCmpGL1(const char* a, const char* b)
{
    for (;;)
    {
        u8 ca = static_cast<u8>(*a);
        u8 cb = static_cast<u8>(*b);
        if (ca != cb)
            return (ca < cb) ? -1 : 1;
        if (!ca)
            return 0;
        ++a;
        ++b;
    }
}










// @decomp va=0x140b75320 symbol=CheckEntKindGL1 status=cleaned name=sub_140b75320 subsys=particles
extern "C" bool CheckEntKindGL1(const CollisionTransform::CollisionProperty* pSelf)
{
    u8 nKind = pSelf->kind;
    if (nKind == 0 || nKind == 2 || nKind == 10 || nKind == 11)
    {
        u8* pEnt = reinterpret_cast<u8*>(pSelf->entity);
        if (!reinterpret_cast<bool(*)(u8*)>((*reinterpret_cast<void***>(pEnt))[0x2e8 / 8])(pEnt))
        {
            u8* pEnt2 = reinterpret_cast<u8*>(pSelf->entity);
            reinterpret_cast<bool(*)(u8*)>((*reinterpret_cast<void***>(pEnt2))[0x230 / 8])(pEnt2);
        }
        if (pSelf->kind == 11)
        {
            u8* pEnt3 = reinterpret_cast<u8*>(pSelf->entity);
            if (reinterpret_cast<void*(*)(u8*)>((*reinterpret_cast<void***>(pEnt3))[0x298 / 8])(pEnt3))
                return true;
        }
        return false;
    }
    return true;
}
} // namespace detail_particles_gold_leaves1

// --- particles_leaf_small1 ---
namespace detail_particles_leaf_small1
{
// Small leaf and trivial accessor functions in particles and shared code.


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
} // namespace detail_particles_leaf_small1

// --- particles_pureint2 ---
namespace detail_particles_pureint2
{
// Particle and shared 1-call pure-integer helper functions.


typedef int8_t   s8;
typedef uint8_t  u8;
typedef int16_t  s16;
typedef uint16_t u16;
typedef int32_t  s32;
typedef uint32_t u32;
typedef int64_t  s64;
typedef uint64_t u64;

struct CEntInfoPI2 {
    void* pEntity;
    s32   nSerial;
    s32   nPad0C;
    void* pPrev;
    void* pNext;
    u8    pad20[0x10];
}; // size 0x30

struct CEntityHandlePI2 {
    u32 m_Index;
    __forceinline void* Get() const;
};

struct CNetworkEntityPI2 {
    u8  pad00[0x58];
    s16 m_nEdict;
};

struct CDirtyFlagTablePI2 {
    u8  pad00[0x40];
    s16 m_Flags[1];
};

struct CServerGameEntsStatePI2 {
    u8                 pad00[0x78];
    CDirtyFlagTablePI2* pEdicts;
};

struct SQRefObjPI2 {
    void** vtable;
    u32    m_nRefCount;
};

struct SQObjectPI2 {
    u32 type;
    u32 pad04;
    union {
        s32          nInt;
        SQRefObjPI2* pRef;
        u64          uVal;
    };
}; // size 0x10

struct EventFieldPI2 {
    u32 m_nType;
    u32 m_nPad04;
    union {
        s32         m_nInt;
        const char* m_pszStr;
        u64         m_uVal;
    };
}; // size 0x10

extern "C" {
    extern CEntInfoPI2 g_EntityListPI2[];
    extern CServerGameEntsStatePI2* g_pGameEntsPI2;
    extern void* g_pGameRulesPI2;
    extern void* g_pGlobalVarsPI2;
    extern void* g_pEventMgrPI2;
    extern void* g_pModelTablePI2;
    extern void* g_pPartMgrPI2;
    extern const char g_szWarnBadIdxPI2[];
    extern const char g_szWarnHasOwnerPI2[];

    extern void* EntPI2_GetOriginFrom(void* pEnt);
    extern void  EntPI2_UpdateBounds(void* pEnt);
    extern void* EntPI2_GetWeaponOwner(void* pEnt);
    extern bool  TeamPI2_IsSpecialPair(u32 a, u32 b);
    extern s32   EntPI2_CountMatching(void* pOwner, s32 nType, void* pBuf, s32 nMax);
    extern void  EventMgrPI2_Fire(void* pMgr, void* pNull, EventFieldPI2* pFields, s32 nCount, u64 z1, u64 z2);
    extern s32   EntPI2_GetWeaponState(void* pOwner, void* pSelf);
    extern void  WarnPI2(const char* fmt, ...);
    extern void  EntPI2_SetSlotState(void* pSelf, s32 idx, s32 val);
    extern bool  EntPI2_CanToggle(void* pSelf);
    extern void  EntPI2_EnableFlag(void* pSelf, s32 flag);
    extern void  PartPI2_UpdateRoot(void* pRoot);
    extern void  PartPI2_SyncNode(void* pNode);
}

__forceinline void* CEntityHandlePI2::Get() const {
    if (m_Index == 0xFFFFFFFFu) {
        return nullptr;
    }
    const CEntInfoPI2* pInfo = &g_EntityListPI2[m_Index & 0xFFFFu];
    if (pInfo->nSerial != static_cast<s32>(m_Index >> 16)) {
        return nullptr;
    }
    return pInfo->pEntity;
}

static __forceinline void MarkNetworkDirtyPI2(CNetworkEntityPI2* pEnt) {
    if (pEnt->m_nEdict != -1) {
        _InterlockedOr16(&g_pGameEntsPI2->pEdicts->m_Flags[pEnt->m_nEdict], 0x200);
    }
}


static __forceinline bool HasSpecialFlagPI2(const u8* pOwner) {
    s32 nIdx = *reinterpret_cast<const s32*>(pOwner + 0x1324);
    if (nIdx >= 0 && static_cast<const u8*>(*reinterpret_cast<const void* const*>(pOwner + 0x15A8))[static_cast<s64>(nIdx) * 0x100 + 0x578A4] != 0) {
        return true;
    }
    return *reinterpret_cast<const u16*>(pOwner + 0x2776) != 0;
}




struct TreeNodePI2 {
    u8  pad00[0x08];
    u32 m_nKeyFlags;
    u8  pad0C[0x1C - 0x0C];
    s32 m_nLeft;
    s32 m_nRight;
    u8  pad24[4];
}; // size 0x28
struct TreePI2 {
    u8           pad00[0x18];
    TreeNodePI2* m_pNodes;
};



// @decomp va=0x140b148b0 symbol=PartPI2_DispatchOpGroup status=cleaned name=PartPI2_DispatchOpGroup subsys=particles
struct PartOpItemPI2 {
    u8* m_pOwner;
    u64 m_u08;
    u16 m_nSlot;
    u16 m_nGroup;
    u32 m_nPad14;
}; // size 0x18

extern "C" void PartPI2_DispatchOpGroup(void* pUnused, PartOpItemPI2** ppCur, PartOpItemPI2* pEnd, void* pCtx) {
    PartOpItemPI2* pItem = *ppCur;
    u16 nGroup = pItem->m_nGroup;
    do {
        u16 nSlot = pItem->m_nSlot;
        u8* pOwner = pItem->m_pOwner;
        u8* pInfo = *reinterpret_cast<u8**>(pOwner + 0x98);
        u8* pObj = (*reinterpret_cast<u8***>(pInfo + 0x228))[nSlot];
        u8* pOff = (*reinterpret_cast<u8***>(pInfo + 0x328))[nSlot];
        u8* pData = pOff + *reinterpret_cast<u64*>(pOwner + 0x160);
        typedef void (*FnOp)(void*, void*, void*, void*, void*);
        FnOp fn = *reinterpret_cast<FnOp*>(*reinterpret_cast<u8**>(pObj) + 0x190);
        fn(pObj, pCtx, pOwner, pInfo + 0x50, pData);
        *ppCur += 1;
        pItem = *ppCur;
    } while (pItem != pEnd && pItem->m_nGroup == nGroup);
}


// @decomp va=0x140b345b0 symbol=SQListPI2_PushFront status=cleaned name=SQListPI2_PushFront subsys=particles
struct SQNodePI2 {
    SQObjectPI2 m_Val;
    u32         m_nPad10;
    u8          m_bFlag14;
    u8          m_pad15[3];
    SQNodePI2*  m_pNext;
};

struct SQListPI2 {
    u32         m_n00;
    s32         m_nCount;
    u64         m_u08;
    SQNodePI2*  m_pFree;
    SQNodePI2** m_ppBuckets;
};

extern "C" SQNodePI2* SQListPI2_PushFront(SQListPI2* pList, s64 nBucket, const SQObjectPI2* pVal) {
    SQNodePI2* pOld = pList->m_ppBuckets[nBucket];
    SQNodePI2* pNode = pList->m_pFree;
    if (pVal->type & 0x08000000u) {
        ++pVal->pRef->m_nRefCount;
    }
    if (pNode->m_Val.type & 0x08000000u) {
        SQRefObjPI2* pRef = pNode->m_Val.pRef;
        pNode->m_Val = *pVal;
        if (--pRef->m_nRefCount == 0) {
            typedef void (*FnRelease)(SQRefObjPI2*);
            reinterpret_cast<FnRelease>(pRef->vtable[1])(pRef);
        }
    } else {
        pNode->m_Val = *pVal;
    }
    pNode->m_bFlag14 = 0;
    pList->m_ppBuckets[nBucket] = pNode;
    pList->m_pFree = pList->m_pFree->m_pNext;
    pNode->m_pNext = pOld;
    ++pList->m_nCount;
    return pNode;
}

struct SQLinkOwnerPI2 {
    u8         pad00[0x4288];
    void*      m_pHead;
};
struct SQLinkNodePI2 {
    u8              pad00[0x08];
    u32             m_nFlags : 31;
    u32             m_bRemoved : 1;
    u8              pad0C[0x28 - 0x0C];
    SQLinkNodePI2*  m_pNext;
    SQLinkNodePI2*  m_pPrev;
    SQLinkOwnerPI2* m_pOwner;
    void*           m_pListener;
};


// @decomp va=0x140b592d0 symbol=EntPI2_IsSpecialWeaponMode status=cleaned name=EntPI2_IsSpecialWeaponMode subsys=particles
extern "C" bool EntPI2_IsSpecialWeaponMode(u8* pSelf) {
    s32 nMode = *reinterpret_cast<s32*>(pSelf + 0x275C);
    if (nMode != 0) {
        return nMode == 3;
    }
    void* pOwner = reinterpret_cast<CEntityHandlePI2*>(pSelf + 0x11F0)->Get();
    if (pOwner && EntPI2_GetWeaponState(pOwner, pSelf) == 1) {
        return true;
    }
    u16 nIdx = *reinterpret_cast<u16*>(pSelf + 0x2948);
    u8* pEntry = *reinterpret_cast<u8**>(static_cast<u8*>(g_pModelTablePI2) + static_cast<u64>(nIdx) * 0x18 + 0x10);
    return *reinterpret_cast<s32*>(pEntry + 0x264) == 2;
}


// @decomp va=0x140b5a660 symbol=EntPI2_SetToggleBit2 status=cleaned name=EntPI2_SetToggleBit2 subsys=particles
extern "C" void EntPI2_SetToggleBit2(u8* pSelf, bool bEnable) {
    if (!EntPI2_CanToggle(pSelf)) {
        return;
    }
    if (bEnable) {
        EntPI2_EnableFlag(pSelf, 2);
        return;
    }
    u32 nFlags = *reinterpret_cast<u32*>(pSelf + 0xC8);
    if ((nFlags & 2) != 0) {
        u32 nNew = nFlags & ~2u;
        if (nFlags != nNew) {
            MarkNetworkDirtyPI2(reinterpret_cast<CNetworkEntityPI2*>(pSelf));
            *reinterpret_cast<u32*>(pSelf + 0xC8) = nNew;
        }
    }
}
} // namespace detail_particles_pureint2

// --- particles_xmm1 ---
namespace detail_particles_xmm1
{
// Zero-call math, quaternion, matrix, and geometry leaf functions.


extern "C" f32 FastAtan2XM1(f32 y, f32 x);

struct Vec3XM1 { f32 x, y, z; };
struct QuatXM1 { f32 w, x, y, z; }; // note: w at +0x00, x +0x04, y +0x08, z +0x0c

struct Mat3x3XM1
{
    f32 m[3][4];
};

extern f32 g_flMinNormXM1;
extern f32 g_flEpsXM1;
extern f32 g_flNegEpsXM1;

extern "C" {

// ---------------------------------------------------------------------------
// 0x140f797a0 (305B) Quaternion (w,x,y,z) to 3x3 matrix (row stride 16)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f79ad0 (259B) Quat derivative (0.5 * omega * q)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f78650 (305B) Combine weighted state block (0x50 bytes)
// ---------------------------------------------------------------------------
struct MassStateXM1
{
    f32 mass;           // +0x00
    f32 pad04[3];
    Vec3XM1 com;        // +0x10
    f32 pad1c;
    f32 vals[12];       // +0x20..0x4c
};


// ---------------------------------------------------------------------------
// 0x140f75280 (327B) Transform two constraint vectors
// ---------------------------------------------------------------------------
struct BodyXformXM1
{
    u8 _pad00[0x60];
    f32 m[3][4];        // +0x60
};

struct JointObjXM1
{
    u8 _pad00[0x40];
    BodyXformXM1* pA;   // +0x40
    u8 _pad48[0x10];
    BodyXformXM1* pB;   // +0x58
    u8 _pad60[0x60];
    Vec3XM1 vA;         // +0xc0
    u8 _padCC[0x04];
    Vec3XM1 vB;         // +0xd0
};


// ---------------------------------------------------------------------------
// 0x140f74a90 (380B)
// ---------------------------------------------------------------------------
struct JointAngleObjXM1
{
    u8 _pad00[0x40];
    BodyXformXM1* pA;   // +0x40
    u8 _pad48[0x10];
    BodyXformXM1* pB;   // +0x58
    u8 _pad60[0x70];
    Vec3XM1 vB;         // +0xd0
    u8 _padDC[0x14];
    Vec3XM1 axis1;      // +0xf0
    u8 _padFC[0x04];
    Vec3XM1 axis2;      // +0x100
};


// ---------------------------------------------------------------------------
// 0x140f703e0 (323B) Sphere-sphere overlap & contact info
// ---------------------------------------------------------------------------
struct SphereContactXM1
{
    Vec3XM1 point;      // +0x00
    f32 pad0c;
    Vec3XM1 normal;     // +0x10
    f32 pad1c;
    f32 depth;          // +0x20
};


// ---------------------------------------------------------------------------
// 0x140f70530 (338B) Closest points params between two lines
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f4d8f0 (291B) Weighted normalized half-vector (2D->3D)
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f434c0 (297B) Point-in-triangle-2D barycentric Z interpolation
// ---------------------------------------------------------------------------
// @decomp va=0x140f434c0 symbol=Tri2D_SampleHeightXM1 status=cleaned name=Tri2D_SampleHeightXM1 subsys=particles
bool Tri2D_SampleHeightXM1(
    const Vec3XM1* p,
    const Vec3XM1* a, const Vec3XM1* b, const Vec3XM1* c,
    f32* outZ)
{
    f32 abx = b->x - a->x;
    f32 aby = b->y - a->y;
    f32 acx = c->x - a->x;
    f32 acy = c->y - a->y;
    f32 area = acy * abx - acx * aby;
    if (area < 1e-3f)
        return false;

    f32 invArea = 1.0f / area;
    f32 v = ((p->y - a->y) * abx - (p->x - a->x) * aby) * invArea;
    f32 u = ((p->y - b->y) * (c->x - b->x) - (p->x - b->x) * (c->y - b->y)) * invArea;
    f32 w = 1.0f - (u + v);
    if (v > g_flNegEpsXM1 && u > g_flNegEpsXM1 && w > g_flNegEpsXM1)
    {
        *outZ = w * b->z + u * a->z + v * c->z;
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------------
// 0x140f43c80 (268B) Polyline lerp with sqrt blend
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f59d80 (305B) OBB vs 3 slabs classify
// ---------------------------------------------------------------------------
struct OBBXM1
{
    Vec3XM1 axes[3];    // +0x00, +0x10, +0x20
    f32 half[3];        // +0x0c, +0x1c, +0x2c
    Vec3XM1 center;     // +0x30
};

struct RawPlaneXM1
{
    Vec3XM1 n;
    f32 d;
};

struct BoxPlaneSetXM1
{
    RawPlaneXM1 planes[3]; // +0x00..0x2f
    Vec3XM1 extents;       // +0x30
};


// ---------------------------------------------------------------------------
// 0x140f4f7d0 (374B) Build orthonormal tangent perpendicular to normal
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// 0x140f74c10 (337B) Init joint limits & matrices
// ---------------------------------------------------------------------------
struct JointDefXM1
{
    u8 _pad00[0x30];
    s32 a30;            // +0x30
    s32 a34;            // +0x34
};

struct JointLimitInitXM1
{
    JointDefXM1* def;   // +0x00
    u8 _pad08[0x28];
    u32 flags30;        // +0x30
    u8 _pad34[0x6c];
    u64 qA0[20];        // +0xa0..0x13f
    u8 raw[0x30];       // +0x140..0x16f
};

extern f32 g_flLimitScaleXM1;


// ---------------------------------------------------------------------------
// 0x140f749e0 (174B)
// ---------------------------------------------------------------------------
struct ConstraintStateXM1
{
    u8 _pad00[0x98];
    s32 m_nMode;        // +0x98
    u8 _pad9c[0x64];
    u32 m_fFlags;       // +0x100
    f32 m_flA;          // +0x104
    f32 m_flB;          // +0x108
};


} // extern "C"
} // namespace detail_particles_xmm1



namespace ParticleState
{
struct Definition
{
    bool active;
    byte data[0x28 - 1];
    int index;
};

// @decomp va=0x140b107b0 symbol=IsActive_140B107B0 status=cleaned name=IsActive subsys=particles
extern "C" DECOMP_NOINLINE bool IsActive_140B107B0(const Definition* def)
{
    return def->active;
}
} // namespace ParticleState
