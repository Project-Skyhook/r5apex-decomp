// Particle and shared 1-call pure-integer helper functions.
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


