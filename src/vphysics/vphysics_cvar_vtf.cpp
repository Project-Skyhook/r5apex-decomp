// CCvar, CEventSystem, CProcessUtils, CUniformRandomStream, and CVTFTexture helpers (physics module range)

#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Structures & interfaces
// ---------------------------------------------------------------------------

class IConCommandBaseVTable
{
public:
    virtual void Slot0() = 0;
    virtual bool IsCommand() = 0;      // +0x08
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual const char* GetName() = 0; // +0x30
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual s32 GetDLLIdentifier() = 0; // +0x58
};

struct ConCommandBaseNode
{
    IConCommandBaseVTable* vftable;
    ConCommandBaseNode* m_pNext;
    bool m_bRegistered;
    u8 _pad11[7];
};

struct CCvarHashEntry
{
    u32 m_nHash;
    u32 _pad04;
    IConCommandBaseVTable* m_pCmd;
    u64 _pad10;
    CCvarHashEntry* m_pNext;
};

struct CCvarHashTable
{
    CCvarHashEntry** m_ppBuckets;
    u8 _pad08[0x10];
    s32 m_nBucketCount;
};

struct CCvarIterHandle
{
    s32 m_nBucket;
    u32 _pad04;
    CCvarHashEntry* m_pEntry;
};

struct CCVarIteratorInternalObj
{
    void* vftable;
    void* m_pCvar;
    CCvarHashTable* m_pTable; // +0x10
    CCvarIterHandle m_Cur;    // +0x18
};

typedef void (__fastcall* FnChangeCallback_t)(void* var, const char* pOldValue, f32 flOldValue);

struct CMatThreadQueuedVar
{
    void* m_pConVar;      // +0x00
    s32 m_nType;          // +0x08
    u32 _pad0C;
    u64 _pad10;
    u8 m_StringVal[0x20]; // +0x18
};

struct CCvarQueuedList
{
    CMatThreadQueuedVar* m_pMemory;
    u8 _pad08[0x20];
};

struct CCvarObj
{
    void* vftable;
    FnChangeCallback_t* m_pGlobalCallbacks; // +0x08
    u8 _pad10[0x10];
    s32 m_nGlobalCallbackCount;             // +0x20
    u32 _pad24;
    void** m_pDisplayFuncs;                 // +0x28
    u8 _pad30[0x10];
    s32 m_nDisplayFuncCount;                // +0x40
    u32 _pad44;
    u64 _pad48;
    ConCommandBaseNode* m_pConCommandList;  // +0x50
    CCvarHashTable m_HashTable;             // +0x58
    u8 _pad74[0xBC];
    CCvarQueuedList m_QueuedVars;           // +0x130
};

struct CUniformRandomStreamObj
{
    void* vftable;
    s32 m_idum;        // +0x08
    u32 _pad0C;
    u8 m_CritSec[0x28]; // +0x10
};

struct CProcessPipeReadObj
{
    void* vftable;
    u8 _pad08[0x08];
    void* m_hPipe;     // +0x10
    u8 _pad18[0x20];
    s64 m_nBuffered;   // +0x38
};

class IProcessPipeVTable
{
public:
    virtual s64 GetNumBytesAvailable() = 0; // +0x00
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void ReadAvailable(void* buf, s64 maxBytes) = 0; // +0x20
};

class IProcessHandleVTable
{
public:
    virtual void Release() = 0;                  // +0x00
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual s32 WaitForComplete() = 0;           // +0x18
    virtual void Slot4() = 0;
    virtual IProcessPipeVTable* GetStdout() = 0; // +0x28
};

class IProcessUtilsVTable
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual IProcessHandleVTable* StartProcess(const char* cmd, bool bCapture, const char* workingDir) = 0; // +0x48
};

class IProcessTier0Cleanup
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0;
    virtual void Unregister(s32 id) = 0; // +0x58
};

struct CProcessUtilsObj
{
    u8 _pad00[0x20];
    IProcessHandleVTable** m_ppProcesses; // +0x20
    u8 _pad28[0x10];
    s64 m_nProcessCount;                  // +0x38
    u8 _pad40[0x20];
    bool m_bInitialized;                  // +0x60
};

struct CUtlBufferGrow
{
    u8 _pad00[0x08];
    s64 m_nAllocated;
    u8 _pad10[0x08];
    s64 m_nSize;
};

struct ImageFormatInfo
{
    u8 _pad00[0x08];
    u8 m_nBlockBytes;
    u8 _pad09[0x06];
    u8 m_nFlags;
};

struct VTFResourceEntry
{
    u32 m_TagAndFlags; // low 24 bits = tag, bit 25 (0x02000000) = no data chunk
    u32 m_nOffsetOrData;
};

struct VTFResourceData
{
    u32 _pad00;
    s32 m_nSize;
    void* m_pData;
};

class IVTFTextureVTable
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0;
    virtual bool UnserializeEx(void* buf, bool bHeaderOnly, s32 nForceFlags, bool bA, bool bB, s32 nSkip) = 0; // +0x50
    virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0;
    virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0;
    virtual void Slot19() = 0; virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0;
    virtual void Slot23() = 0; virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0;
    virtual void Slot27() = 0; virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0;
    virtual void Slot31() = 0; virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0;
    virtual void ComputeMipLevelDimensions(s32 mip, s32* pW, s32* pH, s32* pD) = 0; // +0x118
    virtual void Slot36() = 0; virtual void Slot37() = 0;
    virtual s32 ComputeMipSize(s32 mip) = 0; // +0x130
    virtual void Slot39() = 0; virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0;
    virtual void Slot43() = 0; virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0;
    virtual void Slot47() = 0; virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0;
    virtual void Slot51() = 0; virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0;
    virtual void Slot55() = 0; virtual void Slot56() = 0; virtual void Slot57() = 0;
    virtual void SetPostProcessingSettings(void* p) = 0; // +0x1D0
};

struct CVTFTextureObj
{
    IVTFTextureVTable* vftable;
    u8 _pad08[0x08];
    s32 m_nWidth;              // +0x10
    s32 m_nHeight;             // +0x14
    s32 m_nDepth;              // +0x18
    s32 m_Format;              // +0x1C
    u32 _pad20;
    s32 m_nFrameCount;         // +0x24
    s32 m_nFaceCount;          // +0x28
    s32 m_nImageDataSize;      // +0x2C
    u32 _pad30[2];
    void* m_pImageData;        // +0x38
    u8 _pad40[0x14];
    u8 m_LowResHeader[4];      // +0x54
    s32 m_LowResFormat;        // +0x58
    s32 m_LowResWidth;         // +0x5C
    s32 m_LowResHeight;        // +0x60
    u32 _pad64;
    u8 m_LowResData[0x38];     // +0x68
    VTFResourceEntry* m_pResources; // +0xA0
    u8 _padA8[0x10];
    s32 m_nResourceCount;      // +0xB8
    u32 _padBC;
    VTFResourceData* m_pResourceData; // +0xC0
    u8 _padC8[0x38];
    u32 m_PostProcSettings[9]; // +0x100 (0x24 bytes)
};

struct CEventSystemObj
{
    void* vftable;
    u8 m_Pool[0x0C];
    s32 m_nBlocksAllocated; // +0x14
    u8 _pad18[0x20];
    u8 m_CritSec[0x28];     // +0x38
};

struct CTSHashBucketNode
{
    u64 f00;
    u64 f08;
    u64 f10;
    u64 f18;
    u64 f20;
    u64 f28;
    u64 f30;
    u64 f38;
    u64 f40;
    s64 f48;
    u64 f50;
    u64 f58;
};

struct CTSPoolChunk
{
    CTSPoolChunk* m_pNext;
    s64 m_nCount;
    u8 m_Elements[1]; // each element is 32 bytes (shl 5)
};

struct CTSPoolState
{
    CTSPoolChunk* m_pHead;
    s64 m_nActiveInHead;
};

struct CTSNode10
{
    u8 _pad00[0x10];
    CTSNode10* m_pPrev;
    CTSNode10* m_pNext;
};

struct CTSNode08
{
    u8 _pad00[0x08];
    CTSNode08* m_pPrev;
    CTSNode08* m_pNext;
};

struct CTSListContainer
{
    u8 _pad00[0x18];
    void* m_pHead;     // +0x18
    void* m_pTail;     // +0x20
    u64 _pad28;
    s64 m_nCount;      // +0x30
    u64 _pad38;
    CTSPoolState m_Pool; // +0x40
};

struct CEventHashLookup
{
    void* vftable;
    u8 m_Table[8];
};

// ---------------------------------------------------------------------------
// External runtime / engine / Win32 symbols
// ---------------------------------------------------------------------------

extern "C" {
    extern void* g_CUniformRandomStream_vftable;
    extern void* g_CEventSystem_vftable;
    extern void* g_IEventSystem_vftable;
    extern void* g_EventHashBucketCtor;
    extern void* g_pCvarGlobalPtr;
    extern u8 g_DefaultCvarSingleton[8];
    extern s32 g_nCvarConnectCount;
    extern void* g_pCvarInterfaceGlobal;
    extern u8 g_CvarInterfaceObj[8];
    extern ImageFormatInfo g_ImageFormatInfos[64];
    extern IProcessTier0Cleanup* g_pProcessCleanup;
    extern bool g_bProcessCleanupRegistered;
    extern s32 g_nProcessCleanupId;
    extern void (__fastcall* g_pfnMemLeakLog)(const char* fmt, s32 count);

    // Win32 / IAT function pointers
    extern void (__fastcall* g_pfnEnterCriticalSection)(void* cs);
    extern void (__fastcall* g_pfnLeaveCriticalSection)(void* cs);
    extern void (__fastcall* g_pfnDeleteCriticalSection)(void* cs);
    extern s32 (__fastcall* g_pfnWriteFile)(void* h, const void* buf, u32 n, u32* written, void* ovl);
    extern s32 (__fastcall* g_pfnPeekNamedPipe)(void* h, void* buf, u32 sz, u32* read, u32* avail, u32* left);
    extern s32 (__fastcall* g_pfnMultiByteToWideChar)(u32 cp, u32 flags, const char* src, s32 cb, u16* dst, s32 cch);
    extern s32 (__fastcall* g_pfnWideCharToMultiByte)(u32 cp, u32 flags, const u16* src, s32 cch, char* dst, s32 cb, const char* def, s32* used);

    void Util_OperatorDelete(void* ptr, size_t size);
    void* Util_memcpy(void* dst, const void* src, size_t n);
    void* Util_memmove(void* dst, const void* src, size_t n);
    f32 Util_powf(f32 x, f32 y);
    s32 Util_stricmp(const char* a, const char* b);
    u32 Util_HashStringCaseless(const char* s);
    u32 Util_MurmurHash2(const char* s, size_t len, u32 seed);
    void CCvar_RegisterAll(s32 a, s32 b);
    IConCommandBaseVTable* CCvar_FindInHash(CCvarHashTable* table, const char* name);
    s32 CCvar_QueuedAddToTail(CCvarQueuedList* list);
    void CCvar_UtlStringSet(void* utlStr, const char* src, size_t len);
    void CCvar_HashClear(CCvarHashTable* table, bool bReset);
    void CCvar_HashInsert(CCvarHashTable* table, ConCommandBaseNode* cmd);
    void CEventSystem_ClearAll(void* pool);
    void CEventSystem_FreePool(void* pool);
    u8* CEventSystem_FindOrInsert(void* table, u32 hash, void** ctor);
    void CTSHashBucket_InitBase(CTSHashBucketNode* node);
    bool CTSPool_Check10(CTSListContainer* list, CTSNode10* node, CTSPoolState* pool);
    bool CTSPool_Check08(CTSListContainer* list, CTSNode08* node, CTSPoolState* pool);
    char* CUtlBuffer_AllocSpace(void* buf, s64 size);
    char* CUtlBuffer_Base(CUtlBufferGrow* buf);
    void CUtlBuffer_Grow(CUtlBufferGrow* buf, s64 delta);
    s64 CProcessPipeRead_ReadBytes(CProcessPipeReadObj* self, char* dst, s64 maxBytes);
    s32 CUniformRandomStream_Generate(CUniformRandomStreamObj* self);
    VTFResourceEntry* CVTFTexture_FindResource(CVTFTextureObj* self, u32 tag);
    s32 ImageLoader_GetMemRequired(s32 w, s32 h, s32 d, s32 mips, s32 fmt, void* unused);
    void CVTFTexture_AllocLowRes(void* data, void* hdr, s32 size);
    void CVTFTexture_SetLowResResource(CVTFTextureObj* self, u32 tag);
    void CVTFTexture_ClearLowResResource(CVTFTextureObj* self, u32 tag);
    s32 CVTFTexture_ComputeFaceSize(CVTFTextureObj* self, s32 startMip, s32 fmt);
    f32 Util_ceilf(f32 x);
    VTFResourceEntry* CVTFTexture_FindOrCreateResource(CVTFTextureObj* self, u32 tag);
    void CVTFTexture_DeleteResource(CVTFTextureObj* self, u32 tag);
    void CVTFTexture_AllocResourceBuf(void** ppData, VTFResourceData* pRes, u32 size);
    void CCvar_ClearQueuedList(CCvarQueuedList* list);
}

struct Rect4i
{
    s32 x;
    s32 y;
    s32 w;
    s32 h;
};

struct RBNode24
{
    s32 left;
    s32 right;
    s32 parent;
    s32 color;
    u64 data;
};

struct RBTree32Obj
{
    bool (__fastcall* m_LessFunc)(const u64* a, const u64* b);
    RBNode24* m_pElements;
    u8 _pad10[0x10];
    s32 m_Root;
    s32 m_NumElements;
};

extern "C" {
    RBNode24* RBTree32_Links(RBTree32Obj* self, s32 idx);
    s32 RBTree32_NewNode(RBTree32Obj* self);
    void RBTree32_InsertRebalance(RBTree32Obj* self, s32 elem);
}

// ---------------------------------------------------------------------------
// CCvar
// ---------------------------------------------------------------------------

// @decomp va=0x140597ac0 symbol=CCVarIterator_SetFirst status=cleaned name=CCvar::CCVarIteratorInternal::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void CCVarIterator_SetFirst(CCVarIteratorInternalObj* self)
{
    CCvarHashTable* table = self->m_pTable;
    s32 count = table->m_nBucketCount;
    for (s32 i = 0; i < count; ++i)
    {
        CCvarHashEntry* entry = table->m_ppBuckets[i];
        if (entry)
        {
            CCvarIterHandle h;
            h.m_nBucket = i;
            h.m_pEntry = entry;
            self->m_Cur = h;
            return;
        }
    }
    CCvarIterHandle empty;
    empty.m_nBucket = -1;
    empty.m_pEntry = nullptr;
    self->m_Cur = empty;
}

// @decomp va=0x140598300 symbol=CCvar_UnregisterConCommands status=cleaned name=CCvar::UnregisterConCommands subsys=physics
extern "C" DECOMP_NOINLINE void CCvar_UnregisterConCommands(CCvarObj* self, s32 id)
{
    ConCommandBaseNode* pNewList = nullptr;
    CCvar_HashClear(&self->m_HashTable, true);
    ConCommandBaseNode* pCur = self->m_pConCommandList;
    while (pCur)
    {
        ConCommandBaseNode* pNext = pCur->m_pNext;
        if (reinterpret_cast<IConCommandBaseVTable*>(pCur)->GetDLLIdentifier() != id)
        {
            pCur->m_pNext = pNewList;
            pNewList = pCur;
            CCvar_HashInsert(&self->m_HashTable, pCur);
        }
        else
        {
            pCur->m_bRegistered = false;
            pCur->m_pNext = nullptr;
        }
        pCur = pNext;
    }
    self->m_pConCommandList = pNewList;
}

// ---------------------------------------------------------------------------
// CUniformRandomStream & UTF-8 helpers
// ---------------------------------------------------------------------------

// @decomp va=0x14059ff90 symbol=CUniformRandomStream_SetSeed status=cleaned name=CUniformRandomStream::SetSeed subsys=physics
extern "C" DECOMP_NOINLINE void CUniformRandomStream_SetSeed(CUniformRandomStreamObj* self, s32 seed)
{
    g_pfnEnterCriticalSection(self->m_CritSec);
    self->m_idum = seed;
    g_pfnLeaveCriticalSection(self->m_CritSec);
}

// ---------------------------------------------------------------------------
// CProcess / CProcessPipeRead / CProcessUtils / CEventSystem
// ---------------------------------------------------------------------------

// @decomp va=0x14059e880 symbol=CProcessPipeRead_ReadAvailable status=cleaned name=CProcessPipeRead::ReadAvailable subsys=physics
extern "C" DECOMP_NOINLINE void CProcessPipeRead_ReadAvailable(CProcessPipeReadObj* self, void* pOutBuf, s64 maxBytes)
{
    s64 avail = reinterpret_cast<IProcessPipeVTable*>(self)->GetNumBytesAvailable();
    s64 toRead = (avail < maxBytes) ? avail : maxBytes;
    if (toRead > 0)
    {
        char* pDst = CUtlBuffer_AllocSpace(pOutBuf, toRead + 1);
        s64 nRead = CProcessPipeRead_ReadBytes(self, pDst, toRead);
        pDst[nRead] = '\0';
    }
}

// @decomp va=0x14059e7e0 symbol=CProcessPipeRead_ReadAvailableBuf status=cleaned name=CProcessPipeRead::ReadAvailableBuf subsys=physics
extern "C" DECOMP_NOINLINE void CProcessPipeRead_ReadAvailableBuf(CProcessPipeReadObj* self, CUtlBufferGrow* pOutBuf, s64 maxBytes)
{
    s64 avail = reinterpret_cast<IProcessPipeVTable*>(self)->GetNumBytesAvailable();
    s64 toRead = (avail < maxBytes) ? avail : maxBytes;
    s64 targetLen = (toRead > 0) ? (toRead + 1) : 0;
    pOutBuf->m_nSize = targetLen;
    if (targetLen > pOutBuf->m_nAllocated)
    {
        CUtlBuffer_Grow(pOutBuf, targetLen - pOutBuf->m_nAllocated);
        if (targetLen > pOutBuf->m_nAllocated)
        {
            pOutBuf->m_nSize = pOutBuf->m_nAllocated;
        }
    }
    if (toRead > 0)
    {
        char* pDst = CUtlBuffer_Base(pOutBuf);
        s64 nRead = CProcessPipeRead_ReadBytes(self, pDst, toRead);
        pDst[nRead] = '\0';
    }
}

// @decomp va=0x14059f2c0 symbol=CProcessUtils_Shutdown status=cleaned name=CProcessUtils::Shutdown subsys=physics
extern "C" DECOMP_NOINLINE void CProcessUtils_Shutdown(CProcessUtilsObj* self)
{
    while (self->m_nProcessCount > 0)
    {
        self->m_ppProcesses[0]->Release();
    }
    IProcessTier0Cleanup* pCleanup = g_pProcessCleanup;
    self->m_bInitialized = false;
    if (pCleanup && g_bProcessCleanupRegistered)
    {
        pCleanup->Unregister(g_nProcessCleanupId);
        g_nProcessCleanupId = -1;
        g_bProcessCleanupRegistered = false;
    }
}

// @decomp va=0x14059c160 symbol=CDefaultTSHashConstructor_Init status=cleaned name=CDefaultTSHashConstructor::vfunc_0 subsys=physics
extern "C" DECOMP_NOINLINE void CDefaultTSHashConstructor_Init(void* self, CTSHashBucketNode* node)
{
    (void)self;
    node->f00 = 0;
    node->f08 = 0;
    node->f10 = 0;
    CTSHashBucket_InitBase(node);
    node->f10 = 0;
    node->f40 = 0;
    node->f48 = -1;
    node->f18 = 0;
    node->f20 = 0;
    node->f28 = 0;
    node->f30 = 0;
    node->f38 = 0;
    node->f50 = 0;
    node->f58 = 0;
}

// ---------------------------------------------------------------------------
// CVTFTexture
// ---------------------------------------------------------------------------

// @decomp va=0x1405a2230 symbol=CVTFTexture_Unserialize status=cleaned name=CVTFTexture::vfunc_11 subsys=physics
extern "C" DECOMP_NOINLINE bool CVTFTexture_Unserialize(IVTFTextureVTable* self, void* buf, bool bHeaderOnly, s32 nForceFlags)
{
    return self->UnserializeEx(buf, bHeaderOnly, nForceFlags, false, true, 0);
}

// @decomp va=0x1405a3640 symbol=CVTFTexture_ComputeMipLevelDimensions status=cleaned name=CVTFTexture::vfunc_35 subsys=physics
extern "C" DECOMP_NOINLINE void CVTFTexture_ComputeMipLevelDimensions(
    CVTFTextureObj* self, s32 nMipLevel, s32* pWidth, s32* pHeight, s32* pDepth)
{
    *pWidth = self->m_nWidth >> nMipLevel;
    *pHeight = self->m_nHeight >> nMipLevel;
    *pDepth = self->m_nDepth >> nMipLevel;
    *pWidth = (*pWidth < 1) ? 1 : *pWidth;
    *pHeight = (*pHeight < 1) ? 1 : *pHeight;
    *pDepth = (*pDepth < 1) ? 1 : *pDepth;
}

// @decomp va=0x1405a1930 symbol=CVTFTexture_ImageFileInfo status=cleaned name=CVTFTexture::vfunc_15 subsys=physics
extern "C" DECOMP_NOINLINE s32 CVTFTexture_ImageFileInfo(CVTFTextureObj* self, s32 nSkipMipLevels)
{
    VTFResourceEntry* entry = CVTFTexture_FindResource(self, 0x30);
    s32 offset = static_cast<s32>(entry->m_nOffsetOrData);
    s32 mipSize = reinterpret_cast<IVTFTextureVTable*>(self)->ComputeMipSize(nSkipMipLevels);
    return offset + mipSize * (self->m_nFaceCount * self->m_nFrameCount);
}

// @decomp va=0x1405a1e30 symbol=CVTFTexture_GetResourceTypes status=cleaned name=CVTFTexture::vfunc_9 subsys=physics
extern "C" DECOMP_NOINLINE s32 CVTFTexture_GetResourceTypes(CVTFTextureObj* self, u32* pOutTypes, s32 nMaxTypes)
{
    VTFResourceEntry* cur = self->m_pResources;
    VTFResourceEntry* end = cur + self->m_nResourceCount;
    while (nMaxTypes-- > 0 && cur < end)
    {
        *pOutTypes++ = cur->m_TagAndFlags & 0xFFFFFFu;
        ++cur;
    }
    return self->m_nResourceCount;
}

// @decomp va=0x1405a3440 symbol=CVTFTexture_ComputeMipSize status=cleaned name=CVTFTexture::vfunc_36 subsys=physics
extern "C" DECOMP_NOINLINE s32 CVTFTexture_ComputeMipSize(CVTFTextureObj* self, s32 nMipLevel)
{
    s32 fmt = self->m_Format;
    s32 w, h, d;
    reinterpret_cast<IVTFTextureVTable*>(self)->ComputeMipLevelDimensions(nMipLevel, &w, &h, &d);
    return ImageLoader_GetMemRequired(w, h, d, 1, fmt, nullptr);
}

// @decomp va=0x1405a5ae0 symbol=CVTFTexture_GetCornerCoord status=cleaned name=CVTFTexture_GetCornerCoord subsys=physics
extern "C" DECOMP_NOINLINE void CVTFTexture_GetCornerCoord(CVTFTextureObj* self, s32 nMipLevel, s32 corner, s32* pOutXY)
{
    s32 w, h, d;
    reinterpret_cast<IVTFTextureVTable*>(self)->ComputeMipLevelDimensions(nMipLevel, &w, &h, &d);
    pOutXY[0] = 0;
    pOutXY[1] = 0;
    if (corner == 0 || corner == 3)
    {
        pOutXY[1] = h - 1;
    }
    if (corner == 2 || corner == 3)
    {
        pOutXY[0] = w - 1;
    }
}

// @decomp va=0x1405a14c0 symbol=CVTFTexture_AllocateLowResImageData status=cleaned name=CVTFTexture::vfunc_5 subsys=physics
extern "C" DECOMP_NOINLINE void CVTFTexture_AllocateLowResImageData(CVTFTextureObj* self, s32 w, s32 h, s32 fmt)
{
    self->m_LowResFormat = fmt;
    self->m_LowResWidth = w;
    self->m_LowResHeight = h;
    s32 size = ImageLoader_GetMemRequired(w, h, 1, 1, fmt, nullptr);
    CVTFTexture_AllocLowRes(self->m_LowResData, self->m_LowResHeader, size);
    if (size)
    {
        CVTFTexture_SetLowResResource(self, 1);
    }
    else
    {
        CVTFTexture_ClearLowResResource(self, 1);
    }
}

