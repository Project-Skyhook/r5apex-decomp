// Source Engine Media, Cache, ModelLoader, UtlBuffer, KeyValues & Core Operations

#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

// ============================================================================
// Data Structures & Interfaces
// ============================================================================

struct RTL_CS_MC
{
    u8 data[40];
};

struct SRWLOCK_MC
{
    void* ptr;
};

struct IMemAllocMC
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual void S03() = 0;
    virtual void S04() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};

struct INetStrDictMC
{
    virtual void Destroy(u32 nFlags) = 0; // +0x00
};

struct CNetworkStringTableObjMC
{
    void**         m_vtable;      // +0x00
    u8             m_pad08[8];
    void*          m_pName10;     // +0x10
    u8             m_pad18[0x30];
    INetStrDictMC* m_pDictA;      // +0x48
    INetStrDictMC* m_pDictB;      // +0x50
};

struct UtlLL16Elem_MC
{
    u64 m_Val;   // +0x00
    u16 m_Prev;  // +0x08
    u16 m_Next;  // +0x0A
    u32 m_Pad;   // +0x0C
};

struct UtlLL16_MC
{
    UtlLL16Elem_MC* m_pElems;     // +0x00
    u8              m_pad08[0x10];
    u16             m_Head;       // +0x18
    u16             m_Tail;       // +0x1A
    u16             m_FirstFree;  // +0x1C
    u16             m_Count;      // +0x1E
    u16             m_pad20;      // +0x20
    u16             m_MaxElem;    // +0x22
};

struct UtlLL32Elem_MC
{
    u64 m_Val;   // +0x00
    s32 m_Prev;  // +0x08
    s32 m_Next;  // +0x0C
};

struct UtlLL32_MC
{
    UtlLL32Elem_MC* m_pElems;     // +0x00
    u8              m_pad08[0x10];
    s32             m_Head;       // +0x18
    s32             m_Tail;       // +0x1C
    s32             m_FirstFree;  // +0x20
    s32             m_Count;      // +0x24
    s32             m_pad28;      // +0x28
    s32             m_MaxElem;    // +0x2C
};

struct UtlString32_MC
{
    char* m_pStr;     // +0x00
    u64   m_pad08;    // +0x08
    u64   m_pad10;    // +0x10
    u64   m_nLen;     // +0x18
};

struct UtlStrVec_MC
{
    UtlString32_MC* m_pElems; // +0x00
    u8              m_pad08[0x10];
    s32             m_nCount; // +0x18
};

struct ConVarInt_MC
{
    u8  m_pad00[0x6C];
    s32 m_nValue; // +0x6C
};

struct ConCmdBaseVtbl_MC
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
    virtual void Register() = 0; // +0x68
};

struct ConCmdBaseObj_MC
{
    ConCmdBaseVtbl_MC* m_vtable;        // +0x00 (note: actually vtable ptr)
    ConCmdBaseObj_MC*  m_pNext;         // +0x08
    u8                 m_bRegistered;   // +0x10
    u8                 m_pad11[7];
    const char*        m_pszName;       // +0x18
    const char*        m_pszHelp;       // +0x20
    const char*        m_pszUsage;      // +0x28
    u64                m_nZero30;       // +0x30
    u32                m_nFlags;        // +0x38
};

struct SendProp21A_MC
{
    s32           m_nType;     // +0x00
    u8            m_pad04[0x1C];
    struct SendTable21A_MC* m_pSubTable; // +0x20
};

struct SendTable21A_MC
{
    u64              m_pad00;
    SendProp21A_MC** m_ppProps;       // +0x08
    s32              m_nProps;        // +0x10
    u32              m_pad14;
    SendProp21A_MC*  m_pCollected[148]; // +0x18 .. +0x4B8
    s32              m_nCollected;    // +0x4B8
};

struct SendProp216_MC
{
    s32              m_nType;      // +0x00
    u8               m_pad04[0x6C];
    struct SendTable216_MC* m_pSubTable; // +0x70
    u8               m_pad78[0x10]; // total 0x88
};

struct SendTable216_MC
{
    SendProp216_MC* m_pProps;     // +0x00
    s32             m_nProps;     // +0x08
    u8              m_pad0C[0x4F4];
    u8              m_nFlags500;  // +0x500
    u8              m_pad501[7];
    void*           m_pData508;   // +0x508
};

struct ModelDesc_MC
{
    u8  m_pad00[0x108];
    u32 m_nFlags; // +0x108
};

struct ModelSlot_MC
{
    u8           m_pad00[0x10];
    ModelDesc_MC* m_pModel; // +0x10 (total 0x18)
};

struct ModelLoaderObj_MC
{
    u8            m_pad00[0x10];
    ModelSlot_MC* m_pSlots;     // +0x10
    u8            m_pad18[0x12];
    u16           m_nCount;     // +0x2A
    u8            m_pad2C[0x0C];
    u8            m_SubObj38[8]; // +0x38
};

struct MaterialVtbl_MC
{
    virtual const char* GetName() = 0; // +0x00
};

struct SurfaceMatEntry_MC
{
    u8               m_pad00[0x10];
    MaterialVtbl_MC* m_pMaterial; // +0x10 (total 0x18)
};

struct WorldBrushData_MC
{
    u8                  m_pad00[0x78];
    SurfaceMatEntry_MC* m_pSurfaces; // +0x78
};

struct ModelInfoBrush_MC
{
    u8                 m_pad00[0x140];
    WorldBrushData_MC* m_pBrushData;  // +0x140
    u32                m_nFirstSurf;  // +0x148
    u32                m_nNumSurf;    // +0x14C
};

struct TSQueueNode_MC
{
    TSQueueNode_MC* m_pNext;
};

struct ClientSlotEntry_MC
{
    u8  m_pad00[0x48];
    u16 m_nId;      // +0x48
    u8  m_pad4A[6];
    u64 m_nValue;   // +0x50 (total 0x58)
};

struct ClientSlotMgr_MC
{
    u8                 m_pad00[0x160];
    ClientSlotEntry_MC* m_pSlots; // +0x160
    s32                m_nCount;  // +0x168
};

struct UtlBufEnsure_MC
{
    u8* m_pBase;     // +0x00
    s64 m_nAlloc;    // +0x08
    s64 m_nGrowSize; // +0x10
    u8  m_pad18[0x11];
    u8  m_nFlags29;  // +0x29
};

struct StreamProgressObj_MC
{
    u8  m_pad00[0xE60];
    u64 m_nPending;   // +0xE60
    u8  m_padE68[0xC18];
    s32 m_nCompleted; // +0x1A80
};

struct MemHeapBin_MC
{
    u8            m_pad00[0x30];
    volatile long m_nCount; // +0x30 (at offset +0x60 from heap base when bins start at +0x30? Wait: heap+0x60 + idx*64)
    u8            m_pad34[0x0C];
};

struct MemHeapSmall_MC
{
    u8            m_pad00[0x30];
    volatile long m_Lock;       // +0x30
    u8            m_pad34[0x2C];
    struct { volatile long count; u8 pad[0x3C]; } m_Bins[1]; // +0x60 (stride 0x40)
};

struct MemHeapSmallBase_MC
{
    u8  m_pad00[0xF0048];
    u64 m_nBaseAddr; // +0xF0048
};

struct MemHeapLargeBase_MC
{
    u8  m_pad00[0x8048];
    u64 m_nBaseAddr; // +0x8048
};

struct MemPoolObj_MC
{
    u8 m_pad00[0x10];
    u8 m_SList[0x10]; // +0x10
};

struct UtlTreeNode1C_MC
{
    u8  m_pad00[0x14];
    u16 m_Parent;   // +0x14
    u16 m_FirstChild; // +0x16
    u16 m_PrevSib;  // +0x18
    u16 m_NextSib;  // +0x1A
};

struct UtlTree1C_MC
{
    UtlTreeNode1C_MC* m_pNodes; // +0x00
    u8                m_pad08[0x10];
    u16               m_Root;   // +0x18
};

struct MDLCacheSlot10_MC
{
    u8  m_bActive;   // +0x00
    u8  m_pad01[3];
    u16 m_nListIdx;  // +0x04
    u8  m_bTag06;    // +0x06
    u8  m_pad07;
    u32 m_nFrame;    // +0x08
    u32 m_pad0C;     // total 0x10
};

struct MDLCacheGlobal_MC
{
    u8                 m_pad00[0x08];
    u64                m_nTotalMem;      // +0x08
    u8                 m_pad10[0x1C];
    u32                m_nCurFrame;      // +0x2C
    u8                 m_pad30[0x10];
    MDLCacheSlot10_MC  m_Slots[1];       // +0x40
};

struct EngineListItem_MC
{
    u8  m_bValid; // +0x00
    u8  m_pad01[3];
    s32 m_nId;    // +0x04
};

struct KeyValNode1FE_MC
{
    u8  m_pad00[3];
    u8  m_nLowByte;  // +0x03
    u8  m_pad04[0x26];
    u16 m_nHighWord; // +0x2A
};

struct GlobalVtbl1FE_MC
{
    virtual void S00();
    virtual void S01();
    virtual void S02();
    virtual void S03();
    virtual const char* GetStrById(u32 id); // +0x20
};

struct NetChanStat_MC
{
    u8  m_pad00[0x22C];
    s16 m_nSeqDiff; // +0x22C
};

struct NetChanPing_MC
{
    u8    m_pad00[0xA24];
    s32   m_bLost;   // +0xA24
    float m_flTime;  // +0xA28
};

struct ThreadFastMutex_MC
{
    u32           m_nOwner;  // +0x00
    s32           m_nDepth;  // +0x04
    volatile long m_nCount;  // +0x08
    u32           m_pad0C;
    void* volatile m_hSem;   // +0x10
};

struct BikItem_MC
{
    u8    m_pad00[0x30];
    void* m_hBink; // +0x30
};

struct BikNode_MC
{
    BikItem_MC* m_pItem; // +0x00
    u16         m_Prev;  // +0x08
    u16         m_Next;  // +0x0A
    u32         m_pad0C; // total 0x10
};

struct CBikObj_MC
{
    u8          m_pad00[8];
    BikNode_MC* m_pNodes; // +0x08
    u8          m_pad10[0x10];
    u16         m_Head;   // +0x20
};

struct PartyVtbl_MC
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
    virtual void S0F() = 0;
    virtual void NotifyUpdate(s32 flag) = 0; // +0x80
};

struct ConCmdArgs_MC
{
    u32         m_pad00;
    s32         m_nArgC;   // +0x04
    u8          m_pad08[0x410];
    const char* m_pArg1;   // +0x418
};

struct MD5Ctx_MC
{
    u32 m_Buf[4];   // +0x00
    u32 m_Bits[2];  // +0x10
    u8  m_In[64];   // +0x18
};

struct Block64_MC
{
    u8 data[64];
};

struct StudioAnimDesc_MC
{
    u8    m_pad00[8];
    float m_flFps;     // +0x08
    u32   m_pad0C;
    s32   m_nFrames;   // +0x10
};

struct StudioSeqHdr_MC
{
    u8  m_pad00[0xC0];
    u32 m_nSeqCount;   // +0xC0
    s32 m_nSeqOffset;  // +0xC4
};

struct StudioVirtEntry_MC
{
    u64   m_pad00;
    void* m_pSeqDesc; // +0x08
    u64   m_pad10;    // total 0x18
};

struct StudioVirtModel_MC
{
    u64                 m_pad00;
    StudioVirtEntry_MC* m_pEntries; // +0x08
};

struct StudioHdrWrap_MC
{
    u64                m_pad00;
    StudioSeqHdr_MC*   m_pHdr;       // +0x08
    StudioVirtModel_MC* m_pVirtModel; // +0x10
};

struct PauseNetMsg_MC
{
    void* m_vtable;   // +0x00
    s32   m_nVal08;   // +0x08
    u8    m_bVal0C;   // +0x0C
    u8    m_pad0D[3];
    u64   m_nZero10;  // +0x10
    u64   m_pad18;    // +0x18
    u8    m_bPaused;  // +0x20
};

struct MDLSubEntry_MC
{
    u16 m_hHandle;     // +0x00
    u8  m_pad02[0xEE]; // total 0xF0
};

struct MDLSubList_MC
{
    s32             m_nFirst;   // +0x00
    u8              m_pad04[0x64];
    MDLSubEntry_MC* m_pEntries; // +0x68
    u8              m_pad70[0x10];
    s32             m_nEnd;     // +0x80
};

struct MDLNode_MC
{
    u8             m_pad00[0x38];
    MDLSubList_MC* m_pSubList; // +0x38
};

struct MDLCacheEntry18_MC
{
    u8          m_pad00[0x10];
    MDLNode_MC* m_pNode; // +0x10 (total 0x18)
};

struct MDLCacheObj_MC
{
    u8                  m_pad00[0x10];
    MDLCacheEntry18_MC* m_pEntries; // +0x10
};

struct DataCacheItemPair_MC
{
    u64 m_pData; // +0x00
    u64 m_nSize; // +0x08
};

struct DataCacheSecObj_MC
{
    u8         m_pad00[8];
    void*      m_pCache;    // +0x08
    u8         m_pad10[0x58];
    u8*        m_pTable68;  // +0x68
    u8         m_pad70[0x10];
    RTL_CS_MC* m_pLock;     // +0x80
};

struct UtlTextBuf_MC
{
    char* m_pMem;     // +0x00
    u8    m_pad08[0x10];
    s64   m_Get;      // +0x18
    u8    m_pad20[8];
    u8    m_Flags;    // +0x28
    u8    m_pad29[7];
    s64   m_nMaxPut;  // +0x30
    s64   m_nOffset;  // +0x38
};

struct UtlLL88Elem_MC
{
    u8  m_Data[0x80];
    u16 m_Prev;   // +0x80
    u16 m_Next;   // +0x82
    u32 m_pad84;  // total 0x88
};

struct UtlLL88_MC
{
    UtlLL88Elem_MC* m_pElems;   // +0x00
    u16             m_nAlloc;   // +0x08
    u8              m_pad0A[0x0E];
    u16             m_Head;     // +0x18
    u16             m_Tail;     // +0x1A
    u16             m_pad1C;
    u16             m_Count;    // +0x1E
    u16             m_pad20;
    u16             m_NumAlloc; // +0x22
};

struct UtlLLA8Elem_MC
{
    u8  m_Data[0xA0];
    u16 m_Prev;   // +0xA0
    u16 m_Next;   // +0xA2
    u32 m_padA4;  // total 0xA8
};

struct UtlLLA8_MC
{
    UtlLLA8Elem_MC* m_pElems;   // +0x00
    u16             m_nAlloc;   // +0x08
    u8              m_pad0A[0x0E];
    u16             m_Head;     // +0x18
    u16             m_Tail;     // +0x1A
    u16             m_pad1C;
    u16             m_Count;    // +0x1E
    u16             m_pad20;
    u16             m_NumAlloc; // +0x22
};

struct Vec3f_MC
{
    float x, y, z;
};

struct Quat4f_MC
{
    float x, y, z, w;
};

struct StudioBoneB8_MC
{
    u8       m_pad00[0x20];
    Vec3f_MC m_Pos;     // +0x20
    float    m_qX;      // +0x2C
    float    m_qY;      // +0x30
    float    m_qZ;      // +0x34
    float    m_qW;      // +0x38
    u8       m_pad3C[0x0C];
    Vec3f_MC m_Scale;   // +0x48
    u8       m_pad54[0x64]; // total 0xB8
};

struct StudioLinearBone_MC
{
    u8  m_pad00[0x0C];
    s32 m_nPosOffset;  // +0x0C
    s32 m_nQuatOffset; // +0x10
};

struct StudioBoneHdr_MC
{
    u8  m_pad00[0xA0];
    s32 m_nNumBones;     // +0xA0
    s32 m_nBoneOffset;   // +0xA4
    u8  m_padA8[0xEC];
    s32 m_nLinearOffset; // +0x194
};

struct StudioBoneWrap_MC
{
    u64               m_pad00;
    StudioBoneHdr_MC* m_pHdr; // +0x08
};

struct BoneMaskList_MC
{
    u8  m_Indices[0x100]; // +0x00
    u32 m_nCount;         // +0x100
};

struct OriginGameInfo_MC
{
    const char* m_pszAvailLangs; // +0x00
    u8          m_pad08[0x40];
    const char* m_pszCurLang;    // +0x48
    u8          m_pad50[0x20];   // total 0x70
};

// ============================================================================
// External Symbols
// ============================================================================

extern "C" {
extern void*               g_NetStrTableVTable_MC[];
extern void*               g_NetStrTableBaseVTable_MC[];
extern IMemAllocMC*        g_pMemAlloc_MC;
extern void*               CreateGlobalMemAlloc();
extern void                SizedDelete_MC(void* p, u64 sz);

extern RTL_CS_MC           g_TlsSlotLock_MC;
extern u8                  g_TlsSlotUsed_MC[128];
extern u32                 g_TlsIndex_MC;
extern void (*g_pfnEnterCS_MC)(RTL_CS_MC*);
extern void (*g_pfnLeaveCS_MC)(RTL_CS_MC*);
extern void (*g_pfnTlsSetValue_MC)(u32, void*);
extern void Error_MC(const char* fmt, ...);

extern char* StrStr_MC(const char* haystack, const char* needle);
extern const char* FormatTempStr_MC(const char* fmt, const char* a, const char* b, const char* c);
extern const char* LookupRuiStr_MC(const char* key, void* ctx);

extern UtlLL16_MC          g_UtlLL16_A_MC;
extern UtlLL16_MC          g_UtlLL16_B_MC;
extern UtlLL16_MC          g_UtlLL16_C_MC;
extern UtlLL32_MC          g_UtlLL32_MC;

extern void UtlStrVec_Grow_MC(UtlStrVec_MC* vec);
extern void UtlStr_Set_MC(UtlString32_MC* str, const char* src, s64 len);

extern u8   g_bBSPInitDone_MC;
extern void* g_pBSPFactory_MC;
extern void* g_pBSPFactoryOff8_MC;
extern const u8* GetCPUInfo_MC();
extern void SetGamma_MC(float a, float b);
extern void SeedRandom_MC(u32 seed);
extern void BSPPostInit_MC(void* p);

extern u32  g_PearsonTable_MC[256];
extern s32  ToUpper_MC(s32 c);

extern ConCmdBaseObj_MC* g_pConCmdHead_MC;
extern void*             g_pConCmdAccessor_MC;

extern void CModelLoader_UnloadModel_MC(ModelLoaderObj_MC* self, ModelDesc_MC* pModel);
extern void ModelLoader_ClearSub_MC(void* pSub);

extern void* g_pKeyValuesRoot_MC;
extern void* KeyValues_FindKey_MC(void* kv, const char* name, s32 bCreate);
extern void* KeyValues_ResolveSub_MC(void* kv, bool a, bool b);
extern GlobalVtbl1FE_MC g_GlobalStrTable_MC;

extern s32             g_TSQueueCount_MC;
extern TSQueueNode_MC* g_TSQueueHead_MC;
extern TSQueueNode_MC* g_TSQueueTail_MC;

extern ClientSlotMgr_MC* g_pClientSlotMgr_MC;
extern void UtlBuf_Grow_MC(UtlBufEnsure_MC* self, s64 n);
extern void UtlBuf_EnsureCapacity_MC(UtlBufEnsure_MC* self, s64 n);

extern MemHeapSmall_MC* GetSmallMemHeap_MC();
extern MemHeapSmall_MC* GetLargeMemHeap_MC();
extern void RWLock_ReadLockSlow_MC(volatile long* pLock);
extern void (*g_pfnPushSList_MC)(void* pList, void* pEntry);

extern void V_snprintf_MC(char* dst, s32 size, const char* fmt, ...);
extern void PakFile_Init_MC(const char* vpk, const char* bsp, s32 flags);
extern ConVarInt_MC* g_pCvarMapHook_MC;
extern u32           g_nMapLoadCounter_MC;
extern void          MapLoadHook_MC();
extern u8            g_bSkipLoadingPlaque_MC;
extern void          SCR_BeginLoadingPlaque_MC(const char* mapName);
extern void          JT_HelpWithAnything_MC(bool b);

extern u32              g_MDLCacheFrame_MC;
extern MDLCacheSlot10_MC g_MDLCacheSlots_MC[1];
extern u16              g_MDLCacheActiveList_MC[1];
extern u64              g_MDLCacheActiveCount_MC;
extern u8               g_MDLCacheBase_MC[1];
extern void             MDLCache_ReleaseSlot_MC(u16 handle, s32 flag);

extern SRWLOCK_MC        g_EngineListLock_MC;
extern void (*g_pfnAcquireSRW_MC)(SRWLOCK_MC*);
extern void (*g_pfnReleaseSRW_MC)(SRWLOCK_MC*);
extern s64               g_ListA_Max_MC;
extern s64               g_ListA_Count_MC;
extern EngineListItem_MC* g_ListA_Items_MC[16];
extern s64               g_ListB_Max_MC;
extern s32               g_ListB_Count_MC;
extern EngineListItem_MC* g_ListB_Items_MC[16];
extern s64               g_ListC_Max_MC;
extern s64               g_ListC_Count_MC;
extern EngineListItem_MC* g_ListC_Items_MC[16];
extern void              EngineList_Notify_MC(s32 kind, s32 id);

extern const char**      g_ppCheckoutOffers_MC;
extern void*             g_pOriginCtx_MC;
extern s32               g_nLastCheckoutErr_MC;
extern ConVarInt_MC*     g_pCvarOriginLog1_MC;
extern ConVarInt_MC*     g_pCvarOriginLog2_MC;
extern s32               OriginShowCheckoutUI_MC(void* ctx, const char** ppOffer, s32 count, s32 flags, void* cb);
extern void              OriginLogError_MC(const char* fmt, const char* fn, s32 err);

extern u8*               g_pNetChanStats_MC;

extern void* (*g_pfnCreateSem_MC)(void*, s32, s32, void*);
extern void  (*g_pfnCloseHandle_MC)(void*);
extern void  (*g_pfnReleaseSem_MC)(void*, s32, void*);

extern void (*g_pfnBinkPause_MC)(void*, s32);

extern s32         g_nPartyState1_MC;
extern s32         g_nPartyState2_MC;
extern u8          g_bPartyFlagA_MC;
extern u8          g_bPartyFlagB_MC;
extern PartyVtbl_MC* g_pPartyNotify_MC;
extern void        Party_UpdatePartyPlaylist_MC();
extern void        Party_SetMatchState_MC(const char* a, s32 b, const char* c, const char* d, s32 e);

extern s32         g_nServerState_MC;
extern double      StrToFloatArg_MC(const char* s);
extern void        ServerTickStep_MC();

extern void        MD5Transform_MC(u32 state[4], const u8 block[64]);
extern void        StudioGetAnimWeights_MC(void* pWrap, void* pSeqDesc, s32 nSeq, const float* pPose, StudioAnimDesc_MC** ppAnims, float* pWeights);

extern u8          g_bServerActive_MC;
extern s32         g_nMaxClients_MC;
extern ConVarInt_MC* g_pCvarPausable_MC;
extern u8          g_ServerObj_MC[0x100];
extern u8          g_bServerPauseDirty_MC;
extern const char* g_pPauseRequester_MC;
extern void*       g_PauseMsgVtbl_MC;
extern void        CServer_BroadcastMsg_MC(void* srv, PauseNetMsg_MC* msg, s32 a, s32 b);
extern void        CServer_BroadcastPrint_MC(void* srv, const char* fmt, const char* who, const char* state);

extern void        CMDLCache_DecRef_MC(MDLCacheObj_MC* self, u16 h);
extern void        MDLSubList_Dtor_MC(MDLSubList_MC* p);

extern s32         DataCache_CheckLock_MC(void* pCache);
extern DataCacheItemPair_MC* DataCache_FindItem_MC(void* pTable, void* handle);
extern void        DataCache_UnlockItem_MC(DataCacheSecObj_MC* self, void* handle, s32 mode);

extern void        UtlTextBuf_OnGetOverflow_MC(UtlTextBuf_MC* self, s64 n);
extern double      StrToD_MC(const char* s, char** end);
extern u32         StrToUL_MC(const char* s, char** end, s32 base);
extern s32         StrToL_MC(const char* s, char** end, s32 base);

extern u8          g_bLangInitDone_MC;
extern s32         g_nLangForceFlag_MC;
extern const char* g_pszLangOverride_MC;
extern const char* g_pszLangDefault_MC;
extern u8          g_bOriginActive_MC;
extern char        g_szLangRaw_MC[0x100];
extern char        g_szLangFinal_MC[0x40];
extern s32         OriginGetAllGameInfoSync_MC(OriginGameInfo_MC* info, void** phOut);
extern void        OriginDestroyHandle_MC(void* h);
extern const char* MapOriginLanguage_MC(const char* lang);
extern void        SendTable_FreeData508_MC(void* p, s32 flag);
extern void        V_strncpy_MC(char* dst, const char* src, u64 maxLen);
}

// ============================================================================
// Preserved Verified Exact Match
// ============================================================================

// @decomp va=0x14025c3d0 symbol=CNetworkStringTable_vfunc_0 status=cleaned name=CNetworkStringTable::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE CNetworkStringTableObjMC* CNetworkStringTable_vfunc_0(CNetworkStringTableObjMC* self, u32 nFlags)
{
    self->m_vtable = g_NetStrTableVTable_MC;
    void* pName = self->m_pName10;
    IMemAllocMC* pAlloc = g_pMemAlloc_MC;
    if (!pAlloc)
    {
        pAlloc = static_cast<IMemAllocMC*>(CreateGlobalMemAlloc());
        g_pMemAlloc_MC = pAlloc;
    }
    pAlloc->Free(pName);
    if (self->m_pDictA)
        self->m_pDictA->Destroy(1);
    if (self->m_pDictB)
        self->m_pDictB->Destroy(1);
    self->m_vtable = g_NetStrTableBaseVTable_MC;
    if (nFlags & 1)
        SizedDelete_MC(self, 0x58);
    return self;
}

// ============================================================================
// Tier 2/3 Clean Core Engine & Tier1 Operations
// ============================================================================


// @decomp va=0x14023f2a0 symbol=Rui_DecorateKeyPrompt status=cleaned name=Rui_DecorateKeyPrompt subsys=engine_core
extern "C" DECOMP_NOINLINE const char* Rui_DecorateKeyPrompt(const char* pszKey, void* pCtx, bool bAllowBorder)
{
    if (StrStr_MC(pszKey, "%$"))
    {
        if (!bAllowBorder)
            return pszKey;
    }
    if (!StrStr_MC(pszKey, "%@"))
    {
        const char* pFmt = FormatTempStr_MC("%s%s%s", "%<%%$rui/borders/key_border%", pszKey, "%>%");
        const char* pFound = LookupRuiStr_MC(pFmt, pCtx);
        if (pFound)
            pszKey = pFound;
    }
    return pszKey;
}










// @decomp va=0x14021a7e0 symbol=SendTable_CollectDataTables status=cleaned name=SendTable_CollectDataTables subsys=engine_core
extern "C" DECOMP_NOINLINE void SendTable_CollectDataTables(SendTable21A_MC* self)
{
    for (s32 i = 0; i < self->m_nProps; ++i)
    {
        SendProp21A_MC* pProp = self->m_ppProps[i];
        if (pProp->m_nType == 10)
        {
            self->m_pCollected[self->m_nCollected++] = pProp;
            SendTable_CollectDataTables(pProp->m_pSubTable);
        }
    }
}

// @decomp va=0x140216110 symbol=SendTable_ClearChangedFlags status=cleaned name=SendTable_ClearChangedFlags subsys=engine_core
extern "C" DECOMP_NOINLINE void SendTable_ClearChangedFlags(SendTable216_MC* self)
{
    if (self->m_pData508)
        SendTable_FreeData508_MC(self->m_pData508, 0);
    else
        self->m_nFlags500 &= 0xFD;
    for (s32 i = 0; i < self->m_nProps; ++i)
    {
        if (self->m_pProps[i].m_nType == 10)
            SendTable_ClearChangedFlags(self->m_pProps[i].m_pSubTable);
    }
}










static __forceinline bool TryAcquireHeapReadLock_MC(volatile long* pLock)
{
    if (*pLock & 0x10000)
        return false;
    long cur = static_cast<u16>(*pLock);
    return _InterlockedCompareExchange(pLock, cur + 1, cur) == cur;
}


















// ============================================================================
// Tier 3 Larger Clean Functions (180B - 350B)
// ============================================================================

















// ============================================================================
// Batch F1: Engine Render, BSPPack, MDLCache, VGui & Job System Operations
// ============================================================================

#define VP1_F1(p, i) virtual void p##_##i() = 0
#define VP4_F1(p, b) VP1_F1(p, b##_0); VP1_F1(p, b##_1); VP1_F1(p, b##_2); VP1_F1(p, b##_3)
#define VP8_F1(p, b) VP4_F1(p, b##_a); VP4_F1(p, b##_b)
#define VP16_F1(p, b) VP8_F1(p, b##_a); VP8_F1(p, b##_b)

struct IMatCtx_F1
{
    VP1_F1(mc, 0);
    virtual void Release08() = 0; // +0x08 (1)
    virtual void V10(u64 a, u32 b) = 0; // +0x10 (2)
    VP1_F1(mc, 3); VP4_F1(mc, 4);
    virtual void V40(s32 a) = 0; // +0x40 (8)
    VP8_F1(mc, 9); VP1_F1(mc, 17); VP1_F1(mc, 18);
    virtual void Bind98(void* pMat, void* pProxy) = 0; // +0x98 (19)
    virtual void VA0(s32 val) = 0; // +0xA0 (20)
    VP4_F1(mc, 21); VP1_F1(mc, 25);
    virtual void VD0(bool a, bool b, bool c) = 0; // +0xD0 (26)
    VP1_F1(mc, 27);
    virtual void VE0(void* pArg) = 0; // +0xE0 (28)
    VP1_F1(mc, 29); VP1_F1(mc, 30); VP1_F1(mc, 31);
    VP16_F1(mc, 32); VP16_F1(mc, 48); VP4_F1(mc, 64); VP1_F1(mc, 68); VP1_F1(mc, 69); VP1_F1(mc, 70);
    virtual void V238(s32 a) = 0; // +0x238 (71)
    VP16_F1(mc, 72); VP16_F1(mc, 88);
    virtual void Draw340(void* a, u32 b, void* c, u32 d, u32 e, void* f, u32 g) = 0; // +0x340 (104)
    VP4_F1(mc, 105);
    virtual void V368(float r, float g, float b, float a) = 0; // +0x368 (109)
    VP16_F1(mc, 110); VP8_F1(mc, 126); VP1_F1(mc, 134);
    virtual void V438(void* a, void* b) = 0; // +0x438 (135)
    VP4_F1(mc, 136); VP1_F1(mc, 140); VP1_F1(mc, 141); VP1_F1(mc, 142);
    virtual void V478() = 0; // +0x478 (143)
    virtual void V480() = 0; // +0x480 (144)
    VP8_F1(mc, 145); VP1_F1(mc, 153); VP1_F1(mc, 154);
    virtual void PushEvent4D8(s32 zero, const char* pszName) = 0; // +0x4D8 (155)
    virtual void PopEvent4E0() = 0; // +0x4E0 (156)
};

struct MatConfig_F1
{
    u8 m_pad00[0x22];
    u8 m_bMode22; // +0x22
};

struct IMatSys_F1
{
    VP16_F1(ms, 0); VP4_F1(ms, 16); VP1_F1(ms, 20);
    virtual void VA8(void* pArg) = 0; // +0xA8 (21)
    VP4_F1(ms, 22); VP1_F1(ms, 26); VP1_F1(ms, 27); VP1_F1(ms, 28);
    virtual MatConfig_F1* GetConfigE8() = 0; // +0xE8 (29)
    VP16_F1(ms, 30); VP16_F1(ms, 46); VP16_F1(ms, 62); VP16_F1(ms, 78); VP16_F1(ms, 94);
    VP16_F1(ms, 110);
    virtual IMatCtx_F1* GetRenderCtx3F0() = 0; // +0x3F0 (126)
};

struct IVGui_F1
{
    VP16_F1(vg, 0); VP16_F1(vg, 16); VP16_F1(vg, 32); VP4_F1(vg, 48); VP1_F1(vg, 52);
    virtual void Add1A8(void* pVPanel, bool bFlag) = 0; // +0x1A8 (53)
};

struct ISurface_F1
{
    VP16_F1(sf, 0); VP16_F1(sf, 16); VP16_F1(sf, 32); VP16_F1(sf, 48);
    VP16_F1(sf, 64); VP16_F1(sf, 80); VP16_F1(sf, 96); VP4_F1(sf, 112); VP1_F1(sf, 116); VP1_F1(sf, 117); VP1_F1(sf, 118);
    virtual void V3B8() = 0; // +0x3B8 (119)
};

struct IBSPPackSub_F1
{
    VP1_F1(bp, 0);
    virtual void V08(void* a, void* b) = 0; // +0x08 (1)
    VP4_F1(bp, 2); VP1_F1(bp, 6); VP1_F1(bp, 7); VP1_F1(bp, 8);
    virtual void V48(void* a, void* b, s32 c, bool d) = 0; // +0x48 (9)
};

struct IStudioRdr_F1
{
    VP16_F1(sr, 0); VP16_F1(sr, 16); VP16_F1(sr, 32); VP16_F1(sr, 48); VP8_F1(sr, 64); VP4_F1(sr, 72); VP1_F1(sr, 76);
    virtual void V268(void* fn) = 0; // +0x268 (77)
    VP1_F1(sr, 78);
    virtual void V278(void* fn) = 0; // +0x278 (79)
};

struct IMDLCacheSys_F1
{
    VP8_F1(mc, 0); VP1_F1(mc, 8); VP1_F1(mc, 9);
    virtual void V50(void* pMdl, void* pOut, void* pHdr) = 0; // +0x50 (10)
    VP1_F1(mc, 11); VP1_F1(mc, 12);
    virtual void V68(void* a, void* b, void* c) = 0; // +0x68 (13)
};

struct IClientMesh_F1
{
    VP16_F1(cm, 0); VP16_F1(cm, 16); VP16_F1(cm, 32); VP16_F1(cm, 48); VP16_F1(cm, 64); VP4_F1(cm, 80); VP1_F1(cm, 84);
    virtual void V2A8() = 0; // +0x2A8 (85)
    virtual void V2B0() = 0; // +0x2B0 (86)
};

struct IRdrGlobal_F1
{
    VP16_F1(rg, 0); VP8_F1(rg, 16); VP1_F1(rg, 24);
    virtual void VC8(s32 mode) = 0; // +0xC8 (25)
};

struct IInputSys_F1
{
    VP8_F1(in, 0);
    virtual void V40(void* hWnd) = 0; // +0x40 (8)
};

struct IPhysMgr288_F1
{
    VP16_F1(pm, 0); VP16_F1(pm, 16); VP16_F1(pm, 32); VP16_F1(pm, 48); VP16_F1(pm, 64); VP1_F1(pm, 80);
    virtual void V288(void* a, void* b) = 0; // +0x288 (81)
};

struct IPhysMgr20_F1
{
    VP4_F1(p2, 0);
    virtual void V20(u16 a, u16 b) = 0; // +0x20 (4)
};

struct DispOverlay_F1
{
    u8   m_pad00[0x18];
    u64  m_p18;      // +0x18
    u8   m_pad20[0x18];
    u32  m_nCount38; // +0x38
};

struct WorldObj_F1
{
    u8  m_pad00[0x178];
    u64 m_n178; // +0x178
};

struct ViewObj_F1
{
    u8  m_pad00[8];
    s16 m_w08; // +0x08
};

struct LockSlot64_F1
{
    u8 m_cs[8];   // +0x00
    u8 m_cv[0x38];// +0x08 (total 0x40)
};

struct MDLAsyncReq_F1
{
    u16   m_w00;   // +0x00
    u8    m_pad02[6];
    void* m_p08;   // +0x08
    void* m_p10;   // +0x10
    u16   m_w18;   // +0x18
};

struct MDLSubObj_F1
{
    u8  m_pad00[0x10];
    u8  m_Val10[0x10]; // +0x10
    s32 m_n20;         // +0x20
    u32 m_pad24;
    u32 m_n28;         // +0x28
    u8  m_pad2C[0x14];
    u64 m_n40;         // +0x40
    u32 m_n48;         // +0x48
};

struct MDLEntry_F1
{
    u8            m_pad00[0x12];
    u16           m_wFlags12; // +0x12
    u8            m_pad14[0x0C];
    MDLSubObj_F1* m_pSub20;   // +0x20
    u64           m_nVal28;   // +0x28
    u32           m_nVal30;   // +0x30
    u8            m_pad34[0x4C];
    u8            m_Lock80[0x18]; // +0x80
    u8            m_bNoLock98;    // +0x98
};

struct MDLArrSlot24_F1
{
    u64          m_pad00;
    u64          m_pad08;
    MDLEntry_F1* m_pEntry10; // +0x10 (total 0x18)
};

struct MDLCacheInitObj_F1
{
    u8 m_pad00[0x68];
    u8 m_bFlags68; // +0x68
};

struct PanelObj_F1
{
    void* m_vtable; // +0x00
};

struct BitsetItem68_F1
{
    u8 m_data[0x68];
};

extern IMatSys_F1*      g_pMatSys_F1;
extern IMatSys_F1*      g_pStudioMatSys_F1;
extern IVGui_F1*        g_pVGui_F1;
extern ISurface_F1*     g_pSurface_F1;
extern IBSPPackSub_F1*  g_pBSPPackSub_F1;
extern IStudioRdr_F1*   g_pStudioRdr_F1;
extern IMDLCacheSys_F1* g_pMDLCacheSys_F1;
extern IClientMesh_F1*  g_pClientMesh_F1;
extern IInputSys_F1*    g_pInputSys_F1;
extern IPhysMgr288_F1*  g_pPhysMgr288_F1;
extern IPhysMgr20_F1*   g_pPhysMgr20_F1;

extern "C" {
extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
extern __declspec(dllimport) void __stdcall WakeAllConditionVariable(void* cv);
extern __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* lock);
extern __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* lock);
extern __declspec(dllimport) void* __stdcall GetDC(void* hWnd);
extern __declspec(dllimport) s32   __stdcall GetDeviceCaps(void* hdc, s32 index);
extern __declspec(dllimport) s32   __stdcall ReleaseDC(void* hWnd, void* hdc);

extern void  Panel_BaseCtor_F1(void* self);
extern void* (*g_PanelVtbl_F1[4])(void*);
extern void  Panel_PostInit_F1(void* self, bool bFlag);

extern u32   g_hJob22D_F1;
extern u8    g_JTJobs_F1[4096 * 0x40];
extern void  JT_FinishJob_F1(u32 h, void* pJob);
extern void  JT_WaitForJob_F1(u32 h, s32 a, s64 b);
extern s32   g_nJobDoneCnt_F1;
extern s32   g_nJobActiveFlag_F1;
extern void (*g_pfnJobTail_F1)(void* fn);

extern DispOverlay_F1 g_DispOverlay_F1;
extern void*          g_pDispMat_F1;
extern void           DrawWorldMeshes_F1(void* pList, u32 flags, s32 arg);
extern WorldObj_F1*   g_pWorldObj_F1;
extern LockSlot64_F1  g_LockSlots_F1[64];
extern IBSPPackSub_F1* CreateBSPPackSub_F1(void* self, s32 flags);

extern void  MDL_BuildReqBuf_F1(void* buf, void* pSrc);
extern u8    g_MDLCacheCS_F1[40];
extern MDLArrSlot24_F1* g_pMDLArr_F1;
extern void  MDL_LockEntry_F1(void* pLock);
extern void  MDL_UnlockEntry_F1(void* pLock);
extern u8    g_MDLSRW_F1[8];
extern u32   g_MDLResults_F1[65536 * 4];
extern void  MDL_MarkDone_F1(u16 idx, bool bFlag);
extern void  SizedDelete_F1(void* p, u64 sz);

extern u8              g_ClearBufA_F1[0x1F0480];
extern u8              g_ClearBufB_F1[0x7800];
extern u64             g_ClearCnt_F1;
extern u64             g_ClearMasks_F1[4];
extern BitsetItem68_F1 g_ClearItems_F1[256];
extern void            ClearItem_Cleanup_F1(BitsetItem68_F1* p);

extern void* g_pMDLCacheInitPtr_F1;
extern u8    g_MDLCacheDefaultObj_F1[64];
extern s32   g_nMDLCacheRefCnt_F1;
extern u8    g_MDLCacheStateObj_F1[64];
extern void* g_pMDLCacheStatePtr_F1;
extern u64   g_nMatSysCallback_F1;
extern void  MDL_CallbackA_F1();
extern void  MDL_CallbackB_F1();
extern void  MDL_PostInit_F1();

extern void  UpdateMaterialSystemConfig_F1();
extern void  RenderPrePass_F1();
extern void  RenderPostPass_F1();
extern u8    g_RdrGlobalObj_F1[64];

extern void* g_hMainWnd_F1;
extern s32   g_nDesktopW_F1;
extern s32   g_nDesktopH_F1;
extern s32   g_nDesktopHz_F1;

extern u8    g_bMDLCacheReady_F1;
extern u8*   CMDLCache_FindMDL_F1(void* self, u16 h, s32 flag);

extern void  Phys_BuildQueryA_F1(void* pOut, void* pArg);
extern void  Phys_BuildQueryB_F1(void* pOut, u16 h);
extern u8    g_PhysCtxA_F1[64];
extern u8    g_PhysCtxB_F1[64];
extern void  Phys_RunQuery_F1(void* pCtx, s32 mode, void** pBuf, s32 flag, void* pOut);
}











// @decomp va=0x1401e88a0 symbol=MDLCache_CompleteAsyncLoad status=cleaned name=sub_1401e88a0 subsys=engine_core
extern "C" DECOMP_NOINLINE void MDLCache_CompleteAsyncLoad(MDLAsyncReq_F1* pReq)
{
    u8 buf[0xE0];
    memset(buf, 0, sizeof(buf));
    MDL_BuildReqBuf_F1(buf, pReq->m_p10);
    u16 idx = pReq->m_w18;
    EnterCriticalSection(g_MDLCacheCS_F1);
    MDLEntry_F1* pEntry = g_pMDLArr_F1[idx].m_pEntry10;
    LeaveCriticalSection(g_MDLCacheCS_F1);
    u8 bNoLock = pEntry->m_bNoLock98;
    if (!bNoLock)
        MDL_LockEntry_F1(pEntry->m_Lock80);
    MDLSubObj_F1* pSub = pEntry->m_pSub20;
    g_pMDLCacheSys_F1->V68(pReq->m_p08, buf, pSub->m_Val10);
    pEntry->m_wFlags12 |= (pSub->m_n20 != 0) ? 1 : 8;
    u32 res = pSub->m_n28;
    u16 h = pReq->m_w00;
    AcquireSRWLockExclusive(g_MDLSRW_F1);
    g_MDLResults_F1[static_cast<u64>(h) * 4] = res;
    MDL_MarkDone_F1(h, true);
    ReleaseSRWLockExclusive(g_MDLSRW_F1);
    SizedDelete_F1(pReq, 0x20);
    if (!bNoLock)
        MDL_UnlockEntry_F1(pEntry->m_Lock80);
}




// @decomp va=0x140299f00 symbol=Engine_AttachMainWindow status=cleaned name=sub_140299f00 subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_AttachMainWindow(void* hWnd)
{
    g_hMainWnd_F1 = hWnd;
    g_pInputSys_F1->V40(hWnd);
    if (!g_nDesktopW_F1 || !g_nDesktopH_F1)
    {
        void* pWnd = g_hMainWnd_F1;
        void* hdc = GetDC(pWnd);
        g_nDesktopW_F1 = GetDeviceCaps(hdc, 8);
        g_nDesktopH_F1 = GetDeviceCaps(hdc, 10);
        g_nDesktopHz_F1 = GetDeviceCaps(hdc, 0x74);
        ReleaseDC(pWnd, hdc);
    }
}





// ============================================================================
// Batch H1: High-Call-Density Engine Core Functions (KeyValues, ClientState,
//           ConVar Serialization, BSP Header, MDLCache, Material Edit)
// ============================================================================

#define VP1_H1(p, i) virtual void p##_##i() = 0
#define VP4_H1(p, b) VP1_H1(p, b##_0); VP1_H1(p, b##_1); VP1_H1(p, b##_2); VP1_H1(p, b##_3)
#define VP8_H1(p, b) VP4_H1(p, b##_a); VP4_H1(p, b##_b)
#define VP16_H1(p, b) VP8_H1(p, b##_a); VP8_H1(p, b##_b)

struct IFileWrite08_H1
{
    VP1_H1(fw, 0);
    virtual void Write08(const char* pData, s32 nLen, void* hFile) = 0; // +0x08 (1)
};

struct ISymTbl20_H1
{
    VP4_H1(st, 0);
    virtual const char* GetStr20(u32 id) = 0; // +0x20 (4)
};

struct KVNode_H1
{
    u8  m_pad00[3];
    u8  m_nLo03; // +0x03
    u8  m_pad04[0x26];
    u16 m_wHi2A; // +0x2A
};

struct IMat00_H1
{
    virtual const char* GetName00() = 0; // +0x00 (0)
};

struct IFileSys88_H1
{
    VP16_H1(fs, 0); VP1_H1(fs, 16);
    virtual const char* RelativePath88(const char* pszPath, const char* pszId, char* pOut, s64 nMax, s32 nFlags, void* pOutId) = 0; // +0x88 (17)
    VP16_H1(fs, 18); VP16_H1(fs, 34); VP8_H1(fs, 50); VP1_H1(fs, 58);
    virtual void* OpenEx1D8(const char* pszPath, const char* pszMode, s32 nFlags, const char* pszId, void** ppOut) = 0; // +0x1D8 (59)
};

struct IBaseFileSys_H1
{
    virtual s32  Read00(void* pOut, s32 nSize, void* hFile) = 0; // +0x00 (0)
    VP1_H1(bf, 1); VP1_H1(bf, 2);
    virtual void Close18(void* hFile) = 0;                       // +0x18 (3)
};

struct IP4File_H1
{
    virtual void Release00(s32 flag) = 0; // +0x00 (0)
    VP1_H1(p4, 1);
    virtual void Edit10() = 0;            // +0x10 (2)
};

struct IShellSys18_H1
{
    VP1_H1(sh, 0); VP1_H1(sh, 1); VP1_H1(sh, 2);
    virtual void Exec18(const char* pszVerb, const char* pszFile) = 0; // +0x18 (3)
};

struct IMemDump78_H1
{
    VP8_H1(md, 0); VP4_H1(md, 8); VP1_H1(md, 12); VP1_H1(md, 13); VP1_H1(md, 14);
    virtual void DumpStats78(s32 a, s32 b) = 0; // +0x78 (15)
};

struct IConVarSub_H1
{
    VP4_H1(cv, 0); VP1_H1(cv, 4);
    virtual const char* GetName28() = 0; // +0x28 (5)
    VP1_H1(cv, 6);
    virtual s32 IsDefault38() = 0;       // +0x38 (7)
};

struct ConVarParent_H1
{
    u8          m_pad00[0x50];
    const char* m_pszDefault50; // +0x50
    const char* m_pszVal58;     // +0x58
};

struct IConCmdBase_H1
{
    VP1_H1(cb, 0);
    virtual bool IsCommand08() = 0;        // +0x08 (1)
    virtual bool IsFlagSet10(u32 flag) = 0;// +0x10 (2)
    VP1_H1(cb, 3); VP1_H1(cb, 4); VP1_H1(cb, 5);
    virtual const char* GetName30() = 0;   // +0x30 (6)
    u8               m_pad08[0x30];
    u32              m_nFlags38;           // +0x38
    u32              m_pad3C;
    IConVarSub_H1*   m_pSub40;             // +0x40 (embedded sub-vtable!)
    ConVarParent_H1* m_pParent48;          // +0x48
};

struct IConVarIter_H1
{
    virtual void SetFirst00() = 0;         // +0x00 (0)
    virtual void Next08() = 0;             // +0x08 (1)
    virtual bool IsValid10() = 0;          // +0x10 (2)
    virtual IConCmdBase_H1* Get18() = 0;   // +0x18 (3)
    virtual void Destroy20(s32 flag) = 0;  // +0x20 (4)
};

struct ICvar148_H1
{
    VP16_H1(ic, 0); VP16_H1(ic, 16); VP8_H1(ic, 32); VP1_H1(ic, 40);
    virtual IConVarIter_H1* AllocIter148() = 0; // +0x148 (41)
};

struct CvarPairBuf_H1
{
    char m_szName[0x104];
    char m_szVal[0x104];
};

struct CvarListOut_H1
{
    u8  m_pad00[0x18];
    s32 m_nCount18; // +0x18
};

struct ClientStateSub96_H1
{
    u8  m_pad00;     // +0x00
    u8  m_Str[0x47]; // +0x01 (rbx - 0x47)
    u64 m_Vals[3];   // +0x48 (rbx + 0x00, +0x08, +0x10)
};
static_assert(sizeof(ClientStateSub96_H1) == 0x60, "ClientStateSub96_H1");
struct ClientStateGroup628_H1
{
    u8                  m_Name[0x20]; // +0x00 (rdi - 0x20)
    u64                 m_nCount;     // +0x20 (rdi)
    ClientStateSub96_H1 m_Subs[16];   // +0x28..+0x627
};
static_assert(sizeof(ClientStateGroup628_H1) == 0x628, "ClientStateGroup628_H1");

struct ClientStateNetMsg_H1
{
    u8 m_pad00[0x28];
    u8 m_BitBuf28[8]; // +0x28
};

struct MDLCacheEntryH1
{
    void** m_pPtr00;    // +0x00
    void** m_pAlt08;    // +0x08
    u8     m_pad10[0x70];
    u8     m_Lock80[0x18]; // +0x80
    u8     m_bFlag98;   // +0x98
};

struct MDLArrSlot24_H1
{
    u64         m_pad00;
    const char* m_pszName08; // +0x08
    u64         m_pad10;     // total 0x18
};

struct MDLCacheObjH1
{
    u8               m_pad00[0x10];
    MDLArrSlot24_H1* m_pSlots10; // +0x10
};

struct BSPHeader_H1
{
    u32 m_nIdent;    // +0x00
    s32 m_nVersion;  // +0x04
    s32 m_nRevision; // +0x08
    u8  m_pad0C[0x804];
};
static_assert(sizeof(BSPHeader_H1) == 0x810, "BSPHeader_H1");

struct RBNode24_H1
{
    s32 m_Left;
    s32 m_Right;
    s32 m_Parent;
    s32 m_Color;
    u64 m_Data;
};
static_assert(sizeof(RBNode24_H1) == 0x18, "RBNode24_H1");

struct RBTree_H1
{
    u64          m_pad00;
    RBNode24_H1* m_pNodes08; // +0x08
    u8           m_pad10[0x10];
    s32          m_nRoot20;  // +0x20
};

struct StaticPropJobCtx_H1
{
    u8    m_pad00[0x8018];
    u32   m_nFlag8018;    // +0x8018
    u8    m_pad801C[0x8014];
    u32   m_nFlag10030;   // +0x10030
    u8    m_pad10034[0x20];
    u32   m_hJob10054;    // +0x10054
    u32   m_pad10058;
    u32   m_hJob1005C;    // +0x1005C
    u8    m_pad10060[0x18];
    void* m_pBatch10078;  // +0x10078
    u32   m_hJob10080;    // +0x10080
    u8    m_pad10084[8];
    u8    m_bHasJob1008C; // +0x1008C
};

struct IMatCtx08_H1
{
    VP1_H1(m0, 0);
    virtual void Release08() = 0; // +0x08 (1)
};

struct IMatSys3F0_H1
{
    VP16_H1(ms, 0); VP16_H1(ms, 16); VP16_H1(ms, 32); VP16_H1(ms, 48);
    VP16_H1(ms, 64); VP16_H1(ms, 80); VP16_H1(ms, 96); VP8_H1(ms, 112); VP4_H1(ms, 120); VP1_H1(ms, 124); VP1_H1(ms, 125);
    virtual IMatCtx08_H1* GetRenderCtx3F0() = 0; // +0x3F0 (126)
};

extern IFileSys88_H1*  g_pFileSys_H1;
extern IShellSys18_H1* g_pShellSys_H1;
extern IMemDump78_H1*  g_pMemDump_H1;
extern ICvar148_H1*    g_pCVar_H1;
extern IMatSys3F0_H1*  g_pStudioMatSys_H1;

extern "C" {
extern void  KV_WriteIndent_Impl_H1(IFileWrite08_H1* pFile, void* hFile, void* pBuf, s32 indent);
extern void  UtlBuf_Put_H1(void* pBuf, const char* pData, s32 nLen);
extern u8    g_SymTbl_H1[64];
extern void  KV_WriteEscaped_H1(KVNode_H1* self, IFileWrite08_H1* pFile, void* hFile, void* pBuf, const char* pszStr);
extern void  KV_RecursiveSave_H1(KVNode_H1* self, IFileWrite08_H1* pFile, void* hFile, void* pBuf, s32 indent);

extern IMat00_H1* GetMaterialAtCrossHair_H1();
extern bool       Mat_ResolveVmtPath_H1(char* pOut, void* unused, const char* pszName);
extern char*      StrNCpy_H1(char* dst, const char* src, u64 n);
extern s32        V_snprintf_H1(char* dst, s32 cap, const char* fmt, ...);
extern void*      g_pP4_H1;
extern void       P4_OpenFile_H1(IP4File_H1** ppOut, const char* pszPath);

extern u64        Time64_H1(void* p);
extern const char* GetDumpPrefix_H1();
extern s32        Sprintf_H1(char* dst, const char* fmt, ...);
extern void*      Fopen_H1(const char* path, const char* mode);
extern void       LogSink_Printf_H1(void* pSink, const char* fmt, ...);
extern void       Mem_DumpSummary_H1(void* pSink);
extern s32        Mem_GetTotalMB_H1();
extern s32        Fclose_H1(void* fp);

extern s32        ConVar_CountFlagged_H1(u32 flag, bool bCheckDiff);
extern void       Engine_ConMsg_H1(const char* fmt, ...);
extern const char* ConVar_SanitizeVal_H1(const char* pszVal);
extern void       CvarList_AddPair_H1(CvarListOut_H1* pList, const CvarPairBuf_H1* pPair);
extern s32        StrICmp_H1(const char* a, const char* b);

extern void       MDL_Lock80_H1(void* pLock);
extern void       MDL_Unlock80_H1(void* pLock);
extern u8         g_MDLCacheCS_H1[40];
extern void       Engine_Error_H1(const char* fmt, ...);
extern u32        Hash_Aligned_H1(const char* s);
extern u32        Hash_Unaligned_H1(const char* s);
extern void       CMDLCache_FindCached_H1(MDLCacheObjH1* self, MDLCacheEntryH1* pEntry, void* pArg);

extern s32        g_nBSPRefCount_H1;
extern BSPHeader_H1 g_BSPHeader_H1;
extern void*      g_pBSPMapPtr_H1;
extern void*      g_hBSPFile_H1;
extern char       g_szBSPPath_H1[0x104];
extern u8         g_bBSPSilentErr_H1;
extern void       Host_Error_H1(const char* fmt, ...);
extern s32        g_nBSPRevision_H1;
extern u8         g_BSPDataObj_H1[64];

extern u8         g_ClientStateCS_H1[40];
extern u64        g_ClientStateCount_H1;
extern ClientStateGroup628_H1 g_ClientStateGroups_H1[16];
extern void       BitBuf_ReadBits_H1(void* pBuf, void* pOut, s32 nBits);

extern RBNode24_H1* RBTree_GetNode_H1(RBTree_H1* self, s32 idx);

extern void       JT_WaitForJob_H1(u32 h, s32 a, s64 b);
extern u8         g_StaticPropPool_H1[64];
extern void*      StaticProp_AcquirePool_H1(void* pPool);
extern void*      StaticProp_AllocBatch_H1(void* pPool, s32 zero);
extern void       StaticProp_BuildBatch_H1(StaticPropJobCtx_H1* pCtx, void* pBatch);
extern void       StaticProp_FlushBatch_H1(void* pBatch);
extern void       StaticProp_FreeBatch_H1(void* pBatch);
}

static DECOMP_NOINLINE void KV_WriteIndent_H1(void* self, IFileWrite08_H1* pFile, void* hFile, void* pBuf, s32 indent)
{
    (void)self;
    KV_WriteIndent_Impl_H1(pFile, hFile, pBuf, indent);
}








// @decomp va=0x14028d1b0 symbol=CClientState_vfunc_31 status=cleaned name=CClientState::vfunc_31 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_vfunc_31(void* self, ClientStateNetMsg_H1* pMsg)
{
    (void)self;
    EnterCriticalSection(g_ClientStateCS_H1);
    void* pBuf = pMsg->m_BitBuf28;
    BitBuf_ReadBits_H1(pBuf, &g_ClientStateCount_H1, 0x40);
    for (u64 i = 0; i < g_ClientStateCount_H1; ++i)
    {
        ClientStateGroup628_H1& grp = g_ClientStateGroups_H1[i];
        BitBuf_ReadBits_H1(pBuf, grp.m_Name, 0x100);
        BitBuf_ReadBits_H1(pBuf, &grp.m_nCount, 0x40);
        for (u64 j = 0; j < grp.m_nCount; ++j)
        {
            BitBuf_ReadBits_H1(pBuf, grp.m_Subs[j].m_Str, 0x200);
            BitBuf_ReadBits_H1(pBuf, &grp.m_Subs[j].m_Vals[0], 0x40);
            BitBuf_ReadBits_H1(pBuf, &grp.m_Subs[j].m_Vals[1], 0x40);
            BitBuf_ReadBits_H1(pBuf, &grp.m_Subs[j].m_Vals[2], 0x40);
        }
    }
    LeaveCriticalSection(g_ClientStateCS_H1);
    return true;
}



// ============================================================================
// Batch J1: Low-Branch Medium Engine Functions (139B..160B)
// ============================================================================

#define VP1_J1(p, i) virtual void p##_##i() = 0
#define VP4_J1(p, b) VP1_J1(p, b##_0); VP1_J1(p, b##_1); VP1_J1(p, b##_2); VP1_J1(p, b##_3)
#define VP8_J1(p, b) VP4_J1(p, b##_a); VP4_J1(p, b##_b)
#define VP16_J1(p, b) VP8_J1(p, b##_a); VP8_J1(p, b##_b)

struct MDLSkinOut_J1
{
    u8    m_pad00[0xE8];
    void* m_pDataE8;  // +0xE8
    u8    m_padF0[0x10];
    s32   m_nVal100;  // +0x100
};

struct MDLEntryJ1
{
    struct { u64 m_pad00; void* m_pData08; }* m_pOuter00; // +0x00
    u8    m_pad08[0x0A];
    u8    m_bFlags12;  // +0x12
    u8    m_pad13[0x0D];
    struct { u8 m_pad00[0x40]; u64 m_q40; u32 m_n48; }* m_pHw20; // +0x20
    u64   m_q28;       // +0x28
    u32   m_n30;       // +0x30
    u8    m_pad34[0x2C];
    void* m_pData60;   // +0x60
    u8    m_pad68[0x10];
    s32   m_nVal78;    // +0x78
};

struct MDLSlot24_J1
{
    u64         m_pad00;
    u64         m_pad08;
    MDLEntryJ1* m_pEntry10; // +0x10
};

struct ConCmdArgs_J1
{
    u32         m_pad00;
    s32         m_nArgc04;       // +0x04
    u8          m_pad08[0x410];
    const char* m_pszArg1_418;   // +0x418
    const char* m_pszArg2_420;   // +0x420
};

struct JobSlot16_J1
{
    u32   m_nVal00;
    u32   m_pad04;
    void* m_pArg08;
};

struct JobBatchObj_J1
{
    JobSlot16_J1 m_Slots[16];    // +0x00..+0xFF
    s32          m_nCount100;    // +0x100
    u8           m_pad104[0x28];
    u32          m_hParent12C;   // +0x12C
};

struct NetU64Entry16_J1
{
    u64 m_nVal00;
    u32 m_nTick08;
    u32 m_pad0C;
};

struct NetU64Table_J1
{
    u8                m_pad00[0x1C];
    s32               m_nTick1C;     // +0x1C
    s32               m_nLastTick20; // +0x20
    u32               m_pad24;
    s32               m_nCount28;    // +0x28
    u32               m_pad2C;
    NetU64Entry16_J1* m_pEntries30;  // +0x30
    u32               m_nHashCnt38;  // +0x38
    u32               m_pad3C;
    u64*              m_pHashBase40; // +0x40
    u32*              m_pBuckets48;  // +0x48
    u8                m_pad50[8];
    u32               m_nNextIdx58;  // +0x58
    u32               m_nBucket5C;   // +0x5C
};

struct IStudioHw50_J1
{
    VP8_J1(sh, 0); VP1_J1(sh, 8); VP1_J1(sh, 9);
    virtual void Update50(void* pMdl, u64* pOut, void* pField9C) = 0; // +0x50 (10)
};

struct IMDLCache68_J1
{
    VP8_J1(mc, 0); VP4_J1(mc, 8); VP1_J1(mc, 12);
    virtual u8* GetStudio68(u16 h, s32 flag) = 0; // +0x68 (13)
};

struct StudioAnimSlot240_J1
{
    u16 m_wHandle00;
    u8  m_pad02[0xEE];
};
static_assert(sizeof(StudioAnimSlot240_J1) == 0xF0, "StudioAnimSlot240_J1");

struct StudioSeqPair_J1
{
    s32 m_nGroup00;
    s32 m_nLocal04;
};

struct StudioVModel_J1
{
    u8                    m_pad00[0x68];
    StudioAnimSlot240_J1* m_pGroups68; // +0x68
    u8                    m_pad70[0x38];
    StudioSeqPair_J1*     m_pSeqMapA8; // +0xA8
};

struct StudioHdrWrap_J1
{
    u64              m_pad00;
    u8*              m_pHdr08;    // +0x08
    StudioVModel_J1* m_pVModel10; // +0x10
};

struct ICmdLine_J1
{
    VP4_J1(cl, 0);
    virtual void FindParm20(const char* pszKey, const char** ppVal) = 0; // +0x20 (4)
    VP4_J1(cl, 5); VP1_J1(cl, 9); VP1_J1(cl, 10);
    virtual s32 CheckParm58(const char* pszKey) = 0;                     // +0x58 (11)
};

struct DevShotObj_J1
{
    u8  m_bActive00;    // +0x00
    u8  m_pad01[3];
    u32 m_nVal04;       // +0x04
    u8  m_pad08[8];
    u8  m_Sub10[8];     // +0x10
};

struct IMatCtxFull_J1
{
    VP1_J1(mc, 0);
    virtual void Release08() = 0; // +0x08 (1)
    VP16_J1(mc, 2); VP1_J1(mc, 18);
    virtual void Bind98(void* pMat, void* pProxy) = 0; // +0x98 (19)
    VP16_J1(mc, 20); VP16_J1(mc, 36); VP16_J1(mc, 52); VP16_J1(mc, 68); VP16_J1(mc, 84);
    VP4_J1(mc, 100);
    virtual void DrawMesh340(void* pA, s32 a, void* pB, s32 b, u32 c, void* d, s32 e) = 0; // +0x340 (104)
    VP16_J1(mc, 105); VP16_J1(mc, 121); VP16_J1(mc, 137); VP1_J1(mc, 153); VP1_J1(mc, 154);
    virtual void BeginEvent4D8(s32 a, const char* pszName) = 0; // +0x4D8 (155)
    virtual void EndEvent4E0() = 0;                             // +0x4E0 (156)
};

struct IMatSys3F0_J1
{
    VP16_J1(ms, 0); VP16_J1(ms, 16); VP16_J1(ms, 32); VP16_J1(ms, 48);
    VP16_J1(ms, 64); VP16_J1(ms, 80); VP16_J1(ms, 96); VP8_J1(ms, 112); VP4_J1(ms, 120); VP1_J1(ms, 124); VP1_J1(ms, 125);
    virtual IMatCtxFull_J1* GetRenderCtx3F0() = 0; // +0x3F0 (126)
};

struct AllocTriplet48_J1
{
    u8    m_pad00[0x18];
    void* m_pA18;
    void* m_pB20;
    void* m_pC28;
};
static_assert(sizeof(AllocTriplet48_J1) == 0x30, "AllocTriplet48_J1");

struct AllocPoolObj_J1
{
    AllocTriplet48_J1 m_Items[32]; // +0x00..+0x5FF
    u8                m_pad600[0x10];
    s32               m_nCount610; // +0x610
};

extern IStudioHw50_J1* g_pStudioHw_J1;
extern IMDLCache68_J1* g_pMDLCache68_J1;
extern IMatSys3F0_J1*  g_pMatSys3F0_J1;

extern "C" {
extern __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
extern __declspec(dllimport) void __stdcall FreeToPool_J1(void* pPool, void* pItem);

extern void*          CMDLCache_FindMDL_J1(void* self, u16 h, s32 flag);
extern MDLSkinOut_J1* CMDLCache_GetSkin_J1(void* self, void* pMdl, u16 h);
extern u8             g_MDLCacheCS_J1[40];
extern MDLSlot24_J1*  g_pMDLCacheSlots_J1;

extern u8             g_ConLogCS_J1[40];
extern u8             g_ConLogObj_J1[64];
extern void           ConLog_Write_J1(void* pObj, const char* pszMsg, s32 a, s32 b);

extern u8             g_nJobType_J1;
extern u32            JT_AllocateJob_J1();
extern u8             g_JTJobs_J1[4096 * 64];
extern void           JobWorker_J1();
extern void           JTGuts_AddJob_J1(u8 type, u32 hParent, void (*pfn)(), void* pArg, u32 hJob, void* pJob);

extern u64*           NetU64_FindOrInsert_J1(void* pSub38, u64 val, bool* pCreated);

extern u8             g_bStudioHwEnabled_J1;
extern u8             g_StudioHwSRW_J1[8];
extern void           CMDLCache_CheckData_J1(void* pData, s32 flag);

extern const u32      g_HashTbl_J1[256];

extern u8             g_bCmdLineReady_J1;
extern u8             g_CmdLineObj_J1[64];
extern bool           DevShot_Open_J1(void* pSub10, bool bFlag, const char* pszVal, u32* pVal04);

extern void*          g_pWorldMeshCheck_J1;
extern void*          g_pWorldMeshMat_J1;
extern u8             g_WorldMeshA_J1[0x38];
extern u32            g_nWorldMeshCnt_J1;

extern void           BitBuf_WriteUBitLong_J1(void* pBuf, u32 val, s32 nBits);

extern void           WorldMesh_DrawDepth_J1(void* pView, u32 flags, s32 one);

extern u8             g_PoolA_J1[16];
extern u8             g_PoolB_J1[16];
}

// ============================================================================
// Batch M2: Cbuf Dispatchers, ImageLoader, WaveWriter, MD5, LogFile & VGui
// ============================================================================

struct CbufArgStr_M2
{
    u64  m_pad00;
    s64  m_nOffset08;
    char m_szBuf10[1];
};

struct MD5Ctx_M2
{
    u32 m_State[4];  // +0x00
    u32 m_Bits[2];   // +0x10
    u8  m_In[64];    // +0x18 (total 0x58)
};
static_assert(sizeof(MD5Ctx_M2) == 0x58, "MD5Ctx_M2");

struct LogChannel_M2
{
    const char* m_pszName00;   // +0x00
    u8          m_pad08[0x08];
    void*       m_pBuf10;      // +0x10
    u8          m_pad18[0x18];
    s32         m_nMode30;     // +0x30
    u8          m_pad34[0x3C];
    const char* m_pszExt70;    // +0x70
    u64         m_pad78;
    void*       m_hFile80;     // +0x80
    u64         m_nBytes88;    // +0x88
    u64         m_nSeq90;      // +0x90
    u8          m_pad98[0x18];
    char        m_szPathB0[0x108]; // +0xB0 (total 0x1B8)
};
static_assert(sizeof(LogChannel_M2) == 0x1B8, "LogChannel_M2");

struct LogChannelLock_M2
{
    u8 m_SRW[0x40]; // stride 0x40
};
static_assert(sizeof(LogChannelLock_M2) == 0x40, "LogChannelLock_M2");

struct LogCmdArgs_M2
{
    u32         m_n00;
    s32         m_nArgc04;
    u8          m_pad08[0x408];
    const char* m_pszArg1_410; // +0x410
};

struct DynMeshDesc_M2
{
    u64 m_n00;
    u64 m_n08;
    u32 m_n10;
    s32 m_nCount14;
};

struct MeshBuildCtx_M2
{
    void* m_pArg00;
    void* m_pVerts08;
    s32   m_nBase10;
    s32   m_nNeg80_14;
};

struct IMatRenderCtx240_M2
{
    virtual void S00() = 0;
    virtual void Release08() = 0; // +0x08
    virtual void S02() = 0; virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0;
    virtual void S06() = 0; virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0;
    virtual void S0A() = 0; virtual void S0B() = 0; virtual void S0C() = 0; virtual void S0D() = 0;
    virtual void S0E() = 0; virtual void S0F() = 0; virtual void S10() = 0; virtual void S11() = 0;
    virtual void S12() = 0;
    virtual void Bind98(void* pMat, void* pProxy) = 0; // +0x98 (19)
    virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
    virtual void S18() = 0; virtual void S19() = 0; virtual void S1A() = 0; virtual void S1B() = 0;
    virtual void S1C() = 0; virtual void S1D() = 0; virtual void S1E() = 0; virtual void S1F() = 0;
    virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
    virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
    virtual void S28() = 0; virtual void S29() = 0; virtual void S2A() = 0; virtual void S2B() = 0;
    virtual void S2C() = 0; virtual void S2D() = 0; virtual void S2E() = 0; virtual void S2F() = 0;
    virtual void S30() = 0; virtual void S31() = 0; virtual void S32() = 0; virtual void S33() = 0;
    virtual void S34() = 0; virtual void S35() = 0; virtual void S36() = 0; virtual void S37() = 0;
    virtual void S38() = 0; virtual void S39() = 0; virtual void S3A() = 0; virtual void S3B() = 0;
    virtual void S3C() = 0; virtual void S3D() = 0; virtual void S3E() = 0; virtual void S3F() = 0;
    virtual void S40() = 0; virtual void S41() = 0; virtual void S42() = 0; virtual void S43() = 0;
    virtual void S44() = 0; virtual void S45() = 0; virtual void S46() = 0; virtual void S47() = 0;
    virtual void S48() = 0; virtual void S49() = 0; virtual void S4A() = 0; virtual void S4B() = 0;
    virtual void S4C() = 0; virtual void S4D() = 0; virtual void S4E() = 0; virtual void S4F() = 0;
    virtual void S50() = 0; virtual void S51() = 0; virtual void S52() = 0; virtual void S53() = 0;
    virtual void* LockDyn2A0(DynMeshDesc_M2* pDesc, s32 nType) = 0; // +0x2A0 (84)
    virtual void  UnlockDyn2A8(s32 nUsed) = 0;                      // +0x2A8 (85)
    virtual void S56() = 0; virtual void S57() = 0; virtual void S58() = 0; virtual void S59() = 0;
    virtual void S5A() = 0; virtual void S5B() = 0; virtual void S5C() = 0; virtual void S5D() = 0;
    virtual void S5E() = 0; virtual void S5F() = 0; virtual void S60() = 0; virtual void S61() = 0;
    virtual void S62() = 0; virtual void S63() = 0; virtual void S64() = 0; virtual void S65() = 0;
    virtual void DrawDyn330(DynMeshDesc_M2* pDesc, s32 zero) = 0;   // +0x330 (102)
};

struct IMatSystem240_M2
{
    virtual void S00() = 0;
    // Call via raw vtbl index 126 (+0x3F0)
};

struct MergeSortBuf_M2
{
    void* m_pBuf00;
    s64   m_nCap08;
};

struct CbufSlot_M2
{
    u8 m_Data[0x2698];
};
static_assert(sizeof(CbufSlot_M2) == 0x2698, "CbufSlot_M2");

struct CbufMarkerVec_M2
{
    s32* m_pData00;
    s64  m_nAlloc08;
    s64  m_nGrow10;
    s32  m_nCount18;
};

struct IRandomStream_M2
{
    virtual void S00() = 0;
    virtual void S01() = 0;
    virtual void S02() = 0;
    virtual s32  RandomInt18(s32 lo, s32 hi) = 0; // +0x18
};

extern "C" {
extern __declspec(dllimport) void  __stdcall EnterCriticalSection(void* cs);
extern __declspec(dllimport) void  __stdcall LeaveCriticalSection(void* cs);
extern __declspec(dllimport) void* __stdcall CreateFileA(const char* name, u32 access, u32 share, void* sa, u32 disp, u32 flags, void* tmpl);
extern __declspec(dllimport) s32   __stdcall CloseHandle(void* h);

extern s32         g_nCbufSlots_M2;
extern const char  g_szEmpty_M2[];
extern u8          g_CbufCS_M2[40];
extern CbufSlot_M2 g_CbufSlots_M2[4];
extern void        Cbuf_InsertText_M2(void* pSlot, const char* pszText, s32 nZero, s32 nNegOne);

extern void* CRT_Fopen_M2(const char* name, const char* mode);
extern u64   CRT_Fwrite_M2(const void* buf, u64 sz, u64 cnt, void* fp);
extern s64   CRT_Ftell_M2(void* fp);
extern s32   CRT_Fseek_M2(void* fp, s32 off, s32 origin);
extern s32   CRT_Fclose_M2(void* fp);

extern void  MD5Update_M2(MD5Ctx_M2* ctx, const void* data, u32 len);
extern void  MD5Transform_M2(u32 state[4], const u8 block[64]);

extern u32         g_nLogTimestamp_M2;
extern s64         CRT_Time64_M2(void* p);
extern const char* Log_GetBaseDir_M2();
extern void        Log_SprintfPath_M2(char* dst, const char* fmt, const char* dir, const char* name, u32 ts, u64 seq, const char* ext);
extern void        Log_Strncpy_M2(char* dst, const char* src, u64 maxLen);
extern void        Log_Warning_M2(s32 chan, const char* fmt, const char* path);
extern void        Log_OnOpenFail_M2(LogChannel_M2* pChan);
extern void        Log_WriteBuffer_M2(LogChannel_M2* pChan, void* pBuf, bool bFlag);

extern LogChannel_M2     g_LogChannels_M2[16];
extern LogChannelLock_M2 g_LogLocks_M2[16];
extern s32               CRT_Tolower_M2(s32 ch);
extern void              Log_ActionA_M2(LogChannel_M2* pChan);
extern void              Log_ActionB_M2(LogChannel_M2* pChan);
extern void              Log_ActionC_M2(LogChannel_M2* pChan);

extern void*** g_ppMatSys240_M2;
extern void**  g_ppMat240_M2;
extern void    Mesh240_Build_M2(MeshBuildCtx_M2* pCtx, void* pArg1, s32 zero);

extern CbufMarkerVec_M2 g_CbufMarkers_M2;
extern u8               g_RngStreamObj_M2[64];
extern void             CbufMarkers_Grow_M2(CbufMarkerVec_M2* pVec, s64 delta);
extern void             Cbuf_Snprintf_M2(char* dst, s32 maxLen, const char* fmt, const char* tag, s32 ch, s32 id);

extern void  MergeSort_Small_M2(u8* first, u8* last, s64 count, MergeSortBuf_M2* pBuf, bool bFlag);
extern void  MergeSort_Buffered_M2(u8* first, u8* last, s64 count, MergeSortBuf_M2* pBuf, bool bFlag);
extern void  MergeSort_Merge_M2(u8* first, u8* mid, u8* last, s64 count1, s64 count2, MergeSortBuf_M2* pBuf, bool bFlag);
}

// ============================================================================
// Batch P1: ClientState, JobThread, MDLCache, DataCache, LogChannel & NetStr
// ============================================================================

struct DatatableMsg_P1
{
    u8   m_pad00[0x20];
    u64  m_nChecksum20;
    char m_szName28[1];
};

struct DatatableRec_P1
{
    u8  m_pad00[0x18];
    u64 m_nChecksum18;
};

struct JobSlot40_P1
{
    u64 m_n00;
    u64 m_n08;
    u8  m_nType10;
    u8  m_n11;
    u16 m_w12;
    u32 m_n14;
    u32 m_n18;
    u32 m_n1C;
    u64 m_n20;
    u64 m_n28;
    u64 m_n30;
    u32 m_n38;
    u32 m_n3C;
};
static_assert(sizeof(JobSlot40_P1) == 0x40, "JobSlot40_P1");

struct JobSystemGlob_P1
{
    u8          m_pad00[0x64D0];
    u8          m_bDummy64D0;
    u8          m_pad64D1[0x0F];
    JobSlot40_P1 m_Slots[4096]; // +0x64E0
};

struct MDLCacheFlag68_P1
{
    u8 m_pad00[0x68];
    u8 m_nFlags68;
};

struct IMatSysA8_P1
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0; virtual void S0A() = 0; virtual void S0B() = 0;
    virtual void S0C() = 0; virtual void S0D() = 0; virtual void S0E() = 0; virtual void S0F() = 0;
    virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0;
    virtual void S14() = 0;
    virtual void RegisterCbA8(void* p) = 0; // +0xA8 (21)
};

struct IStudioReg268_P1
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0; virtual void S0A() = 0; virtual void S0B() = 0;
    virtual void S0C() = 0; virtual void S0D() = 0; virtual void S0E() = 0; virtual void S0F() = 0;
    virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0;
    virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
    virtual void S18() = 0; virtual void S19() = 0; virtual void S1A() = 0; virtual void S1B() = 0;
    virtual void S1C() = 0; virtual void S1D() = 0; virtual void S1E() = 0; virtual void S1F() = 0;
    virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
    virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
    virtual void S28() = 0; virtual void S29() = 0; virtual void S2A() = 0; virtual void S2B() = 0;
    virtual void S2C() = 0; virtual void S2D() = 0; virtual void S2E() = 0; virtual void S2F() = 0;
    virtual void S30() = 0; virtual void S31() = 0; virtual void S32() = 0; virtual void S33() = 0;
    virtual void S34() = 0; virtual void S35() = 0; virtual void S36() = 0; virtual void S37() = 0;
    virtual void S38() = 0; virtual void S39() = 0; virtual void S3A() = 0; virtual void S3B() = 0;
    virtual void S3C() = 0; virtual void S3D() = 0; virtual void S3E() = 0; virtual void S3F() = 0;
    virtual void S40() = 0; virtual void S41() = 0; virtual void S42() = 0; virtual void S43() = 0;
    virtual void S44() = 0; virtual void S45() = 0; virtual void S46() = 0; virtual void S47() = 0;
    virtual void S48() = 0; virtual void S49() = 0; virtual void S4A() = 0; virtual void S4B() = 0;
    virtual void S4C() = 0;
    virtual void SetCb268(void (*pfn)()) = 0; // +0x268 (77)
    virtual void S4E() = 0;
    virtual void SetCb278(void (*pfn)()) = 0; // +0x278 (79)
};

struct DataCacheParent_P1
{
    u8            m_pad00[0x08];
    u8            m_DataMgr08[0xB8];
    volatile s64  m_nLockedBytesC0;  // +0xC0
    volatile s64  m_nLockedItemsC8;  // +0xC8
};

struct DataCacheItem_P1
{
    u64   m_n00;
    s64   m_nSize08;
    u64   m_n10;
    void* m_pSec18;
};

struct DataCacheSection_P1
{
    u64                 m_pad00;
    void*               m_pSub08;      // +0x08
    u8                  m_pad10[0x10];
    s64                 m_nLocked20;   // +0x20
    s64                 m_nLockCnt28;  // +0x28
    u8                  m_pad30[0x38];
    DataCacheParent_P1* m_pParent68;   // +0x68
};

struct LogChanStop_P1
{
    u8    m_pad00[0x34];
    s32   m_n34;       // +0x34
    u8    m_pad38[0x48];
    void* m_hFile80;   // +0x80
    u64   m_nBytes88;  // +0x88
    u8    m_pad90[0x18];
    u64   m_nA8;       // +0xA8
    u8    m_padB0[0x108]; // total 0x1B8
};
static_assert(sizeof(LogChanStop_P1) == 0x1B8, "LogChanStop_P1");

struct INetDict08_P1
{
    virtual void S00() = 0;
    virtual s32  GetCount08() = 0; // +0x08
};

struct NetStrTable21_P1
{
    u8             m_pad00[0x10];
    const char*    m_pszName10;  // +0x10
    s32            m_nMax18;     // +0x18
    u8             m_pad1C[0x0C];
    u8             m_nFlags28;   // +0x28
    u8             m_pad29[3];
    s32            m_nTick2C;    // +0x2C
    s32            m_nUserSize30;// +0x30
    s32            m_nUserBits34;// +0x34
    u8             m_pad38[0x10];
    INetDict08_P1* m_pDict48;    // +0x48
};

struct NetStrCreateMsg_P1
{
    u8          m_pad00[0x20];
    const char* m_pszName20;   // +0x20
    s32         m_nMax28;      // +0x28
    s32         m_nCount2C;    // +0x2C
    u8          m_bUserData30; // +0x30
    u8          m_pad31[3];
    s32         m_nUserSize34; // +0x34
    s32         m_nUserBits38; // +0x38
    s32         m_nTick3C;     // +0x3C
    u8          m_pad40[0x48];
    void*       m_pBuf88;      // +0x88
    s32         m_nBytes90;    // +0x90
    s32         m_nBits94;     // +0x94
    s32         m_nCurBit98;   // +0x98
    u8          m_bOverflow9C; // +0x9C
};

struct BitBufRead_P1
{
    u8   m_pad00[0x10];
    s64  m_nDataBits10; // +0x10
    s32  m_n18;         // +0x18
    u8   m_pad1C[8];
    s32  m_nBitsAvail24;// +0x24
    u8*  m_pCur28;      // +0x28
    u64  m_pad30;
    u8*  m_pBase38;     // +0x38
};

struct SendPropFlag58_P1
{
    u8  m_pad00[0x58];
    u32 m_nFlags58;
};

extern "C" {
extern __declspec(dllimport) s32 __stdcall FlushFileBuffers(void* hFile);

extern DatatableRec_P1* Datatable_FindByName_P1(const char* pszName);
extern void Localize_FormatDisc_P1(const char* pszKey, const char** ppArgs, s32 nArgs, char* pOut, s32 nOutSize, void* pUnused);
extern void COM_ExplainDisc_P1(s32 nType, const char* pszMsg);
extern void CClientState_Disc_P1(void* self, bool bShowMenu);
extern void CClientState_BadDT_P1(void* self, const DatatableMsg_P1* pMsg, const char* pszKey);

extern JobSystemGlob_P1 g_JobSystem_P1;
extern void JT_JobWaitPred_P1();
extern void JT_HelpWithJobTypes_P1(void (*pred)(), u32 hJob, u64 a, u64 mask);
extern void JT_HelpWithJobTypesOrSleep_P1(void (*pred)(), u32 hJob, u64 helpMask, u64 mask, void* pSlot, bool bZero);
extern u32  JT_AddJobInternal_P1(u8 type, u32 hParent, void* pfn, void* pArg, s32 nCount, void* pDeps, u32 hSlot, JobSlot40_P1* pSlot, bool bFlag);

extern s32  g_nDecalPending_P1;
extern u8   g_nDecalJobType_P1;
extern void DecalAsyncWorker_P1();
extern void JT_EnqueueJob_P1(u8 type, u32 hSlot);
extern void JT_WakeWorkers_P1(u8 type, s32 count);
extern u32  g_hDecalAsyncJob_P1;

extern void*            g_pGlobalPtr300_P1;
extern u8               g_DefaultObj300_P1[16];
extern s32              g_nInitRefCount_P1;
extern IStudioReg268_P1* g_pStudioReg_P1;
extern u8               g_GlobalObj6F0_P1[16];
extern void*            g_pGlobalPtr6F0_P1;
extern IMatSysA8_P1*    g_pMatSysA8_P1;
extern u64              g_MatSysFlag2F0_P1;
extern void             MDLCache_CbA_P1();
extern void             MDLCache_CbB_P1();
extern void             MDLCache_PostInit_P1();

extern DataCacheItem_P1* DataMgr_GetItem_P1(void* pMgr, void* hItem);
extern bool DataCacheSec_CanDiscard_P1(DataCacheSection_P1* self, DataCacheItem_P1* pItem, s32 nMode);
extern s32  DataCacheSec_CheckRef_P1(void* pSub, void* hItem);
extern void DataMgr_ReleaseRef_P1(void* pSub, void* hItem);
extern void DataMgr_FreeItem_P1(void* pSub, void* hItem);

extern LogChanStop_P1 g_LogChanStop_P1[16];
extern void LogChan_SetMode_P1(LogChanStop_P1* pChan, s32 nMode);
extern void LogChan_FlushBuf_P1(LogChanStop_P1* pChan);
extern void LogChan_OpenNext_P1(LogChanStop_P1* pChan);

extern s32  NetStrTable_WriteEntries_P1(NetStrTable21_P1* self, s32 zero, void* pBuf, s32 neg1);

extern void BitBuf_SeekToBit_P1(BitBufRead_P1* pBuf, s64 nBit);
extern void SendTable_SkipFloat_P1(SendPropFlag58_P1* pProp, BitBufRead_P1* pBuf);
}

// ============================================================================
// Batch Q1: Clean Zero-Branch & QCall Sweetspot Engine Functions
// ============================================================================

struct IKeyValSys_Q1
{
    virtual void S00() = 0; virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0;
    virtual s32  GetSym50(s32* pOutSym, const char* pszName, bool bCreate) = 0; // +0x50
};

struct KeyValuesObj_Q1
{
    union
    {
        struct { u32 m_iKeyName : 24; };
        struct { u8 m_pad00[3]; u8 m_cCase1; };
    };
    u32   m_pad04;
    void* m_p08;   // +0x08
    void* m_p10;   // +0x10
    void* m_p18;   // +0x18
    u64   m_pad20;
    u16   m_w28;   // +0x28
    u16   m_wCase2;// +0x2A
    u32   m_pad2C;
    void* m_p30;   // +0x30
    void* m_p38;   // +0x38
    void* m_p40;   // +0x40
};

struct NetClearObj_Q1
{
    u8  m_pad00[0x88];
    u16 m_w88;        // +0x88
    u16 m_pad8A;
    u32 m_n8C;        // +0x8C
    u32 m_n90;        // +0x90
    u32 m_n94;        // +0x94
    u32 m_n98;        // +0x98
    s32 m_n9C;        // +0x9C
    u32 m_nA0;        // +0xA0
    u32 m_nA4;        // +0xA4
    u64 m_padA8;
    u64 m_qB0;        // +0xB0
    u64 m_qB8;        // +0xB8
    u64 m_qC0;        // +0xC0
    u8  m_BufC8[0x1800]; // +0xC8
    u8  m_b18C8;      // +0x18C8
    u8  m_pad18C9[0x3F];
    u8  m_Buf1908[0x300]; // +0x1908
    u8  m_pad1C08[8];
    u8  m_b1C10;      // +0x1C10
};

struct ModelSlotTable_Q1
{
    u8    m_pad00[0x2D07600];
    short m_Flags[0x4000];  // +0x2D07600
    u16   m_Word0[0x4000];  // +0x2D0F600
    u16   m_Word1[0x4000];  // +0x2D17600
    u8    m_Byte1[0x4000];  // +0x2D1F600
    u64   m_Ptr1[0x4000];   // +0x2D23600
    u64   m_Ptr2[0x4000];   // +0x2D43600
};

struct IModelCb10_Q1
{
    virtual void S00() = 0; virtual void S01() = 0;
    virtual void OnClear10(s64 idx) = 0; // +0x10
};

struct IMatSys1A8_Q1
{
    virtual void S00() = 0;
    virtual void S01() = 0; virtual void S02() = 0; virtual void S03() = 0;
    virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
    virtual void S08() = 0; virtual void S09() = 0; virtual void S0A() = 0; virtual void S0B() = 0;
    virtual void S0C() = 0; virtual void S0D() = 0; virtual void S0E() = 0; virtual void S0F() = 0;
    virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0;
    virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
    virtual void S18() = 0; virtual void S19() = 0; virtual void S1A() = 0; virtual void S1B() = 0;
    virtual void S1C() = 0; virtual void S1D() = 0; virtual void S1E() = 0; virtual void S1F() = 0;
    virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
    virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
    virtual void S28() = 0; virtual void S29() = 0; virtual void S2A() = 0; virtual void S2B() = 0;
    virtual void S2C() = 0; virtual void S2D() = 0; virtual void S2E() = 0; virtual void S2F() = 0;
    virtual void S30() = 0; virtual void S31() = 0; virtual void S32() = 0; virtual void S33() = 0;
    virtual void S34() = 0;
    virtual void RegPanel1A8(void* pPanel, bool bFlag) = 0; // +0x1A8 (53)
};

#define VF_PAD_Q1(n) virtual void S##n() = 0
#define VF_PAD8_Q1(p) VF_PAD_Q1(p##0); VF_PAD_Q1(p##1); VF_PAD_Q1(p##2); VF_PAD_Q1(p##3); VF_PAD_Q1(p##4); VF_PAD_Q1(p##5); VF_PAD_Q1(p##6); VF_PAD_Q1(p##7)

struct IOtherSys3B8_Q1
{
    VF_PAD8_Q1(a0); VF_PAD8_Q1(a1); VF_PAD8_Q1(a2); VF_PAD8_Q1(a3);
    VF_PAD8_Q1(a4); VF_PAD8_Q1(a5); VF_PAD8_Q1(a6); VF_PAD8_Q1(a7);
    VF_PAD8_Q1(a8); VF_PAD8_Q1(a9); VF_PAD8_Q1(aa); VF_PAD8_Q1(ab);
    VF_PAD8_Q1(ac); VF_PAD8_Q1(ad);
    VF_PAD_Q1(ae0); VF_PAD_Q1(ae1); VF_PAD_Q1(ae2); VF_PAD_Q1(ae3);
    VF_PAD_Q1(ae4); VF_PAD_Q1(ae5); VF_PAD_Q1(ae6); // 119 slots = 0x3B8
    virtual void OnInit3B8() = 0; // +0x3B8
};

struct BitBufWr_Q1
{
    void* m_pData00;   // +0x00
    s32   m_nBytes08;  // +0x08
    s32   m_nBits0C;   // +0x0C
    s32   m_nCurBit10; // +0x10
    u8    m_bOver14;   // +0x14
};

struct NetU64Ctx_Q1
{
    u8          m_pad00[0x20];
    u64         m_p20;     // +0x20
    u32         m_n28;     // +0x28
    u32         m_n2C;     // +0x2C
    u8          m_b30;     // +0x30
    u8          m_pad31[3];
    u32         m_n34;     // +0x34
    u32         m_n38;     // +0x38
    u32         m_n3C;     // +0x3C
    u8          m_pad40[0x48];
    BitBufWr_Q1 m_Buf88;   // +0x88
};

struct NetU64Tbl_Q1
{
    u8  m_pad00[0x10];
    u64 m_p10;  // +0x10
    u32 m_n18;  // +0x18
    u8  m_pad1C[0x0C];
    u32 m_n28;  // +0x28
};

struct StreamSlot1B8_Q1
{
    u8  m_pad00[0x30];
    s32 m_nState30;     // +0x30
    u8  m_pad34[0x184]; // total 0x1B8 (440)
};
static_assert(sizeof(StreamSlot1B8_Q1) == 0x1B8, "StreamSlot1B8_Q1 size");

struct StreamLock40_Q1
{
    u8 m_SRW[0x40];
};

struct BikInner_Q1
{
    u8  m_pad00[0x0C];
    u32 m_nFrame0C;
};

struct BikSlot_Q1
{
    u8           m_pad00[0x30];
    BikInner_Q1* m_pBink30;   // +0x30
    u8           m_pad38[0xAC];
    u32          m_nFrameE4;  // +0xE4
    u8           m_padE8[0x80];
    u8           m_CS168[0x28]; // +0x168
    u8           m_CS190[0x28]; // +0x190
};

struct IRenderCtx_Q1
{
    VF_PAD_Q1(r0);
    virtual void Release08() = 0; // +0x08 (1)
    VF_PAD_Q1(r2); VF_PAD_Q1(r3); VF_PAD_Q1(r4); VF_PAD_Q1(r5); VF_PAD_Q1(r6); VF_PAD_Q1(r7);
    VF_PAD8_Q1(r1); VF_PAD8_Q1(r2); VF_PAD_Q1(r30); VF_PAD_Q1(r31); VF_PAD_Q1(r32); VF_PAD_Q1(r33); // 28 = 0xE0
    virtual void VFuncE0(void* a1) = 0; // +0xE0 (28)
    virtual void VFuncE8() = 0;         // +0xE8 (29)
    VF_PAD_Q1(r36); VF_PAD_Q1(r37);
    VF_PAD8_Q1(r4); VF_PAD8_Q1(r5); VF_PAD8_Q1(r6); VF_PAD8_Q1(r7);
    VF_PAD8_Q1(r8); VF_PAD8_Q1(r9); VF_PAD8_Q1(ra); VF_PAD8_Q1(rb);
    VF_PAD8_Q1(rc); VF_PAD8_Q1(rd); VF_PAD8_Q1(re); VF_PAD8_Q1(rf);
    VF_PAD_Q1(rg0); VF_PAD_Q1(rg1); VF_PAD_Q1(rg2); VF_PAD_Q1(rg3); VF_PAD_Q1(rg4); VF_PAD_Q1(rg5); VF_PAD_Q1(rg6); // 135 = 0x438
    virtual void VFunc438(void* a1, void* a2) = 0; // +0x438 (135)
    virtual s32  VFunc440() = 0;                   // +0x440 (136)
};

struct IMatSysCtx_Q1
{
    VF_PAD8_Q1(m0); VF_PAD8_Q1(m1); VF_PAD8_Q1(m2); VF_PAD8_Q1(m3);
    VF_PAD8_Q1(m4); VF_PAD8_Q1(m5); VF_PAD8_Q1(m6); VF_PAD8_Q1(m7);
    VF_PAD8_Q1(m8); VF_PAD8_Q1(m9); VF_PAD8_Q1(ma); VF_PAD8_Q1(mb);
    VF_PAD8_Q1(mc); VF_PAD8_Q1(md); VF_PAD8_Q1(me);
    VF_PAD_Q1(mf0); VF_PAD_Q1(mf1); VF_PAD_Q1(mf2); VF_PAD_Q1(mf3); VF_PAD_Q1(mf4); VF_PAD_Q1(mf5); // 126 = 0x3F0
    virtual IRenderCtx_Q1* GetRenderContext3F0() = 0; // +0x3F0 (126)
};

struct SendProxy48_Q1
{
    u8 m_pad00[0x48];
    void (*m_pfn48)(void* self, void* pStruct, void* pOut); // +0x48
};

struct SendDecodeDirect_Q1
{
    u8              m_pad00[0x20];
    u64             m_nVal20;    // +0x20
    u8              m_pad28[0x10];
    SendProxy48_Q1* m_pProxy38;  // +0x38
    u8              m_pad40[0x10];
    void*           m_pStruct50; // +0x50
    void*           m_pOut58;    // +0x58
    void*           m_pProp60;   // +0x60
    void*           m_pBuf68;    // +0x68
};

struct QCallStream_Q1
{
    u64 m_pad00;
    u8* m_pBase08;  // +0x08
    u32 m_nWrite10; // +0x10
    u32 m_nRead14;  // +0x14
};

struct QCallRec20_Q1
{
    u32 (*m_pfn00)(void* pArg, u32 nArg); // +0x00
    u32*  m_pOut08;                       // +0x08
    void* m_pArg10;                       // +0x10
    u32   m_nArg18;                       // +0x18
};

struct QCallItem10_Q1
{
    void* m_pfn00;
    void* m_pArg08;
};

struct BikFlagObj_Q1
{
    u8 m_pad00[0x10B];
    u8 m_nFlags10B;
};

extern "C" {
extern __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
extern __declspec(dllimport) u16  __stdcall RtlHashOrSlot_Q1(void* pPtr);

extern u8 g_KeyValSysBuf_Q1[16];
extern void KV_SetValA_Q1(KeyValuesObj_Q1* self, void* a2, void* a3);
extern void KV_SetValB_Q1(KeyValuesObj_Q1* self, void* a2, void* a3);

extern ModelSlotTable_Q1 g_ModelSlotTbl_Q1;
extern IModelCb10_Q1*    g_pModelCb10_Q1;

extern void  ConPanelBase_Ctor_Q1(void* self);
extern void* (*g_ConPanelVTable_Q1[])(void*);
extern IMatSys1A8_Q1*  g_pMatSys1A8_Q1;
extern IOtherSys3B8_Q1* g_pOtherSys3B8_Q1;
extern void  ConPanel_SetFlag_Q1(void* self, bool bFlag);

extern u32 NetU64_VFunc20_Q1(NetU64Tbl_Q1* self, s32 zero, BitBufWr_Q1* pBuf, s32 neg1);

extern StreamSlot1B8_Q1 g_StreamSlots_Q1[64];
extern StreamLock40_Q1  g_StreamLocks_Q1[64];

extern u8* MemPool_GetA_Q1();
extern u8* MemPool_GetB_Q1();

extern u32 g_hRenderJob_Q1;
extern u8  g_JTJobArr_Q1[0x1000 * 0x40];
extern void JT_Func5B310_Q1(u32 hJob, void* pSlot);
extern void JT_WaitForJobTypes_Q1(u32 hJob, s32 zero, s64 mask);
extern s32 g_nRenderFlushCnt_Q1;
extern s32 g_nRenderPending_Q1;
extern void (*g_pfnQCallFlush_Q1)(void* pfnSelf);

extern IMatSysCtx_Q1* g_pMatSysCtxA_Q1;
extern IMatSysCtx_Q1* g_pMatSysCtxB_Q1;

extern u8  g_BitsetCS_Q1[40];
extern u32 g_BitsetWords_Q1[64];

extern void SendDecode_Direct_Q1(SendDecodeDirect_Q1* self, void* pProp, void* pBuf, u64* pVal);

extern QCallStream_Q1* (*g_pfnQCallAlloc_Q1)(void* pfnExec, u32 nSize, u32 nAlignMask);
extern void (*g_pfnQCallCommitA_Q1)(u32 nSize);
extern void (*g_pfnQCallCommitB_Q1)(u32 nSize);
extern s32  (*g_pfnQCallIsQueued_Q1)();
extern void QCall_Exec10_Q1();
extern void QCall_TargetA_Q1();
extern void QCall_TargetB_Q1();
extern void QCall_TargetC_Q1();
extern void QCall_TargetD_Q1();
extern void QCall_TargetE_Q1(void* pThis);
extern u8   g_StudioRenderObj_Q1[16];
}











// @decomp va=0x140461120 symbol=MemBin_CompareA status=cleaned name=sub_140461120 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 MemBin_CompareA(const s32* pA, const s32* pB)
{
    u8* pBase = MemPool_GetA_Q1();
    s32 nA = RtlHashOrSlot_Q1(pBase + 0x70 + (s64)(*pA) * 64);
    nA -= RtlHashOrSlot_Q1(pBase + 0x70 + (s64)(*pB) * 64);
    return nA;
}

// @decomp va=0x140461180 symbol=MemBin_CompareB status=cleaned name=sub_140461180 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 MemBin_CompareB(const s32* pA, const s32* pB)
{
    u8* pBase = MemPool_GetB_Q1();
    s32 nA = RtlHashOrSlot_Q1(pBase + 0x70 + (s64)(*pA) * 64);
    nA -= RtlHashOrSlot_Q1(pBase + 0x70 + (s64)(*pB) * 64);
    return nA;
}

// ============================================================================
// Batch S2: Direct-Call-Heavy Engine & Cache Functions
// ============================================================================

struct CmdArgs_S2
{
    u32         m_n00;
    s32         m_nArgc04;
    u8          m_pad08[0x410];
    const char* m_pArg1_418;
    const char* m_pArg2_420;
};

struct MDLDataEntry_S2
{
    void** m_ppObj00;   // +0x00
    u8     m_pad08[0x0A];
    u8     m_bFlags12;  // +0x12
    u8     m_pad13[0x0D];
    u8*    m_pHWData20; // +0x20
    u8     m_Bounds28[12]; // +0x28..+0x33
    u8     m_pad34[0x2C];
    void*  m_pAnim60;   // +0x60
    u8     m_pad68[0x10];
    s32    m_nAnim78;   // +0x78
};

struct MDLCacheSlot18_S2
{
    u8               m_pad00[0x10];
    MDLDataEntry_S2* m_pEntry10; // +0x10
};

struct MDLAnimObj_S2
{
    u8    m_pad00[0xE8];
    void* m_pAnimE8;   // +0xE8
    u8    m_padF0[0x10];
    s32   m_nAnim100;  // +0x100
};

struct ClientState7_S2
{
    u8 m_pad00[0x31C];
    u8 m_bFlag31C;
};

struct ClientMsg7_S2
{
    u8 m_pad00[0x20];
    u8 m_bFlag20;
    u8 m_pad21[7];
    u8 m_Data28[8];
};

struct KVLookup_S2
{
    u8  m_pad00[3];
    u8  m_cCase1_03;
    u8  m_pad04[0x26];
    u16 m_wCase2_2A;
};

struct IKVNameSys20_S2
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual const char* GetName20(u32 nSym) = 0; // +0x20
};

struct SListItem30_S2
{
    u8    m_pad00[0x18];
    void* m_pA18;
    void* m_pB20;
    void* m_pC28;
};
static_assert(sizeof(SListItem30_S2) == 0x30, "SListItem30_S2 size");

struct SListBatch_S2
{
    SListItem30_S2 m_Items[32]; // +0x00..+0x5FF
    u8             m_pad600[0x10];
    s32            m_nCount610; // +0x610
};

struct BikSlot10_S2
{
    void* m_pObj00;
    u16   m_wPrev08;
    u16   m_wNext0A;
    u32   m_pad0C;
};

struct BikListWrap_S2
{
    BikSlot10_S2* m_pSlots00; // +0x00
    u8            m_pad08[0x14];
    u16           m_wFreeHead1C; // +0x1C
};

struct CBikSelf_S2
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0; virtual void S0A()=0; virtual void S0B()=0;
    virtual void S0C()=0; virtual void S0D()=0; virtual void S0E()=0; virtual void S0F()=0;
    virtual u16  FindItem80(void* pArg) = 0; // +0x80 (16)
    BikListWrap_S2 m_List08; // +0x08
    u8             m_pad28[0x10];
    BikListWrap_S2 m_List38; // +0x38 (+0x54 is m_wFreeHead)
};

struct IModelRender50_S2
{
    virtual void S00()=0; virtual void S01()=0; virtual void S02()=0; virtual void S03()=0;
    virtual void S04()=0; virtual void S05()=0; virtual void S06()=0; virtual void S07()=0;
    virtual void S08()=0; virtual void S09()=0;
    virtual void ComputeBounds50(void* pHdr, void* pOutBounds, void* pSrc) = 0; // +0x50 (10)
};

struct ClientInfoBuf_S2
{
    u8   m_pad00[0x0C];
    char m_szName0C[0xD4]; // total 0xE0
};

struct ConVarFlag_S2
{
    u8  m_pad00[0x6C];
    s32 m_nVal6C;
};

struct DataCacheSec8_S2
{
    u64   m_pad00;
    void* m_pSub08;
    u8    m_pad10[0x58];
    u8*   m_pParent68;
    u8    m_pad70[0x10];
    void* m_pCS80;
};

struct DataCacheRec8_S2
{
    void* m_pData00;
    u64   m_nSize08;
};

extern "C" {
extern __declspec(dllimport) void* __stdcall InterlockedPushEntrySList(void* pHead, void* pEntry);
extern __declspec(dllimport) s32   __stdcall TlsSetValue(u32 dwTlsIdx, void* lpVal);
extern __declspec(dllimport) void  __stdcall AVIFileInit();

extern s32  V_snprintf_S2(char* dst, size_t maxLen, const char* fmt, ...);
extern u8   g_CmdCS_S2[40];
extern u8   g_CmdBufObj_S2[16];
extern void CmdBuf_AddText_S2(void* pBuf, const char* pszText, s32 zero, s32 neg1);

extern s32   StdMtx_Lock_S2(void* pMtx);
extern s32   StdMtx_Unlock_S2(void* pMtx);
extern void  StdMtx_Throw_S2(s32 err);
extern u8    g_StdMtx_S2[80];
extern u32   g_nStdSeq_S2;
extern u8    g_StdTable_S2[16];
extern void* g_pStdLast_S2;
extern void* StdTable_Insert_S2(void* pTbl, void* unused, u32 nSeq, void* unused3, void* pArg);

extern u8                 g_MDLCacheCS_S2[40];
extern MDLCacheSlot18_S2* g_pMDLCacheArr_S2;
extern u8                 g_MDLStateLock_S2[8];
extern void               MDL_TouchState_S2(void* pObj, s32 one);
extern void*              MDLCache_FindModel_S2(void* self, u16 hMDL, s32 zero);
extern MDLAnimObj_S2*     MDLCache_GetAnim_S2(void* self, void* pHdr, u16 hMDL);

extern void* Client_ParseTable_S2(void* pData);
extern bool  Client_ApplyTable_S2(void* pTbl, bool bFlag);
extern void  Client_FreeTable_S2(void* pTbl);
extern void  Client_Warn_S2(s32 chan, const char* pszMsg);

extern KVLookup_S2* GameMode_GetRoot_S2(void* pArg);
extern void*        KV_FindKey_S2(void* pKV, const char* pszKey, bool bCreate);
extern u8           g_KVNameSysBuf_S2[16];
extern void*        g_pPlaylistsKV_S2;
extern const char*  KV_GetString_S2(void* pKV, const char* pszKey, const char* pszDef);

extern u8 g_SListHeadA_S2[16];
extern u8 g_SListHeadB_S2[16];

extern bool Bik_PreDestroy_S2(void* pObj);
extern void Bik_DestroyObj_S2(void* pObj);
extern void Bik_UnlinkSlot_S2(BikListWrap_S2* pList, u16 idx);
extern void Bik_CloseSub_S2(void* pObj);
extern void SizedFree38_S2(void* pObj, size_t sz);

extern bool  Client_GetInfo_S2(s32 idx, ClientInfoBuf_S2* pOut);
extern char* CRT_strncpy_S2(char* dst, const char* src, size_t n);

extern u8                 g_bBoundsEnabled_S2;
extern IModelRender50_S2* g_pModelRender50_S2;

extern void           VPK_MountMap_S2(const char* pszPath, const char* pszMap, s32 zero);
extern ConVarFlag_S2* g_pConVarMapFlag_S2;
extern s32            g_nMapLoadSeq_S2;
extern void           Map_PostMount_S2();
extern u8             g_bSkipMapNotify_S2;
extern void           Map_NotifyLoaded_S2(const char* pszName);
extern void           Map_FinishMount_S2(bool bFlag);

extern u8   g_TlsAllocCS_S2[40];
extern u8   g_TlsSlotsUsed_S2[128];
extern u32  g_dwTlsIndex_S2;
extern void Engine_Error_S2(const char* pszMsg);

extern s32               DataCache_GetLockCount_S2(void* pSub);
extern DataCacheRec8_S2* DataCache_FindRec_S2(void* pSub, void* hItem);
extern void              DataCache_Discard_S2(DataCacheSec8_S2* self, void* hItem, s32 nFlags);

extern void Avi_SubInit_S2(s32 a, s32 b);
extern void* g_pAviFlag_S2;
}







































































