#include "tier0/platform.h"

#include <cstring>

// ============================================================================
// Source / RTech Material, Filesystem & Streaming Operations
// ============================================================================

struct MatParamSlot6
{
    uint16 m_nNameIdx; // +0x00
    uint16 m_nOffset;  // +0x02
    uint8  m_nType;    // +0x04
    int8   m_nFlags;   // +0x05
};
static_assert(sizeof(MatParamSlot6) == 6, "MatParamSlot6 size");

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##_a) VPAD4(n##_b) VPAD4(n##_c) VPAD4(n##_d)

class IMaterialSystem5B0
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD16(5) VPAD16(6) VPAD16(7)
    VPAD16(8) VPAD16(9) VPAD16(10)
    VPAD4(11a)
    virtual void v180() = 0; virtual void v181() = 0;
    virtual void* GetErrorTexture5B0() = 0; // slot 182 = +0x5B0
};

class IMaterialTexture
{
public:
    VPAD16(0)
    virtual void v16() = 0;
    virtual void Preload88(int32 a, int32 b, int32 c) = 0; // slot 17 = +0x88
    virtual uint32 GetApproxMem90() = 0;                   // slot 18 = +0x90
    virtual void v19() = 0;
    VPAD4(1b)
    virtual void v24() = 0; virtual void v25() = 0;
    virtual bool IsLoadedD0() = 0;                         // slot 26 = +0xD0
    virtual void v27() = 0;
    VPAD4(1d) VPAD4(2a)
    virtual void v36() = 0; virtual void v37() = 0;
    virtual void Restore130() = 0;                         // slot 38 = +0x130
};

class IMaterialParentFull
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD16(5)
    virtual void vp_96() = 0; virtual void vp_97() = 0; virtual void vp_98() = 0;
    virtual int16 FindVar318(const char* name, int32 a, int32 flags) = 0;          // slot 99 = +0x318
    virtual void vp_100() = 0; virtual void vp_101() = 0; virtual void vp_102() = 0; virtual void vp_103() = 0;
    virtual const char* GetVarName340(int16 idx) = 0;                              // slot 104 = +0x340
    virtual void vp_105() = 0;
    virtual void* GetTextureVal350(int16 idx) = 0;                                 // slot 106 = +0x350
    virtual void vp_107() = 0;
    virtual float GetFloat360(int16 idx) = 0;                                      // slot 108 = +0x360
    virtual void vp_109() = 0; virtual void vp_110() = 0; virtual void vp_111() = 0;
    virtual void vp_112() = 0; virtual void vp_113() = 0; virtual void vp_114() = 0;
    virtual void vp_115() = 0; virtual void vp_116() = 0; virtual void vp_117() = 0;
    virtual void vp_118() = 0; virtual void vp_119() = 0; virtual void vp_120() = 0;
    virtual void vp_121() = 0; virtual void vp_122() = 0;
    virtual void SetVec3_3D8(int16 idx, float x, float y, float z) = 0;            // slot 123 = +0x3D8
    virtual void vp_124() = 0;
    virtual void SetVec4_3E8(int16 idx, float x, float y, float z, float w) = 0;   // slot 125 = +0x3E8
};

class CMaterialSubRectClass
{
public:
    void*                vtable;        // +0x00
    IMaterialParentFull* m_pParent;     // +0x08
    uint8                m_pad10[0x28];
    uint32               m_nFlags38;    // +0x38
    uint32               m_pad3C;
    MatParamSlot6*       m_pParams;     // +0x40
    uint8*               m_pDataBase;   // +0x48
    uint8                m_pad50[0x08];
    uint16               m_nParamCount; // +0x58
};

class IMatProxyCheck
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual bool CheckProxy20() = 0; // +0x20
};

struct CMaterialCore
{
    void*            vtable;          // +0x00
    uint8            m_pad08[0x1E];
    uint16           m_nFlags26;      // +0x26
    uint8            m_pad28[0x08];
    uint32           m_nProxyCount30; // +0x30
    uint32           m_pad34;
    MatParamSlot6*   m_pParams38;     // +0x38
    uint8*           m_pState40;      // +0x40
    uint8            m_pad48[0x08];
    uint16           m_nParamCount50; // +0x50
    uint8            m_pad52[0x06];
    IMatProxyCheck** m_ppProxies58;   // +0x58
};

class IRefCounted8
{
public:
    virtual void v0() = 0;
    virtual void AddRef08() = 0; // +0x08
};

struct MatAttachSlot
{
    uint8         m_pad00[0x108];
    IRefCounted8* m_pRef108; // +0x108
};

struct UtlVec16Raw
{
    uint16* m_pData;   // +0x00
    uint8   m_pad08[0x10];
    int32   m_nCount;  // +0x18
};

struct ColorCorrectionLookup
{
    int32             m_nHandle; // +0x00
    uint32            m_pad04;
    IMaterialTexture* m_pTex08;  // +0x08
    void*             m_pData10; // +0x10
    uint32            m_pad18;
    float             m_flWeight;// +0x1C
};

struct CColorCorrectionSystemRaw
{
    uint8                   m_pad00[0x08];
    ColorCorrectionLookup** m_ppLookups08; // +0x08
    uint8                   m_pad10[0x10];
    int32                   m_nCount20;    // +0x20
    uint32                  m_pad24;
    int32                   m_nActive28;   // +0x28
};

struct ImeCandidateRaw
{
    uint16 m_wszName[64]; // +0x00 .. +0x80
    int32  m_nVal80;      // +0x80
    int32  m_nVal84;      // +0x84
    int32  m_nVal88;      // +0x88
    int32  m_nVal8C;      // +0x8C
    uint8  m_bFlag90;     // +0x90
};

class IImeDocMgr
{
public:
    VPAD4(0) VPAD4(1)
    virtual void v8() = 0;
    virtual void CreateContext48(void* doc, void* clientId, void** outUnk) = 0; // slot 9 = +0x48
};

class IComUnknown
{
public:
    virtual void v0() = 0;
    virtual void AddRef08() = 0;  // +0x08
    virtual void Release10() = 0; // +0x10
};

struct MatDictRaw
{
    uint8  m_pad00[0x20];
    uint16 m_nRoot20; // +0x20
};

struct CMaterialSystemDictRaw
{
    uint8      m_pad00[0x3D0];
    MatDictRaw m_Dict; // +0x3D0
};

class IBaseFileSystemOps
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD16(5) VPAD16(6)
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0;
    virtual void v115() = 0; virtual void v116() = 0; virtual void v117() = 0;
    virtual int32 CheckError3B0(void* handle) = 0; // slot 118 = +0x3B0
    virtual void v119() = 0; virtual void v120() = 0; virtual void v121() = 0;
    virtual void v122() = 0; virtual void v123() = 0; virtual void v124() = 0;
    virtual void v125() = 0;
    virtual int32 GetSectorSize3F0(void* handle) = 0; // slot 126 = +0x3F0
};

struct FileHandleRaw
{
    uint8               m_pad00[0x10];
    void*               m_pPackFile10; // +0x10
    int32               m_nPackIdx18;  // +0x18
    uint8               m_pad1C[0x5C];
    void*               m_pStdFile78;  // +0x78
    IBaseFileSystemOps* m_pOwner80;    // +0x80
    uint32              m_nMagic88;    // +0x88 ('CFHa' = 0x43464861)
};

struct PackFileHandleInner
{
    uint8               m_pad00[0x78];
    void*               m_pStdFile78; // +0x78
    int32               m_nType80;    // +0x80
    uint8               m_pad84[0x54];
    IBaseFileSystemOps* m_pOwnerD8;   // +0xD8
};

struct PackFileEntryWrap
{
    uint8                m_pad00[0x10];
    PackFileHandleInner* m_pInner10; // +0x10
};

struct CBaseFileSystemListenersRaw
{
    uint8 m_pad00[0x10];
    void (**m_ppAsync10)(void*, int32, void*); // +0x10
    uint8 m_pad18[0x10];
    int32 m_nAsyncCount28;                     // +0x28
    uint32 m_pad2C;
    void (**m_ppLog30)(void*, int32, void*);   // +0x30
    uint8 m_pad38[0x10];
    int32 m_nLogCount48;                       // +0x48
};

struct InputEventRaw
{
    int32 m_nType;  // +0x00
    int32 m_nTick;  // +0x04
    int32 m_nData;  // +0x08
    int32 m_nData2; // +0x0C
    int32 m_nData3; // +0x10
};

struct FileMonitorRaw
{
    uint8       m_pad00[0x10];
    uint8       m_List10[0x38]; // +0x10
    uint8       m_bActive48;    // +0x48
    uint8       m_pad49[7];
    void*       m_hFile50;      // +0x50
    const char* m_pszPath58;    // +0x58
    uint8       m_pad60[0x10];
    int64       m_nLen70;       // +0x70
    uint8       m_Info78[0x10]; // +0x78
};

class IInputDeviceRaw
{
public:
    virtual void Release00() = 0; // +0x00
};

struct InputSystemDevicesRaw
{
    uint8             m_pad00[0x120];
    IInputDeviceRaw** m_ppDevices120; // +0x120
    uint8             m_pad128[0x10];
    int32             m_nCount138;    // +0x138
    uint8             m_pad13C[0x60];
    uint8             m_bLocked19C;   // +0x19C
    uint8             m_bPending19D;  // +0x19D
};

struct DisplayAspectInfo
{
    bool  m_bWidescreen; // +0x00
    bool  m_bHD;         // +0x01
    uint8 m_pad02[2];
    float m_flAspect4;   // +0x04
    float m_flAspect8;   // +0x08
    float m_flScaleC;    // +0x0C
    float m_flScale10;   // +0x10
    bool  m_bValid14;    // +0x14
};

struct UtlBufGrowable
{
    uint8* m_pData;     // +0x00
    uint32 m_nSize;     // +0x08
    uint32 m_nCapacity; // +0x0C
};

class IInputStackHost
{
public:
    VPAD4(0) VPAD4(1)
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0;
    virtual void DetachContext58(int32 id) = 0; // slot 11 = +0x58
};

struct CInputStackSystemRaw
{
    uint8  m_pad00[0x08];
    void** m_ppContexts08; // +0x08
    uint8  m_pad10[0x10];
    int32  m_nCount20;     // +0x20
};

struct CMaterialSystemInitRaw
{
    uint8 m_pad00[0x918];
    void* m_pCallback918; // +0x918
};

struct CInputSystemWindowRaw
{
    uint8 m_pad00[0x08];
    void* m_pOldWndProc08; // +0x08
    void* m_hWnd10;        // +0x10
};

struct CFileStreamRaw
{
    uint8 m_pad00[0x08];
    void* m_pStdFile08; // +0x08
    void* m_hOsFile10;  // +0x10
};

struct AsyncJobItemRaw
{
    uint8 m_pad00[0x68];
    uint8 m_bFlag68; // +0x68
};

struct UtlBuf64Raw
{
    uint8* m_pData;   // +0x00
    int64  m_nAlloc;  // +0x08
    int64  m_nGrow;   // +0x10
    int64  m_nCount;  // +0x18
};

class IPackFileMount
{
public:
    VPAD4(0)
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0;
    virtual void Mount38() = 0;   // slot 7 = +0x38
    virtual void Unmount40() = 0; // slot 8 = +0x40
};

struct SearchPathEntryRaw
{
    uint8           m_pad00[0x20];
    IPackFileMount* m_pPack20; // +0x20
    uint8           m_pad28[0x08];
};
static_assert(sizeof(SearchPathEntryRaw) == 0x30, "SearchPathEntryRaw size");

struct CBaseFileSystemPathsRaw
{
    uint8               m_pad00[0x50];
    uint8               m_Lock50[0x30]; // +0x50
    SearchPathEntryRaw* m_pPaths80;     // +0x80
    uint8               m_pad88[0x10];
    int32               m_nPathCount98; // +0x98
};

struct Guid16
{
    uint64 lo;
    uint64 hi;
};

class IZipDirLookup
{
public:
    VPAD16(0) VPAD16(1)
    VPAD4(2a) VPAD4(2b)
    virtual void v40() = 0; virtual void v41() = 0;
    virtual void GetName150(const void* entry, char* outBuf, int64 outLen) = 0; // slot 42 = +0x150
};

struct ZipDirEntryRaw
{
    uint8 m_pad00[0x10];
    uint32 m_nNameField10; // +0x10
};
static_assert(sizeof(ZipDirEntryRaw) == 0x14, "ZipDirEntryRaw size");

struct CZipPackFileRaw
{
    uint8           m_pad00[0xD8];
    IZipDirLookup*  m_pLookupD8;  // +0xD8
    ZipDirEntryRaw* m_pEntriesE0; // +0xE0
};

struct SearchPathVec48
{
    uint8* m_pData;  // +0x00
    uint8  m_pad08[0x10];
    int32  m_nCount; // +0x18
};

#undef VPAD16
#undef VPAD4

extern "C" const char** g_ppMaterialVarNames;
extern "C" uint8 g_MaterialSystemObj[64];
extern "C" uint8 g_ParamTypeCompatTable[10 * 16];
extern "C" uint32 g_nAsyncIoPriority;
extern "C" uint8 g_AsyncIoMutex[64];
extern "C" uint8 g_bAsyncIoDirty;
extern "C" uint8 g_AsyncIoEvent[64];
extern "C" uint8 g_ImeTextStoreObj[64];
extern "C" IImeDocMgr* g_pImeDocMgr;
extern "C" void* g_pImeClientId;
extern "C" void* g_pImeActiveDoc;
extern "C" void* g_pImeActiveStore;
extern "C" void* g_pFileSymTable;
extern "C" const char g_szEmptyFs[1];
extern "C" int32 g_nDisplayWidth;
extern "C" int32 g_nDisplayHeight;
extern "C" DisplayAspectInfo g_DisplayAspectInfo;
extern "C" IInputStackHost* g_pInputStackHost;
extern "C" uint8 g_bInputStackAttached;
extern "C" int32 g_nInputStackContextId;
extern "C" int32 g_nMatInitAdapter;
extern "C" void* g_pMatInitParam5;
extern "C" void* g_pMatInitParam4;
extern "C" int32 g_nAsyncQueueCount;
extern "C" Guid16 g_IID_IUnknown;
extern "C" Guid16 g_IID_ITfEditSession;

extern "C" void Material_EnsureLoaded(void* mat, int32 a, int32 b, int32 c);
extern "C" void Material_EnsureFullLoaded(void* mat);
extern "C" void UtlVec16_Grow(void* vec, int32 count);
extern "C" void CColorCorrectionSystem_UpdateWeights(void* self);
extern "C" void CColorCorrectionSystem_ResetLookupByHandle(void* self, int32 handle);
extern "C" void ImeTextStore_Init(void* store);
extern "C" uint16* MatDict_GetNode(void* dict, uint16 idx);
extern "C" void FileSym_Lock();
extern "C" const char* FileSym_GetString(void* tbl, const uint16* sym);
extern "C" int32 crt_stricmp(const char* a, const char* b);
extern "C" void CInputSystem_PostDeviceEvent(void* self, int32 a, int32 b, int32 c, int32 d, int32 e, int32 f);
extern "C" void CInputSystem_PostGenericEvent(void* self, int32 a, int32 b, int32 c, int32 d, int32 e);
extern "C" void* crt_strchr_or_ctime(int64* pTime);
extern "C" char* crt_strncpy_fs(char* dst, const char* src, size_t n);
extern "C" void FileMonitor_ClearList(void* list);
extern "C" void* FileMonitor_OpenHandle(void* info, const char** pPath);
extern "C" bool UtlBuf_EnsureCapacity(void* buf, uint32 newSize, bool bExact, int32 elemSize, bool bZero);
extern "C" void* crt_memset_fs(void* dst, int val, size_t n);
extern "C" void* crt_memmove_fs(void* dst, const void* src, size_t n);
extern "C" void operator_delete_sized_fs(void* ptr, size_t size);
extern "C" int16 MatParamBlock_FindVarEx(void* block, const char* name, void* a, int32 b, int32 flags, void* d);
extern "C" int16 MatParamBlock_FindVarSimple(void* block, const char* name, int32 a, int32 flags);
extern "C" void MatSystem_FactoryCallback();
extern "C" void MatSystem_InterfaceGetter();
extern "C" bool CMaterialSystem_Connect(void* self, void* factory);
extern "C" int32 CMaterialSystem_Init(void* self);
extern "C" void CInputSystem_ResetKeys(void* self, int32 a, int32 b);
extern "C" void CInputSystem_ClearAnalog(void* self, int32 first, int32 last);
extern "C" void CInputSystem_ResetMouse(void* self, int32 a);
extern "C" int32 crt_ftell(void* f);
extern "C" void UtlBuf64_Grow(void* buf, int64 delta);
extern "C" void* KeyValues_FindKey_fs(void* kv, const char* name, bool bCreate);
extern "C" void Material_ApplyPatchKV(void* mat, void* kv, bool bReplace);
extern "C" void SearchPathVec_EnsureGrow(void* vec, int32 delta);
extern "C" void SearchPathEntry_Construct(void* elem);

extern "C" void (__stdcall *g_pfnEnterCriticalSection_fs)(void* cs);
extern "C" void (__stdcall *g_pfnLeaveCriticalSection_fs)(void* cs);
extern "C" void (__stdcall *g_pfnSetEvent_fs)(void* ev);
extern "C" uint32 (__stdcall *g_pfnGetCurrentDirectoryA)(uint32 len, char* buf);
extern "C" void (__stdcall *g_pfnCloseHandle_fs)(void* h);
extern "C" void (__stdcall *g_pfnDeleteFileA_fs)(const char* path);
extern "C" void (__stdcall *g_pfnReleaseCapture)(void* a);
extern "C" void (__stdcall *g_pfnSetWindowLongPtrA)(void* hwnd, int32 idx, void* val);
extern "C" uint32 (__stdcall *g_pfnSetFilePointer)(void* h, int32 distLo, int32* distHi, uint32 method);
extern "C" uint32 (__stdcall *g_pfnGetLastError)();
extern "C" void (__stdcall *g_pfnAcquireSRWLockExclusive)(void* lock);
extern "C" void (__stdcall *g_pfnReleaseSRWLockExclusive)(void* lock);

// ============================================================================
// Matched Functions
// ============================================================================

// @decomp va=0x1403b66c0 symbol=CMaterialSubRect_vfunc104 status=matched name=CMaterialSubRect::vfunc_104 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* CMaterialSubRect_vfunc104(CMaterialSubRectClass* self, int16 idx)
{
    if (idx < 1000)
        return self->m_pParent->GetVarName340(idx);
    return g_ppMaterialVarNames[self->m_pParams[idx - 1000].m_nNameIdx];
}

// @decomp va=0x1403b6760 symbol=CMaterialSubRect_vfunc106 status=matched name=CMaterialSubRect::vfunc_106 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CMaterialSubRect_vfunc106(CMaterialSubRectClass* self, int16 idx)
{
    if (idx < 1000)
        return self->m_pParent->GetTextureVal350(idx);
    void* tex = *reinterpret_cast<void**>(self->m_pDataBase + self->m_pParams[idx - 1000].m_nOffset);
    if (tex == reinterpret_cast<void*>(-1))
        return reinterpret_cast<IMaterialSystem5B0*>(g_MaterialSystemObj)->GetErrorTexture5B0();
    return tex;
}

// @decomp va=0x1403b6810 symbol=CMaterialSubRect_vfunc108 status=matched name=CMaterialSubRect::vfunc_108 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE float CMaterialSubRect_vfunc108(CMaterialSubRectClass* self, int16 idx)
{
    if (idx < 1000)
        return self->m_pParent->GetFloat360(idx);
    MatParamSlot6* p = &self->m_pParams[idx - 1000];
    uint8* ptr = self->m_pDataBase + p->m_nOffset;
    if (p->m_nType == 0)
        return (float)*reinterpret_cast<int32*>(ptr);
    return *reinterpret_cast<float*>(ptr);
}

// @decomp va=0x1403b6b30 symbol=CMaterialSubRect_vfunc122 status=matched name=CMaterialSubRect::vfunc_122 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_vfunc122(CMaterialSubRectClass* self, int16 idx, const float* v)
{
    if (idx < 1000)
        self->m_pParent->SetVec3_3D8(idx, v[0], v[1], v[2]);
}

// @decomp va=0x1403b6b70 symbol=CMaterialSubRect_vfunc124 status=matched name=CMaterialSubRect::vfunc_124 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_vfunc124(CMaterialSubRectClass* self, int16 idx, const float* v)
{
    if (idx < 1000)
        self->m_pParent->SetVec4_3E8(idx, v[0], v[1], v[2], v[3]);
}

// @decomp va=0x1403b04a0 symbol=CMaterial_vfunc103 status=matched name=CMaterial::vfunc_103 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int16 CMaterial_vfunc103(CMaterialCore* self, int32 type, int16 prevIdx)
{
    uint64 count = self->m_nParamCount50;
    uint64 i = (uint64)(int64)((int32)prevIdx + 1);
    if (i >= count)
        return -1;
    MatParamSlot6* params = self->m_pParams38;
    int64 row = (int64)type * 10;
    for (; i < count; ++i)
    {
        if (g_ParamTypeCompatTable[row + params[i].m_nType] != 0)
            return (int16)i;
    }
    return -1;
}

// @decomp va=0x1403b0420 symbol=CMaterial_vfunc102 status=matched name=CMaterial::vfunc_102 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int16 CMaterial_vfunc102(CMaterialCore* self, int32 type)
{
    if ((self->m_nFlags26 & 0x18) == 0)
        Material_EnsureLoaded(self, 0, 0, 0);
    uint64 count = self->m_nParamCount50;
    for (uint64 i = 0; i < count; ++i)
    {
        if (g_ParamTypeCompatTable[(int64)type * 10 + self->m_pParams38[i].m_nType] != 0)
            return (int16)i;
    }
    return -1;
}

// @decomp va=0x1403b0110 symbol=CMaterial_vfunc81 status=matched name=CMaterial::vfunc_81 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 CMaterial_vfunc81(CMaterialCore* self)
{
    Material_EnsureFullLoaded(self);
    uint8* dataBase = self->m_pState40;
    uint32 total = 0;
    for (uint32 i = 0; i < self->m_nParamCount50; ++i)
    {
        MatParamSlot6* p = &self->m_pParams38[i];
        if (p->m_nType == 8 && p->m_nFlags >= 0)
        {
            IMaterialTexture* tex = *reinterpret_cast<IMaterialTexture**>(dataBase + p->m_nOffset);
            if (reinterpret_cast<uint64>(tex) - 1 <= static_cast<uint64>(-3))
                total += tex->GetApproxMem90();
        }
    }
    return total;
}

// @decomp va=0x1403ade00 symbol=CMaterial_vfunc137 status=matched name=CMaterial::vfunc_137 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_vfunc137(CMaterialCore* self)
{
    Material_EnsureFullLoaded(self);
    uint8* dataBase = self->m_pState40;
    for (uint32 i = 0; i < self->m_nParamCount50; ++i)
    {
        MatParamSlot6* p = &self->m_pParams38[i];
        if (p->m_nType == 8 && p->m_nFlags >= 0)
        {
            IMaterialTexture* tex = *reinterpret_cast<IMaterialTexture**>(dataBase + p->m_nOffset);
            if (reinterpret_cast<uint64>(tex) - 1 <= static_cast<uint64>(-3))
            {
                if (!tex->IsLoadedD0())
                    tex->Preload88(0, 0, 0);
            }
        }
    }
}

// @decomp va=0x14039bc10 symbol=ImeCandidate_Copy status=matched name=sub_14039bc10 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ImeCandidate_Copy(ImeCandidateRaw* dst, const ImeCandidateRaw* src)
{
    int64 diff = reinterpret_cast<uint8*>(dst) - reinterpret_cast<const uint8*>(src);
    const uint16* s = src->m_wszName;
    uint16 ch;
    do
    {
        ch = *s;
        *reinterpret_cast<uint16*>(reinterpret_cast<uint8*>(const_cast<uint16*>(s)) + diff) = ch;
        ++s;
    } while (ch);
    dst->m_nVal80 = src->m_nVal80;
    dst->m_nVal8C = src->m_nVal8C;
    dst->m_nVal84 = src->m_nVal84;
    dst->m_nVal88 = src->m_nVal88;
    dst->m_bFlag90 = src->m_bFlag90;
}

// @decomp va=0x14039e250 symbol=Ime_ActivateDocument status=matched name=sub_14039e250 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Ime_ActivateDocument(void* doc)
{
    ImeTextStore_Init(g_ImeTextStoreObj);
    g_pImeActiveDoc = doc;
    g_pImeActiveStore = g_ImeTextStoreObj;
    IComUnknown* unk;
    g_pImeDocMgr->CreateContext48(doc, g_pImeClientId, reinterpret_cast<void**>(&unk));
    if (unk)
        unk->Release10();
}

// @decomp va=0x140387e40 symbol=CBaseFileSystem_IsOk status=matched name=CBaseFileSystem::vfunc_26 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CBaseFileSystem_IsOk(void* self, FileHandleRaw* fh)
{
    if (!fh)
        return false;
    if (fh->m_nPackIdx18 != -1)
        return true;
    if (fh->m_pStdFile78)
    {
        if (fh->m_nMagic88 != 0x43464861)
            return false;
        if (fh->m_pOwner80->CheckError3B0(fh->m_pStdFile78) == 0)
            return true;
        return false;
    }
    if (!fh->m_pPackFile10)
        return false;
    return fh->m_nMagic88 == 0x43464861;
}

// @decomp va=0x14038f6e0 symbol=CFileSystem_SymLess status=matched name=sub_14038f6e0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CFileSystem_SymLess(const uint16* lhs, const uint16* rhs)
{
    uint16 tmp = *rhs;
    FileSym_Lock();
    const char* strR = FileSym_GetString(g_pFileSymTable, &tmp);
    tmp = *lhs;
    FileSym_Lock();
    const char* strL = FileSym_GetString(g_pFileSymTable, &tmp);
    return crt_stricmp(strL, strR) < 0;
}

// @decomp va=0x1403ba0b0 symbol=CMaterialSystem_GetDisplayAspect status=matched name=CMaterialSystem::vfunc_59 subsys=files_and_rpak
#pragma float_control(precise, on)
extern "C" DECOMP_NOINLINE DisplayAspectInfo* CMaterialSystem_GetDisplayAspect(void* self)
{
    int32 h = g_nDisplayHeight;
    float aspect = (float)g_nDisplayWidth / (float)h;
    g_DisplayAspectInfo.m_flScaleC = 1.0f;
    g_DisplayAspectInfo.m_flScale10 = 1.0f;
    g_DisplayAspectInfo.m_bValid14 = true;
    g_DisplayAspectInfo.m_flAspect4 = aspect;
    g_DisplayAspectInfo.m_flAspect8 = aspect;
    g_DisplayAspectInfo.m_bWidescreen = (aspect >= 1.5999f);
    g_DisplayAspectInfo.m_bHD = (h >= 720);
    return &g_DisplayAspectInfo;
}
#pragma float_control(precise, off)

// @decomp va=0x1403af780 symbol=Material_ApplyKeyValuesPatch status=matched name=sub_1403af780 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Material_ApplyKeyValuesPatch(void* mat, void* kv)
{
    void* pInsert = KeyValues_FindKey_fs(kv, "insert", false);
    void* pReplace = KeyValues_FindKey_fs(kv, "replace", false);
    if (pInsert)
        Material_ApplyPatchKV(mat, pInsert, false);
    if (pReplace)
        Material_ApplyPatchKV(mat, pReplace, true);
}

// ============================================================================
// CMaterial, CMaterialSubRect, CMaterialGlue, IME & InputSystem Operations
// ============================================================================

extern "C" void Material_EnsurePrecached3AB3C0(void* self);
extern "C" bool Material_FindVarEx3AD7E0(void* self, void* a, void* b, void* c);
extern "C" int16 MatParamBlock_FindVarSub3DDAB0(void* block, const char* name, void* a, int32 b, int32 flags, void* out);
extern "C" void* ShaderDynamic_GetImpl(void* shader, int32 zero, void* globA, void* globB, int32 zero5);
extern "C" void CInputSystem_PostButtonEvent(void* self, int32 type, int32 dev, int32 btn, int32 ts, int32 zero);
extern "C" void ImeContext_ReadCandidates(void* self, void* iface);
extern "C" int32 crt_wcsncpy_s(uint16* dst, size_t dstWords, const uint16* src, size_t count);

extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##_a) VPAD4(n##_b) VPAD4(n##_c) VPAD4(n##_d)

class IMatSubRectParentEx
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD16(5)
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual int16 FindVarEx320(const char* name, void* a, int32 b, int32 flags, void* out) = 0; // slot 100 = +0x320
    virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    VPAD4(6c) VPAD4(6d)
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0;
    virtual void SetVar115_398(int16 idx) = 0; // slot 115 = +0x398
    virtual void SetVar116_3A0(int16 idx) = 0; // slot 116 = +0x3A0
    virtual void SetVar117_3A8(int16 idx) = 0; // slot 117 = +0x3A8
    virtual void SetVar118_3B0(int16 idx) = 0; // slot 118 = +0x3B0
    virtual void SetVar119_3B8(int16 idx) = 0; // slot 119 = +0x3B8
    virtual void v120() = 0;
    virtual void SetVar121_3C8(int16 idx) = 0; // slot 121 = +0x3C8
    virtual void v122() = 0;
    virtual void SetVar123_3D8(int16 idx) = 0; // slot 123 = +0x3D8
    virtual void v124() = 0;
    virtual void SetVar125_3E8(int16 idx) = 0; // slot 125 = +0x3E8
    virtual void SetVar126_3F0(int16 idx) = 0; // slot 126 = +0x3F0
};

class IShaderImpl68
{
public:
    VPAD4(0) VPAD4(1) VPAD4(2)
    virtual void v12() = 0;
    virtual void UpdateState68(void* shaderData, void* pKey) = 0; // slot 13 = +0x68
};

class IMatShaderFlags18
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual uint32 GetShaderFlags18() = 0; // slot 3 = +0x18
};

class IMaterialGetShader450
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD16(5) VPAD16(6) VPAD16(7)
    VPAD4(8a) VPAD4(8b)
    virtual void v136() = 0; virtual void v137() = 0;
    virtual IMatShaderFlags18* GetShader450() = 0; // slot 138 = +0x450
};

class IImeCandidateList48
{
public:
    VPAD4(0) VPAD4(1)
    virtual void v8() = 0;
    virtual int32 GetCount48(uint32* outCount) = 0; // slot 9 = +0x48
};

#undef VPAD16
#undef VPAD4

struct CMaterialSubRectExRaw
{
    void*                vtable;      // +0x00
    IMatSubRectParentEx* m_pParent08; // +0x08
    uint8                m_pad10[0x30];
    uint8                m_Params40[0x20]; // +0x40
};

struct CMaterialExtRaw
{
    void*  vtable;           // +0x00
    uint8  m_pad08[0x08];
    void*  m_pShader10;      // +0x10
    uint16 m_nWidth18;       // +0x18
    uint16 m_nHeight1A;      // +0x1A
    uint8  m_pad1C[0x0A];
    uint8  m_nFlags26;       // +0x26
    uint8  m_pad27[0x21];
    void*  m_pShaderData48;  // +0x48
    uint8  m_pad50[0x10];
    void*  m_pState60;       // +0x60
    uint32 m_nStateKey68;    // +0x68
    uint32 m_pad6C;
    uint32 m_nStateFlags70;  // +0x70
    uint8  m_pad74[0x74];
    uint32* m_pVertexFmtE8;  // +0xE8
    uint8  m_padF0[0x34];
    uint16 m_uShaderMask124; // +0x124
};

struct MaterialBindOutRaw
{
    void*  m_pShaderData00; // +0x00
    void*  m_pVertexFmt08;  // +0x08
    void*  m_pShader10;     // +0x10
    void*  m_pStateKey18;   // +0x18
    uint32 m_nStateFlags20; // +0x20
};

struct CMaterialGlueRaw
{
    uint8 m_pad00[0x88];
    uint8 m_nFlags88; // +0x88
    uint8 m_pad89[0x77];
};
static_assert(sizeof(CMaterialGlueRaw) == 0x100, "CMaterialGlueRaw size");

struct ImeCandBufEntry8B8
{
    uint32 m_nCount00;      // +0x00
    uint32 m_nPageStart04;  // +0x04
    uint64 m_uZero08;       // +0x08
    uint64 m_uZero10;       // +0x10
    struct Item8 { uint32 m_nOffset; uint32 m_nLen; } m_aItems18[20]; // +0x18..+0xB8
    uint16 m_wszPoolB8[0x400]; // +0xB8..+0x8B8
};
static_assert(sizeof(ImeCandBufEntry8B8) == 0x8B8, "ImeCandBufEntry8B8 size");

struct ImeTextStoreFullRaw
{
    uint8              m_pad00[0x2C8];
    ImeCandBufEntry8B8 m_aPages2C8[2]; // +0x2C8..+0x1438
    uint8              m_pad1438[0x304];
    uint32             m_aEvents173C[32]; // +0x173C
    uint8              m_pad17BC[0x28];
    uint16             m_uLangId17E4;  // +0x17E4
    uint8              m_pad17E6[3];
    uint8              m_nActivePage17E9; // +0x17E9
    uint8              m_pad17EA[2];
    uint8              m_nEventCount17EC; // +0x17EC
};

struct InputSysButtonRaw
{
    uint8  m_pad00[0x1A];
    uint8  m_nActiveSet1A; // +0x1A
    uint8  m_pad1B[5];
    uint32 m_aStateBits20[2][36]; // +0x20, stride 0x90 (36*4)
    uint8  m_csLock140[0x28]; // +0x140
};

struct InputSysQuery13Raw
{
    uint8  m_pad00[0xB0];
    uint32 m_aKeyBitsB0[32]; // +0xB0
};

extern "C" uint32 g_nGlobalShaderMask;
extern "C" uint8 g_ShaderGlobA[64];
extern "C" uint8 g_ShaderGlobB[64];
extern "C" CMaterialGlueRaw g_aMaterialGluePool[1];

// @decomp va=0x1403abd00 symbol=CMaterial_GetStatePtr status=matched name=CMaterial::vfunc_145 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void** CMaterial_GetStatePtr(CMaterialExtRaw* self)
{
    Material_EnsurePrecached3AB3C0(self);
    return &self->m_pState60;
}

// @decomp va=0x1403ad1b0 symbol=CMaterial_GetStateVal status=matched name=CMaterial::vfunc_30 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CMaterial_GetStateVal(CMaterialExtRaw* self)
{
    Material_EnsurePrecached3AB3C0(self);
    return self->m_pState60;
}

// @decomp va=0x1403adf50 symbol=CMaterial_GetMappingWidth status=matched name=CMaterial::vfunc_5 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint16 CMaterial_GetMappingWidth(CMaterialExtRaw* self)
{
    Material_EnsurePrecached3AB3C0(self);
    return self->m_nWidth18;
}

// @decomp va=0x1403adf70 symbol=CMaterial_GetMappingHeight status=matched name=CMaterial::vfunc_6 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint16 CMaterial_GetMappingHeight(CMaterialExtRaw* self)
{
    Material_EnsurePrecached3AB3C0(self);
    return self->m_nHeight1A;
}

// @decomp va=0x1403b6a00 symbol=CMaterialSubRect_vfunc115 status=matched name=CMaterialSubRect::vfunc_115 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_vfunc115(CMaterialSubRectExRaw* self, int16 idx)
{
    if (idx < 1000)
        self->m_pParent08->SetVar115_398(idx);
}

// @decomp va=0x1403b6a20 symbol=CMaterialSubRect_vfunc116 status=matched name=CMaterialSubRect::vfunc_116 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_vfunc116(CMaterialSubRectExRaw* self, int16 idx)
{
    if (idx < 1000)
        self->m_pParent08->SetVar116_3A0(idx);
}

// @decomp va=0x1403b6a40 symbol=CMaterialSubRect_vfunc117 status=matched name=CMaterialSubRect::vfunc_117 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_vfunc117(CMaterialSubRectExRaw* self, int16 idx)
{
    if (idx < 1000)
        self->m_pParent08->SetVar117_3A8(idx);
}

// @decomp va=0x1403b6a60 symbol=CMaterialSubRect_vfunc118 status=matched name=CMaterialSubRect::vfunc_118 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_vfunc118(CMaterialSubRectExRaw* self, int16 idx)
{
    if (idx < 1000)
        self->m_pParent08->SetVar118_3B0(idx);
}

// @decomp va=0x1403b6a80 symbol=CMaterialSubRect_vfunc119 status=matched name=CMaterialSubRect::vfunc_119 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_vfunc119(CMaterialSubRectExRaw* self, int16 idx)
{
    if (idx < 1000)
        self->m_pParent08->SetVar119_3B8(idx);
}

// @decomp va=0x1403b6aa0 symbol=CMaterialSubRect_vfunc121 status=matched name=CMaterialSubRect::vfunc_121 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_vfunc121(CMaterialSubRectExRaw* self, int16 idx)
{
    if (idx < 1000)
        self->m_pParent08->SetVar121_3C8(idx);
}

// @decomp va=0x1403b6ac0 symbol=CMaterialSubRect_vfunc123 status=matched name=CMaterialSubRect::vfunc_123 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_vfunc123(CMaterialSubRectExRaw* self, int16 idx)
{
    if (idx < 1000)
        self->m_pParent08->SetVar123_3D8(idx);
}

// @decomp va=0x1403b6ae0 symbol=CMaterialSubRect_vfunc125 status=matched name=CMaterialSubRect::vfunc_125 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_vfunc125(CMaterialSubRectExRaw* self, int16 idx)
{
    if (idx < 1000)
        self->m_pParent08->SetVar125_3E8(idx);
}

// @decomp va=0x1403b6bc0 symbol=CMaterialSubRect_vfunc126 status=matched name=CMaterialSubRect::vfunc_126 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterialSubRect_vfunc126(CMaterialSubRectExRaw* self, int16 idx)
{
    if (idx < 1000)
        self->m_pParent08->SetVar126_3F0(idx);
}

// @decomp va=0x1403a0140 symbol=CInputSystem_IsButtonDown status=matched name=CInputSystem::vfunc_13 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CInputSystem_IsButtonDown(const InputSysQuery13Raw* self, int32 code)
{
    return (self->m_aKeyBitsB0[code >> 5] & (1u << (code & 31))) != 0;
}

// @decomp va=0x1403b00f0 symbol=CMaterial_GetVertexFormat status=matched name=CMaterial::vfunc_80 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 CMaterial_GetVertexFormat(CMaterialExtRaw* self)
{
    Material_EnsurePrecached3AB3C0(self);
    return *self->m_pVertexFmtE8;
}

// @decomp va=0x1403ab480 symbol=CMaterial_vfunc136 status=matched name=CMaterial::vfunc_136 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CMaterial_vfunc136(CMaterialExtRaw* self, void* unused, void* a, void* b, void* c)
{
    if (self->m_nFlags26 & 0x18)
        return true;
    return Material_FindVarEx3AD7E0(self, a, b, c);
}
