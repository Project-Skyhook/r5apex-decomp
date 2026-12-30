// Source Engine Tier1: ConVar, KeyValues, StrTools, CUtlBuffer, CUtlString,
// CDataManagerBase, CNetworkU64Table & NetworkStringTable Helpers

#include "tier0/platform.h"
#include "tier0/sized_delete.h"
#include <cstdarg>
#include <intrin.h>

// ============================================================================
// Data Structures
// ============================================================================

struct ConVarFull_t
{
    void** m_vtable0;       // +0x00
    void*  m_pNext;         // +0x08
    bool   m_bRegistered;   // +0x10
    u8     m_pad11[7];
    void*  m_pszName;       // +0x18
    void*  m_pszHelp;       // +0x20
    void*  m_pszUsage;      // +0x28
    void*  m_pszSchema;     // +0x30
    u32    m_nFlags;        // +0x38
    u32    m_pad3C;         // +0x3C
    void** m_vtable1;       // +0x40
    u8     m_pad48[0x38];   // +0x48..+0x7F
    u64    m_nVal80;        // +0x80
    u64    m_nVal88;        // +0x88
    u64    m_nVal90;        // +0x90
    u32    m_nVal98;        // +0x98
};

struct Color32_t
{
    u8 r, g, b, a;
};

struct IConVarInternal
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void InternalSetColorFromColor(Color32_t col) = 0; // +0x80
};

struct KeyValues_t
{
    u32  m_iKeyName;
    u32  m_pad04;
    char* m_sValue;
    wchar_t* m_wsValue;
    u8   m_Color[4];         // +0x18
    u8   m_pad1C[0x0C];
    s8   m_iDataType;        // +0x28
};

struct CNetworkU64Table_t
{
    u8  m_pad00[0x10];
    u64 m_nVal10;      // +0x10
    u32 m_nVal18;      // +0x18
    u8  m_pad1C[0x0C];
    u32 m_nCount28;    // +0x28
};

struct CNetworkU64Msg_t
{
    u8    m_pad00[0x20];
    u64   m_nVal20;      // +0x20
    u32   m_nVal28;      // +0x28
    u32   m_nCount2C;    // +0x2C
    u8    m_bFlag30;     // +0x30
    u8    m_pad31[3];
    u64   m_nVal34;      // +0x34 (unaligned u64)
    u32   m_nVal3C;      // +0x3C
    u8    m_pad40[0x48];
    void* m_pBufData;    // +0x88
    u32   m_nBufBytes;   // +0x90
    u32   m_nBufBits;    // +0x94
    u32   m_nBufCurBit;  // +0x98
    u8    m_bBufOverflow; // +0x9C
};

struct DataMgrListEntry_t
{
    u16 m_nPrev; // +0x00
    u16 m_nNext; // +0x02
    u16 m_nVal4; // +0x04
    u16 m_pad6;  // +0x06
    u16 m_pad8;  // +0x08 (stride 10 bytes)
};

struct CDataManagerBase_t
{
    void**              m_vtable;      // +0x00
    u64                 m_nMaxSize;    // +0x08
    u64                 m_nUsedSize;   // +0x10
    void*               m_pMem18;      // +0x18
    u64                 m_nAlloc20;    // +0x20
    u64                 m_nGrow28;     // +0x28
    DataMgrListEntry_t* m_pList30;     // +0x30
    u64                 m_nAlloc38;    // +0x38
    u64                 m_nGrow40;     // +0x40
    u32                 m_nVal48;      // +0x48
    u32                 m_nVal4C;      // +0x4C
    u32                 m_nVal50;      // +0x50
    u32                 m_pad54;       // +0x54
    void*               m_pBase58;     // +0x58
    u64                 m_nVal60;      // +0x60
    u64                 m_nVal68;      // +0x68
    void*               m_pBase70;     // +0x70
    u16                 m_hList0;      // +0x78
    u16                 m_hList1;      // +0x7A
    u16                 m_hList2;      // +0x7C
    u16                 m_nFlags7E;    // +0x7E
};

struct DataCacheSectionBase_t
{
    void** m_vtable;      // +0x00
    u64    m_pad08;       // +0x08
    u64    m_nMaxSize;    // +0x10
    u64    m_nUsedSize;   // +0x18
};

struct BitWriteStream_t
{
    u8* m_pData;     // +0x00
    u64 m_pad08;     // +0x08
    s32 m_iCurBit;   // +0x10
};

struct ImagePlaneDesc_t
{
    s32 m_nPad00;
    s32 m_nWidth;          // +0x04
    s32 m_nHeight;         // +0x08
    s32 m_nDepth;          // +0x0C
    u8  m_pad10[0x110];
    s32 m_nPlaneFmt[224];  // +0x120..+0x49F
    u32 m_nPlaneFlags;     // +0x4A0
};

struct MD5Context_t
{
    u32 buf[4];
    u32 bits[2];
    u8  in[64];
};

struct DataCacheLimits_t
{
    u8 data[32];
};

struct DataCacheSectionLim_t
{
    u8                m_pad00[0x40];
    DataCacheLimits_t m_Limits; // +0x40..+0x5F
};

struct DataCacheItemRec_t
{
    u64   m_pad00;
    u64   m_nSize;     // +0x08
    u64   m_pad10;
    void* m_pData18;   // +0x18
};

struct DataCacheParent_t
{
    u8           m_pad00[0x08];
    u8           m_Mgr[0xB8];      // +0x08
    volatile s64 m_nTotalBytes;    // +0xC0
    volatile s64 m_nTotalItems;    // +0xC8
};

struct DataCacheSectionObj_t
{
    u64                m_pad00;
    void*              m_pMgr;      // +0x08
    u8                 m_pad10[0x10];
    u64                m_nBytes;    // +0x20
    u64                m_nItems;    // +0x28
    u8                 m_pad30[0x38];
    DataCacheParent_t* m_pParent;   // +0x68
};

struct DataCacheInitBlock_t
{
    u8  m_pad00[0x12];
    u64 m_nMaxBytes; // placeholder for external
};

struct CountedStrEntry_t
{
    u64         m_pad00;
    const char* m_pszStr; // +0x08 (stride 16)
};

struct CountedStringPool_t
{
    u64                m_pad00;
    CountedStrEntry_t* m_pEntries;   // +0x08
    u16                m_nAlloc;     // +0x10
    u8                 m_pad12[0x14];
    u16                m_nMaxIdx;    // +0x26
};

struct UtlStringBuf_t
{
    char* m_pBuf;      // +0x00
    s64   m_nAlloc;    // +0x08
    u64   m_pad10;     // +0x10
    s64   m_nLen;      // +0x18
};

struct UtlTreeNode_t
{
    u8  m_pad00[0x14];
    u16 m_hParent;     // +0x14
    u16 m_hFirstChild; // +0x16
    u16 m_hPrevSib;    // +0x18
    u16 m_hNextSib;    // +0x1A (total size 0x1C)
};

struct UtlTree_t
{
    UtlTreeNode_t* m_pNodes; // +0x00
    u8             m_pad08[0x10];
    u16            m_hRoot;  // +0x18
};

struct StdStringRaw_t
{
    union {
        char  m_szBuf[16];
        char* m_pPtr;
    };
    u64 m_nSize;       // +0x10
    u64 m_nRes;        // +0x18
};

struct BitWriteWord_t
{
    u32* m_pData;      // +0x00
    u32  m_nDataBytes; // +0x08
    s32  m_nDataBits;  // +0x0C
    s32  m_iCurBit;    // +0x10
    u8   m_bOverflow;  // +0x14
};

struct StrListTable_t
{
    const char* m_pszNeedle; // +0x00
    char*       m_pBase;     // +0x08 (stride 128)
};

struct CmdBufItem_t
{
    s32           m_nTick;     // +0x00
    u32           m_pad04;
    s64           m_nOffset;   // +0x08
    s64           m_nArgLen;   // +0x10
    s32           m_nSource;   // +0x18
    u32           m_pad1C;
    u64           m_pad20;
    CmdBufItem_t* m_pNextFree; // +0x28
};

struct CmdBufParsed_t
{
    s32  m_nSource;   // +0x00
    s32  m_nArgc;     // +0x04
    u64  m_nVal08;    // +0x08
    u8   m_bFlag10;   // +0x10
};

struct CCommandBufferObj_t
{
    u8             m_pad00[0x2008];
    u8             m_Queue[0x18];   // +0x2008
    CmdBufItem_t*  m_pHead;         // +0x2020
    u64            m_pad2028;
    CmdBufItem_t*  m_pFreeList;     // +0x2030
    u64            m_nCount;        // +0x2038
    u8             m_pad2040[0x20];
    s32            m_nCurTick;      // +0x2060
    s32            m_nMaxTick;      // +0x2064
    u64            m_pad2068;
    CmdBufItem_t*  m_pNextActive;   // +0x2070
    u8             m_pad2078[0x10];
    CmdBufParsed_t m_CurCmd;        // +0x2088
};

struct NetU64Slot_t
{
    u64 m_nVal;
    s32 m_nTick;
    u32 m_pad0C; // stride 0x10
};

struct NetU64TableFull_t
{
    u8            m_pad00[0x1C];
    s32           m_nCurTick;     // +0x1C
    s32           m_nLastTick;    // +0x20
    u32           m_pad24;
    s32           m_nEntryCount;  // +0x28
    u32           m_pad2C;
    NetU64Slot_t* m_pEntries;     // +0x30
    s32           m_nMapCount;    // +0x38
    u32           m_pad3C;
    u64*          m_pMapValues;   // +0x40
    s32*          m_pMapBuckets;  // +0x48
    u64           m_pad50;
    s32           m_nBucketVal;   // +0x58
    u32           m_nBucketIdx;   // +0x5C
};

struct JsonWriterHeader_t
{
    u32 m_nSize;   // -0x10
    u32 m_nCap;    // -0x0C
    u64 m_nTagged; // -0x08 (low 48 bits ptr, top 16 bits type at -2)
};

struct JsonWriterState_t
{
    u8    m_pad00[0x10];
    void* m_pAlloc; // +0x10
    u8    m_pad18[0x20];
    u8*   m_pStack; // +0x38
};

// ============================================================================
// External APIs & globals
// ============================================================================

extern "C" {
extern void*     g_INetworkStringTableContainerVtable;
extern void*     g_INetworkStringDictVtable;
extern void*     g_INetMessageVtable;
extern void*     g_ConVarVtable0;
extern void*     g_ConVarVtable1;
extern void*     g_CDataManagerBaseVtable;
extern const u32 g_PearsonHashTable[256];
extern const u64 g_ImageFormatSizes[64];
extern void*     g_pDataCacheGlobalTarget;
extern s32       g_nDataCacheInitCount;
extern u8        g_DataCacheDefaultObj[1];
extern u64       g_nDataCacheMaxBytes;
extern u8        g_DataCacheMgrGlobal[64];
extern void*     g_pDataCacheInstance;
extern s32       g_nHostTempFmtIdx;
extern char      g_szHostTempFmtBuf[8][512];
extern const u32 g_BitWriteMasks[32][33];

extern KeyValues_t* KeyValues_FindKey(KeyValues_t* self, const char* keyName, bool bCreate);
extern s32          CNetworkU64Table_WriteEntries(CNetworkU64Table_t* self, s32 nStart, void* pBuf, s32 nCount);
extern void         ConVar_Create(ConVarFull_t* self, const char* pName, const char* pDefault, s32 flags, const char* pHelp, bool bMin, float fMin, bool bMax, float fMax, void* pCb, const char* pUsage);
extern u16          DataManagerList_AllocNode(void* pList, u16 nVal);
extern void         CDataManagerBase_PurgeStorage(void* pMem);
extern void         CCountedStringPool_Dtor(void* self);
extern void         Color_Parse4Ints(s32 out[4], const char* pStrA, const char* pStrB);
extern void         Stream_OpenWithFlags(void* self, u32 nFlags);
extern u64          CDataManagerBase_EnsureCapacity(void* pMgr, u64 nBytes);
extern void*        CRT_memcpy_raw(void* dst, const void* src, size_t n);
extern u64*         CRT_LocalPrintfOptions_T1();
extern s32          CRT_stdio_common_vsprintf_T1(u64 opts, char* dst, size_t count, const char* fmt, void* locale, va_list ap);
extern s32          CRT_stdio_common_vswprintf_T1(u64 opts, wchar_t* dst, size_t count, const wchar_t* fmt, void* locale, va_list ap);
extern void         MD5_Update(MD5Context_t* ctx, const void* buf, u32 len);
extern void         MD5_Transform(u32 buf[4], const u8 in[64]);
extern void*        CRT_memset_raw(void* dst, s32 val, size_t n);
extern DataCacheItemRec_t* DataCache_LookupItem(void* pMgr, void* hItem);
extern bool         DataCacheSection_TryFreeItem(DataCacheSectionObj_t* self, DataCacheItemRec_t* pRec, s32 nFlags);
extern s32          DataCache_IsItemLoaded(void* pMgr, void* hItem);
extern void         DataCache_RemoveFromList(void* pMgr, void* hItem);
extern void         DataCache_FreeHandle(void* pMgr, void* hItem);
extern s32          KeyValues_GetIntVal(void* a, void* b, s32 c);
extern s32          V_stricmp_T1(const char* a, const char* b);
extern u16          CountedStringPool_FindBucket(CountedStringPool_t* self, const char** ppKey);
extern u16*         CountedStringPool_GetSlotTag(CountedStringPool_t* self, u16 nIdx);
extern void         UtlStringBuf_Grow(UtlStringBuf_t* self, s64 nDelta);
extern u16          UtlTree_AllocNode(UtlTree_t* self);
extern void         UtlTree_InitNode(UtlTree_t* self, u16 hNode);
extern void         StdString_Tidy(StdStringRaw_t* self);
extern char*        StdString_AllocBuf(u64 nBytes);
extern s32          T1_vsnprintf_CRT(char* dst, size_t nSize, const char* fmt, va_list ap);
extern const char*  V_stristr_T1(const char* pStr, const char* pSearch);
extern void         CmdBuf_Tokenize(CmdBufParsed_t* pOut, const char* pszCmd);
extern void         CmdBuf_RemoveHead(void* pQueue, CmdBufItem_t* pItem);
extern u64*         CRT_LocalScanfOptions_T1();
extern s32          CRT_stdio_common_vsscanf_T1(u64 opts, const char* str, size_t maxLen, const char* fmt, void* locale, va_list ap);
extern void*        CRT_acrt_iob_func_T1(u32 idx);
extern s32          CRT_stdio_common_vfprintf_T1(u64 opts, void* stream, const char* fmt, void* locale, va_list ap);
extern u64*         NetU64Map_FindOrInsert(void* pMap, u64 nKey, bool* pInserted);
extern void*        JsonAlloc_AllocBytes(void* pAlloc, u64 nBytes);
}

// ============================================================================
// Verified Tier1 Functions
// ============================================================================

// @decomp va=0x140229880 symbol=INetworkStringTableContainer_VectorDtor status=cleaned name=INetworkStringTableContainer::`vector deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* INetworkStringTableContainer_VectorDtor(void** self, u32 flags)
{
    *self = &g_INetworkStringTableContainerVtable;
    if (flags & 1)
    {
        operator_delete_sized(self, 8);
    }
    return self;
}

// @decomp va=0x140229a50 symbol=INetworkStringDict_VectorDtor status=cleaned name=INetworkStringDict::`vector deleting destructor' subsys=engine_core
extern "C" DECOMP_NOINLINE void* INetworkStringDict_VectorDtor(void** self, u32 flags)
{
    *self = &g_INetworkStringDictVtable;
    if (flags & 1)
    {
        operator_delete_sized(self, 8);
    }
    return self;
}

// @decomp va=0x1401efb50 symbol=UtlStream_OpenFlag2 status=cleaned name=UtlStream_OpenFlag2 subsys=engine_core
extern "C" DECOMP_NOINLINE void* UtlStream_OpenFlag2(void* self, u32 nFlags)
{
    Stream_OpenWithFlags(self, nFlags | 2);
    return self;
}

// @decomp va=0x140229040 symbol=UtlMem_CopyRange status=cleaned name=UtlMem_CopyRange subsys=engine_core
extern "C" DECOMP_NOINLINE u8* UtlMem_CopyRange(const u8* pBegin, const u8* pEnd, u8* pDst)
{
    size_t nBytes = (size_t)(pEnd - pBegin);
    CRT_memcpy_raw(pDst, pBegin, nBytes);
    return pDst + nBytes;
}

// @decomp va=0x1402292c0 symbol=V_vsnprintf_CRT status=cleaned name=V_vsnprintf_CRT subsys=engine_core
extern "C" DECOMP_NOINLINE s32 V_vsnprintf_CRT(char* dst, size_t count, const char* fmt, va_list ap)
{
    s32 nRet = CRT_stdio_common_vsprintf_T1(*CRT_LocalPrintfOptions_T1() | 2, dst, count, fmt, nullptr, ap);
    return nRet < 0 ? -1 : nRet;
}

// @decomp va=0x14047d8b0 symbol=Color_ReadFromString status=cleaned name=Color_ReadFromString subsys=engine_core
extern "C" DECOMP_NOINLINE void Color_ReadFromString(u8* pOutColor, const char* pszText)
{
    s32 nRGBA[4];
    Color_Parse4Ints(nRGBA, pszText, pszText);
    pOutColor[0] = (u8)nRGBA[0];
    pOutColor[1] = (u8)nRGBA[1];
    pOutColor[2] = (u8)nRGBA[2];
    pOutColor[3] = (u8)nRGBA[3];
}

// @decomp va=0x1401f60f0 symbol=CDataCacheSection_SetLimits status=cleaned name=CDataCacheSection::vfunc_3 subsys=engine_core
extern "C" DECOMP_NOINLINE void CDataCacheSection_SetLimits(DataCacheSectionLim_t* self, const DataCacheLimits_t* pLimits)
{
    self->m_Limits = *pLimits;
}

// @decomp va=0x1401f71d0 symbol=CDataCache_Init status=cleaned name=CDataCache::vfunc_1 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CDataCache_Init(void* self)
{
    void* p = g_pDataCacheGlobalTarget;
    g_nDataCacheMaxBytes = 0x2000000ULL;
    if (!p)
        p = g_DataCacheDefaultObj;
    ++g_nDataCacheInitCount;
    g_pDataCacheGlobalTarget = p;
    CDataManagerBase_EnsureCapacity(g_DataCacheMgrGlobal, 0);
    g_pDataCacheInstance = self;
    return true;
}

// @decomp va=0x1401fb0b0 symbol=KeyValues_GetBool status=cleaned name=KeyValues_GetBool subsys=engine_core
extern "C" DECOMP_NOINLINE bool KeyValues_GetBool(void* self, void* keyName, u8 bDefault)
{
    return KeyValues_GetIntVal(self, keyName, (s32)bDefault) != 0;
}

// @decomp va=0x14047bc90 symbol=UtlString_CompareLess_14047BC90 status=cleaned name=UtlString_CompareLess subsys=engine_core
extern "C" DECOMP_NOINLINE bool UtlString_CompareLess_14047BC90(const char* const* a, const char* const* b)
{
    return static_cast<u32>(V_stricmp_T1(*a, *b)) >> 31;
}

// @decomp va=0x1401e11b0 symbol=StdString_MoveAssign status=cleaned name=StdString_MoveAssign subsys=engine_core
extern "C" DECOMP_NOINLINE StdStringRaw_t* StdString_MoveAssign(StdStringRaw_t* self, StdStringRaw_t* pOther)
{
    if (self != pOther)
    {
        StdString_Tidy(self);
        *self = *pOther;
        pOther->m_nSize = 0;
        pOther->m_nRes = 15;
        pOther->m_szBuf[0] = '\0';
    }
    return self;
}

// @decomp va=0x1401fb080 symbol=INetMessage_VectorDtor status=cleaned name=INetMessage::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* INetMessage_VectorDtor(void** self, u32 flags)
{
    *self = &g_INetMessageVtable;
    if (flags & 1)
    {
        operator_delete_sized(self, 8);
    }
    return self;
}
