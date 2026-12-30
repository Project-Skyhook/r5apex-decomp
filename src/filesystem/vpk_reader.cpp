#include "tier0/platform.h"

#include <cstring>
#include <intrin.h>

// ============================================================================
// Source Engine FileSystem, VPK Reader, Localize, & InputSystem Operations
// ============================================================================

extern "C" void* crt_memmove(void* dst, const void* src, size_t n);
extern "C" void* crt_memset(void* dst, int32 val, size_t n);
extern "C" int32 crt_stricmp(const char* a, const char* b);
extern "C" void FS_ZipLookupPath(void* zipDir, char* outBuf, size_t maxLen, uint32* pFileIdx);
extern "C" void FS_LocalizeClearTree(void* tree);
extern "C" void FS_ResetSearchPaths(void* fs);
extern "C" void FS_PostInputEvent(void* inputSys, int32 type, int32 tick, int32 d1, int32 d2, int32 d3);
extern "C" void FS_FreeZipBuffer(void* buf);
extern "C" void FS_ZipInitInternal(void* self);
extern "C" void* FS_AllocAligned(size_t sz, int32 flags);
extern "C" void FS_LocalizePreLookup(uint16 id);
extern "C" const char* FS_LocalizeResolveSymbol(void* tbl, uint16* pId);
extern "C" int32 CLocalize_FindIndex(void* self, const char* name);
extern "C" void FS_GrowFileArray(void* arr, int32 count);
extern "C" void FS_InitFileEntry(void* entry);
extern "C" int32 VPK_ReadFile(void* vpk, void* buf, size_t len, void* a, void* b, void* c);
extern "C" void* VPK_GetFileInfo(void* vpk, void* tmpOut, void* path);
extern "C" void operator_delete_sized(void* ptr, size_t size);
extern "C" void* CreateInterfaceInternal(const char* name);
extern "C" void* MatSubRect_DefaultTexture();
extern "C" void CInputSystem_EnqueueEvent(void* self, int32 type, int32 tick, int32 d1, int32 d2, int32 d3);
extern "C" int32* LocalizeTree_GetNode(void* tree, int32 idx);
extern "C" void Material_EnsureLoaded(void* mat, int32 a, int32 b, int32 c);
extern "C" void CBaseFileSystem_Dtor(void* self);
extern "C" void CInputStack_UpdateFocus(void* self);
extern "C" void CZip_DtorInner(void* inner);
extern "C" void Localize_InitHelper(int32 a, int32 b);
extern "C" void* KeyValues_FindKey(void* kv, const char* name, bool bCreate);
extern "C" int32 Q_snprintf_fs(char* dst, int32 maxLen, const char* fmt, ...);
extern "C" void* MatSys_FindTexture(const char* name);
extern "C" void* MatSys_CreateTextureFallback(const char* name, int32 a, int32 b, int32 c, void* d);
extern "C" void UtlBuf8_Resize(void* buf, uint32 newSize);

extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) void DeleteCriticalSection(void* cs);
extern "C" __declspec(dllimport) int32 WideCharToMultiByte(uint32 cp, uint32 flags, const uint16* src, int32 srcLen, char* dst, int32 dstLen, const char* def, int32* usedDef);
extern "C" __declspec(dllimport) void* TlsGetValue(uint32 idx);
extern "C" __declspec(dllimport) int32 TlsSetValue(uint32 idx, void* val);

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##_a) VPAD4(n##_b) VPAD4(n##_c) VPAD4(n##_d)

class IBaseFileSystemVTable
{
public:
    VPAD16(0)
    virtual void vp_16() = 0;
    virtual void* OpenEx88(const char* name, uint32 flags, const char* pathID, char** ppszResolved, uint32 a, void* b) = 0; // +0x88
    virtual void vp_18() = 0; virtual void vp_19() = 0;
    VPAD4(1a) VPAD4(1b) VPAD4(1c)
    VPAD16(2)
    VPAD4(3a) VPAD4(3b)
    virtual void vp_56() = 0; virtual void vp_57() = 0; virtual void vp_58() = 0;
    virtual void* Open1D8(const char* name, const char* options, int32 a, void* b, void* c) = 0; // +0x1D8
    VPAD4(3d)
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0;
    virtual void v67() = 0; virtual void v68() = 0;
    virtual bool GetOptimalIO228(void* fh, uint64* pAlign, void* a, void* b) = 0; // slot 69 = +0x228
    VPAD4(4b) VPAD4(4c) VPAD4(4d)
    VPAD16(5)
    VPAD4(6a) VPAD4(6b)
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0;
    virtual void FlushFile368(void* handle) = 0; // slot 109 = +0x368
    virtual void v110() = 0; virtual void v111() = 0;
    virtual int64 TellFile380(void* handle) = 0; // slot 112 = +0x380
};

class IMaterialSubRectParent
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD16(5)
    VPAD4(6a) VPAD4(6b)
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0;
    virtual int32 GetInt358(int16 idx) = 0;              // slot 107 = +0x358
    virtual void v108() = 0; virtual void v109() = 0;
    virtual void GetVec2_370(int16 idx, uint32* out) = 0;// slot 110 = +0x370
    virtual void GetVec3_378(int16 idx, uint32* out) = 0;// slot 111 = +0x378
    virtual void GetVec4_380(int16 idx, uint32* out) = 0;// slot 112 = +0x380
    virtual void* GetTexture388(int16 idx) = 0;          // slot 113 = +0x388
};

class IInputStackSelf
{
public:
    VPAD4(0) VPAD4(1) VPAD4(2)
    virtual void v12() = 0;
    virtual void ClearCursor68(void* ctx, bool bFlag) = 0; // slot 13 = +0x68
};

class ICommandLineRaw
{
public:
    VPAD4(0) VPAD4(1)
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0;
    virtual int32 FindParm58(const char* parm) = 0; // slot 11 = +0x58
};

class IInputSystemFocus
{
public:
    VPAD16(0) VPAD16(1)
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0;
    virtual void SetCursorPos118(void* cursor) = 0; // slot 35 = +0x118
    virtual void v36() = 0;
    virtual void EnableInput128() = 0;  // slot 37 = +0x128
    virtual void DisableInput130() = 0; // slot 38 = +0x130
};

class IVoiceFrameCodec
{
public:
    virtual void v0() = 0;
    virtual bool Init08(int32 a, int32 b, int32* pFrameBytes, int32* pEncBytes) = 0; // +0x08
    virtual void Release10() = 0; // +0x10
};

class ITexturePreload
{
public:
    VPAD4(0) VPAD4(1)
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0;
    virtual bool NeedsLoad58() = 0; // slot 11 = +0x58
    VPAD4(3)
    virtual void v16() = 0;
    virtual void Preload88(int32 a, int32 b, void* c) = 0; // slot 17 = +0x88
};

class ID3D11DeviceCtxRaw
{
public:
    VPAD4(0) VPAD4(1) VPAD4(2)
    virtual void v12() = 0; virtual void v13() = 0;
    virtual void Map70(void* res, uint32 subres, uint32 mapType, uint32 flags, void* outMapped) = 0; // slot 14 = +0x70
    virtual void Unmap78(void* res, uint32 subres) = 0; // slot 15 = +0x78
};

#undef VPAD16
#undef VPAD4

struct CWin32ReadOnlyFileRaw
{
    void*  vtable;        // +0x00
    int64  m_nPos;        // +0x08
    uint8  m_pad10[0x18];
    uint8  m_CS28[0x28];  // +0x28
    uint32 m_nSectorSize; // +0x50
};

struct CBaseFileSystemRaw
{
    uint8 m_pad00[0x1E0];
    int32 m_nSearchMode; // +0x1E0
};

struct CZipRaw
{
    void*  vtable;      // +0x00
    uint8  m_pad08[4];
    uint32 m_nAlign0C;  // +0x0C
    uint8  m_bAligned10;// +0x10
    uint8  m_bFlag11;   // +0x11
    uint8  m_pad12[0x8E];
    uint8  m_bResetA0;  // +0xA0
    uint8  m_padA1[7];
    void*  m_pBufA;     // +0xA8
    uint8  m_padB0[0x08];
    void*  m_pBufB;     // +0xB8
};

#pragma pack(push, 4)
struct CZipInitObj
{
    uint8  m_pad00[0x0C];
    uint64 m_nField0C; // +0x0C
    uint32 m_nField14; // +0x14
    uint8  m_pad18[0x8C];
    uint32 m_nFieldA4; // +0xA4
    void*  m_pBufA;    // +0xA8
    uint32 m_nFieldB0; // +0xB0
    uint32 m_padB4;
    void*  m_pBufB;    // +0xB8
};
#pragma pack(pop)

struct CLocalizeEntry32
{
    uint8  m_pad00[0x10];
    int32  m_nStringOffset; // +0x10
    uint8  m_pad14[0x04];
    uint16 m_nSymbolId;     // +0x18
    uint8  m_pad1A[0x06];
};
static_assert(sizeof(CLocalizeEntry32) == 0x20, "CLocalizeEntry32 size");

struct CLocalizeFileEntry6
{
    uint16 m_nSymbolId; // +0x00
    uint8  m_pad02[4];
};
static_assert(sizeof(CLocalizeFileEntry6) == 6, "CLocalizeFileEntry6 size");

struct CLocalizeRaw
{
    uint8                m_pad00[0x48];
    uint8                m_Tree[0x08];   // +0x48
    CLocalizeEntry32*    m_pEntries;     // +0x50
    uint8                m_pad58[0x10];
    int32                m_nRoot68;      // +0x68
    uint8                m_pad6C[0x2C];
    int32                m_nCount98;     // +0x98
    uint8                m_pad9C[0x04];
    uint16*              m_pWideStrings; // +0xA0
    uint8                m_padA8[0x10];
    int32                m_nCountB8;     // +0xB8
    uint8                m_padBC[0x04];
    CLocalizeFileEntry6* m_pFileEntries; // +0xC0
    uint8                m_padC8[0x10];
    int32                m_nCountD8;     // +0xD8
    uint8                m_padDC[0xBF];
    bool                 m_bAllLangs19B; // +0x19B
};

struct FileArrayRaw
{
    uint8* m_pData;  // +0x00
    uint8  m_pad08[0x10];
    int32  m_nCount; // +0x18
};

struct VpkFileInfo72
{
    uint8 m_data[0x48];
};

struct InputEvent20
{
    int32 m_nType;  // +0x00
    int32 m_nTick;  // +0x04
    int32 m_nData;  // +0x08
    int32 m_nData2; // +0x0C
    int32 m_nData3; // +0x10
};
static_assert(sizeof(InputEvent20) == 0x14, "InputEvent20 size");

struct InputControllerSlot
{
    int32 m_nId00;       // +0x00
    uint8 m_pad04[0x3C];
    uint8 m_bDirty40;    // +0x40
    uint8 m_pad41[3];
    float m_flRumble[4]; // +0x44..+0x50
    uint8 m_pad54[0x1C0 - 0x54];
};
static_assert(sizeof(InputControllerSlot) == 0x1C0, "InputControllerSlot size");

struct CInputSystemFull
{
    uint8               m_pad00[0x1B];
    uint8               m_bWindowActive1B; // +0x1B
    uint8               m_pad1C[0x154];
    uint8               m_CS_Coalesce[0x30];// +0x170
    InputEvent20        m_CoalescedEv[12]; // +0x1A0
    int32               m_CoalescedSeq[12];// +0x290
    InputEvent20        m_Ring[128];       // +0x2C0
    volatile long       m_nReadSeqCC0;     // +0xCC0
    uint8               m_padCC4[0x18];
    int32               m_nCurTickCDC;     // +0xCDC
    uint8               m_padCE0[0x3A0];
    InputControllerSlot m_Controllers[4];  // +0x1080
    int32               m_nActiveCtrls1780;// +0x1780
};

struct InputDeviceHead40
{
    uint64 m_q[5];
};

struct InputDeviceCopyState
{
    InputDeviceHead40 m_Head;
    uint32            m_Fields[26];
};

struct MatParamSlot6FS
{
    uint16 m_nNameIdx; // +0x00
    uint16 m_nOffset;  // +0x02
    uint8  m_nType;    // +0x04
    int8   m_nFlags;   // +0x05
};
static_assert(sizeof(MatParamSlot6FS) == 6, "MatParamSlot6FS size");

struct CMaterialSubRectFS
{
    void*                   vtable;      // +0x00
    IMaterialSubRectParent* m_pParent;   // +0x08
    uint8                   m_pad10[0x30];
    MatParamSlot6FS*        m_pParams;   // +0x40
    uint8*                  m_pDataBase; // +0x48
};

struct FileInnerTell
{
    uint8  m_pad00[8];
    int64  m_nPos08;   // +0x08
    void*  m_pPack10;  // +0x10
};

struct PackInnerFlush
{
    uint8                  m_pad00[0x78];
    void*                  m_pStdFile78; // +0x78
    uint8                  m_pad80[0x58];
    IBaseFileSystemVTable* m_pOwnerD8;   // +0xD8
};

struct FileHandleTell
{
    uint8                  m_pad00[0x10];
    FileInnerTell*         m_pInner10;   // +0x10
    int32                  m_nPackIdx18; // +0x18
    uint8                  m_pad1C[0x14];
    int64                  m_nPackPos30; // +0x30
    uint8                  m_pad38[0x40];
    void*                  m_pStdFile78; // +0x78
    IBaseFileSystemVTable* m_pOwner80;   // +0x80
};

struct LocalizeSymCmp
{
    const char* m_pszDirect; // +0x00
    uint32      m_pad08;
    int32       m_nOffset0C; // +0x0C
};

struct MatCoreFlags18
{
    uint8   m_pad00[0x26];
    uint16  m_nFlags26; // +0x26
    uint8   m_pad28[0x18];
    uint32* m_pState40; // +0x40
};

struct MatQueueCallF4
{
    void (*m_pfn)(void*, uint16, float, float, float, float); // +0x00
    void*  m_pObj08; // +0x08
    uint16 m_uIdx10; // +0x10
    uint16 m_pad12;
    float  m_f14;    // +0x14
    float  m_f18;    // +0x18
    float  m_f1C;    // +0x1C
    float  m_f20;    // +0x20
};

struct MatQueueCall64
{
    bool (*m_pfn)(uint8*, void*, void*, void*, void*); // +0x00
    int32  m_nOff08;  // +0x08
    uint32 m_pad0C;
    bool*  m_pOut10;  // +0x10
    uint8* m_pBase18; // +0x18
    void*  m_pA20;    // +0x20
    void*  m_pB28;    // +0x28
    void*  m_pC30;    // +0x30
    void*  m_pD38;    // +0x38
};

struct MatQueueBufRaw
{
    uint8  m_pad00[0x08];
    uint8* m_pBuf08;  // +0x08
    uint32 m_pad10;
    uint32 m_nRead14; // +0x14
};

struct FileSystemStdioRaw
{
    void* vtable0; // +0x00
    void* vtable8; // +0x08
};

struct InputStackCtxRaw
{
    void* m_pCursor00; // +0x00
    uint8 m_bEnabled08;// +0x08
    uint8 m_bHasCur09; // +0x09
    uint8 m_bBlock0A;  // +0x0A
};

struct InputStackSysFocus
{
    uint8              m_pad00[0x08];
    InputStackCtxRaw** m_ppCtx08; // +0x08
    uint8              m_pad10[0x10];
    int32              m_nCount20;// +0x20
};

struct ImeTextStoreRaw
{
    void* m_vt[8]; // +0x00 .. +0x38
};

struct VoiceCodecFrameRaw
{
    uint8             m_pad00[0x810];
    IVoiceFrameCodec* m_pCodec810;     // +0x810
    int32             m_nFrameBytes818;// +0x818
    int32             m_nHalfBytes81C; // +0x81C
    int32             m_nEncBytes820;  // +0x820
};

struct D3DBufWrapRaw
{
    uint8 m_pad00[0x108];
    void* m_pResource108; // +0x108
};

struct UtlResetObjRaw
{
    uint64 m_u00;    // +0x00
    uint64 m_u08;    // +0x08
    uint64 m_u10;    // +0x10
    uint64 m_u18;    // +0x18
    uint64 m_u20;    // +0x20
    uint64 m_u28;    // +0x28
    uint64 m_u30;    // +0x30
    uint64 m_u38;    // +0x38
    uint64 m_u40;    // +0x40
    uint8  m_Buf48[0x10]; // +0x48
    uint8  m_Buf58[0x18]; // +0x58
    uint32 m_nFlag70;// +0x70
    uint32 m_pad74;
    uint64 m_u78;    // +0x78
    uint64 m_u80;    // +0x80
    uint32 m_n88;    // +0x88
    uint32 m_pad8C;
    uint64 m_u90;    // +0x90
    uint64 m_u98;    // +0x98
    uint32 m_nA0;    // +0xA0
    uint32 m_nA4;    // +0xA4
};

extern "C" uint8 g_FsCacheData[0x10000];
extern "C" int32 g_nFsCacheCount;
extern "C" void* g_pLocalizeSymTable;
extern "C" int32 g_nInputMouseActive;
extern "C" int32 g_nInputPollTick;
extern "C" uint8 g_InputSystemObj[0x100];
extern "C" uint8 g_MatHwConfigObj[64];
extern "C" const uint16 g_wszEmptyLoc[1];
extern "C" void* g_CWin32ReadOnlyFile_vftable;
extern "C" const char* g_pszLocalizePool;
extern "C" void* g_CFileSystem_Stdio_vt0;
extern "C" void* g_CFileSystem_Stdio_vt8;
extern "C" void* g_CZip_vftable;
extern "C" uint32 g_nFsTlsIndex;
extern "C" void* g_pInputStackGlobal;
extern "C" uint8 g_CommandLineObj[64];
extern "C" uint8 g_bCommandLineInit;
extern "C" void* g_ImeTextStore_vt_141357178[];
extern "C" void* g_ImeTextStore_vt_141357050[];
extern "C" void* g_ImeTextStore_vt_141356f20[];
extern "C" void* g_ImeTextStore_vt_141356fa8[];
extern "C" void* g_ImeTextStore_vt_141356ff0[];
extern "C" void* g_ImeTextStore_vt_141356f80[];
extern "C" void* g_ImeTextStore_vt_141357028[];
extern "C" void* g_ImeTextStore_vt_141357098[];
extern "C" IInputSystemFocus* g_pInputSystemFocus;
extern "C" ID3D11DeviceCtxRaw* g_pD3D11ImmediateCtx;

// ============================================================================
// FileSystem, VPK & InputSystem Core Operations
// ============================================================================

// @decomp va=0x14038dc00 symbol=CWin32ReadOnlyFile_FS_GetSectorSize status=cleaned name=CWin32ReadOnlyFile::FS_GetSectorSize subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 CWin32ReadOnlyFile_FS_GetSectorSize(const CWin32ReadOnlyFileRaw* self)
{
    return self->m_nSectorSize;
}

// @decomp va=0x14038eb90 symbol=CWin32ReadOnlyFile_FS_ftell status=cleaned name=CWin32ReadOnlyFile::FS_ftell subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int64 CWin32ReadOnlyFile_FS_ftell(const CWin32ReadOnlyFileRaw* self)
{
    return self->m_nPos;
}

// @decomp va=0x1403801f0 symbol=CBaseFileSystem_SetCacheEntries status=cleaned name=CBaseFileSystem::SetCacheEntries subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem_SetCacheEntries(void* self, const void* src, uint32 count)
{
    memcpy(g_FsCacheData, src, (size_t)count * 32);
    g_nFsCacheCount = (int32)count;
}

// @decomp va=0x140386c20 symbol=CBaseFileSystem_OpenThunk status=cleaned name=CBaseFileSystem::OpenThunk subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CBaseFileSystem_OpenThunk(uint8* self, const char* name, const char* options, void* d, int32 e)
{
    return reinterpret_cast<IBaseFileSystemVTable*>(self - 8)->Open1D8(name, options, e, d, NULL);
}

// @decomp va=0x14038b500 symbol=CBaseFileSystem_OpenExDefault status=cleaned name=CBaseFileSystem::OpenExDefault subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CBaseFileSystem_OpenExDefault(IBaseFileSystemVTable* self, const char* name, const char* pathID, char** ppszResolved)
{
    return self->OpenEx88(name, 0, pathID, ppszResolved, 0, NULL);
}

// @decomp va=0x140381990 symbol=CZipPackFile_GetFilePath status=cleaned name=CZipPackFile::GetFilePath subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CZipPackFile_GetFilePath(uint8* self, uint32 fileIdx, char* outBuf, size_t maxLen)
{
    outBuf[0] = '\0';
    FS_ZipLookupPath(self + 0x148, outBuf, maxLen, &fileIdx);
}

// @decomp va=0x1403a5c50 symbol=CLocalize_RemoveAll status=cleaned name=CLocalize::RemoveAll subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CLocalize_RemoveAll(CLocalizeRaw* self)
{
    FS_LocalizeClearTree(self->m_Tree);
    self->m_nCount98 = 0;
    self->m_nCountB8 = 0;
    self->m_nCountD8 = 0;
}

// @decomp va=0x14037fbe0 symbol=CBaseFileSystem_ResetSearchPathsWithMode status=cleaned name=CBaseFileSystem::ResetSearchPathsWithMode subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem_ResetSearchPathsWithMode(CBaseFileSystemRaw* self)
{
    int32 oldMode = self->m_nSearchMode;
    self->m_nSearchMode = 1;
    FS_ResetSearchPaths(self);
    self->m_nSearchMode = oldMode;
}

// @decomp va=0x14037cd00 symbol=CZip_FreeBuffers status=cleaned name=CZip_FreeBuffers subsys=files_and_rpak
extern "C" DECOMP_NOINLINE CZipRaw* CZip_FreeBuffers(CZipRaw* self)
{
    if (self->m_pBufA)
        FS_FreeZipBuffer(self->m_pBufA);
    if (self->m_pBufB)
        FS_FreeZipBuffer(self->m_pBufB);
    return self;
}

// @decomp va=0x1403a5ff0 symbol=CLocalize_GetNameByIndex status=cleaned name=CLocalize::GetNameByIndex subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* CLocalize_GetNameByIndex(const CLocalizeRaw* self, uint32 idx)
{
    uint16 sym = self->m_pEntries[idx].m_nSymbolId;
    FS_LocalizePreLookup(sym);
    return FS_LocalizeResolveSymbol(g_pLocalizeSymTable, &sym);
}

// @decomp va=0x1403a6150 symbol=CLocalize_GetFileNameByIndex status=cleaned name=CLocalize::GetFileNameByIndex subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* CLocalize_GetFileNameByIndex(const CLocalizeRaw* self, int32 idx)
{
    uint16 sym = self->m_pFileEntries[idx].m_nSymbolId;
    FS_LocalizePreLookup(sym);
    return FS_LocalizeResolveSymbol(g_pLocalizeSymTable, &sym);
}

// @decomp va=0x14038d440 symbol=FS_AddFileArrayEntry status=cleaned name=FS_AddFileArrayEntry subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 FS_AddFileArrayEntry(FileArrayRaw* self)
{
    int32 idx = self->m_nCount;
    FS_GrowFileArray(self, 1);
    FS_InitFileEntry(self->m_pData + (int64)idx * 0x30);
    return idx;
}

// @decomp va=0x140384270 symbol=CBaseFileSystem_ReadVPKFile status=cleaned name=CBaseFileSystem::ReadVPKFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 CBaseFileSystem_ReadVPKFile(void* self, void* vpk, void* buf, size_t len, void* a, void* b, void* c)
{
    return VPK_ReadFile(vpk, buf, len, a, b, c);
}

// @decomp va=0x14037bcf0 symbol=CZip_Ctor status=cleaned name=CZip_Ctor subsys=files_and_rpak
extern "C" DECOMP_NOINLINE CZipInitObj* CZip_Ctor(CZipInitObj* self)
{
    self->m_nField0C = 0;
    self->m_nField14 = 0;
    self->m_nFieldA4 = 0;
    self->m_pBufA = NULL;
    self->m_nFieldB0 = 0;
    self->m_pBufB = NULL;
    FS_ZipInitInternal(self);
    return self;
}

// @decomp va=0x1403a5740 symbol=CLocalize_Find status=cleaned name=CLocalize::Find subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const uint16* CLocalize_Find(CLocalizeRaw* self, const char* tokenName)
{
    int32 idx = CLocalize_FindIndex(self, tokenName);
    if (idx == -1)
        return NULL;
    return &self->m_pWideStrings[self->m_pEntries[(uint32)idx].m_nStringOffset];
}

// @decomp va=0x14037bcb0 symbol=FS_AllocWideBufWithHeader status=cleaned name=FS_AllocWideBufWithHeader subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint8* FS_AllocWideBufWithHeader(uint32 count)
{
    size_t n = count ? count : 1;
    uint8* mem = reinterpret_cast<uint8*>(FS_AllocAligned((size_t)n * 2 + 16, 0));
    if (!mem)
        return NULL;
    uint8* res = mem + 16;
    *reinterpret_cast<uint32*>(res - 4) = n;
    *reinterpret_cast<uint32*>(res - 8) = ~n;
    return res;
}

// @decomp va=0x1403842c0 symbol=CBaseFileSystem_GetVPKFileInfo status=cleaned name=CBaseFileSystem::GetVPKFileInfo subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem_GetVPKFileInfo(void* self, void* vpk, void* path, VpkFileInfo72* outInfo)
{
    VpkFileInfo72 tmp;
    *outInfo = *reinterpret_cast<VpkFileInfo72*>(VPK_GetFileInfo(vpk, &tmp, path));
}

// @decomp va=0x1403a05d0 symbol=Input_PostMouseMove status=cleaned name=Input_PostMouseMove subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Input_PostMouseMove(void* unused, uint64 lParam)
{
    if (g_nInputMouseActive <= 0)
        return;
    int32 x = (int16)(lParam & 0xFFFF);
    int32 y = (int16)((lParam >> 16) & 0xFFFF);
    FS_PostInputEvent(g_InputSystemObj, 0xC8, g_nInputPollTick, x, y, 0);
}

// @decomp va=0x14039f730 symbol=CInputSystem_DispatchCoalescedEvents status=cleaned name=CInputSystem_DispatchCoalescedEvents subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputSystem_DispatchCoalescedEvents(
    CInputSystemFull* self, void (*callback)(const InputEvent20*))
{
    EnterCriticalSection(self->m_CS_Coalesce);
    int32 readSeq = self->m_nReadSeqCC0;
    for (int32 i = 0; i < 12; ++i)
    {
        if (self->m_CoalescedSeq[i] == readSeq)
        {
            self->m_CoalescedSeq[i] = readSeq - 1;
            InputEvent20 ev = self->m_CoalescedEv[i];
            LeaveCriticalSection(self->m_CS_Coalesce);
            callback(&ev);
            EnterCriticalSection(self->m_CS_Coalesce);
        }
    }
    LeaveCriticalSection(self->m_CS_Coalesce);
}

#pragma float_control(precise, on)
// @decomp va=0x14039feb0 symbol=CInputSystem_SetControllerRumble status=cleaned name=CInputSystem::SetControllerRumble subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputSystem_SetControllerRumble(
    CInputSystemFull* self, float a, float b, float c, float d, int32 ctrlIdx)
{
    if (ctrlIdx == -1)
        return;
    InputControllerSlot* slot = &self->m_Controllers[ctrlIdx];
    if (slot->m_nId00 == -1)
        return;
    if (a == 0.0f && b == 0.0f && c == 0.0f && d == 0.0f &&
        a == slot->m_flRumble[0] && b == slot->m_flRumble[1] &&
        c == slot->m_flRumble[2] && d == slot->m_flRumble[3])
        return;
    slot->m_flRumble[0] = a;
    slot->m_flRumble[1] = b;
    slot->m_flRumble[2] = c;
    slot->m_flRumble[3] = d;
    slot->m_bDirty40 = 1;
}
#pragma float_control(precise, off)

// @decomp va=0x14039fc10 symbol=InputDeviceState_Copy status=cleaned name=InputDeviceState_Copy subsys=files_and_rpak
extern "C" DECOMP_NOINLINE InputDeviceCopyState* InputDeviceState_Copy(
    InputDeviceCopyState* dst, const InputDeviceCopyState* src)
{
    dst->m_Head = src->m_Head;
    for (int32 i = 0; i < 26; ++i)
        dst->m_Fields[i] = src->m_Fields[i];
    return dst;
}

// ============================================================================
// FileSystem, Localize, InputSystem & Material Helpers
// ============================================================================

// @decomp va=0x1403874f0 symbol=CBaseFileSystem_Tell status=cleaned name=CBaseFileSystem::Tell subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int64 CBaseFileSystem_Tell(void* self, FileHandleTell* fh)
{
    if (!fh)
        return 0;
    if (fh->m_nPackIdx18 != -1)
        return fh->m_nPackPos30;
    if (fh->m_pStdFile78)
        return fh->m_pOwner80->TellFile380(fh->m_pStdFile78);
    if (fh->m_pInner10)
        return fh->m_pInner10->m_nPos08;
    return -1;
}

// @decomp va=0x1403a56f0 symbol=Localize_SymLess status=cleaned name=Localize_SymLess subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Localize_SymLess(const LocalizeSymCmp* a, const LocalizeSymCmp* b)
{
    const char* sA = (a->m_nOffset0C == -1) ? a->m_pszDirect : (g_pszLocalizePool + a->m_nOffset0C);
    const char* sB = (b->m_nOffset0C == -1) ? b->m_pszDirect : (g_pszLocalizePool + b->m_nOffset0C);
    return (u32(crt_stricmp(sA, sB)) >> 31) != 0;
}

// @decomp va=0x14037dc20 symbol=FS_AlignReadSize status=cleaned name=FS_AlignReadSize subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint64 FS_AlignReadSize(IBaseFileSystemVTable* fs, void* fh, uint64 size)
{
    uint64 align;
    if (fs->GetOptimalIO228(fh, &align, nullptr, nullptr))
        return (size + align - 1) & ~(align - 1);
    return size;
}

// @decomp va=0x14039e740 symbol=CInputStackSystem_EnableContext status=cleaned name=CInputStackSystem::EnableContext subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputStackSystem_EnableContext(IInputStackSelf* self, InputStackCtxRaw* ctx, bool bEnable)
{
    if (!ctx)
        return;
    if (ctx->m_bEnabled08 == bEnable)
        return;
    if (!bEnable)
        self->ClearCursor68(ctx, false);
    ctx->m_bEnabled08 = bEnable;
    CInputStack_UpdateFocus(self);
}

// @decomp va=0x1403a3a60 symbol=CLocalize_Init status=cleaned name=CLocalize::Init subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 CLocalize_Init(CLocalizeRaw* self)
{
    if (g_pInputStackGlobal)
        Localize_InitHelper(0, 0);
    ICommandLineRaw* cmdLine = (!g_bCommandLineInit) ? nullptr : reinterpret_cast<ICommandLineRaw*>(g_CommandLineObj);
    self->m_bAllLangs19B = (cmdLine->FindParm58("-all_languages") > 0);
    return 1;
}

// @decomp va=0x1403abf90 symbol=Material_FindPatchKV status=cleaned name=Material_FindPatchKV subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* Material_FindPatchKV(const char* prefix, const char* name, void* kv)
{
    void* found = KeyValues_FindKey(kv, name, false);
    if (found)
        return found;
    char buf[0x100];
    Q_snprintf_fs(buf, sizeof(buf), "%s_%s", prefix, name);
    return KeyValues_FindKey(kv, buf, false);
}

// @decomp va=0x14039c120 symbol=ImeTextStore_ScalarDeletingDtor status=cleaned name=ImeTextStore::ScalarDeletingDtor subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* ImeTextStore_ScalarDeletingDtor(ImeTextStoreRaw* self, uint32 flags)
{
    self->m_vt[0] = g_ImeTextStore_vt_141357178;
    self->m_vt[1] = g_ImeTextStore_vt_141357050;
    self->m_vt[2] = g_ImeTextStore_vt_141356f20;
    self->m_vt[3] = g_ImeTextStore_vt_141356fa8;
    self->m_vt[4] = g_ImeTextStore_vt_141356ff0;
    self->m_vt[5] = g_ImeTextStore_vt_141356f80;
    self->m_vt[6] = g_ImeTextStore_vt_141357028;
    self->m_vt[7] = g_ImeTextStore_vt_141357098;
    if (flags & 1)
        operator_delete_sized(self, 0x17F8);
    return self;
}

// @decomp va=0x14037c900 symbol=UtlResetObj_Clear status=cleaned name=UtlResetObj_Clear subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void UtlResetObj_Clear(UtlResetObjRaw* self)
{
    self->m_u00 = 0;
    self->m_u08 = 0;
    self->m_u10 = 0;
    self->m_u18 = 0;
    self->m_u38 = 0;
    self->m_u40 = 0;
    self->m_nA4 = 0;
    self->m_u78 = 0;
    self->m_u80 = 0;
    self->m_n88 = 0;
    UtlBuf8_Resize(self->m_Buf48, 0);
    UtlBuf8_Resize(self->m_Buf58, 0);
    if (self->m_nFlag70)
        self->m_nFlag70 = 0;
    self->m_u28 = 0;
    self->m_u30 = 0;
    self->m_u90 = 0;
    self->m_u98 = 0;
    self->m_nA0 = 0;
}
