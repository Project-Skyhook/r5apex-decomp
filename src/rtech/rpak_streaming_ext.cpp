#include "tier0/platform.h"

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* lock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* lock);


#include <cstring>
#include <intrin.h>

#pragma function(memset)
#pragma function(memcpy)
#pragma intrinsic(strcmp)

// ============================================================================
// RPak Streaming, RBTree Rotations, Material, IME, Input & FileSystem Helpers
// ============================================================================

extern "C" __declspec(dllimport) int32 __stdcall MultiByteToWideChar(uint32 cp, uint32 flags, const char* src, int32 cb, uint16* dst, int32 cch);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) int32 __stdcall CloseHandle(void* h);
extern "C" __declspec(dllimport) uint32 __stdcall WaitForSingleObject(void* h, uint32 ms);
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSectionAndSpinCount(void* cs, uint32 spin);
extern "C" __declspec(dllimport) int32 __stdcall GetCursorPos(void* pt);
extern "C" __declspec(dllimport) int32 __stdcall ScreenToClient(void* hwnd, void* pt);
extern "C" __declspec(dllimport) void __stdcall WakeAllConditionVariable(void* cv);

class ID3DContextUpload
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0;
    virtual void Map(void* res, uint32 subres, uint32 mapType, uint32 flags, void* outMapped) = 0; // +0x70
    virtual void Unmap(void* res, uint32 subres) = 0;                                             // +0x78
};

struct MatBufObj
{
    uint8 m_pad00[0x108];
    void* m_pResource; // +0x108
};

struct MaterialGlueAssetFlags
{
    uint8  m_pad00[0x10];
    uint64 m_nFlags; // +0x10
};

struct MaterialGlueCheckObj
{
    uint8                   m_pad00[0x58];
    MaterialGlueAssetFlags* m_pAsset; // +0x58
    uint8                   m_pad60[0x28];
    uint32                  m_nFlags88; // +0x88
};

class ILocalizeListener
{
public:
    virtual void OnChange() = 0; // +0x00
};

struct LocalizeListenerObj
{
    uint8               m_pad00[0x120];
    ILocalizeListener** m_ppListeners; // +0x120
    uint8               m_pad128[0x10];
    int32               m_nCount;      // +0x138
    uint8               m_pad13C[0x60];
    uint8               m_bDefer;      // +0x19C
    uint8               m_bPending;    // +0x19D
};

struct Guid16Rpak { uint64 lo; uint64 hi; };

class IComAddRefRpak
{
public:
    virtual void v0() = 0;
    virtual uint32 AddRef() = 0; // +0x08
};

// CUtlRBTree link helpers
struct RBLinks16 { uint16 m_Left; uint16 m_Right; uint16 m_Parent; uint16 m_Tag; };
struct RBNode24  { uint16 m_Left; uint16 m_Right; uint16 m_Parent; uint16 m_Tag; uint8 m_data[16]; };
static_assert(sizeof(RBNode24) == 24, "RBNode24");

struct RBTree16_24
{
    void*     m_LessFunc; // +0x00
    RBNode24* m_Elements; // +0x08
    uint8     m_pad10[0x10];
    uint16    m_Root;     // +0x20
};

struct RBLinks64 { int64 m_Left; int64 m_Right; int64 m_Parent; int64 m_Tag; };
struct RBNode48  { int64 m_Left; int64 m_Right; int64 m_Parent; int64 m_Tag; uint8 m_data[16]; };
static_assert(sizeof(RBNode48) == 48, "RBNode48");

struct RBTree64_48
{
    void*     m_LessFunc; // +0x00
    RBNode48* m_Elements; // +0x08
    uint8     m_pad10[0x10];
    int64     m_Root;     // +0x20
};

struct MatViewBlock
{
    uint32 a, b, c, d;
    uint32 e, f, g, h;
    uint32 i, j, k;
    uint32 l, m, n;
    uint8  m_bFlag; // +0x38
};

struct Vec4f16 { float x, y, z, w; };

struct AsyncFileSlot
{
    uint32 m_nPad00;
    int32  m_nRefCount; // +0x04
    void*  m_hFile;     // +0x08
};
static_assert(sizeof(AsyncFileSlot) == 16, "AsyncFileSlot");

class ICursorTransform
{
public:
    virtual void v0() = 0;
    virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0;
    virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0;
    virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0;
    virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
    virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0;
    virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0;
    virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0;
    virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0; virtual void v40() = 0;
    virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0;
    virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0; virtual void v48() = 0;
    virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0;
    virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0; virtual void v56() = 0;
    virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0; virtual void v60() = 0;
    virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0; virtual void v64() = 0;
    virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0; virtual void v68() = 0;
    virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0; virtual void v72() = 0;
    virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0; virtual void v76() = 0;
    virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0; virtual void v80() = 0;
    virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0; virtual void v84() = 0;
    virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0; virtual void v88() = 0;
    virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0; virtual void v92() = 0;
    virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0; virtual void v96() = 0;
    virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0; virtual void v100() = 0;
    virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0; virtual void v104() = 0;
    virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0; virtual void v108() = 0;
    virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0; virtual void v112() = 0;
    virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0; virtual void v116() = 0;
    virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0; virtual void v120() = 0;
    virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0; virtual void v124() = 0;
    virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0; virtual void v128() = 0;
    virtual void v129() = 0; virtual void v130() = 0; virtual void v131() = 0; virtual void v132() = 0;
    virtual void v133() = 0; virtual void v134() = 0; virtual void v135() = 0; virtual void v136() = 0;
    virtual void v137() = 0; virtual void v138() = 0; virtual void v139() = 0; virtual void v140() = 0;
    virtual void v141() = 0; virtual void v142() = 0; virtual void v143() = 0; virtual void v144() = 0;
    virtual void v145() = 0; virtual void v146() = 0;
    virtual void TransformCursor498(int32* x, int32* y) = 0; // +0x498
};

// ============================================================================
// External Globals & Functions
// ============================================================================

extern "C" ID3DContextUpload* g_pD3DContext;
extern "C" int32 Localize_FindIndex(void* self, const char* token);
extern "C" void Localize_FormatIndexed(void* self, uint16* dst, int32 maxBytes, int32 idx, void* args);
extern "C" void CInputSystem_WndProcImpl(void* self, void* hWnd, uint32 msg, uint64 wParam, int64 lParam);

extern "C" RBLinks16* FsTree24_Links(RBTree16_24* tree, uint16 i);
extern "C" RBLinks64* FsTree64_Links(RBTree64_48* tree, int64 i);
extern "C" RBLinks16* MatTree24_Links(RBTree16_24* tree, uint16 i);

extern "C" Guid16Rpak g_IID_TS0, g_IID_TS1, g_IID_TS2, g_IID_TS3, g_IID_TS4, g_IID_TS5, g_IID_TS6, g_IID_TS7;

extern "C" int32 g_nMatSysThreadMode;
extern "C" void MatSysCb_Stub();
extern "C" void MatSysCb_0(), MatSysCb_1(), MatSysCb_2(), MatSysCb_3(), MatSysCb_4(), MatSysCb_5(), MatSysCb_6(), MatSysCb_7();
extern "C" void MatSysCb_8(), MatSysCb_9(), MatSysCb_10(), MatSysCb_11(), MatSysCb_12(), MatSysCb_13(), MatSysCb_14(), MatSysCb_15(), MatSysCb_16();
extern "C" __m128 g_MatSysInitVecA;
extern "C" __m128 g_MatSysInitVecB;

extern "C" void* g_CPackFile_vftable0;
extern "C" void* g_CPackFile_vftable1;
extern "C" void CPackFile_InitSubObj(void* sub);
extern "C" void FsTree_DefaultLess();

extern "C" void* g_pFrameConstBuf;
extern "C" void* g_pViewConstBuf;
extern "C" float g_flMatFrameTime;
extern "C" float g_flMatGamma;
extern "C" struct { uint8 pad[0x68]; uint32 val; }* g_pMatCvar68;
extern "C" uint8 g_bMatFlagByte;
extern "C" __m128* g_pMatColorMatrix;
extern "C" uint32 g_nMatExtraParam;
extern "C" __m128 g_MatViewMatrixDefault[2];
extern "C" __m128* g_pMatViewMatrixAlt;

extern "C" AsyncFileSlot g_AsyncFileSlots[1024];
extern "C" uint8 g_AsyncFileCS[40];
extern "C" uint8 g_AsyncFilePool[64];
extern "C" void AsyncFilePool_FreeIndex(void* pool, uint32 idx);

extern "C" ICursorTransform* g_pCursorTransformObj;
extern "C" uint8 g_FsAsyncCS[40];
extern "C" int32 g_nFsAsyncPending;
extern "C" uint8 g_FsAsyncCondVar[8];

// ============================================================================
// Verified Existing Matches (539 B)
// ============================================================================

// @decomp va=0x1403b4710 symbol=MatBuf_UploadD3D status=cleaned name=MatBuf_UploadD3D subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatBuf_UploadD3D(MatBufObj* self, const void* src, size_t size)
{
    {
        struct MappedRes { void* pData; uint32 rowPitch; uint32 depthPitch; } mapped;
        g_pD3DContext->Map(self->m_pResource, 0, 4, 0, &mapped);
        memcpy(mapped.pData, src, size);
    }
    g_pD3DContext->Unmap(self->m_pResource, 0);
}

// @decomp va=0x1403a6540 symbol=CLocalize_ConstructString status=cleaned name=CLocalize::vfunc_18 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CLocalize_ConstructString(
    void* self, uint16* dst, int32 maxBytes, const char* token, void* args)
{
    int32 idx = Localize_FindIndex(self, token);
    if (idx != -1)
    {
        Localize_FormatIndexed(self, dst, maxBytes, idx, args);
        return;
    }
    uint64 maxChars = (uint64)(int64)maxBytes >> 1;
    MultiByteToWideChar(65001, 0, token, -1, dst, (int32)maxChars);
    dst[maxChars - 1] = 0;
}

// @decomp va=0x1403b4390 symbol=CMaterialGlue_CheckFlag status=cleaned name=CMaterialGlue::vfunc_43 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CMaterialGlue_CheckFlag(MaterialGlueCheckObj* self, int32 flagType)
{
    switch (flagType)
    {
    case 0: return (self->m_nFlags88 >> 29) & 1;
    case 1: return true;
    case 2: return false;
    case 3: return ((uint8)self->m_pAsset->m_nFlags >> 4) & 1;
    case 4: return (self->m_pAsset->m_nFlags & 0xF00000000ULL) != 0;
    case 5: return false;
    case 6: return (self->m_nFlags88 >> 10) & 1;
    default: return false;
    }
}

// @decomp va=0x1403a3fe0 symbol=CLocalize_NotifyListeners status=cleaned name=CLocalize_NotifyListeners subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CLocalize_NotifyListeners(LocalizeListenerObj* self)
{
    if (self->m_bDefer)
    {
        self->m_bPending = 1;
        return;
    }
    int64 count = self->m_nCount;
    if (count > 0)
    {
        int64 i = 0;
        do
        {
            self->m_ppListeners[i]->OnChange();
            ++i;
        } while (i < count);
    }
}

// ============================================================================
// CUtlRBTree RotateLeft / RotateRight / NextInorder Template Tests
// ============================================================================

// ============================================================================
// Large Straight-Line files_and_rpak Functions
// ============================================================================

// @decomp va=0x14039e040 symbol=ImeTextStore_SwapBuffer status=cleaned name=ImeTextStore::vfunc_18 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ImeTextStore_SwapBuffer(uint8* self)
{
    uint8 oldIdx = self[0x17E9];
    uint8 newIdx = (self[0x17E9] ^= 1);
    uint8* src = self + 0x2C8 + (uint64)oldIdx * 0x8B8;
    uint8* dst = self + 0x2C8 + (uint64)newIdx * 0x8B8;
    uint32 count = *reinterpret_cast<uint32*>(src + 0x00);
    *reinterpret_cast<uint32*>(dst + 0x00) = count;
    *reinterpret_cast<uint32*>(dst + 0x04) = *reinterpret_cast<uint32*>(src + 0x04);
    *reinterpret_cast<uint32*>(dst + 0x0C) = *reinterpret_cast<uint32*>(src + 0x0C);
    *reinterpret_cast<uint32*>(dst + 0x08) = *reinterpret_cast<uint32*>(src + 0x08);
    *reinterpret_cast<uint32*>(dst + 0x10) = *reinterpret_cast<uint32*>(src + 0x10);
    *reinterpret_cast<uint32*>(dst + 0x14) = *reinterpret_cast<uint32*>(src + 0x14);
    memcpy(dst + 0x18, src + 0x18, (uint64)count * 8);
    memcpy(dst + 0xB8, src + 0xB8, (uint64)(*reinterpret_cast<uint32*>(dst + 0x14)) * 2);
    self[0x17EB] = 1;
}


// ============================================================================
// Batch B — High-Yield Input, IME, Material & FileSystem Chains (subsys=files_and_rpak)
// ============================================================================

struct RawInputDev16
{
    uint16 usUsagePage;
    uint16 usUsage;
    uint32 dwFlags;
    void*  hwndTarget;
};
static_assert(sizeof(RawInputDev16) == 16, "RawInputDev16");

struct InputTraceSlot
{
    uint64 m_pad00;
    uint8* m_pBuf;   // +0x08
    uint32 m_nOff;   // +0x10
};

struct MatCullDesc60
{
    uint8 m_Data[0x3C];
};
static_assert(sizeof(MatCullDesc60) == 0x3C, "MatCullDesc60");

class IMatCullMgr
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual MatCullDesc60* GetCullState180() = 0;              // +0x180
    virtual void SetCullState188(MatCullDesc60* desc) = 0;     // +0x188
};

class IFileSysSeekVtbl
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0;
    virtual void Seek378(void* fp, int64 pos, int32 seekType) = 0;  // +0x378
    virtual int64 Tell380(void* fp) = 0;                            // +0x380
    virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0; virtual void v116() = 0;
    virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0; virtual void v120() = 0;
    virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0; virtual void v124() = 0;
    virtual void v125() = 0;
    virtual int32 GetOptimalIO3F0(void* fp) = 0;                    // +0x3F0
};

struct FsStdioFileObj
{
    uint8  m_pad00[0x10];
    uint8* m_pPack;        // +0x10
    int32  m_nVpkIdx;      // +0x18
    uint32 m_pad1C;
    uint64 m_pad20;
    int64  m_nVpkSize;     // +0x28
    int64  m_nVpkPos;      // +0x30
    uint8  m_pad38[0x30];
    int64  m_nFileSize;    // +0x68
    uint64 m_pad70;
    void*  m_pFp;          // +0x78
    IFileSysSeekVtbl* m_pFs; // +0x80
};

class IInputRawAccumHost
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void PollC8() = 0; // +0xC8
};

class IInputRawSubCtx
{
public:
    virtual void v0() = 0;
    virtual void Release8() = 0; // +0x08
    virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0; virtual void v9() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0;
    virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0;
    virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0; virtual void v21() = 0;
    virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0; virtual void v25() = 0;
    virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
    virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0;
    virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0;
    virtual void v38() = 0; virtual void v39() = 0; virtual void v40() = 0; virtual void v41() = 0;
    virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0; virtual void v45() = 0;
    virtual void v46() = 0; virtual void v47() = 0; virtual void v48() = 0; virtual void v49() = 0;
    virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0;
    virtual void v54() = 0; virtual void v55() = 0; virtual void v56() = 0; virtual void v57() = 0;
    virtual void v58() = 0; virtual void v59() = 0; virtual void v60() = 0; virtual void v61() = 0;
    virtual void v62() = 0; virtual void v63() = 0; virtual void v64() = 0; virtual void v65() = 0;
    virtual void v66() = 0; virtual void v67() = 0; virtual void v68() = 0; virtual void v69() = 0;
    virtual void v70() = 0; virtual void v71() = 0; virtual void v72() = 0; virtual void v73() = 0;
    virtual void v74() = 0; virtual void v75() = 0; virtual void v76() = 0; virtual void v77() = 0;
    virtual void v78() = 0; virtual void v79() = 0; virtual void v80() = 0; virtual void v81() = 0;
    virtual void v82() = 0; virtual void v83() = 0; virtual void v84() = 0; virtual void v85() = 0;
    virtual void v86() = 0; virtual void v87() = 0; virtual void v88() = 0; virtual void v89() = 0;
    virtual void v90() = 0; virtual void v91() = 0; virtual void v92() = 0; virtual void v93() = 0;
    virtual void v94() = 0; virtual void v95() = 0; virtual void v96() = 0; virtual void v97() = 0;
    virtual void v98() = 0; virtual void v99() = 0; virtual void v100() = 0; virtual void v101() = 0;
    virtual void v102() = 0; virtual void v103() = 0; virtual void v104() = 0; virtual void v105() = 0;
    virtual void v106() = 0; virtual void v107() = 0; virtual void v108() = 0; virtual void v109() = 0;
    virtual void v110() = 0; virtual void v111() = 0; virtual void v112() = 0; virtual void v113() = 0;
    virtual void v114() = 0; virtual void v115() = 0; virtual void v116() = 0; virtual void v117() = 0;
    virtual void v118() = 0; virtual void v119() = 0; virtual void v120() = 0; virtual void v121() = 0;
    virtual void v122() = 0; virtual void v123() = 0; virtual void v124() = 0; virtual void v125() = 0;
    virtual void v126() = 0; virtual void v127() = 0; virtual void v128() = 0; virtual void v129() = 0;
    virtual void v130() = 0; virtual void v131() = 0; virtual void v132() = 0; virtual void v133() = 0;
    virtual void v134() = 0; virtual void v135() = 0; virtual void v136() = 0; virtual void v137() = 0;
    virtual void v138() = 0;
    virtual void SetAccum450(double v) = 0; // +0x450
};

class IInputRawSubMgr
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v89() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v82() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0;
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0;
    virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0;
    virtual void v124() = 0; virtual void v125() = 0;
    virtual IInputRawSubCtx* GetSubCtx3F0() = 0; // +0x3F0
};

class IImeComUnk
{
public:
    virtual int32 QueryInterface(const Guid16Rpak* riid, void** ppv) = 0; // +0x00
    virtual uint32 AddRef() = 0;                                          // +0x08
    virtual uint32 Release() = 0;                                         // +0x10
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual int32 GetObj30(uint32 idx, IImeComUnk** outObj) = 0;          // +0x30
};

class IFileReadOp114
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void* GetHandle20() = 0;                                             // +0x20
    virtual void v5() = 0;
    virtual int64 DoRead30(void* dst, int64 a, int64 b) = 0;                     // +0x30
};

extern "C" __declspec(dllimport) int64 __stdcall GetWindowLongPtrA(void* hwnd, int32 nIndex);
extern "C" __declspec(dllimport) int64 __stdcall SetWindowLongPtrA(void* hwnd, int32 nIndex, int64 dwNewLong);
extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleA(const char* name);
extern "C" __declspec(dllimport) int32 __stdcall RegisterRawInputDevices(const RawInputDev16* devs, uint32 nDevs, uint32 cbSize);
extern "C" __declspec(dllimport) int32 __stdcall ClientToScreen(void* hwnd, void* pt);
extern "C" __declspec(dllimport) int32 __stdcall SetCursorPos(int32 x, int32 y);

extern "C" InputTraceSlot* (__fastcall* g_pfnTraceBegin)(void* tag, int32 sz, int32 align);
extern "C" void (__fastcall* g_pfnTraceEnd)(int32 sz);
extern "C" uint8 g_InputAttachTag;
extern "C" void* g_InputAttachMarker;
extern "C" void __fastcall InputSystem_WndProcThunkFn();
extern "C" void* g_hInputRawTarget;
extern "C" void __fastcall CInputSystem_ResetInputState(uint8* self, bool bFull);
extern "C" struct { uint8 pad[0x6C]; int32 m_nInt; }* g_pMatCullCvar;
extern "C" void __fastcall MatSys_FlushRenderCmds();
extern "C" IMatCullMgr* g_pMatCullMgr;
extern "C" void __fastcall CInputSystem_PostEvent(uint8* self, int32 a, int32 b, int32 c, int32 d, int32 e, int32 f);
extern "C" IInputRawAccumHost* g_pInputRawHost;
extern "C" struct { uint8 pad[0x6C]; int32 m_nInt; }* g_pInputRawCvar;
extern "C" IInputRawSubMgr* g_pInputRawSubMgr;
extern "C" Guid16Rpak g_IID_ImeSrc, g_IID_ImeKeyDown, g_IID_ImeTestKey;
extern "C" void __fastcall ImeTextStore_HandleKeyDown(uint8* self, IImeComUnk* obj);
extern "C" void __fastcall ImeTextStore_HandleTestKey(uint8* self, IImeComUnk* obj);
extern "C" const char* g_pszJoyButtonNames[32];
extern "C" const char* g_pszJoyPovNames[4];
extern "C" const char* g_pszJoyAxisNames[12];
extern "C" const char* g_pszBaseKeyNames[256];
extern "C" void __fastcall CFileSystem_Stdio_TrackIO(void* self, void* handle, int64 bytes, IFileReadOp114* op, bool bStart);
extern "C" uint8 g_MatEndFrameTag;
extern "C" void __fastcall MatEndFrame_CmdA();
extern "C" void __fastcall MatEndFrame_CmdB();

// @decomp va=0x1403ba590 symbol=MatSys_UpdateCullState status=cleaned name=MatSys_UpdateCullState subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MatSys_UpdateCullState()
{
    MatCullDesc60 desc;
    if (g_pMatCullCvar->m_nInt != 0)
    {
        MatSys_FlushRenderCmds();
        desc = *g_pMatCullMgr->GetCullState180();
        desc.m_Data[0x18] = 0x0C;
        if (desc.m_Data[0x17] == 1)
        {
            desc.m_Data[0x16] = 2;
            desc.m_Data[0x17] = 2;
        }
    }
    else
    {
        desc = *g_pMatCullMgr->GetCullState180();
        desc.m_Data[0x14] &= 0xF7;
    }
    g_pMatCullMgr->SetCullState188(&desc);
}

// @decomp va=0x14039f250 symbol=CInputSystem_ButtonCodeToString status=cleaned name=CInputSystem::vfunc_25 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* CInputSystem_ButtonCodeToString(void* self, int32 code)
{
    (void)self;
    if (code >= 0x73 && code <= 0xF2)
        return g_pszJoyButtonNames[(code - 0x73) % 32];
    if (code >= 0xF3 && code <= 0x102)
        return g_pszJoyPovNames[(code - 0xF3) % 4];
    if (code >= 0x103 && code <= 0x132)
        return g_pszJoyAxisNames[(code - 0x103) % 12];
    return g_pszBaseKeyNames[code];
}


// ============================================================================
// Batch F — Zero-Saved-Reg FileSystem, Material, IME & ColorCorr Ops (subsys=files_and_rpak)
// ============================================================================

struct BatchF_SubVar6
{
    uint16 m_nName;
    uint16 m_nOff;
    uint8  m_nType;
    uint8  m_pad05;
};
static_assert(sizeof(BatchF_SubVar6) == 6, "BatchF_SubVar6");

class IBatchF_MatSubFwd
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0;
    virtual int32 GetInt358(int16 idx) = 0;                     // +0x358
    virtual void v108() = 0; virtual void v109() = 0;
    virtual void GetVec2_370(int16 idx, uint32* out) = 0;       // +0x370
    virtual void GetVec3_378(int16 idx, uint32* out) = 0;       // +0x378
    virtual void GetVec4_380(int16 idx, uint32* out) = 0;       // +0x380
    virtual const char* GetStr388(int16 idx) = 0;               // +0x388
    virtual const char* GetName390(int16 idx) = 0;              // +0x390
};

class IBatchF_Fs368
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0;
    virtual void Flush368(void* fp) = 0; // +0x368
};

class IBatchF_MatSys80
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void SetFlag80(bool bVal) = 0; // +0x80
};

class IBatchF_MatMgr5C0
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0;
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0;
    virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0; virtual void v121() = 0; virtual void v122() = 0; virtual void v123() = 0;
    virtual void v124() = 0; virtual void v125() = 0; virtual void v126() = 0; virtual void v127() = 0;
    virtual void v128() = 0; virtual void v129() = 0; virtual void v130() = 0; virtual void v131() = 0;
    virtual void v132() = 0; virtual void v133() = 0; virtual void v134() = 0; virtual void v135() = 0;
    virtual void v136() = 0; virtual void v137() = 0; virtual void v138() = 0; virtual void v139() = 0;
    virtual void v140() = 0; virtual void v141() = 0; virtual void v142() = 0; virtual void v143() = 0;
    virtual void v144() = 0; virtual void v145() = 0; virtual void v146() = 0; virtual void v147() = 0;
    virtual void v148() = 0; virtual void v149() = 0; virtual void v150() = 0; virtual void v151() = 0;
    virtual void v152() = 0; virtual void v153() = 0; virtual void v154() = 0; virtual void v155() = 0;
    virtual void v156() = 0; virtual void v157() = 0; virtual void v158() = 0; virtual void v159() = 0;
    virtual void v160() = 0; virtual void v161() = 0; virtual void v162() = 0; virtual void v163() = 0;
    virtual void v164() = 0; virtual void v165() = 0; virtual void v166() = 0; virtual void v167() = 0;
    virtual void v168() = 0; virtual void v169() = 0; virtual void v170() = 0; virtual void v171() = 0;
    virtual void v172() = 0; virtual void v173() = 0; virtual void v174() = 0; virtual void v175() = 0;
    virtual void v176() = 0; virtual void v177() = 0; virtual void v178() = 0; virtual void v179() = 0;
    virtual void v180() = 0; virtual void v181() = 0; virtual void v182() = 0; virtual void v183() = 0;
    virtual void ReleaseMat5C0(void* mat) = 0; // +0x5C0
};

extern "C" __declspec(dllimport) int32 __stdcall GetFileAttributesExA(const char* name, int32 lvl, void* info);
extern "C" __declspec(dllimport) int32 __stdcall _stat64i32(const char* path, void* buf);

extern "C" const char* __fastcall BatchF_SubVarStrFallback(void* a, int16 b);
extern "C" const char* __fastcall BatchF_SubVarGetName(void* sub, int32 idx, int32 zero);
extern "C" int32 g_BatchF_CCIds[32];
extern "C" uint8 g_BatchF_CCItems[32 * 0x2C];
extern "C" IBatchF_MatSys80* g_pBatchF_MatSys80;
extern "C" int32 __fastcall BatchF_Stat64(const char* path, void* buf);
extern "C" void* __fastcall BatchF_AllocObj(int32 a, int32 b, int32 c);
extern "C" uint8 g_BatchF_MatMgrRaw[16];
extern "C" __m128 g_BatchF_ImeGuid;
extern "C" int32 (__fastcall* g_BatchF_EditSessTable[16])(void* self);
extern "C" void* g_pBatchF_ImeHandle;
extern "C" struct { uint8 pad[0x6C]; int32 val; }* g_pBatchF_ImeCvar;
extern "C" uint8 g_BatchF_MatGluePool[0x10000];
extern "C" void __fastcall BatchF_ZipAddFile(void* sub, void* a, void* b, int32 c, uint8 d);
extern "C" void __fastcall BatchF_Fs36Impl(void* self, void* a, void* b, void* c);
extern "C" void __fastcall BatchF_ImeAddRef(uint8* self);
extern "C" void __fastcall BatchF_ImeRelease(uint8* self);
extern "C" void __fastcall BatchF_ImeQI(uint8* self, void* riid, void** ppv);
extern "C" int32 __fastcall BatchF_WndProcDirect(void* a, void* hwnd, uint32 msg, uint64 wp, int64 lp);

// @decomp va=0x1403925b0 symbol=CZip_AddFileToZip status=cleaned name=CZip::vfunc_9 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CZip_AddFileToZip(uint8* self, void* a, void* b, int32 c, uint8 d)
{
    BatchF_ZipAddFile(self + 8, a, b, c, d);
}

// @decomp va=0x14039ca10 symbol=ImeTextStore_HasLockFlags status=cleaned name=ImeTextStore::vfunc_6 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool ImeTextStore_HasLockFlags(const uint8* self)
{
    uint16 v = *reinterpret_cast<const uint16*>(self + 0x17E4);
    return (static_cast<uint16>(v - 0x0404u) & 0xFBFFu) == 0;
}

// @decomp va=0x14039d200 symbol=ImeTextStore_SetActiveContext status=cleaned name=ImeTextStore::vfunc_4 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 ImeTextStore_SetActiveContext(uint8* self, void* ctx)
{
    if (ctx != *reinterpret_cast<void**>(self + 0x50))
        *reinterpret_cast<void**>(self + 0x50) = ctx;
    return 0;
}

// @decomp va=0x14039ef90 symbol=CInputSystem_WndProcThunk status=cleaned name=CInputSystem_WndProcThunk subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 CInputSystem_WndProcThunk(void* hWnd, uint32 msg, uint64 wParam, int64 lParam)
{
    return BatchF_WndProcDirect(hWnd, hWnd, msg, wParam, lParam);
}

// @decomp va=0x1403adfd0 symbol=CMaterial_GetDefaultUVs status=cleaned name=CMaterial::vfunc_9 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_GetDefaultUVs(void* self, float* outMin, float* outMax)
{
    (void)self;
    outMax[0] = 1.0f;
    outMin[0] = 0.0f;
    outMin[1] = 0.0f;
    outMax[1] = 1.0f;
}



// ============================================================================
// Batch I — High-Yield FileSystem, MaterialSystem & IME Ops (subsys=files_and_rpak)
// ============================================================================

class IBatchI_VpkTime20
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual bool FindFile20(const char* name, void* a, void* b, void* c) = 0; // +0x20
};

class IBatchI_FsStat3C8
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual void v48() = 0; virtual void v49() = 0; virtual void v50() = 0; virtual void v51() = 0;
    virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0; virtual void v55() = 0;
    virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
    virtual void v60() = 0; virtual void v61() = 0; virtual void v62() = 0; virtual void v63() = 0;
    virtual void v64() = 0; virtual void v65() = 0; virtual void v66() = 0; virtual void v67() = 0;
    virtual void v68() = 0; virtual void v69() = 0; virtual void v70() = 0; virtual void v71() = 0;
    virtual void v72() = 0; virtual void v73() = 0; virtual void v74() = 0; virtual void v75() = 0;
    virtual void v76() = 0; virtual void v77() = 0; virtual void v78() = 0; virtual void v79() = 0;
    virtual void v80() = 0; virtual void v81() = 0; virtual void v82() = 0; virtual void v83() = 0;
    virtual void v84() = 0; virtual void v85() = 0; virtual void v86() = 0; virtual void v87() = 0;
    virtual void v88() = 0; virtual void v89() = 0; virtual void v90() = 0; virtual void v91() = 0;
    virtual void v92() = 0; virtual void v93() = 0; virtual void v94() = 0; virtual void v95() = 0;
    virtual void v96() = 0; virtual void v97() = 0; virtual void v98() = 0; virtual void v99() = 0;
    virtual void v100() = 0; virtual void v101() = 0; virtual void v102() = 0; virtual void v103() = 0;
    virtual void v104() = 0; virtual void v105() = 0; virtual void v106() = 0; virtual void v107() = 0;
    virtual void v108() = 0; virtual void v109() = 0; virtual void v110() = 0; virtual void v111() = 0;
    virtual void v112() = 0; virtual void v113() = 0; virtual void v114() = 0; virtual void v115() = 0;
    virtual void v116() = 0; virtual void v117() = 0; virtual void v118() = 0; virtual void v119() = 0;
    virtual void v120() = 0;
    virtual int32 Stat3C8(const char* path, void* outStat) = 0; // +0x3C8
};

class IBatchI_MatMgr78
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
    virtual void Unregister78(void* handle) = 0; // +0x78
};

class IBatchI_D3DMap70
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0;
    virtual int32 Map70(void* res, uint32 subres, uint32 mapType, uint32 flags, void* outMapped) = 0; // +0x70
    virtual void Unmap78(void* res, uint32 subres) = 0;                                               // +0x78
};

struct BatchI_StagingBlock
{
    uint8  m_pad00[0x20];
    void*  m_pBufs[3];   // +0x20
    void*  m_pMappedPtr; // +0x38
    uint32 m_nCurIdx;    // +0x40
    uint32 m_nFenceIdx;  // +0x44
};

extern "C" Guid16Rpak g_BatchI_IID0;
extern "C" Guid16Rpak g_BatchI_IID1;
extern "C" Guid16Rpak g_BatchI_IID2;
extern "C" Guid16Rpak g_BatchI_IID3;
extern "C" Guid16Rpak g_BatchI_IID4;
extern "C" Guid16Rpak g_BatchI_IID5;
extern "C" Guid16Rpak g_BatchI_IID6;
extern "C" Guid16Rpak g_BatchI_IID7;
extern "C" uint8 g_BatchI_PathSymTbl[0x40];
extern "C" const char* __fastcall BatchI_SymString(void* tbl, uint16* pSym);
extern "C" int32 __cdecl BatchI_Snprintf(char* dst, int64 maxLen, const char* fmt, ...);
extern "C" char* __fastcall BatchI_Strncpy(char* dst, const char* src, int64 n);
extern "C" IBatchI_MatMgr78* g_pBatchI_MatMgr78;
extern "C" void __fastcall BatchI_ReleaseShader(void* sh);
extern "C" uint8 g_BatchI_SlotCSA[40];
extern "C" uint8 g_BatchI_SlotCSB[40];
extern "C" uint64 g_BatchI_SlotBitsA[256];
extern "C" uint64 g_BatchI_SlotBitsB[256];
extern "C" void __fastcall BatchI_OnSlotFreed();
extern "C" BatchI_StagingBlock g_BatchI_Staging;
extern "C" IBatchI_D3DMap70* g_pBatchI_D3DCtx;
extern "C" void* g_pBatchI_LastUnmapped;
extern "C" void __fastcall BatchI_FlushFence();
extern "C" uint32 g_nBatchI_MapMode;
extern "C" uint32 g_nBatchI_NullMapErrs;
extern "C" uint32 g_nBatchI_FailMapErrs;
extern "C" void __fastcall BatchI_DefaultLessFn();

static __forceinline bool BatchI_IsAbsPath(const char* p)
{
    if (p[0] == '\0')
        return false;
    return p[1] == ':' || p[0] == '/' || p[0] == '\\';
}

// @decomp va=0x1403b4c30 symbol=CMaterial_ReleaseShaderSlots status=cleaned name=CMaterial_ReleaseShaderSlots subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CMaterial_ReleaseShaderSlots(uint8* self)
{
    if (g_pBatchI_MatMgr78 && (*reinterpret_cast<uint32*>(self + 0x88) & 0x800u))
        g_pBatchI_MatMgr78->Unregister78(*reinterpret_cast<void**>(self + 0x18));
    void* shA = *reinterpret_cast<void**>(self + 0x100);
    if (shA)
        BatchI_ReleaseShader(shA);
    void* shB = *reinterpret_cast<void**>(self + 0x108);
    if (shB)
        BatchI_ReleaseShader(shB);
    if ((self[0x88] & 0x40) && *reinterpret_cast<uint16*>(self + 0x11C) != 0x3FFFu)
    {
        AcquireSRWLockExclusive(g_BatchI_SlotCSA);
        uint32 idxA = *reinterpret_cast<uint16*>(self + 0x11C);
        g_BatchI_SlotBitsA[idxA >> 6] &= ~(1ULL << (idxA & 0x3F));
        ReleaseSRWLockExclusive(g_BatchI_SlotCSA);
    }
    AcquireSRWLockExclusive(g_BatchI_SlotCSB);
    uint32 idxB = *reinterpret_cast<uint16*>(self + 0x11E);
    g_BatchI_SlotBitsB[idxB >> 6] &= ~(1ULL << (idxB & 0x3F));
    BatchI_OnSlotFreed();
    ReleaseSRWLockExclusive(g_BatchI_SlotCSB);
}

