// Clean leaf and single-call particle, entity, and Squirrel helper functions (batch 2).
// @decomp-flags /fp:precise

#include "tier0/platform.h"

struct EntHandleEntryLB2
{
    void* m_pEntity;
    s32 m_nSerial;
    s32 _pad0c;
    void* _pPrev;
    void* _pNext;
    u8 _pad20[0x10];
}; // size 0x30

struct SQRefObjLB2
{
    void** vtable;     // +0x00
    u32 m_nRefCount;   // +0x08
    u32 _pad0c;
};

struct SQObjLB2
{
    u32 m_nType;
    u32 _pad04;
    union {
        u64 m_uVal;
        SQRefObjLB2* m_pRef;
    };
};

struct SQCollectableLB2
{
    void* vtable;                  // +0x00
    u32 m_nRefCount;               // +0x08
    u32 _pad0c;
    void* m_pWeakRef;              // +0x10
    u8 _pad18[0x10];
    SQCollectableLB2* m_pNext;     // +0x28
    SQCollectableLB2* m_pPrev;     // +0x30
    u8* m_pSS;                     // +0x38
};

struct Vec3LB2
{
    f32 x, y, z;
};

struct AABBLB2
{
    Vec3LB2 mins;
    Vec3LB2 maxs;
};

struct HeapItemLB2
{
    u8 _pad00[0x10];
    f32 m_flKey;
};

struct HeapLB2
{
    HeapItemLB2** m_pItems;
};

struct GlobalVarsLB2
{
    u8 _pad00[0x6c];
    s32 m_nFlag6C;
};

struct SaveHandlerLB2
{
    void* vtable;
    u8 _pad08[0x68];
    u8 m_bFlag70;
    u8 _pad71[0x97];
    u8 m_Data108[1];
};

struct CallbackEntryLB2
{
    u8 _pad00[0x18];
    void*** m_pSlots[32];
};

struct NetSlotLB2
{
    u8 _pad00[0x40];
    u8 m_Data40[1];
};

struct EntityBaseLB2
{
    void* vtable;
    u8 _pad08[0x50];
    s16 m_nEdict;
};

struct DirtyMgrLB2
{
    u8 _pad00[0x78];
    s16* m_pFlags;
};

extern "C" {
extern EntHandleEntryLB2 g_EntList_14241f1a8[];
extern u8 g_bFlag_142348aa1;
extern u16 g_wMagic_141724ef8;
extern const char g_szSaveName_141726760[];
extern s32 g_nOffA_142387ae0;
extern s32 g_nOffB_1423877c8;
extern s32 g_nOffC_142386ba8;
extern u16 g_wTable_142371a50[];
extern f32 g_flScale_1415bb170;
extern f32 g_flGlobalX_1427215060;
extern f32 g_flGlobalY_1427215064;
extern f32 g_flGlobalZ_1427215068;
extern void*** g_pOverlay_14d4ecc50;
extern CallbackEntryLB2 g_Callbacks_14238dc70;
extern u8* g_pEntMgr_14d4eceF8;
extern const char g_szWarnParent_141432428[];
extern void* g_vtblCollect1_1414d61b8;
extern void* g_vtblCollect2_1414d5bc0;
extern const char g_szEmpty_141324120[];

void Msg_1408ddb70(const char* pFmt, ...);
void SetEntInt_140b1dfa0(void* pSelf, s32 nVal);
bool FilterFallback_140c41580(void* pFilter, void* pEnt, s32 nMask);
const char* GetSubName_140b4dcd0(void* pSub, s32 nIdx);
}

static __forceinline void* ResolveHandleLB2(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntHandleEntryLB2* pE = &g_EntList_14241f1a8[h & 0xffffu];
    return (pE->m_nSerial == (h >> 16)) ? pE->m_pEntity : nullptr;
}



// @decomp va=0x140bd4830 symbol=SaveBlock_vf6LB2 status=cleaned name=CPhysSaveRestoreBlockHandler::vfunc_6 subsys=particles
extern "C" void SaveBlock_vf6LB2(SaveHandlerLB2* pSelf, void*** pSave)
{
    typedef u16 (*FnGetVer)(void*);
    pSelf->m_bFlag70 = (reinterpret_cast<FnGetVer>((*pSave)[0x68 / 8])(pSave) == g_wMagic_141724ef8);
    typedef void (*FnRead)(void*, void*, const char*);
    reinterpret_cast<FnRead>((*pSave)[0x10 / 8])(pSave, pSelf->m_Data108, g_szSaveName_141726760);
}







// @decomp va=0x140b199e0 symbol=PartQuery_ZeroAllLB2 status=cleaned name=C_DefaultParticleSystemQuery::vfunc_21 subsys=particles
extern "C" void PartQuery_ZeroAllLB2(void* pSelf, void* a1, void* a2, s32 nCount, void* a4, void* a5,
                                     Vec3LB2* pA, void* a7, Vec3LB2* pB, u32* pC)
{
    (void)pSelf; (void)a1; (void)a2; (void)a4; (void)a5; (void)a7;
    for (s32 i = 0; i < nCount; ++i)
    {
        pA[i].x = 0.0f;
        pA[i].y = 0.0f;
        pA[i].z = 0.0f;
        if (pC)
            pC[i] = 0;
        if (pB)
        {
            pB[i].x = 0.0f;
            pB[i].y = 0.0f;
            pB[i].z = 0.0f;
        }
    }
}




// @decomp va=0x140bde570 symbol=StructBde_InitLB2 status=cleaned name=sub_140bde570 subsys=particles
static __forceinline void InitInvalidVecLB2(Vec3LB2* pOut)
{
    u32 nNan = 0x7fc00000u;
    f32 flNan = *reinterpret_cast<f32*>(&nNan);
    pOut->z = flNan;
    pOut->y = flNan;
    pOut->x = flNan;
}

extern "C" void StructBde_InitLB2(u8* pSelf)
{
    *reinterpret_cast<f32*>(pSelf + 0x08) = 1.0f;
    *reinterpret_cast<s32*>(pSelf + 0x10) = 0;
    *reinterpret_cast<u64*>(pSelf + 0x00) = 0;
    pSelf[0x0c] = 0;
    *reinterpret_cast<f32*>(pSelf + 0x18) = g_flGlobalX_1427215060;
    *reinterpret_cast<f32*>(pSelf + 0x1c) = g_flGlobalY_1427215064;
    *reinterpret_cast<f32*>(pSelf + 0x20) = g_flGlobalZ_1427215068;
    InitInvalidVecLB2(reinterpret_cast<Vec3LB2*>(pSelf + 0x24));
    *reinterpret_cast<s32*>(pSelf + 0x30) = 6;
}



// @decomp va=0x140b76950 symbol=OverlayDrawLB2 status=cleaned name=sub_140b76950 subsys=particles
extern "C" void OverlayDrawLB2(void* a0, void* a1, s32 a2, s32 a3, s32 a4, s32 a5, u8 a6, f32 a7)
{
    if (!g_pOverlay_14d4ecc50)
        return;
    typedef void (*FnDraw)(void*, void*, void*, s32, s32, s32, s32, u8, f32);
    reinterpret_cast<FnDraw>((*g_pOverlay_14d4ecc50)[0xd0 / 8])(g_pOverlay_14d4ecc50, a0, a1, a2, a3, a4, a5, a6, a7);
}








// @decomp va=0x140f6ea80 symbol=AddPointToBoundsLB2 status=cleaned name=sub_140f6ea80 subsys=particles
extern "C" void AddPointToBoundsLB2(AABBLB2* pBox, const Vec3LB2* pPt)
{
    if (pBox->mins.x > pPt->x) pBox->mins.x = pPt->x;
    if (pPt->x > pBox->maxs.x) pBox->maxs.x = pPt->x;
    if (pBox->mins.y > pPt->y) pBox->mins.y = pPt->y;
    if (pPt->y > pBox->maxs.y) pBox->maxs.y = pPt->y;
    if (pBox->mins.z > pPt->z) pBox->mins.z = pPt->z;
    if (pPt->z > pBox->maxs.z) pBox->maxs.z = pPt->z;
}



// @decomp va=0x140b33430 symbol=SQGCChain_ReleaseLB2 status=cleaned name=sub_140b33430 subsys=particles
extern "C" s32 SQGCChain_ReleaseLB2(u8* pSS)
{
    SQCollectableLB2* pCur = *reinterpret_cast<SQCollectableLB2**>(pSS + 0x4288);
    if (!pCur)
        return 0;
    ++pCur->m_nRefCount;
    s32 nCount = 0;
    do
    {
        SQCollectableLB2* pNext = pCur->m_pNext;
        if (pNext)
            ++pNext->m_nRefCount;
        reinterpret_cast<void(*)(SQCollectableLB2*)>((*reinterpret_cast<void***>(pCur))[3])(pCur);
        if (--pCur->m_nRefCount == 0)
            reinterpret_cast<void(*)(SQCollectableLB2*)>((*reinterpret_cast<void***>(pCur))[1])(pCur);
        ++nCount;
        pCur = pNext;
    } while (pCur);
    return nCount;
}

// @decomp va=0x140f4d7c0 symbol=HeapSiftUpLB2 status=cleaned name=sub_140f4d7c0 subsys=particles
extern "C" void HeapSiftUpLB2(HeapLB2* pHeap, s32 nHole, HeapItemLB2* pVal)
{
    s32 nParent = (nHole - 1) / 2;
    while (nHole > 0 && pHeap->m_pItems[nParent]->m_flKey > pVal->m_flKey)
    {
        pHeap->m_pItems[nHole] = pHeap->m_pItems[nParent];
        nHole = nParent;
        nParent = (nHole - 1) / 2;
    }
    pHeap->m_pItems[nHole] = pVal;
}


struct SQWeakObjLB2
{
    u8 _pad00[0x28];
    u32 m_nType;
    u32 m_nPad;
    u64 m_uVal;
};

// @decomp va=0x140f43060 symbol=Sort3VecX_LB2 status=cleaned name=sub_140f43060 subsys=particles
extern "C" void Sort3VecX_LB2(Vec3LB2* a, Vec3LB2* b, Vec3LB2* c)
{
    if (b->x > a->x)
    {
        Vec3LB2 t = *b;
        *b = *a;
        *a = t;
    }
    if (c->x > b->x)
    {
        Vec3LB2 t = *c;
        *c = *b;
        *b = t;
        if (b->x > a->x)
        {
            Vec3LB2 t2 = *b;
            *b = *a;
            *a = t2;
        }
    }
}


