// Small scalar particle, studio, entity, memory-purge, and movement helpers.
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include <intrin.h>

struct IMemAllocS2
{
    void** vtable;
};

struct EntHandleEntryS2
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 _pad0c[0x24];
}; // size 0x30

struct CDirtyFlagTableS2
{
    u8 _pad00[0x40];
    s16 m_Flags[1]; // +0x40
};

struct CNetGlobalsS2
{
    u8 _pad00[0x78];
    CDirtyFlagTableS2* m_pDirtyTbl; // +0x78
};

struct CModelInfoS2
{
    void** vtable;
};

struct CUtlMemRawS2
{
    void* m_pMemory;        // +0x00
    s32 m_nAllocationCount; // +0x08
    s32 m_nGrowSize;        // +0x0c
    s64 m_nFlags10;         // +0x10
};

struct CUtlVecPurge00
{
    void* m_pMemory;        // +0x00
    s32 m_nAllocationCount; // +0x08
    s32 m_nGrowSize;        // +0x0c
    s64 m_nFlags10;         // +0x10
    s32 m_nSize;            // +0x18
};

struct CUtlVecPurge08
{
    void* _p0;              // +0x00
    void* m_pMemory;        // +0x08
    s32 m_nAllocationCount; // +0x10
    s32 m_nGrowSize;        // +0x14
    s64 m_nFlags18;         // +0x18
    s32 m_nSize;            // +0x20
};

struct CObjF59
{
    u8 _pad00[0x30];
    void* m_p30;
    void* m_p38;
};

struct CObjB0c
{
    void* _p0;              // +0x00
    void* m_pMem08;         // +0x08
    s32 m_nAlloc10;         // +0x10
    s32 m_nGrow14;          // +0x14
    s64 m_nFlags18;         // +0x18
    s64 m_nSize20;          // +0x20
    u8 _pad28[0x20];
    void* m_pMem48;         // +0x48
    s32 m_nAlloc50;         // +0x50
    s32 m_nGrow54;          // +0x54
    s64 m_nFlags58;         // +0x58
    s64 m_nSize60;          // +0x60
};

struct CObjB1c
{
    void** m_pMemory;       // +0x00
    s32 m_nAllocationCount; // +0x08
    s32 m_nGrowSize;        // +0x0c
    s64 m_nFlags10;         // +0x10
    s32 m_nSize;            // +0x18
};

struct CObjBc2
{
    void** vtable;          // +0x00
    void* m_pMemory;        // +0x08
    s32 m_nAllocationCount; // +0x10
    s32 m_nGrowSize;        // +0x14
    s64 m_nFlags18;         // +0x18
    s32 m_nSize;            // +0x20
};

struct CObjF45
{
    void* m_p00;
    void* m_p08;
    void* m_p10;
};

struct CObjB35
{
    s32 m_nBucket;          // +0x00
    u32 _pad04;
    u8* m_pMemory;          // +0x08
    u32 m_nSize;            // +0x10
    u32 m_nCap;             // +0x14
};

struct CObjB5e
{
    void** vtable;          // +0x00
    u8 _pad08[0x50];
    s16 m_nNetIndex;        // +0x58
    u8 _pad5a[0x84];
    s16 m_nModelIdx;        // +0xde
};

struct CStudioRawS2
{
    u8 _pad00[0x0e];
    u16 m_nOffset0E;        // +0x0e
    u8 _pad10[0x04];
    s16 m_nIndices14[1];    // +0x14
    u8 _pad16[0xaa];
    s32 m_nCountC0;         // +0xc0
    u8 _padc4[0x28];
    s32 m_nCountEC;         // +0xec
    s32 m_nOffsetF0;        // +0xf0
};

struct CStudioNodeS2
{
    void* _p0;
    CStudioRawS2* m_pRaw;   // +0x08
    u8 _pad10[0x08];
}; // size 0x18

struct CStudioHolderS2
{
    u8 _pad00[0x08];
    CStudioNodeS2* m_pNodes; // +0x08
    u8 _pad10[0x10];
    s32 m_nCount20;          // +0x20
};

struct CStudioOwnerS2
{
    void* _p0;
    CStudioRawS2* m_pRaw;       // +0x08
    CStudioHolderS2* m_pHolder; // +0x10
};

struct CEntB4d2
{
    u8 _pad00[0xde];
    s16 m_nModelIdx;        // +0xde
    u8 _pad0e0[0xef8];
    CStudioOwnerS2* m_pHdr; // +0xfd8
};

struct CEntB47
{
    void* m_pModel;         // +0x00 (derefs +0xde)
    CStudioRawS2* m_pRaw;   // +0x08
};

struct CEntB47Model
{
    u8 _pad00[0xde];
    s16 m_nModelIdx;        // +0xde
};

struct CEntBe1
{
    u8 _pad00[0x234];
    u32 m_nFlags234;        // +0x234
    u8 _pad238[0xf0];
    u8 m_ColProp328[1];     // +0x328
    u8 _pad329[0x5bdf];
    u8* m_pExtData;         // +0x5f08
    u8 _pad5f10[0x370];
    s32 m_nType6280;        // +0x6280
    u8 _pad6284[0x378];
    u8 m_Mins65FC[0x0c];    // +0x65fc
    u8 m_Maxs6608[0x0c];    // +0x6608
    u8 m_Mins6614[0x0c];    // +0x6614
    u8 m_Maxs6620[0x0c];    // +0x6620
};

struct CEntBf7Sub
{
    u8 _pad00[0x6a5];
    u8 m_b6A5;              // +0x6a5
};

struct CEntBf7Child
{
    u8 _pad00[0x15a8];
    CEntBf7Sub* m_pSub;     // +0x15a8
};

struct CEntBf7
{
    u8 _pad00[0x16b4];
    u32 m_hArr[6];          // +0x16b4..+0x16cb
    u32 m_hMain;            // +0x16cc
};

struct CEntBa8Sub
{
    u32 m_hArr[8];          // +0x00..+0x1f
    u8 m_Data20[0x80];      // +0x20..+0x9f
    s32 m_nCount;           // +0xa0
};

struct CEntBa8
{
    u8 _pad00[0x08];
    void* m_pArg08;         // +0x08
    CEntBa8Sub* m_pSub;     // +0x10
};

struct CEntB62
{
    u8 _pad00[0x49c];
    u32 m_hTarget;          // +0x49c
};

struct CMoveEntS2
{
    u8 _pad00[0x234];
    u32 m_nFlags234;        // +0x234
    u8 _pad238[0x254];
    s32 m_nState48C;        // +0x48c
    u8 _pad490[0x5a78];
    u8* m_pExtData;         // +0x5f08
};

struct CGameMoveS2
{
    void** vtable;          // +0x00
    CMoveEntS2* m_pPlayer;  // +0x08
    void* m_pCmd;           // +0x10
    u8* m_pExtData;         // +0x18
    u8* m_pStruct20;        // +0x20
    s32 m_nIdx28;           // +0x28
};

struct CEntB6ce
{
    u8 _pad00[0x78];
    const char* m_pszClass; // +0x78
    u8 _pad80[0x5e];
    s16 m_nModelIdx;        // +0xde
    u8 _pad0e0[0x230];
    u32 m_hParent;          // +0x310
};

struct CTeamGlobal1S2
{
    u8 _pad00[0x8028];
    u64 m_Bits[2];          // +0x8028
};

struct CTeamGlobal2S2
{
    u8 _pad00[0x58];
    s16 m_nNetIndex;        // +0x58
    u8 _pad5a[0xb06];
    u64 m_Bits[2];          // +0xb60
};

struct CFreeListS2
{
    u8 _pad00[0x3e818];
    s32 m_nCount;           // +0x3e818
    u16 m_nHead;            // +0x3e81c
    u16 m_nNext[1024];      // +0x3e81e
    u8 _pad3f01e[0x02];
    void* m_pSlots[1024];   // +0x3f020
    u8 m_Sub41020[1];       // +0x41020
};

struct CFreeItemS2
{
    u8 _pad00[0x14];
    s32 m_nSlot;            // +0x14
};

struct CEntBf0
{
    u8 _pad00[0x234];
    u32 m_nFlags234;        // +0x234
    u8 _pad238[0x6090];
    void*** m_pChild62C8;   // +0x62c8
};

struct CEntBcf7
{
    u8 _pad00[0x18];
    void*** m_pEnt;         // +0x18
    s32 m_nResult;          // +0x20
};

struct CEntBcf7Target
{
    void** vtable;          // +0x00
    u8 _pad08[0x398];
    u32 m_hOwner;           // +0x3a0
};

struct CEntF61
{
    u8 _pad00[0x3b8];
    void*** m_pPhys3B8;     // +0x3b8
};

struct CEntF61Arg
{
    void** vtable;          // +0x00
    u8 _pad08[0x308];
    u32 m_hParent;          // +0x310
};

struct CEntB76
{
    u8 _pad00[0x328];
    u8 m_ColProp[0x28];     // +0x328
};

extern "C" {
extern IMemAllocS2* g_pMemAlloc_14d40b538;
extern u64 g_nMemByBucket_14d4f3900[];
extern u64 g_nMemTotal_14d4f38f8;
extern EntHandleEntryS2 g_EntList_14241f1a8[];
extern CNetGlobalsS2* g_pNetGlobals_14d4ec368;
extern CModelInfoS2* g_pModelInfo_14d4ec360;
extern const char g_szNoModel_141434240[];
extern const char g_szNotFound_141432730[];
extern const char g_szNoModelStr_141432720[];
extern const char g_szUnknown_1412fbcc0[];
extern const char g_szBodyGroupFmt_141432e10[];
extern u32 g_nOffBase_1423864ac;
extern u32 g_nOffMins_142387d60;
extern u32 g_nOffMaxs_142387e38;
extern s32 g_nMoveOff_142387f6c;
extern s32 g_nMoveStride_142387f74;
extern const char g_szInfoTarget_1413c73a0[];
extern const char g_szInfoLandmark_141435978[];
extern const char g_szPathCorner_141435968[];
extern CTeamGlobal1S2 g_TeamGlob1_142364ea0;
extern CTeamGlobal2S2* g_pTeamGlob2_14d4ecef8;
extern const char g_szInvalidTeam_1414e21b0[];
extern CFreeListS2* g_pFreeList_14172bfb0;
extern void* g_vtableBc2_1414d9df8;
extern const char g_szAttachGnd_1414bda20[];
extern void*** g_pDebugOverlay_14d4ecc50;
extern s32* g_pCvarDebug_14234a6c8; // +0x6c

IMemAllocS2* CreateGlobalMemAlloc_140462930();
void OperatorDelete_14117fcf0(void* pPtr, size_t nSize);
void B35ElemDtor_140b2f540(void* pElem);
void Msg_1408ddb70(const char* pFmt, ...);
void sq_newtable_141061fb0(void* v);
void B5eFillTable_1407d9660(void* v, void* pData);
CStudioOwnerS2* B4cGetHdr_140b38a40(void* pSelf);
void* B4cGetPart_1401d1f80(CStudioOwnerS2* pHdr, s32 nIdx);
void B4dLockStudio_140b4f170(void* pSelf);
f32 B4dTail_140b4d000(void* pSelf, CStudioOwnerS2* pHdr, s32 nIdx);
void SetCollisionBounds_140b73330(void* pCol, const void* pMins, const void* pMaxs);
bool Ba8Check_140b7d0e0(void* pEnt, void* pArg, void* p2, void* p3);
s32 B62Lookup_140b62790(CEntB62* pSelf, void* pArg);
void B62EvalF_140c18f50(void* pEnt, void* pArg, s32 nIdx, f32* pOut);
void B62DefF_140c19110(void* pArg, s32 nIdx, f32* pOut);
void B62EvalI_140c18ea0(void* pEnt, void* pArg, s32 nIdx, s32* pOut);
void B62DefI_140c19070(void* pArg, s32 nIdx, s32* pOut);
bool StrEqCI_140ce36b0(const char* pA, const char* pB);
void F6aPost_140f6b510(void* pSub, CFreeItemS2** ppItems, s32 nCount);
void* Bf0Sub1_140bf0530(CEntBf0* pSelf);
bool Bf0Sub2_140bf05a0(CEntBf0* pSelf, void* pSub);
void F61Attach_140b5fba0(CEntF61* pSelf, const char* pMsg, CEntF61Arg* pArg, s32 n4, bool b5);
void* B76GetPos_140b72d70(void* pCol, u8* pOut);
}

static FORCEINLINE void FreeMemS2(void* pPtr)
{
    if (!g_pMemAlloc_14d40b538)
        g_pMemAlloc_14d40b538 = CreateGlobalMemAlloc_140462930();
    typedef void (*FreeFn)(IMemAllocS2*, void*);
    reinterpret_cast<FreeFn>(g_pMemAlloc_14d40b538->vtable[5])(g_pMemAlloc_14d40b538, pPtr);
}

static FORCEINLINE void* ResolveHandleS2(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntHandleEntryS2* pE = &g_EntList_14241f1a8[h & 0xffffu];
    return (pE->m_nSerial == (h >> 16)) ? pE->m_pEntity : nullptr;
}

// @decomp va=0x140f59ce0 symbol=ObjF59_Reset status=cleaned name=sub_140f59ce0 subsys=particles
extern "C" DECOMP_NOINLINE void ObjF59_Reset(CObjF59* pSelf)
{
    if (pSelf->m_p30)
        FreeMemS2(pSelf->m_p30);
    if (pSelf->m_p38)
        FreeMemS2(pSelf->m_p38);
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(pSelf) + 0x00) = 0xffffffffu;
    *reinterpret_cast<u64*>(reinterpret_cast<u8*>(pSelf) + 0x04) = 0;
    *reinterpret_cast<u64*>(reinterpret_cast<u8*>(pSelf) + 0x0c) = 0;
    *reinterpret_cast<u64*>(reinterpret_cast<u8*>(pSelf) + 0x14) = 0;
    *reinterpret_cast<u64*>(reinterpret_cast<u8*>(pSelf) + 0x1c) = 0;
    *reinterpret_cast<u64*>(reinterpret_cast<u8*>(pSelf) + 0x24) = 0;
    pSelf->m_p30 = nullptr;
    pSelf->m_p38 = nullptr;
}

struct IMemAllocVirtS2
{
    virtual void _0() = 0;
    virtual void _1() = 0;
    virtual void _2() = 0;
    virtual void _3() = 0;
    virtual void _4() = 0;
    virtual void Free(void* pMem) = 0;
};

#define FREE_MEM_MEMBER_S2(ptrExpr) \
    do { \
        void* _p = (ptrExpr); \
        if (_p) { \
            IMemAllocS2* _a = g_pMemAlloc_14d40b538; \
            if (!_a) { \
                _a = CreateGlobalMemAlloc_140462930(); \
                _p = (ptrExpr); \
                g_pMemAlloc_14d40b538 = _a; \
            } \
            reinterpret_cast<IMemAllocVirtS2*>(_a)->Free(_p); \
        } \
    } while (0)

static __forceinline void PurgeMemS2(void** ppMem, s64* pAllocCnt, s64 nGrowSize)
{
    if (nGrowSize >= 0)
    {
        void* p = *ppMem;
        if (p)
        {
            IMemAllocS2* a = g_pMemAlloc_14d40b538;
            if (!a)
            {
                a = CreateGlobalMemAlloc_140462930();
                p = *ppMem;
                g_pMemAlloc_14d40b538 = a;
            }
            reinterpret_cast<IMemAllocVirtS2*>(a)->Free(p);
            *ppMem = nullptr;
        }
        *pAllocCnt = 0;
    }
}

// @decomp va=0x140b0c690 symbol=ObjB0c_Purge status=cleaned name=sub_140b0c690 subsys=particles
extern "C" DECOMP_NOINLINE void ObjB0c_Purge(u8* pSelf)
{
    *reinterpret_cast<s64*>(pSelf + 0x60) = 0;
    PurgeMemS2(reinterpret_cast<void**>(pSelf + 0x48), reinterpret_cast<s64*>(pSelf + 0x50), *reinterpret_cast<s64*>(pSelf + 0x58));
    *reinterpret_cast<s64*>(pSelf + 0x20) = 0;
    PurgeMemS2(reinterpret_cast<void**>(pSelf + 0x08), reinterpret_cast<s64*>(pSelf + 0x10), *reinterpret_cast<s64*>(pSelf + 0x18));
}



// @decomp va=0x140bd59e0 symbol=ObjBd5_Delete status=cleaned name=sub_140bd59e0 subsys=particles
extern "C" DECOMP_NOINLINE u8* ObjBd5_Delete(u8* pSelf)
{
    *reinterpret_cast<s32*>(pSelf + 0x18) = 0;
    PurgeMemS2(reinterpret_cast<void**>(pSelf + 0x00), reinterpret_cast<s64*>(pSelf + 0x08), *reinterpret_cast<s64*>(pSelf + 0x10));
    PurgeMemS2(reinterpret_cast<void**>(pSelf + 0x00), reinterpret_cast<s64*>(pSelf + 0x08), *reinterpret_cast<s64*>(pSelf + 0x10));
    OperatorDelete_14117fcf0(pSelf, 0x20);
    return pSelf;
}

// @decomp va=0x140f451f0 symbol=ObjF45_Dtor status=cleaned name=sub_140f451f0 subsys=particles
extern "C" DECOMP_NOINLINE CObjF45* ObjF45_Dtor(CObjF45* pSelf)
{
    if (pSelf->m_p00)
        FreeMemS2(pSelf->m_p00);
    if (pSelf->m_p10)
        FreeMemS2(pSelf->m_p10);
    if (pSelf->m_p08)
        FreeMemS2(pSelf->m_p08);
    return pSelf;
}


// @decomp va=0x140b5ef90 symbol=EntB5e_PushModelTable status=cleaned name=sub_140b5ef90 subsys=particles
extern "C" DECOMP_NOINLINE s32 EntB5e_PushModelTable(CObjB5e* pSelf, void* v)
{
    typedef void* (*GetMdlFn)(CModelInfoS2*, s32);
    s32 nModel = pSelf->m_nModelIdx;
    void* pModel = reinterpret_cast<GetMdlFn>(g_pModelInfo_14d4ec360->vtable[1])(
        g_pModelInfo_14d4ec360, nModel);
    if (!pModel)
    {
        s32 nIdx = (pSelf->m_nNetIndex != -1) ? pSelf->m_nNetIndex : 0;
        Msg_1408ddb70(g_szNoModel_141434240, nIdx);
        return 0;
    }
    sq_newtable_141061fb0(v);
    typedef void* (*GetDataFn)(CModelInfoS2*, void*);
    void* pData = reinterpret_cast<GetDataFn>(g_pModelInfo_14d4ec360->vtable[0x130 / 8])(
        g_pModelInfo_14d4ec360, pModel);
    if (pData)
        B5eFillTable_1407d9660(v, pData);
    return 1;
}



// @decomp va=0x140b4d060 symbol=EntB4d_QueryPart status=cleaned name=sub_140b4d060 subsys=particles
extern "C" DECOMP_NOINLINE f32 EntB4d_QueryPart(CEntB4d2* pSelf, s32 nIdx)
{
    if (!pSelf->m_pHdr)
    {
        typedef void* (*GetMdlFn)(CModelInfoS2*, s32);
        s32 nModel = pSelf->m_nModelIdx;
        if (reinterpret_cast<GetMdlFn>(g_pModelInfo_14d4ec360->vtable[1])(g_pModelInfo_14d4ec360, nModel))
            B4dLockStudio_140b4f170(pSelf);
    }
    CStudioOwnerS2* pHdr = pSelf->m_pHdr;
    if (pHdr && pHdr->m_pRaw && nIdx >= 0)
    {
        bool bValid;
        if (!pHdr->m_pHolder)
        {
            bValid = nIdx < pHdr->m_pRaw->m_nCountC0;
        }
        else if (nIdx < pHdr->m_pHolder->m_nCount20)
        {
            bValid = pHdr->m_pHolder->m_pNodes[nIdx].m_pRaw != nullptr;
        }
        else
        {
            return 0.0f;
        }
        if (bValid)
            return B4dTail_140b4d000(pSelf, pHdr, nIdx);
    }
    return 0.0f;
}










// @decomp va=0x140bf0600 symbol=EntBf0_Forward status=cleaned name=sub_140bf0600 subsys=particles
extern "C" DECOMP_NOINLINE void EntBf0_Forward(CEntBf0* pSelf, void* p1, void* p2, void* p3, f32 fl4)
{
    if (!pSelf->m_pChild62C8)
        return;
    bool bFlag = (pSelf->m_nFlags234 & 1u) != 0;
    void* pSub = Bf0Sub1_140bf0530(pSelf);
    if (!Bf0Sub2_140bf05a0(pSelf, pSub))
        pSub = nullptr;
    typedef void (*Vfn)(void*, void*, void*, void*, f32, bool, void*);
    reinterpret_cast<Vfn>((*pSelf->m_pChild62C8)[1])(pSelf->m_pChild62C8, p1, p2, p3, fl4, bFlag, pSub);
}


