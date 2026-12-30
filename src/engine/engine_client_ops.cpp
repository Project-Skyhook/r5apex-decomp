// Source Engine Client, SplitScreen, Trace, NetworkStringTable & VGui Operations

#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include <cmath>
#include <cstdarg>
#include <cstring>
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>

// ============================================================================
// Data Structures & Interfaces
// ============================================================================

struct Vec3_CO
{
    float x, y, z;
};

struct Vec4f_CO
{
    float x, y, z, w;
};

struct GameTrace180_CO
{
    Vec4f_CO m_v00;          // +0x00
    Vec4f_CO m_v10;          // +0x10
    u32      m_n20;          // +0x20
    u32      m_n24;          // +0x24
    u32      m_n28;          // +0x28
    u32      m_n2C;          // +0x2C
    float    m_flFraction;   // +0x30
    u32      m_n34;          // +0x34
    u8       m_b38;          // +0x38
    u8       m_b39;          // +0x39
    u8       m_b3A;          // +0x3A
    u8       m_b3B;          // +0x3B
    u32      m_pad3C;        // +0x3C
    Vec4f_CO m_v40;          // +0x40
    u32      m_n50;          // +0x50
    u32      m_n54;          // +0x54
    u16      m_w58;          // +0x58
    u16      m_w5A;          // +0x5A
    u32      m_n5C;          // +0x5C
    u64      m_n60;          // +0x60
    u32      m_n68;          // +0x68
    u32      m_n6C;          // +0x6C
    u8       m_Tail70[0x110];// +0x70 .. +0x180
};

struct IConVarIntSet_CO
{
    virtual void S00() = 0;
    virtual void SetInt(s32 val) = 0; // +0x08
};

struct ConVarCheckBtn_CO
{
    u8  m_pad00[0x478];
    struct IDestroy30_CO* m_pSub478; // +0x478
    u8  m_pad480[0x10];
    u8* m_pConVar490;                // +0x490
};

struct IDestroy30_CO
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void S05() = 0;
    virtual void Destroy30(s32 flags) = 0; // +0x30
};

struct IAudioNotify_CO
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void Release() = 0;            // +0x10
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void S05() = 0;
    virtual void S06() = 0;
    virtual void Unregister(void* p) = 0;  // +0x38
};

struct MonitorDefaultObj_CO
{
    void**           m_vtable;   // +0x00
    u64              m_pad08;    // +0x08
    IAudioNotify_CO* m_pClient;  // +0x10
};

struct ForeachCtx_CO
{
    void (*m_pfn)(void* ctx, u8* elem); // +0x00
    void* m_pCtx;                       // +0x08
    u64   m_nStride;                    // +0x10
};

struct RefBlockVtbl_CO
{
    void (*m_pfn00)();
    void (*m_pfnRelease)(void* self, void* pBlock); // +0x08
};

struct RefBlock_CO
{
    RefBlockVtbl_CO* m_pVtbl;   // +0x00
    volatile long    m_nRefCnt; // +0x08
    u32              m_pad0C;   // +0x0C (payload at +0x10)
};

struct RefPair_CO
{
    u8* m_pA; // +0x00
    u8* m_pB; // +0x08
};

struct ISplitClientMgr_CO
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual s32  GetActiveSlot() = 0; // +0x28
};

struct SplitClientSlot_CO
{
    u8    m_pad00[0x171];
    u16   m_w171;         // +0x171 (actually two u8s)
    u8    m_pad173;
    s32   m_n174;         // +0x174
    s32   m_n178;         // +0x178
    s32   m_n17C;         // +0x17C
    u8    m_pad180[0x1D8];
    u8    m_Data358[0x18000];
    u8    m_bFlag18358;   // +0x18358
    u8    m_pad18359[0x9BF];
    u8    m_bFlag18D18;   // +0x18D18
    u8    m_pad18D19[0x57];
    u8    m_bFlag18D70;   // +0x18D70
    u8    m_pad18D71[0x1BCB7]; // total 0x34A28
};

struct SplitSlotOffEntry_CO
{
    u64 m_nOffset; // +0x00
    u8  m_pad08[0x18]; // total 0x20
};

struct IMatRenderCtx298_CO
{
    virtual void S00() = 0;
    virtual void Release() = 0; // +0x08
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void S05() = 0;
    virtual void S06() = 0;
    virtual void S07() = 0;
    virtual void S08() = 0;
    virtual void S09() = 0;
    virtual void S0A() = 0;
    virtual void S0B() = 0;
    virtual void S0C() = 0;
    virtual void S0D() = 0;
    virtual void S0E() = 0;
    virtual void S0F() = 0;
    virtual void S10() = 0;
    virtual void S11() = 0;
    virtual void S12() = 0;
    virtual void S13() = 0;
    virtual void S14() = 0;
    virtual void Submit298(s32 count, void* buf) = 0; // +0xA8
};

struct IMatSystem298_CO
{
    u8 m_pad[8];
};

struct IFileSystem1E0_CO
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void* Open(const char* name, const char* mode, const char* pathId, s32 flags) = 0; // +0x10
};

struct IConCmdName_CO
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void S05() = 0;
    virtual const char* GetName() = 0; // +0x30
};

struct AsyncIOHandle_CO
{
    u8    m_bOpen;   // +0x00
    u8    m_pad01[7];
    void* m_hFile;   // +0x08
};

struct AsyncIOReq_CO
{
    AsyncIOHandle_CO* m_pHandle; // +0x00
    s32               m_nState;  // +0x08
    u32               m_pad0C;
    u64               m_pad10;
    void (*m_pfnCb)(s32 id, void* pData); // +0x18
    u8                m_pad20[0x40];
    s32               m_nCbId;   // +0x60
    u8                m_CbData[4]; // +0x64
};

struct IConVarStr_CO
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void S05() = 0;
    virtual void S06() = 0;
    virtual void S07() = 0;
    virtual void S08() = 0;
    virtual void S09() = 0;
    virtual void S0A() = 0;
    virtual void S0B() = 0;
    virtual void S0C() = 0;
    virtual void S0D() = 0;
    virtual void SetValue(const char* val) = 0; // +0x70
    virtual const char* GetDefault() = 0;       // +0x78
    virtual void SetInt80(s32 val) = 0;         // +0x80
};

struct ConVarStrObj_CO
{
    void**      m_vtable;  // +0x00
    u8          m_pad08[0x50];
    const char* m_pszVal;  // +0x58
    u8          m_pad60[0x0C];
    s32         m_nVal6C;  // +0x6C
};

struct INetStrDict_CO
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual const char* GetString(s32 idx) = 0; // +0x18
    virtual bool        IsValid(s32 idx) = 0;   // +0x20
};

struct NetStrTableObj_CO
{
    u8              m_pad00[0x48];
    INetStrDict_CO* m_pItems;       // +0x48
    INetStrDict_CO* m_pClientItems; // +0x50
};

struct ICollideRelease_CO
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void S05() = 0;
    virtual void S06() = 0;
    virtual void S07() = 0;
    virtual void S08() = 0;
    virtual void S09() = 0;
    virtual void S0A() = 0;
    virtual void S0B() = 0;
    virtual void S0C() = 0;
    virtual void S0D() = 0;
    virtual void Destroy70(void* p) = 0; // +0x70
};

struct StudioVCollideObj_CO
{
    void** m_vtable;   // +0x00
    u64    m_pad08;    // +0x08
    u8     m_Data10[0x20]; // +0x10 (total 0x30)
};

struct StudioHWDataObj_CO
{
    void** m_vtable;   // +0x00
    u64    m_pad08;    // +0x08
    u8     m_Data10[0x48]; // +0x10 (total 0x58)
};

struct MDLCacheFlagObj_CO
{
    u8 m_pad00[0x68];
    u8 m_nFlags68; // +0x68
};

struct ICommandLine_CO
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void S05() = 0;
    virtual void S06() = 0;
    virtual void S07() = 0;
    virtual void S08() = 0;
    virtual const char* ParmValue(const char* name, const char* defVal) = 0; // +0x48
};

struct IMaterialCross_CO
{
    virtual const char* GetName() = 0; // +0x00
};

struct CmdBufSlot_CO
{
    u64 m_pad00;
    u8* m_pBase;    // +0x08
    u32 m_pad10;
    u32 m_nOffset;  // +0x14
};

struct CmdBufItem178_CO
{
    void (*m_pfn)(void* a, void* b, u32 c, void* d, u32 e, u32 f); // +0x00
    void* m_pArg0;      // +0x08
    u8    m_Data10[0x150]; // +0x10
    u32   m_nArg2;      // +0x160
    u32   m_pad164;
    void* m_pArg3;      // +0x168
    u32   m_nArg4;      // +0x170
    u32   m_nArg5;      // +0x174 (total 0x178)
};

struct CmdBufItem38_CO
{
    void (*m_pfn)(void* a, u32 b, void* c, void* d, void* e, u32 f, u32 g); // +0x00
    void* m_pArg0;  // +0x08
    u32   m_nArg1;  // +0x10
    u32   m_pad14;
    void* m_pArg2;  // +0x18
    void* m_pArg3;  // +0x20
    void* m_pArg4;  // +0x28
    u32   m_nArg5;  // +0x30
    u32   m_nArg6;  // +0x34 (total 0x38)
};

struct ClientStateMsg18_CO
{
    u8  m_pad00[0x20];
    u32 m_n20;    // +0x20
    u32 m_n24;    // +0x24
    u32 m_n28;    // +0x28
    u32 m_n2C;    // +0x2C
    u32 m_n30;    // +0x30
    u8  m_Data34[4]; // +0x34
};

struct ClientStateObj_CO
{
    u8  m_pad00[0x88];
    s32 m_nSignonState; // +0x88
};

struct ModelStudioDesc_CO
{
    u8  m_pad00[0x108];
    u32 m_nFlags;    // +0x108
    u8  m_pad10C[0x34];
    u16 m_hStudio;   // +0x140
};

struct IModelInfoHelper_CO
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void S05() = 0;
    virtual void* GetStudioHdr(void* pModel) = 0; // +0x30
    virtual void S07() = 0;
    virtual void* ResolveModel(void* pKey) = 0;   // +0x40
};

struct IDataCacheParent_CO
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void S05() = 0;
    virtual void S06() = 0;
    virtual void S07() = 0;
    virtual void S08() = 0;
    virtual void S09() = 0;
    virtual void S0A() = 0;
    virtual void S0B() = 0;
    virtual void S0C() = 0;
    virtual void S0D() = 0;
    virtual void S0E() = 0;
    virtual void SetSectionOpt(s32 val, const char* name) = 0; // +0x78
};

struct DataCacheSec17_CO
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual const char* GetName() = 0; // +0x10
    u8                   m_pad08[0x60];
    IDataCacheParent_CO* m_pCache;     // +0x68
};

struct EngineListItem_CO
{
    u8  m_bValid; // +0x00
    u8  m_pad01[3];
    s32 m_nId;    // +0x04
};

// ============================================================================
// External Symbols
// ============================================================================

extern "C" {
extern void VGui_CheckButton_SetSelected_CO(ConVarCheckBtn_CO* self, bool bSel);

extern void* g_MonitorDefaultVtbl_CO[];
extern void* g_ConVarCheckBtnVtbl_CO[];
extern void  VGui_CheckButton_Dtor_CO(ConVarCheckBtn_CO* self);

extern u8                   g_SplitClientMgr_CO[0x100000];
extern SplitSlotOffEntry_CO g_SplitSlotOffsets_CO[1];
extern s32                  g_nSplitSlotRefTick_CO;
extern Vec3_CO              g_SplitSlotViewPos_CO[1];

extern void*** g_ppMatSystem_CO;
extern s32     g_nMat298Enabled_CO;
extern s32     Mat298_BuildData_CO(void* buf);

extern IFileSystem1E0_CO* g_pFileSystem_CO;
extern void Error_CO(const char* fmt, ...);

extern s32 StrICmp_CO(const char* a, const char* b);
extern void (*g_pfnCloseHandle_CO)(void*);

extern u32             g_nEngineFlags_CO;
extern ConVarStrObj_CO* g_pCvarTarget_CO;
extern IConVarStr_CO*  g_pCvarDefaultSrc_CO;

extern void* g_StudioVCollideVtbl_CO[];
extern void* g_StudioHWDataVtbl_CO[];
extern void* g_StudioBaseVtbl_CO[];
extern ICollideRelease_CO* g_pPhysCollision_CO;
extern ICollideRelease_CO* g_pStudioRender_CO;

extern void*** g_ppStudioMatSys_CO;
extern void    MDLCache_CbA_CO();
extern void    MDLCache_CbB_CO();

extern u8              g_CommandLine_CO[64];
extern u8              g_bCommandLineInit_CO;

extern IMaterialCross_CO* GetMaterialAtCrossHair_CO();

extern IConVarStr_CO*  g_pCvarFogA_CO;
extern ConVarStrObj_CO* g_pCvarFogB_CO;
extern ConVarStrObj_CO* g_pCvarFogC_CO;
extern IConVarStr_CO*  g_pCvarFogDst_CO;
extern alignas(16) Vec4f_CO g_vFogColorZero_CO;

extern void*** g_ppNetHandler_CO;

extern void*** g_ppMDLCache_CO;
extern void    CModelLoader_Studio_LoadModel_CO(ModelStudioDesc_CO* pModel);

extern u8                  g_ModelInfoHelper_CO[64];

extern u64                g_ListA_Count_CO;
extern EngineListItem_CO* g_ListA_Items_CO[1];
extern u64                g_ListB_Count_CO;
extern EngineListItem_CO* g_ListB_Items_CO[1];
extern u64                g_ListC_Count_CO;
extern EngineListItem_CO* g_ListC_Items_CO[1];
}

// ============================================================================
// Preserved Verified Exact Matches
// ============================================================================

// @decomp va=0x140220bf0 symbol=GameTrace_CopyAssign status=cleaned name=sub_140220bf0 subsys=engine_core
extern "C" DECOMP_NOINLINE GameTrace180_CO* GameTrace_CopyAssign(GameTrace180_CO* dst, const GameTrace180_CO* src)
{
    dst->m_v00 = src->m_v00;
    dst->m_v10 = src->m_v10;
    dst->m_n20 = src->m_n20;
    dst->m_n24 = src->m_n24;
    dst->m_n28 = src->m_n28;
    dst->m_n2C = src->m_n2C;
    dst->m_flFraction = src->m_flFraction;
    dst->m_n34 = src->m_n34;
    dst->m_b38 = src->m_b38;
    dst->m_b39 = src->m_b39;
    dst->m_b3A = src->m_b3A;
    dst->m_b3B = src->m_b3B;
    dst->m_v40 = src->m_v40;
    dst->m_n50 = src->m_n50;
    dst->m_n54 = src->m_n54;
    dst->m_w58 = src->m_w58;
    dst->m_w5A = src->m_w5A;
    dst->m_n5C = src->m_n5C;
    dst->m_n60 = src->m_n60;
    dst->m_n68 = src->m_n68;
    dst->m_n6C = src->m_n6C;
    memcpy(dst->m_Tail70, src->m_Tail70, 0x110);
    return dst;
}

// @decomp va=0x140288f60 symbol=CConVarCheckButton_vfunc_286 status=cleaned name=CConVarCheckButton::vfunc_286 subsys=engine_core
extern "C" DECOMP_NOINLINE void CConVarCheckButton_vfunc_286(ConVarCheckBtn_CO* self, bool bSel)
{
    VGui_CheckButton_SetSelected_CO(self, bSel);
    reinterpret_cast<IConVarIntSet_CO*>(self->m_pConVar490 + 0x40)->SetInt(bSel);
}

// @decomp va=0x14021ded0 symbol=Engine_ReturnOne32 status=cleaned name=shared_vfunc_21ded0 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 Engine_ReturnOne32()
{
    return 1;
}

// ============================================================================
// Batch D1: Clean Virtual-Call Dispatchers & Engine Client Operations
// ============================================================================

// @decomp va=0x1402a45b0 symbol=MonitorDefaultChanges_vfunc_8 status=cleaned name=MonitorDefaultChanges::vfunc_8 subsys=engine_core
extern "C" DECOMP_NOINLINE MonitorDefaultObj_CO* MonitorDefaultChanges_vfunc_8(MonitorDefaultObj_CO* self, u32 nFlags)
{
    self->m_vtable = g_MonitorDefaultVtbl_CO;
    if (self->m_pClient)
    {
        self->m_pClient->Unregister(self);
        self->m_pClient->Release();
        self->m_pClient = nullptr;
    }
    if (nFlags & 1)
        operator_delete_sized(self, 0x18);
    return self;
}








// @decomp va=0x140288f00 symbol=CConVarCheckButton_vfunc_37 status=cleaned name=CConVarCheckButton::vfunc_37 subsys=engine_core
extern "C" DECOMP_NOINLINE ConVarCheckBtn_CO* CConVarCheckButton_vfunc_37(ConVarCheckBtn_CO* self, u32 nFlags)
{
    *reinterpret_cast<void***>(self) = g_ConVarCheckBtnVtbl_CO;
    if (self->m_pSub478)
        self->m_pSub478->Destroy30(1);
    VGui_CheckButton_Dtor_CO(self);
    if (nFlags & 1)
        operator_delete_sized(self, 0x498);
    return self;
}

// @decomp va=0x1401e0c20 symbol=FileSystem_OpenWriteOrError status=cleaned name=FileSystem_OpenWriteOrError subsys=engine_core
extern "C" DECOMP_NOINLINE void* FileSystem_OpenWriteOrError(const char* pszFilename)
{
    void* h = g_pFileSystem_CO->Open(pszFilename, "wb", "MOD", 0);
    if (!h)
        Error_CO("Error opening %s! (Check for write enable)\n", pszFilename);
    return h;
}








// @decomp va=0x1401f96c0 symbol=Array_ReverseDestroy status=cleaned name=Array_ReverseDestroy subsys=engine_core
extern "C" DECOMP_NOINLINE void Array_ReverseDestroy(u8* pBase, u64 nStride, u64 nCount, void (*pfnDtor)(void*))
{
    u8* pCur = pBase + nStride * nCount;
    for (u64 i = nCount; i != 0; --i)
    {
        pCur -= nStride;
        pfnDtor(pCur);
    }
}























// ============================================================================
// Batch F2: Pixel Converters, StringTable, SplitClient, ModelRender & Threads
// ============================================================================

#define VP1_F2(p, i) virtual void p##_##i() = 0
#define VP4_F2(p, b) VP1_F2(p, b##_0); VP1_F2(p, b##_1); VP1_F2(p, b##_2); VP1_F2(p, b##_3)
#define VP8_F2(p, b) VP4_F2(p, b##_a); VP4_F2(p, b##_b)
#define VP16_F2(p, b) VP8_F2(p, b##_a); VP8_F2(p, b##_b)

struct ISplitMgr28_F2
{
    VP4_F2(sm, 0); VP1_F2(sm, 4);
    virtual s32 GetSlot28() = 0; // +0x28 (5)
};

struct SplitClientSlot_F2
{
    u8  m_pad00[0xA8];
    s32 m_nSignonA8;    // +0xA8
    u8  m_padAC[0x18C74];
    s32 m_nPrevVec[3];  // +0x18D20
    s32 m_npad18D2C;
    s32 m_nCurVec[3];   // +0x18D30
    s32 m_nCurVal18D3C; // +0x18D3C
    s32 m_nTargetIdx;   // +0x18D40
    s32 m_nMinTick;     // +0x18D44
    u8  m_padEnd[0x34A28 - 0x18D48];
};
static_assert(sizeof(SplitClientSlot_F2) == 0x34A28, "SplitClientSlot_F2");

struct INetStrTableB8_F2
{
    VP16_F2(nt, 0); VP4_F2(nt, 16); VP1_F2(nt, 20); VP1_F2(nt, 21); VP1_F2(nt, 22);
    virtual void SetLockB8(bool bLock) = 0; // +0xB8 (23)
};

struct INetStrContainer20_F2
{
    VP4_F2(nc, 0);
    virtual INetStrTableB8_F2* GetTable20(s32 idx) = 0; // +0x20 (4)
};

struct IRdrNotify58_F2
{
    VP8_F2(rn, 0); VP1_F2(rn, 8); VP1_F2(rn, 9); VP1_F2(rn, 10);
    virtual void Notify58(s32 a, s32 b) = 0; // +0x58 (11)
};

struct NetStrTableChanged_F2
{
    u8   m_pad00[0x20];
    s32  m_nVal20; // +0x20
    s32  m_nVal24; // +0x24
    u8   m_pad28[0x10];
    void (*m_pfnChanged38)(void* pUser, void* pTable, s32 idx, const char* pszStr, void* pData); // +0x38
    void* m_pUser40; // +0x40
};

struct TokenParser_F2
{
    s32   m_n00; // +0x00
    s32   m_n04; // +0x04
    void* m_p08; // +0x08
    u8    m_b10; // +0x10
};

struct ModelRdrItem17_F2
{
    u8    m_pad00[0x0C];
    u32   m_n0C;   // +0x0C
    u32   m_pad10;
    float m_fl14;  // +0x14
    float m_fl18;  // +0x18
};

struct StdString_F2
{
    union
    {
        char  m_Buf[16];
        char* m_pPtr;
    };
    u64 m_nSize;     // +0x10
    u64 m_nCapacity; // +0x18
};

struct CurveSeg_F2
{
    s8 m_nBase;  // +0x00
    s8 m_nBias;  // +0x01
    s8 m_nScale; // +0x02
};

struct ThreadLaunchPair_F2
{
    u64 (*m_pfn)(void* arg);
    void* m_pArg;
};

struct StrCursor24_F2
{
    const char* m_pCur;
    u64         m_n08;
    u64         m_n10;
};

struct ICmdLine_F2
{
    VP4_F2(cl, 0);
    virtual const char* ParmValue20(const char* pszKey, const char** pOut) = 0; // +0x20 (4)
    VP4_F2(cl, 5); VP1_F2(cl, 9); VP1_F2(cl, 10);
    virtual s32 CheckParm58(const char* pszKey) = 0; // +0x58 (11)
};

struct DevShotsObj_F2
{
    u8 m_bActive00; // +0x00
    u8 m_pad01[3];
    u8 m_Sub04[0x0C]; // +0x04
    u8 m_Sub10[0x10]; // +0x10
};

struct LogSink_F2
{
    void* m_pFile00; // +0x00
    u8    m_b08;     // +0x08
    u8    m_bWarn09; // +0x09
};

struct IMDLCache68_F2
{
    VP8_F2(md, 0); VP4_F2(md, 1); VP1_F2(md, 12);
    virtual u8* GetStudio68(u16 h, s32 zero) = 0; // +0x68 (13)
};

struct ISpatialPart_F2
{
    VP16_F2(sp, 0); VP4_F2(sp, 16);
    virtual void VA0(u16 h, float* pMin, float* pMax) = 0; // +0xA0 (20)
    virtual void VA8(u16 h) = 0;                           // +0xA8 (21)
    virtual void VB0() = 0;                                // +0xB0 (22)
};

struct StaticPropLink10_F2
{
    u16 m_hSpatial; // +0x00
    u16 m_pad02;
    u32 m_nPropIdx; // +0x04
    u64 m_pad08;    // total 0x10
};

struct StaticPropData20_F2
{
    u16 m_hMdl;     // +0x00
    u8  m_pad02[6];
    u32 m_nPacked08;// +0x08
    u8  m_pad0C[0x14]; // total 0x20
};

struct StaticPropMgr_F2
{
    u8                   m_pad00[0x10];
    StaticPropData20_F2* m_pProps10;   // +0x10
    u8                   m_pad18[0x10];
    StaticPropLink10_F2* m_pLinks28;   // +0x28
    u8                   m_pad30[8];
    u8*                  m_pMatrices38;// +0x38
    u8                   m_pad40[0x0C];
    u32                  m_nCount4C;   // +0x4C
};

extern IMDLCache68_F2* g_pMDLCache68_F2;

extern "C" {
extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
extern __declspec(dllimport) void* __stdcall TlsGetValue(u32 dwTlsIndex);

extern u8    g_SplitClientObj_F2[0x100000];
extern s32   g_EntityTicks_F2[65536];
extern s32   g_nServerState_F2;
extern void  Host_ChangeLevel_F2(void* pArgs);
extern void  Host_MapFallback_F2(void* pArgs, s32 zero);

extern u8    g_NetStrContainerObj_F2[0x40];
extern u8    g_bNetStrLock_F2;
extern s32   g_nNetStrTableCount_F2;

extern u8    g_RdrNotifyObj_F2[0x40];
extern const char* CNetworkStringTable_GetStr_F2(NetStrTableChanged_F2* self, s32 idx);

extern u8    g_bTokenInit_F2;
extern u8    g_TokenCharMap_F2[0x100];

extern void  ModelRender_PassA_F2(void* self, ModelRdrItem17_F2* pItem, u32 n0C, float fl14, u8* pOut50, u16* pOut2);
extern void  ModelRender_PassB_F2(ModelRdrItem17_F2* pItem, float fl18, u8* pOut50, s32 zero, s32 thirty);
extern u16   FloatToHalf_F2(float v);
extern char* StdStr_Alloc_F2(u64 sz);

extern CurveSeg_F2 g_CurveTable_F2[256];
extern float       Curve_EvalLeaf_F2(const u8* pNode, s32 rem);

extern void  Thread_PreFree_F2(void* p);
extern void  SizedDelete_F2(void* p, u64 sz);
extern u8    g_ThreadCS_F2[40];
extern s32   g_nThreadTls_F2;
extern u8    g_ThreadFlags_F2[256];

extern u8    g_bCmdLineReady_F2;
extern u8    g_CmdLineObj_F2[64];
extern bool  DevShots_Init_F2(void* pSub10, bool bHasFlag, const char* pszFile, void* pSub04);

extern u64*  COM_GetPrintOptions_F2();
extern s32   Vsnprintf_CRT_F2(u64 opts, char* buf, u64 cnt, const char* fmt, void* locale, va_list ap);
extern s32   Fputs_CRT_F2(const char* str, void* file);
extern void  Engine_Warning_F2(s32 chan, const char* fmt, ...);

extern void  TransformAABB_F2(float* pOutMin, float* pOutMax, const u8* pMat, const float* pInMin, const float* pInMax);
extern u8    g_SpatialPartObj_F2[64];
}





// @decomp va=0x1401b9b70 symbol=ImageLoader_RGBA8888ToARGB1555 status=cleaned name=sub_1401b9b70 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToARGB1555(const u8* pSrc, u16* pDst, s32 nPixels)
{
    const u8* pEnd = pSrc + nPixels * 4;
    for (; pSrc < pEnd; pSrc += 4, ++pDst)
    {
        u16 val = static_cast<u16>(((pSrc[0] & 0xFFF8) << 5) | pSrc[1]);
        val = static_cast<u16>(((val & 0xFFF8) | ((pSrc[3] & 0xFF80) << 6)) << 2);
        *pDst = static_cast<u16>(val | (pSrc[2] >> 3));
    }
}

// @decomp va=0x1401b9a90 symbol=ImageLoader_RGBA8888ToRGB565 status=cleaned name=sub_1401b9a90 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToRGB565(const u8* pSrc, u16* pDst, s32 nPixels)
{
    const u8* pEnd = pSrc + nPixels * 4;
    for (; pSrc < pEnd; pSrc += 4, ++pDst)
    {
        u16 val = static_cast<u16>(((pSrc[0] & 0xFFF8) << 5) | pSrc[1]);
        *pDst = static_cast<u16>(((val & 0xFFFC) << 3) | (pSrc[2] >> 3));
    }
}

// @decomp va=0x1401b9b10 symbol=ImageLoader_RGBA8888ToRGB555 status=cleaned name=sub_1401b9b10 subsys=engine_core
extern "C" DECOMP_NOINLINE void ImageLoader_RGBA8888ToRGB555(const u8* pSrc, u16* pDst, s32 nPixels)
{
    u16* out = pDst;
    const u8* pEnd = pSrc + nPixels * 4;
    for (; pSrc < pEnd; pSrc += 4, ++out)
    {
        u16 val = static_cast<u16>(((pSrc[0] & 0xFFF8) << 5) | pSrc[1]);
        *out = static_cast<u16>(((val & 0xFFF8) << 2) | (pSrc[2] >> 3));
    }
}

// ============================================================================
// Batch L1: Precise Floating-Point & SSE Engine Operations
// ============================================================================

#pragma float_control(precise, on, push)

struct ModelLoaderSlot160_L1
{
    u8      m_pad00[0x118];
    Vec3_CO m_vMins; // +0x118
    Vec3_CO m_vMaxs; // +0x124
    u8      m_pad130[0x30]; // total 0x160
};
static_assert(sizeof(ModelLoaderSlot160_L1) == 0x160, "ModelLoaderSlot160_L1");

struct ModelLoaderObj_L1
{
    u8                     m_pad00[0x68];
    ModelLoaderSlot160_L1* m_pSlots68; // +0x68
};

struct IMatRenderCtx_L1
{
    virtual void S00() = 0;
    virtual void Release08() = 0; // +0x08
    VP16_F2(rc, 2);
    VP8_F2(rc, 18);
    VP1_F2(rc, 26); VP1_F2(rc, 27);
    virtual void SetAmbientE0(const void* pCubes) = 0; // +0xE0 (28)
    VP16_F2(rc, 29); VP8_F2(rc, 45); VP4_F2(rc, 53);
    virtual void PopMatrix1C8(s32 mode) = 0; // +0x1C8 (57)
    VP16_F2(rc, 58); VP16_F2(rc, 74); VP16_F2(rc, 90); VP16_F2(rc, 106);
    VP8_F2(rc, 122); VP4_F2(rc, 130); VP1_F2(rc, 134);
    virtual void GetViewport438(s32* pW, s32* pH) = 0; // +0x438 (135)
    virtual s32  GetViewportYOff440() = 0;              // +0x440 (136)
};

struct IMatSystem3F0_L1
{
    VP16_F2(ms, 0); VP16_F2(ms, 16); VP16_F2(ms, 32); VP16_F2(ms, 48);
    VP16_F2(ms, 64); VP16_F2(ms, 80); VP16_F2(ms, 96); VP8_F2(ms, 112);
    VP4_F2(ms, 120); VP1_F2(ms, 124); VP1_F2(ms, 125);
    virtual IMatRenderCtx_L1* GetRenderContext3F0() = 0; // +0x3F0 (126)
};

struct TraceBoxList_L1
{
    u8     m_pad00[0x428];
    u64    m_nCount428;   // +0x428
    void*  m_pTrace430;   // +0x430
    u64    m_pad438;
    __m128 m_vMins440;    // +0x440
    __m128 m_vMaxs450;    // +0x450
};

struct IEngineTrace_L1
{
    virtual void  TraceRayInternal00(void* pRayBuf, void* pFilter) = 0; // +0x00 (0)
    VP8_F2(et, 1); VP1_F2(et, 9);
    virtual void* ResolveCollideable50(void* pEnt) = 0;                 // +0x50 (10)
    VP8_F2(et, 11); VP1_F2(et, 19); VP1_F2(et, 20);
    virtual void* GetSpatialPartitionA8() = 0;                          // +0xA8 (21)
    virtual u16   GetWorldHandleB0() = 0;                               // +0xB0 (22)
};

struct DefaultTraceFilter_L1
{
    void** m_pVtbl;
    s32    m_nZero;
    u32    m_pad0C;
};

struct ViewPopScope_L1
{
    Vec3_CO m_vSavedPos; // +0x00
    u8      m_bSkip0C;   // +0x0C
};

struct DecodeFloatCtx_L1
{
    __m128 m_vVal00;     // +0x00
    u8     m_pad10[0x10];
    float  m_flOut20;    // +0x20
    float  m_flOut24;    // +0x24
    u8     m_pad28[0x10];
    u8*    m_pProp38;    // +0x38
    u8     m_pad40[0x10];
    void*  m_pStruct50;  // +0x50
    void*  m_pOut58;     // +0x58
    void*  m_pProp60;    // +0x60
    void*  m_pBuf68;     // +0x68
};

struct SendProp58_L1
{
    u8  m_pad00[0x58];
    u32 m_nFlags58; // +0x58
};

struct StudioRenderView_L1
{
    u64     m_pad00;
    Vec3_CO m_v08;    // +0x08
    Vec3_CO m_v14;    // +0x14
    Vec3_CO m_v20;    // +0x20
    Vec3_CO m_v2C;    // +0x2C
    float   m_fl38;   // +0x38
    float   m_fl3C;   // +0x3C
    u8      m_pad40[0x114];
    s32     m_n154;   // +0x154
};

struct StateSnapshot1AC_L1
{
    u8      m_pad00[0x38];
    Vec3_CO m_v38;        // +0x38
    __m128  m_q44;        // +0x44
    u8      m_pad54[0x1C];
    u32     m_n70;        // +0x70
    u8      m_pad74[0x18];
    u32     m_n8C;        // +0x8C
    u32     m_pad90;
    Vec3_CO m_v94;        // +0x94
    u8      m_padA0[0xAC];
    Vec3_CO m_v14C;       // +0x14C
    __m128  m_q158;       // +0x158
    u64     m_n168;       // +0x168
    u64     m_n170;       // +0x170
    u64     m_n178;       // +0x178
    u32     m_n180;       // +0x180
    u8      m_pad184[0x1C];
    Vec3_CO m_v1A0;       // +0x1A0
    float   m_fl1AC;      // +0x1AC
};

struct IModelInfo08_L1
{
    virtual void S00() = 0;
    virtual u8*  GetModel08(s32 idx) = 0; // +0x08
};

struct IMDLCacheA8_L1
{
    VP16_F2(mc, 0); VP4_F2(mc, 16); VP1_F2(mc, 20);
    virtual void* GetStudioHdrA8(u16 h) = 0; // +0xA8 (21)
};

struct AmbientCubeBuf_L1
{
    __m128 m_v00;
    __m128 m_v10;
    __m128 m_v20;
    __m128 m_v30;
    u64    m_n40;
    u64    m_n48;
};

struct QpcFreqInfo_L1
{
    u64 m_pad00;
    u64 m_nFreq08;
};

struct EntSerialEntry_L1
{
    u32 m_n00;
    u32 m_nSerial04;
    u8  m_pad08[0x38]; // stride 0x40
};
static_assert(sizeof(EntSerialEntry_L1) == 0x40, "EntSerialEntry_L1");

struct IConVar78_L1
{
    VP8_F2(cv, 0); VP4_F2(cv, 8); VP1_F2(cv, 12); VP1_F2(cv, 13); VP1_F2(cv, 14);
    virtual void SetFloat78(float v) = 0; // +0x78 (15)
    virtual void SetInt80(s32 v) = 0;     // +0x80 (16)
};

struct ConVarFloat68_L1
{
    void** m_pVtbl;
    u8     m_pad08[0x60];
    float  m_flVal68; // +0x68
};

struct ModelRender10In_L1
{
    u8  m_pad00[0x0C];
    u32 m_n0C; // +0x0C
    u16 m_w10; // +0x10
};

extern "C" {
extern IMatSystem3F0_L1* g_pMatSystem_L1;
extern IMDLCacheA8_L1*   g_pMDLCacheA8_L1;
extern double            g_flModelInfoTime_L1;
extern double            Plat_FloatTime_L1();
extern void              Trace_SetupRay_L1(const void* pRay, u32 nMask, void* pRayBuf);
extern void              Trace_InitEntCtx_L1(void* pCtx, void* pRayBuf, s32 zero);
extern void              Trace_ClipEntity_L1(void* pCtx, void* pColl, void* pRayBuf, void* pHitBuf, u64 zero);
extern void              Trace_Finalize_L1(void* pRayBuf, GameTrace180_CO* pTrace);
extern void              Spatial_EnumBox_L1(void* pSpatial, u16 hWorld, const void* pBox, s32 zero, void* pList);
extern void*             g_DefaultTraceFilterVtbl_L1[];
extern Vec4f_CO          g_DefaultTraceSurf_L1;
extern alignas(16) __m128 g_SavedMatrix4x4_L1[4];
extern Vec3_CO           g_SavedViewPos_L1;
extern alignas(16) __m128 g_MatrixMaskW_L1;
extern float             g_flNormalizeEps_L1;
extern s32               g_nBackoffAttempts_L1;
extern u8                g_BackoffRng_L1[64];
extern double            Rng_NextDouble_L1(void* pRng);
extern s64               g_nBackoffCur_L1;
extern s64               g_nBackoffMax_L1;
extern double            g_flBackoffMin_L1;
extern double            g_flBackoffMax_L1;
extern s64               GetTime100ns_L1();
extern s64               g_nBackoffNextTime_L1;
extern float             Noise_Sample3D_L1(const Vec3_CO* pPos);
extern float             SqrtF_L1(float x);
extern float             DecodeFloat_L1(DecodeFloatCtx_L1* pCtx, void* pProp, void* pBuf);
extern void              ReadBitVec3Raw_L1(void* pBuf, Vec3_CO* pOut);
extern ConVarStrObj_CO*  g_pConVar7E050_L1;
extern s32               g_nVal7E050_L1;
extern void              RenderOverlayPass_L1(void* pObj, s32 nIdx, s32 nPass, s32 nVal, float flVal);
extern u32               ModelLight_FindIdx_L1(void* pArg, s32* pOutA, u16* pOutB);
extern void              ModelLight_Unpack_L1(u32 nIdx, float flScale, void* pOut);
extern void              ModelLight_Apply_L1(void* pArg, void* pOut);
extern QpcFreqInfo_L1*   Qpc_GetInfo_L1();
extern u64               g_nQpcFreq_L1;
extern double            g_flQpcInvUs_L1;
extern double            g_flQpcInvMs_L1;
extern EntSerialEntry_L1 g_EntSerialTable_L1[4096];
extern double            g_flEntCheckTime_L1;
extern IConVar78_L1*     g_pCvarFogA_L1;
extern ConVarStrObj_CO*  g_pCvarFogB_L1;
extern ConVarStrObj_CO*  g_pCvarFogC_L1;
extern IConVar78_L1*     g_pCvarFogDst_L1;
extern alignas(16) __m128 g_vFogZero_L1;
extern void              Engine_VFunc223_Target_L1(void* a, void* b, u8 c, float d, void* e, void* f, void* pad, void* g);
extern float             g_flViewFov_L1;
extern u32               g_nViewFlags_L1;
extern Vec3_CO           g_vViewOrigin_L1;
extern s32               g_nConVarMinVal_L1;
extern float             g_flConVarSaved_L1;
extern ConVarFloat68_L1* g_pConVarFloat68_L1;

extern float Math_FloorF_R1(float x);
extern float Math_SqrtF_R1(float x);
extern Vec3_CO g_NoiseGradTbl_R1[12];
extern float Noise_Perlin3D_R1(const Vec3_CO* pPos);
extern u32   Plat_MSTime_R1();
}

struct Vec2_R1 { float x, y; };

struct SampleGrid_R1
{
    const float* pX;
    const float* pY;
    const float* pDX;
    const float* pDY;
};

struct DbgFrameRec_R1
{
    u32   m_nTime00;     // +0x00
    float m_flVal04;     // +0x04
    float m_flVal08;     // +0x08
    float m_flVal0C;     // +0x0C
    u8    m_pad10[0x10];
    void* m_p20;         // +0x20
    void* m_p28;         // +0x28
    void* m_p30;         // +0x30
    u8    m_Data38[0x400]; // +0x38 (total 0x438)
};
static_assert(sizeof(DbgFrameRec_R1) == 0x438, "DbgFrameRec_R1 size");

extern "C" {
extern Vec2_R1        g_SampleOffsets_R1[5];
extern u32            g_nDbgIdxA_R1;
extern DbgFrameRec_R1 g_DbgFramesA_R1[4];
extern u32            g_nDbgIdxB_R1;
extern DbgFrameRec_R1 g_DbgFramesB_R1[4];
}













// @decomp va=0x1402b3810 symbol=Noise_EvalBand3D status=cleaned name=sub_1402b3810 subsys=engine_core
extern "C" DECOMP_NOINLINE float Noise_EvalBand3D(const Vec3_CO* pPos, float t)
{
    Vec3_CO pt;
    pt.x = pPos->x * 0.33f;
    float y = pPos->y;
    float s = t * 10.0f;
    pt.y = (y - s) * 0.33f;
    pt.z = s + 100.0f;
    float n = Noise_Sample3D_L1(&pt);
    float val = (n * 0.8f + 0.5f) - (y - 3.0f) * 0.3f - 1.0f + t * 3.0f;
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(val), _mm_setzero_ps()), _mm_set_ss(1.0f)));
}

static __forceinline float Clamp01_R1(float v)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(v), _mm_setzero_ps()), _mm_set_ss(1.0f)));
}



































#pragma float_control(pop)














// ============================================================================
// Batch U2B: Clean Medium Engine Core, Client, MDLCache, DataCache & Stdio Ops
// ============================================================================

struct CfgFlag6C_U2B
{
    u8  m_pad00[0x6C];
    s32 m_nFlag6C;
};

struct LockedMgr80_U2B
{
    u8 m_pad00[0x80];
    u8 m_CS80[40];
};

struct MDLCacheSlot18_U2B
{
    u64   m_n00;
    u64   m_n08;
    void* m_pEntry10;
};
static_assert(sizeof(MDLCacheSlot18_U2B) == 0x18, "MDLCacheSlot18_U2B");

struct MDLPhysWrap_U2B
{
    u8    m_pad00[0x10];
    void* m_pData10;
};

struct MDLSubHdr_U2B
{
    u8               m_pad00[0x20];
    MDLPhysWrap_U2B* m_pPhys20;
};

struct MDLHdrPtr_U2B
{
    void*          m_p00;
    MDLSubHdr_U2B* m_pSub08;
};

struct MDLStudio20_U2B
{
    u8    m_pad00[0x40];
    void* m_p40;
    u32   m_n48;
};

struct MDLCacheEntry_U2B
{
    MDLHdrPtr_U2B*   m_pHdr00;
    u8               m_pad08[0x18];
    MDLStudio20_U2B* m_p20;
    u8               m_Sub28[0x18];
};

struct IStudioNotify58_U2B
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0;
    virtual void Notify58(void* pSub) = 0; // +0x58
};

struct ConCmdArgs_U2B
{
    s32         m_n00;
    s32         m_nArgc04;
    u8          m_pad08[0x408];
    const char* m_ppArgv410[8];
};

struct LogSink45e_U2B
{
    void* m_pFile00;
    u8    m_b08;
    u8    m_bEcho09;
};

struct SpinLockObj_U2B
{
    u8 m_pad00[0x60];
    union {
        struct {
            volatile s32 m_nLock60;
            u32          m_nOwner64;
        };
        u64 m_nCombined60;
    };
};

struct DataCacheSec11_U2B
{
    u64    m_pad00;
    void*  m_pMgr08;
    u8     m_pad10[0x70];
    void*  m_pCS80;
};

struct IJobSys3C0_U2B
{
    VP16_F2(js, 0); VP16_F2(js, 16); VP16_F2(js, 32); VP16_F2(js, 48);
    VP16_F2(js, 64); VP16_F2(js, 80); VP16_F2(js, 96); VP8_F2(js, 112);
    virtual void Notify3C0() = 0; // +0x3C0 (slot 120)
};

struct JTJobSlot40_U2B
{
    u8 m_data[0x40];
};

struct ChatSlotAC_U2B
{
    u8   m_bActive00;
    u8   m_pad01[0x47];
    char m_szMod48[0x40];
    u8   m_bTerm88;
    u8   m_pad89[0x1F];
    s32  m_nHandleA8;
};
static_assert(sizeof(ChatSlotAC_U2B) == 0xAC, "ChatSlotAC_U2B");

extern "C" {
extern __declspec(dllimport) u32 __stdcall GetCurrentThreadId();

extern u64*   CRT_GetPrintOpts_U2B();
extern s32    CRT_vsprintf_common_U2B(u64 opts, char* buf, size_t cnt, const char* fmt, void* loc, va_list ap);
extern s32    CRT_vsnprintf_s_common_U2B(u64 opts, char* buf, size_t cnt, size_t maxCnt, const char* fmt, void* loc, va_list ap);
extern s32    CRT_vsscanf_common_U2B(u64 opts, const char* buf, size_t cnt, const char* fmt, void* loc, va_list ap);
extern s32    CRT_vswprintf_common_U2B(u64 opts, wchar_t* buf, size_t cnt, const char* fmt, void* loc, va_list ap);
extern void   Log_OutputFmt_U2B(void* pObj, s32 zero, const char* fmt, const char* str);
extern void*  DataMgr_Lookup_U2B(void* pMgr, void* h);
extern void*  MDLCache_Find_U2B(void* self, u16 h, s32 zero);
extern s32    V_stricmp_U2B(const char* a, const char* b);
extern void*  Client_VFunc14_Impl_U2B(void* pArg);
extern char*  CRT_strncpy_U2B(char* dst, const char* src, size_t n);
extern s32    V_snprintf_U2B(char* dst, s32 maxLen, const char* fmt, ...);
extern void   CmdBuf_InsertText_U2B(void* pBuf, const char* pszText, s32 zero, s32 neg1);
extern s32    CRT_fputs_U2B(const char* str, void* file);
extern void   Engine_Msg_U2B(s32 chan, const char* fmt, const char* str);
extern void   SymTbl_Init_U2B();
extern void   SpinLock_SlowLock_U2B(volatile s32* pLock);
extern void   SymTbl_AddString_U2B(SpinLockObj_U2B* pTbl, u16* pOut, const char* pszStr);
extern s32    StdMutex_Lock_U2B(void* pMtx);
extern s32    StdMutex_Unlock_U2B(void* pMtx);
extern void   StdMutex_Throw_U2B(s32 err);
extern void*  Table_Insert_U2B(void* pTbl, s32 nUnused, s32 nId, void* pUnused, void* pVal);
extern bool   JT_TryHelp_U2B(void (*pfn)(), s32 zero, u64 neg1, s32 zero2);
extern void   JT_WaitHelp_U2B(void (*pfn)(), s32 zero, u64 neg1, s32 zero2, u64 zero3, bool bOne);
extern void   JT_Pred22d0a0_U2B();
extern void   JT_Submit_U2B(u32 hJob, JTJobSlot40_U2B* pSlot);
extern u64    Origin_GetPersona_U2B();
extern void   Origin_GrantAch_U2B(void* pMgr, u64 persona, u32 nId, s32 one, const char* pszGuid, s32 timeout, void (*pfnCb)(), void* user);
extern void   Origin_DummyCb_U2B();
extern bool   KV_EvalCond_U2B(void* pEval, bool* pOut, const char* pszExpr, void* pSym);
extern void   KV_ReportErr_U2B(void* self, const char* pszMsg);
extern void   Chat_AbortHandle_U2B(s32 h);

extern void*                g_pLogObj23b_U2B;
extern CfgFlag6C_U2B*       g_pCfg6C_U2B;
extern LockedMgr80_U2B      g_MgrA_U2B;
extern LockedMgr80_U2B      g_MgrB_U2B;
extern u8                   g_MDLTableCS_U2B[40];
extern MDLCacheSlot18_U2B*  g_pMDLSlots_U2B;
extern u32                  g_nBrowseComm_U2B;
extern u32                  g_nMyComm_U2B;
extern char                 g_szClient14Src_U2B[256];
extern char                 g_szClient402Key_U2B[16];
extern char                 g_szClient402Dst_U2B[16];
extern s32                  g_nClient402Flag_U2B;
extern u8                   g_CmdCS20d_U2B[40];
extern u8                   g_CmdBuf20d_U2B[16];
extern SpinLockObj_U2B*     g_pSymTbl_U2B;
extern u8                   g_StdMtx1f0_U2B[80];
extern s32                  g_nSeq1f0_U2B;
extern u8                   g_Tbl1f0_U2B[64];
extern void*                g_pLast1f0_U2B;
extern s32                  g_nJobCur22d_U2B;
extern u32                  g_nJobHead22d_U2B;
extern IJobSys3C0_U2B*      g_pJobSys3C0_U2B;
extern JTJobSlot40_U2B      g_JobSlots22d_U2B[4096];
extern u8                   g_bOriginFlagA_U2B;
extern u8                   g_bOriginReady_U2B;
extern s32                  g_nOriginDisabled_U2B;
extern void*                g_pOriginMgr_U2B;
extern u8                   g_bMDLFlag41_U2B;
extern IStudioNotify58_U2B* g_pStudioNotify58_U2B;
extern u8                   g_KVEvaluator_U2B[64];
extern ChatSlotAC_U2B       g_ChatSlots_U2B[2];
}





















