// Source Engine: MDLCache, Studio Physics, DataCache, SendTable & EngineClient Helpers

#include "tier0/platform.h"
#include <cstdarg>

// ============================================================================
// Data Structures
// ============================================================================

struct MDLCacheSlot_t
{
    u64   m_pad00;  // +0x00
    void* m_pName;  // +0x08
    void* m_pEntry; // +0x10 (stride 0x18)
};

struct ParentLinkObj_t
{
    u8               m_pad00[0x500];
    u8               m_nFlags;       // +0x500
    u8               m_pad501[7];    // +0x501
    ParentLinkObj_t* m_pParent;      // +0x508
};

struct Vec4U32_t
{
    u32 v[4];
};

struct StudioAnimCopy_t
{
    u32 f00, f04, f08, f0C, f10, f14, f18, f1C, f20, f24, f28, f2C;
    Vec4U32_t m_v30;
    u32 f40, f44, f48, f4C, f50, f54, f58, f5C, f60, f64, f68;
    u32 m_pad6C;
    u64 m_p70;
    u32 f78, f7C, f80, f84, f88, f8C;
};

struct StudioPoseBlock_t
{
    u8        m_pad00[0x38];
    u32       m_src38[3];      // +0x38..+0x43
    Vec4U32_t m_src44;         // +0x44..+0x53
    u8        m_pad54[0x1C];
    u32       m_nVal70;        // +0x70
    u8        m_pad74[0x18];
    u32       m_nVal8C;        // +0x8C
    u32       m_pad90;         // +0x90
    u32       m_src94[3];      // +0x94..+0x9F
    u8        m_padA0[0xAC];
    u32       m_dst14C[3];     // +0x14C..+0x157
    Vec4U32_t m_dst158;        // +0x158..+0x167
    u64   m_zero168[3];    // +0x168..+0x17F
    u32   m_zero180;       // +0x180
    u8    m_pad184[0x1C];
    u32   m_dst1A0[3];     // +0x1A0..+0x1AB
    float m_fl1AC;         // +0x1AC
};

struct DataMgrConVar_t
{
    u8  m_pad00[0x6C];
    s32 m_nValue; // +0x6C
};

struct DataMgrPool_t
{
    u8 m_pad00[0x80];
    u8 m_Lock[0x28]; // +0x80
};

struct ResListPair_t
{
    char m_szA[0x104];
    char m_szB[0x104];
};

struct ResListObj_t
{
    void** m_vtable;    // +0x00
    s32    m_nType;     // +0x08
    u8     m_bFlag;     // +0x0C
    u8     m_pad0D[3];
    u64    m_nVal10;    // +0x10
    u64    m_nVal18;    // +0x18
    u64    m_nVal20;    // +0x20
    u64    m_nVal28;    // +0x28
    u64    m_nVal30;    // +0x30
    u32    m_nVal38;    // +0x38
};

struct Vec3U32_t
{
    u32 x, y, z;
};

struct StudioViewState_t
{
    void**    m_vtable;   // +0x00
    Vec3U32_t m_v0;       // +0x08
    Vec3U32_t m_v1;       // +0x14
    Vec3U32_t m_v2;       // +0x20
    Vec3U32_t m_v3;       // +0x2C
    float     m_flA;      // +0x38
    float     m_flB;      // +0x3C
    u8        m_pad40[0x114];
    s32       m_nFlag154; // +0x154
};

struct StudioMidBlock_t
{
    u8 data[0x50]; // 5 * 16 bytes -> 3 blocks = 0xF0 (matches 5+5+5 movups pattern!)
};

struct StudioConfigBlock_t
{
    u32 h00, h04, h08, h0C, h10, h14, h18, h1C, h20, h24, h28, h2C, h30, h34, h38, h3C, h40, h44;
    StudioMidBlock_t m_mid0; // +0x48..+0x97
    StudioMidBlock_t m_mid1; // +0x98..+0xE7
    StudioMidBlock_t m_mid2; // +0xE8..+0x137
    u32 t0, t1, t2, t3, t4, t5; // +0x138..+0x14F
};

struct StudioTexMipObj_t
{
    u8          m_pad00[0x30];
    u32         m_nWidth;      // +0x30
    u32         m_nHeight;     // +0x34
    u8          m_pad38[0x18];
    u32         m_nMipLevel;   // +0x50
    u8          m_pad54[0x14];
    const char* m_pszErr0;     // +0x68
    const char* m_pszErr1;     // +0x70
    s32         m_nErrCode0;   // +0x78
    s32         m_nErrCode1;   // +0x7C
    const char* m_pszFile0;    // +0x80
    const char* m_pszFile1;    // +0x88
};

struct StudioVModelEntry_t
{
    u64   m_pad00;
    void* m_pAnimDesc; // +0x08
    u64   m_pad10;     // stride 0x18
};

struct StudioVModel_t
{
    u64                  m_pad00;
    StudioVModelEntry_t* m_pAnims; // +0x08
};

struct StudioHdrRaw_t
{
    u8  m_pad00[0xC0];
    u32 m_nNumLocalAnim; // +0xC0
    s32 m_nLocalAnimIdx; // +0xC4
};

struct CStudioHdr_t
{
    void*           m_pad00;
    StudioHdrRaw_t* m_pStudioHdr; // +0x08
    StudioVModel_t* m_pVModel;    // +0x10
};

struct MDLModelNode_t
{
    u8              m_pad00[0x870];
    void*           m_pData870;  // +0x870
    MDLModelNode_t* m_pPrev;     // +0x878
    MDLModelNode_t* m_pNext;     // +0x880
    u16             m_hMDL;      // +0x888
};

struct MDLCacheEntry_t
{
    u8              m_pad00[0x58];
    MDLModelNode_t* m_pHead;     // +0x58
    u8              m_pad60[0x20];
    u8              m_Lock[0x28]; // +0x80
};

struct StudioAssetRec_t
{
    u64 m_pad00;
    u64 m_nTimestamp; // +0x08
};

struct StudioSlotRec_t
{
    s32 m_nActive;
    u8  m_pad04[0x2694]; // stride 0x2698
};

struct ModelRenderState_t
{
    u8  m_pad00[0x140];
    u8* m_pSlots; // +0x140
    u32 m_pad148;
    s32 m_nBase;  // +0x14C
};

struct BoneWeightEntry_t
{
    u64   m_pad00;
    float m_flWeight; // +0x08
    u32   m_pad0C;    // stride 0x10
};

struct BoneWeightList_t
{
    u64                m_pad00;
    BoneWeightEntry_t* m_pData; // +0x08
};

struct Matrix3x4U32_t
{
    u32 m[3][4];
};

struct ModelRenderInst_t
{
    u8  m_pad00[0x54];
    u8  m_Origin54[0x18]; // +0x54
    s32 m_nHandle6C;      // +0x6C
};

struct ModelRenderSlot_t
{
    u64                m_pad00;
    u64                m_pad08;
    ModelRenderInst_t* m_pInst;  // +0x10
    u64                m_pad18;  // stride 0x20
};

struct CModelRenderObj_t
{
    u64                m_pad00;
    ModelRenderSlot_t* m_pSlots; // +0x08
};

struct ModelLoaderEntry_t
{
    u64   m_pad00;
    u64   m_pad08;
    void* m_pModel; // +0x10 (stride 0x18)
};

struct ModelLoaderSlot160_t
{
    u8  m_pad00[0x152];
    u16 m_nFlags; // +0x152
    u8  m_pad154[0x0C]; // stride 0x160
};

struct CModelLoaderObj_t
{
    u8                    m_pad00[0x10];
    ModelLoaderEntry_t*   m_pEntries;  // +0x10
    u8                    m_pad18[0x50];
    ModelLoaderSlot160_t* m_pSlots;    // +0x68
};

struct ModelFlagObj_t
{
    u8  m_pad00[0x108];
    u32 m_nFlags; // +0x108
};

struct ModelInfoEntry_t
{
    u8 m_data[0x48]; // stride 72 (9 * 8)
};

struct StudioAmbientState_t
{
    u8        m_pad00[0x40];
    Vec3U32_t m_Color; // +0x40
};

struct MDLCacheSubData_t
{
    u8    m_pad00[0xE8];
    void* m_pDataE8;    // +0xE8
    u8    m_padF0[0x10];
    s32   m_nVal100;    // +0x100
};

struct MDLCacheFallback_t
{
    u8    m_pad00[0x60];
    void* m_pData60;    // +0x60
    u8    m_pad68[0x10];
    s32   m_nVal78;     // +0x78
};

struct MDLLruHandleRec_t
{
    u8  m_pad00[0x06];
    u8  m_nLruIdx;      // +0x06 (at +0x46 from base)
    u8  m_pad07[0x09];  // stride 0x10
};

struct MDLLruRingEntry_t
{
    u16 m_hAsset;       // +0x00
    u16 m_pad02;
    u32 m_nExpireFrame; // +0x04
};

struct MDLLruState_t
{
    u8                m_pad00[0x40];
    MDLLruHandleRec_t m_Handles[138244]; // +0x40..+0x21C07F
    u8                m_pad21C080[0x08];
    MDLLruRingEntry_t m_Ring[128];       // +0x21C088
};

struct MDLCacheInner_t
{
    u64  m_pad00;
    u16* m_pHandle;     // +0x08
};

struct MDLCacheObj_t
{
    MDLCacheInner_t* m_pInner; // +0x00
};

struct SendProxyFnObj_t
{
    u8   m_pad00[0x48];
    void (*m_pfnProxy)(void* pCtx, void* pArg1, void* pOut); // +0x48
};

struct SendDecodeCtx_t
{
    u8                m_pad00[0x20];
    float             m_flVal20;  // +0x20
    float             m_flVal24;  // +0x24
    float             m_flVal28;  // +0x28
    u8                m_pad2C[0x0C];
    SendProxyFnObj_t* m_pProxy;   // +0x38
    u8                m_pad40[0x10];
    void*             m_pArg50;   // +0x50
    void*             m_pOut58;   // +0x58
    void*             m_pArg60;   // +0x60
    void*             m_pArg68;   // +0x68
};

struct SendDecode2DCtx_t
{
    float m_fl0; // +0x00
    float m_fl1; // +0x04
};

struct SendDecode4Ctx_t
{
    u8                m_pad00[0x20];
    Vec4U32_t         m_Val;      // +0x20..+0x2F
    u8                m_pad30[0x08];
    SendProxyFnObj_t* m_pProxy;   // +0x38
    u8                m_pad40[0x10];
    void*             m_pArg50;   // +0x50
    Vec4U32_t*        m_pOut58;   // +0x58
    void*             m_pArg60;   // +0x60
    void*             m_pArg68;   // +0x68
};

struct TraceTail272_t
{
    u8 data[0x110];
};

struct TraceResultCopy_t
{
    Vec4U32_t      m_v00;     // +0x00
    Vec4U32_t      m_v10;     // +0x10
    u32            m_f20, m_f24, m_f28, m_f2C, m_f30, m_f34;
    u8             m_b38, m_b39, m_b3A, m_b3B;
    u32            m_pad3C;
    Vec4U32_t      m_v40;     // +0x40
    u32            m_f50, m_f54;
    u16            m_w58, m_w5A;
    u32            m_f5C;
    u64            m_p60;
    u32            m_f68, m_f6C;
    TraceTail272_t m_Tail;    // +0x70..+0x17F
};

struct CpuInfoRec_t
{
    u32 m_pad00;
    u8  m_nFlags; // +0x04
};

struct MDLReadyRec_t
{
    u8 m_nState;
    u8 m_pad01[0x0F]; // stride 0x10
};

struct MDLCacheLinkEntry_t
{
    u8              m_pad00[0x14];
    u16             m_hMDL;     // +0x14
    u8              m_pad16[0x42];
    MDLModelNode_t* m_pHead;    // +0x58
    u8              m_pad60[0x20];
    u8              m_Lock[0x28]; // +0x80
};

struct StudioDebugPos_t
{
    float x, y, z;
};

struct StudioQueueBuf_t
{
    u64 m_pad00;
    u8* m_pData;   // +0x08
    u32 m_nOffset; // +0x10
};

struct StudioQueueDrawCmd_t
{
    void*               m_pFunc;  // +0x00
    void*               m_pCtx;   // +0x08
    StudioConfigBlock_t m_Config; // +0x10..+0x15F
    u32                 m_nArg9;  // +0x160
    u32                 m_pad164; // +0x164
    u64                 m_nArg5;  // +0x168
    u32                 m_nArg6;  // +0x170
    u32                 m_nArg7;  // +0x174
};

// ============================================================================
// External APIs & globals
// ============================================================================

extern "C" {
extern void*            g_CRefCountBaseVtable;
extern void*            g_IDataCacheSectionVtable;
extern void*            g_SharedVfunc1F9940Vtable;
extern void*            g_ResListObjVtable;
extern u8               g_StudioQueueDrawId[1];
extern u8               g_StudioRenderObj[1];
extern StudioQueueBuf_t* (*g_pfnStudioQueueAlloc)(void* pId, u32 nSize, u32 nAlign);
extern void             (*g_pfnStudioQueueSubmit)(u32 nSize);
extern u8               g_MDLCacheLock[0x28];
extern MDLCacheSlot_t*  g_pMDLCacheSlots;
extern char             g_szButtonCategoryNames[8][64];
extern DataMgrConVar_t* g_pDataMgrModeConVar;
extern DataMgrPool_t    g_DataMgrPool0;
extern DataMgrPool_t    g_DataMgrPool1;
extern u8               g_StudioAssetTable[64];
extern StudioSlotRec_t  g_StudioSlots[64];
extern void*            g_StudioLogVtable;
extern ModelRenderState_t* g_pModelRenderState;
extern void           (*g_pfnStudioCheckThread)();
extern ModelInfoEntry_t* g_pModelInfoEntries;
extern u8               g_MDLLruLock[8];
extern MDLLruState_t    g_MDLLruState;
extern u32              g_nMDLLruFrame;
extern u64              g_nMDLLruHead;
extern u64              g_nMDLLruCount;
extern MDLReadyRec_t    g_MDLReadyTable[4096];
extern u8               g_bBspPackInited;
extern void*            g_pBspPackSystem;
extern void*            g_pBspPackSubSystem;
extern u8               g_bStudioDbgEnabled;
extern u8               g_bStudioDbgFlag;
extern void*            g_pStudioDbgTarget;
extern char             g_szStudioDbgName[32];
extern float            g_flStudioDbgX;
extern float            g_flStudioDbgY;
extern float            g_flStudioDbgZ;

extern void             SizedDelete(void* ptr, size_t size);
extern void             Sub1401E9980(void* self, void* pArg1, s64 nArg2);
extern s32              Sub1411590E0(void* pObj);
extern void             Sub141158BA8(s32 nCode);
extern bool             Engine_CheckStringValid(const char* psz);
extern void             SendTable_ProcessProp(void* a, void* b);
extern void*            DataManager_FindObject(DataMgrPool_t* pPool, void* hObj);
extern void             CMDLCache_ReleaseEntry(void* self, void* pEntry);
extern char*            Engine_strncpy_raw(char* dst, const char* src, size_t n);
extern void             ResListObj_AddPair(void* pList, ResListPair_t* pPair);
extern float            SendTable_DecodeFloat(void* a, void* b, void* c);
extern u32              StudioTex_ComputeMip(StudioTexMipObj_t* self, s32 nAxis, u32 nDim, u32 nMip);
extern void             MDLCacheEntry_Lock(void* pLock);
extern void*            CRT_memset_sm(void* dst, s32 val, size_t n);
extern void             MDLCacheEntry_Unlock(void* pLock);
extern StudioAssetRec_t* StudioAsset_Lookup(void* pTable, u64 nKey);
extern void             StudioSlot_Update(s32 nIdx, void* a, void* b);
extern void             SendTable_SkipProp(void* a, void* b);
extern void             StudioLog_FormatV(void* self, const char* fmt, va_list ap);
extern ModelFlagObj_t*  ModelLoader_GetModelObj(void* self, void* a);
extern void             StudioRender_Forward12(void* a, void* b, void* c);
extern void             StudioRender_Forward13(void* a, void* b, void* c);
extern void*            CMDLCache_FindSubObj(void* self, u16 hMDL, s32 nZero);
extern MDLCacheSubData_t* CMDLCache_GetSubData(void* self, void* pSub, u16 hMDL);
extern CpuInfoRec_t*    Sys_GetCpuInfo();
extern void             Sys_FatalError(const char* pszMsg);
extern void             MathLib_Init(float a, float b);
extern void             MathLib_SeedRandom(u32 nSeed);
extern void             BSPPack_RegisterInterface(void* pArg);

extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCS);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCS);
extern __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
extern __declspec(dllimport) void __stdcall AcquireSRWLockShared(void* pLock);
extern __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void* pLock);
}

// ============================================================================
// Verified Batch 1 Functions
// ============================================================================

// @decomp va=0x1401e9370 symbol=CRefCountServiceBase_VectorDtor status=cleaned name=CRefCountServiceBase::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CRefCountServiceBase_VectorDtor(void** self, u32 flags)
{
    *self = &g_CRefCountBaseVtable;
    if (flags & 1)
    {
        SizedDelete(self, 0x10);
    }
    return self;
}

// @decomp va=0x1401e93a0 symbol=StudioUtlArray_Init status=cleaned name=StudioUtlArray_Init subsys=engine_core
extern "C" DECOMP_NOINLINE void* StudioUtlArray_Init(u8* self, void* pArg1, s32 nArg2)
{
    Sub1401E9980(self, pArg1, (s64)nArg2);
    *(s32*)(self + 0x18) = 0;
    return self;
}

// @decomp va=0x1401f0ea0 symbol=StudioThread_CheckAndSignal status=cleaned name=StudioThread_CheckAndSignal subsys=engine_core
extern "C" DECOMP_NOINLINE void StudioThread_CheckAndSignal(void** pObj)
{
    s32 code = Sub1411590E0(*pObj);
    if (code != 0)
    {
        Sub141158BA8(code);
    }
}

// @decomp va=0x1401f5e90 symbol=IDataCacheSection_VectorDtor status=cleaned name=IDataCacheSection::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* IDataCacheSection_VectorDtor(void** self, u32 flags)
{
    *self = &g_IDataCacheSectionVtable;
    if (flags & 1)
    {
        SizedDelete(self, 8);
    }
    return self;
}

// @decomp va=0x1401f9940 symbol=SharedVfunc1F9940_VectorDtor status=cleaned name=shared_vfunc_1f9940 subsys=engine_core
extern "C" DECOMP_NOINLINE void* SharedVfunc1F9940_VectorDtor(void** self, u32 flags)
{
    *self = &g_SharedVfunc1F9940Vtable;
    if (flags & 1)
    {
        SizedDelete(self, 0x10);
    }
    return self;
}

// @decomp va=0x1401fb500 symbol=ParentLinkObj_GetFlagBit1 status=cleaned name=ParentLinkObj_GetFlagBit1 subsys=engine_core
extern "C" DECOMP_NOINLINE bool ParentLinkObj_GetFlagBit1(const ParentLinkObj_t* self)
{
    while (self->m_pParent)
    {
        self = self->m_pParent;
    }
    return (self->m_nFlags >> 1) & 1;
}

// @decomp va=0x1401fe450 symbol=CEngineClient_ValidateNonEmptyStr status=cleaned name=CEngineClient::vfunc_83 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineClient_ValidateNonEmptyStr(void* /*self*/, const char* pStr)
{
    s64 len = -1;
    do
    {
        ++len;
    } while (pStr[len] != '\0');
    if ((u64)len < 1)
        return false;
    return Engine_CheckStringValid(pStr);
}

// @decomp va=0x1401feb70 symbol=CEngineClient_GetCategoryName status=cleaned name=CEngineClient::vfunc_115 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CEngineClient_GetCategoryName(void* /*self*/, u8 nCat)
{
    if ((u8)(nCat - 1) <= 5)
    {
        return g_szButtonCategoryNames[nCat];
    }
    return "";
}

// @decomp va=0x1402175e0 symbol=SendTable_ProcessPropTwice status=cleaned name=SendTable_ProcessPropTwice subsys=engine_core
extern "C" DECOMP_NOINLINE void SendTable_ProcessPropTwice(void* a, void* b)
{
    SendTable_ProcessProp(a, b);
    SendTable_ProcessProp(a, b);
}

// ============================================================================
// High-Byte Straight-Line Studio / MDLCache / SendTable Functions
// ============================================================================

// @decomp va=0x1401cdc00 symbol=StudioAnimState_CopyAssign status=cleaned name=StudioAnimState_CopyAssign subsys=engine_core
extern "C" DECOMP_NOINLINE StudioAnimCopy_t* StudioAnimState_CopyAssign(StudioAnimCopy_t* dst, const StudioAnimCopy_t* src)
{
    dst->f00 = src->f00; dst->f04 = src->f04; dst->f08 = src->f08; dst->f0C = src->f0C;
    dst->f10 = src->f10; dst->f14 = src->f14; dst->f18 = src->f18; dst->f1C = src->f1C;
    dst->f20 = src->f20; dst->f24 = src->f24; dst->f28 = src->f28; dst->f2C = src->f2C;
    dst->m_v30 = src->m_v30;
    dst->f40 = src->f40; dst->f44 = src->f44; dst->f48 = src->f48; dst->f4C = src->f4C;
    dst->f50 = src->f50; dst->f54 = src->f54; dst->f58 = src->f58; dst->f5C = src->f5C;
    dst->f60 = src->f60; dst->f64 = src->f64; dst->f68 = src->f68;
    dst->m_p70 = src->m_p70;
    dst->f78 = src->f78; dst->f7C = src->f7C; dst->f80 = src->f80;
    dst->f84 = src->f84; dst->f88 = src->f88; dst->f8C = src->f8C;
    return dst;
}

// @decomp va=0x1401e5c20 symbol=CMDLCache_UnloadSlot status=cleaned name=CMDLCache_UnloadSlot subsys=engine_core
extern "C" DECOMP_NOINLINE void CMDLCache_UnloadSlot(void* self, u16 hMDL)
{
    EnterCriticalSection(g_MDLCacheLock);
    void* pEntry = g_pMDLCacheSlots[hMDL].m_pEntry;
    LeaveCriticalSection(g_MDLCacheLock);

    CMDLCache_ReleaseEntry(self, pEntry);

    EnterCriticalSection(g_MDLCacheLock);
    g_pMDLCacheSlots[hMDL].m_pEntry = nullptr;
    LeaveCriticalSection(g_MDLCacheLock);
}

// @decomp va=0x140217610 symbol=SendTable_DecodeVector4 status=cleaned name=SendTable_DecodeVector4 subsys=engine_core
extern "C" DECOMP_NOINLINE void SendTable_DecodeVector4(void* a, void* b, void* c, float* pOut)
{
    pOut[0] = SendTable_DecodeFloat(a, b, c);
    pOut[1] = SendTable_DecodeFloat(a, b, c);
    pOut[2] = SendTable_DecodeFloat(a, b, c);
    pOut[3] = SendTable_DecodeFloat(a, b, c);
}

// @decomp va=0x1404589a0 symbol=StudioConfigBlock_CopyAssign status=cleaned name=StudioConfigBlock_CopyAssign subsys=engine_core
extern "C" DECOMP_NOINLINE StudioConfigBlock_t* StudioConfigBlock_CopyAssign(
    StudioConfigBlock_t* dst,
    const StudioConfigBlock_t* src)
{
    dst->h00 = src->h00; dst->h04 = src->h04; dst->h08 = src->h08; dst->h0C = src->h0C;
    dst->h10 = src->h10; dst->h14 = src->h14; dst->h18 = src->h18; dst->h1C = src->h1C;
    dst->h20 = src->h20; dst->h24 = src->h24; dst->h28 = src->h28; dst->h2C = src->h2C;
    dst->h30 = src->h30; dst->h34 = src->h34; dst->h38 = src->h38; dst->h3C = src->h3C;
    dst->h40 = src->h40; dst->h44 = src->h44;
    dst->m_mid0 = src->m_mid0;
    dst->m_mid1 = src->m_mid1;
    dst->m_mid2 = src->m_mid2;
    dst->t0 = src->t0; dst->t1 = src->t1; dst->t2 = src->t2;
    dst->t3 = src->t3; dst->t4 = src->t4; dst->t5 = src->t5;
    return dst;
}

// @decomp va=0x1401d1f80 symbol=StudioHdr_GetAnimDesc status=cleaned name=StudioHdr_GetAnimDesc subsys=engine_core
extern "C" DECOMP_NOINLINE void* StudioHdr_GetAnimDesc(const CStudioHdr_t* self, s32 nIdx)
{
    StudioVModel_t* pVModel = self->m_pVModel;
    if (!pVModel)
    {
        StudioHdrRaw_t* pHdr = self->m_pStudioHdr;
        s32 i = ((u32)nIdx < pHdr->m_nNumLocalAnim) ? nIdx : 0;
        return (u8*)pHdr + pHdr->m_nLocalAnimIdx + (s64)i * 0xD0;
    }
    return pVModel->m_pAnims[nIdx].m_pAnimDesc;
}

// @decomp va=0x1401f84d0 symbol=StudioAsset_CompareTimestamp status=cleaned name=StudioAsset_CompareTimestamp subsys=engine_core
extern "C" DECOMP_NOINLINE bool StudioAsset_CompareTimestamp(const u64* pKeyA, const u64* pKeyB)
{
    StudioAssetRec_t* pA = StudioAsset_Lookup(g_StudioAssetTable, *pKeyA);
    StudioAssetRec_t* pB = StudioAsset_Lookup(g_StudioAssetTable, *pKeyB);
    return pA->m_nTimestamp < pB->m_nTimestamp;
}

// @decomp va=0x14020d450 symbol=StudioSlot_MarkActiveAndUpdate status=cleaned name=StudioSlot_MarkActiveAndUpdate subsys=engine_core
extern "C" DECOMP_NOINLINE void StudioSlot_MarkActiveAndUpdate(s32 nIdx, void* a, void* b)
{
    g_StudioSlots[nIdx].m_nActive = 1;
    StudioSlot_Update(nIdx, a, b);
}

// @decomp va=0x1402177c0 symbol=SendTable_SkipProp4 status=cleaned name=SendTable_SkipProp4 subsys=engine_core
extern "C" DECOMP_NOINLINE void SendTable_SkipProp4(void* a, void* b)
{
    SendTable_SkipProp(a, b);
    SendTable_SkipProp(a, b);
    SendTable_SkipProp(a, b);
    SendTable_SkipProp(a, b);
}

// @decomp va=0x140222110 symbol=StudioLog_CtorFormat status=cleaned name=StudioLog_CtorFormat subsys=engine_core
extern "C" DECOMP_NOINLINE void* StudioLog_CtorFormat(void** self, const char* fmt, ...)
{
    *self = &g_StudioLogVtable;
    va_list ap;
    va_start(ap, fmt);
    StudioLog_FormatV(self, fmt, ap);
    va_end(ap);
    return self;
}

// @decomp va=0x140457400 symbol=CStudioRenderContext_SetBoneWeight status=cleaned name=CStudioRenderContext::vfunc_22 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStudioRenderContext_SetBoneWeight(
    void* /*self*/,
    BoneWeightList_t* pList,
    s32 nIdx,
    float flWeight)
{
    g_pfnStudioCheckThread();
    pList->m_pData[nIdx].m_flWeight = flWeight;
}

// @decomp va=0x1401c21c0 symbol=Vec3_CopyAssign status=cleaned name=Vec3_CopyAssign subsys=engine_core
extern "C" DECOMP_NOINLINE Vec3U32_t* Vec3_CopyAssign(Vec3U32_t* dst, const Vec3U32_t* src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    return dst;
}

// @decomp va=0x1401cb180 symbol=Matrix3x4_GetOrigin status=cleaned name=Matrix3x4_GetOrigin subsys=engine_core
extern "C" DECOMP_NOINLINE void Matrix3x4_GetOrigin(const Matrix3x4U32_t* pMat, Vec3U32_t* pOut)
{
    pOut->x = pMat->m[0][3];
    pOut->y = pMat->m[1][3];
    pOut->z = pMat->m[2][3];
}

// @decomp va=0x140244db0 symbol=CModelRender_GetInstanceOrigin status=cleaned name=CModelRender::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CModelRender_GetInstanceOrigin(const CModelRenderObj_t* self, u32 nIdx)
{
    return self->m_pSlots[nIdx].m_pInst->m_Origin54;
}

// @decomp va=0x140244dd0 symbol=CModelRender_IsInstanceValid status=cleaned name=CModelRender::vfunc_4 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CModelRender_IsInstanceValid(const CModelRenderObj_t* self, u32 nIdx)
{
    return self->m_pSlots[nIdx].m_pInst->m_nHandle6C != -1;
}

// @decomp va=0x140253500 symbol=CModelLoader_GetSlotModel status=cleaned name=CModelLoader::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE void* CModelLoader_GetSlotModel(const CModelLoaderObj_t* self, u16 hSlot)
{
    return self->m_pEntries[hSlot].m_pModel;
}

// @decomp va=0x1402537f0 symbol=CModelLoader_MarkModelFlag status=cleaned name=CModelLoader::vfunc_9 subsys=engine_core
extern "C" DECOMP_NOINLINE void CModelLoader_MarkModelFlag(void* self, void* pArg)
{
    ModelLoader_GetModelObj(self, pArg)->m_nFlags |= 2u;
}

// @decomp va=0x140258230 symbol=CModelInfoClient_GetEntry status=cleaned name=CModelInfoClient::vfunc_28 subsys=engine_core
extern "C" DECOMP_NOINLINE ModelInfoEntry_t* CModelInfoClient_GetEntry(void* /*self*/, u32 nIdx)
{
    return &g_pModelInfoEntries[nIdx];
}

// @decomp va=0x1404572c0 symbol=CStudioRenderContext_Forward12 status=cleaned name=CStudioRenderContext::vfunc_12 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStudioRenderContext_Forward12(void* /*self*/, void* a, void* b, void* c)
{
    StudioRender_Forward12(a, b, c);
}

// @decomp va=0x1404572e0 symbol=CStudioRenderContext_Forward13 status=cleaned name=CStudioRenderContext::vfunc_13 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStudioRenderContext_Forward13(void* /*self*/, void* a, void* b, void* c)
{
    StudioRender_Forward13(a, b, c);
}

// @decomp va=0x1404573e0 symbol=CStudioRenderContext_GetBoneWeight status=cleaned name=CStudioRenderContext::vfunc_21 subsys=engine_core
extern "C" DECOMP_NOINLINE float CStudioRenderContext_GetBoneWeight(void* /*self*/, const BoneWeightList_t* pList, s32 nIdx)
{
    return pList->m_pData[nIdx].m_flWeight;
}

// @decomp va=0x140457c10 symbol=CStudioRenderContext_SetAmbientColor status=cleaned name=CStudioRenderContext::vfunc_23 subsys=engine_core
extern "C" DECOMP_NOINLINE void CStudioRenderContext_SetAmbientColor(StudioAmbientState_t* self, const Vec3U32_t* pColor)
{
    self->m_Color.x = pColor->x;
    self->m_Color.y = pColor->y;
    self->m_Color.z = pColor->z;
}

// @decomp va=0x140216d20 symbol=SendTable_DecodeFloatProxy status=cleaned name=SendTable_DecodeFloatProxy subsys=engine_core
extern "C" DECOMP_NOINLINE void SendTable_DecodeFloatProxy(SendDecodeCtx_t* self)
{
    float flVal = SendTable_DecodeFloat(self, self->m_pArg60, self->m_pArg68);
    self->m_flVal20 = flVal;
    if (self->m_pProxy && self->m_pProxy->m_pfnProxy)
    {
        self->m_pProxy->m_pfnProxy(self, self->m_pArg50, self->m_pOut58);
        return;
    }
    *(float*)self->m_pOut58 = flVal;
}

// @decomp va=0x140217460 symbol=SendTable_DecodeVector2D status=cleaned name=SendTable_DecodeVector2D subsys=engine_core
extern "C" DECOMP_NOINLINE void SendTable_DecodeVector2D(
    SendDecode2DCtx_t* self,
    void* pArg1,
    void* pArg2,
    float* pOut)
{
    float flSaved = self->m_fl1;
    pOut[0] = SendTable_DecodeFloat(self, pArg1, pArg2);
    self->m_fl0 = flSaved;
    pOut[1] = SendTable_DecodeFloat(self, pArg1, pArg2);
}

// @decomp va=0x1401cb410 symbol=Studio_SetDebugTarget status=cleaned name=Studio_SetDebugTarget subsys=engine_core
extern "C" DECOMP_NOINLINE void Studio_SetDebugTarget(
    void* pTarget,
    u8 bEnable,
    u8 bFlag,
    const char* pszName,
    const StudioDebugPos_t* pPos)
{
    g_bStudioDbgEnabled = bEnable;
    if (bEnable)
    {
        g_bStudioDbgFlag = bFlag;
        g_pStudioDbgTarget = pTarget;
        Engine_strncpy_raw(g_szStudioDbgName, pszName, 32);
        g_szStudioDbgName[31] = '\0';
        g_flStudioDbgX = pPos->x;
        g_flStudioDbgY = pPos->y;
        g_flStudioDbgZ = pPos->z;
    }
}

// @decomp va=0x140458850 symbol=CStudioRenderContext_QueueDrawCall status=cleaned name=CStudioRenderContext_QueueDrawCall subsys=engine_core
extern "C" DECOMP_NOINLINE void CStudioRenderContext_QueueDrawCall(
    void* pFunc,
    void* /*pUnused*/,
    const StudioConfigBlock_t* pConfig,
    u32 nArg9,
    u64 nArg5,
    u32 nArg6,
    u32 nArg7)
{
    StudioQueueBuf_t* pBuf = g_pfnStudioQueueAlloc(g_StudioQueueDrawId, sizeof(StudioQueueDrawCmd_t), 7);
    StudioQueueDrawCmd_t* pCmd = (StudioQueueDrawCmd_t*)(pBuf->m_pData + pBuf->m_nOffset);
    CRT_memset_sm(pCmd, 0, sizeof(StudioQueueDrawCmd_t));
    pCmd->m_pFunc = pFunc;
    pCmd->m_pCtx = g_StudioRenderObj;
    StudioConfigBlock_t tmp = *pConfig;
    StudioConfigBlock_CopyAssign(&pCmd->m_Config, &tmp);
    pCmd->m_nArg5 = nArg5;
    pCmd->m_nArg6 = nArg6;
    pCmd->m_nArg7 = nArg7;
    pCmd->m_nArg9 = nArg9;
    g_pfnStudioQueueSubmit(sizeof(StudioQueueDrawCmd_t));
}

// @decomp va=0x1402176c0 symbol=SendTable_DecodeVec4Proxy status=cleaned name=SendTable_DecodeVec4Proxy subsys=engine_core
extern "C" DECOMP_NOINLINE void SendTable_DecodeVec4Proxy(SendDecode4Ctx_t* self)
{
    void* pArg2 = self->m_pArg68;
    void* pArg1 = self->m_pArg60;
    float* pDst = (float*)&self->m_Val;
    pDst[0] = SendTable_DecodeFloat(self, pArg1, pArg2);
    pDst[1] = SendTable_DecodeFloat(self, pArg1, pArg2);
    pDst[2] = SendTable_DecodeFloat(self, pArg1, pArg2);
    pDst[3] = SendTable_DecodeFloat(self, pArg1, pArg2);
    if (self->m_pProxy && self->m_pProxy->m_pfnProxy)
    {
        self->m_pProxy->m_pfnProxy(self, self->m_pArg50, self->m_pOut58);
        return;
    }
    *self->m_pOut58 = self->m_Val;
}
