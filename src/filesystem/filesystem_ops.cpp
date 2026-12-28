#include "tier0/platform.h"

#include <intrin.h>

// ============================================================================
// Source Engine FileSystem, IME, Localization, & InputSystem Operations
// ============================================================================

extern "C" void* FS_OpenInternal(void* arg);
extern "C" void FS_UnpackPathName(void* self, const char* path);
extern "C" void CInputStackSystem_UpdateCursorState(void* self);
extern "C" int32 crt_fseek(void* f, int32 offset);
extern "C" void FS_ForwardClose(void* handle, void* a, int32 b);

extern "C" __declspec(dllimport) int TlsGetValue(uint32 dwTlsIndex);
extern "C" __declspec(dllimport) int ClipCursor(const void* lpRect);
extern "C" __declspec(dllimport) int ReleaseCapture();
extern "C" __declspec(dllimport) void* SetCapture(void* hWnd);
extern "C" __declspec(dllimport) int GetWindowRect(void* hWnd, void* lpRect);
extern "C" __declspec(dllimport) int GetCursorPos(void* lpPoint);
extern "C" __declspec(dllimport) int ScreenToClient(void* hWnd, void* lpPoint);
extern "C" __declspec(dllimport) int MultiByteToWideChar(uint32 codePage, uint32 flags, const char* src, int cbSrc, uint16* dst, int cchDst);
extern "C" __declspec(dllimport) int CloseHandle(void* hObject);
extern "C" __declspec(dllimport) uint32 WaitForSingleObject(void* hHandle, uint32 dwMilliseconds);
extern "C" __declspec(dllimport) void EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) int CreateDirectoryA(const char* lpPathName);
extern "C" __declspec(dllimport) void VariantInit(void* pvarg);

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##_a) VPAD4(n##_b) VPAD4(n##_c) VPAD4(n##_d)

// ============================================================================
// Interfaces & Structures
// ============================================================================

struct ImeContextSlot
{
    uint16 m_szComp[0x40]; // +0x00
    int32  m_nCompLen;     // +0x80
    int32  m_nField84;     // +0x84
    int32  m_nField88;     // +0x88
    int32  m_nField8C;     // +0x8C
    uint8  m_nFlag90;      // +0x90
    uint8  m_pad91[3];     // +0x91
};
static_assert(sizeof(ImeContextSlot) == 0x94, "ImeContextSlot size");

struct ImeCandidateBuf
{
    uint8  m_pad00[0x2C8];
    uint32 m_nCount;     // +0x2C8
    uint32 m_nPageStart; // +0x2CC
    uint32 m_nPageSize;  // +0x2D0
    uint32 m_nTotal;     // +0x2D4
    uint32 m_nSelection; // +0x2D8
    uint8  m_pad2DC[0x5DC];
};
static_assert(sizeof(ImeCandidateBuf) == 0x8B8, "ImeCandidateBuf size");

class IImeCompartment
{
public:
    virtual int32 QueryInterface(const void* riid, void** ppv) = 0; // +0x00
    virtual uint32 AddRef() = 0;                                    // +0x08
    virtual uint32 Release() = 0;                                   // +0x10
    virtual int32 Disable() = 0;                                    // +0x18
    virtual int32 Enable() = 0;                                     // +0x20
};

class ITfRange
{
public:
    virtual int32 QueryInterface(const void* riid, void** ppv) = 0; // +0x00
    virtual uint32 AddRef() = 0;                                    // +0x08
    virtual uint32 Release() = 0;                                   // +0x10
    virtual void v3() = 0;
    virtual int32 SetText(uint32 ec, uint32 flags, const uint16* text, int32 len) = 0; // +0x20
    virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual int32 ShiftEnd(uint32 ec, int32 cchReq, int32* pcch, const void* pHalt) = 0; // +0x48
    VPAD4(2b) VPAD4(2c) VPAD4(2d)
    virtual void v21() = 0; virtual void v22() = 0;
    virtual int32 Clone(ITfRange** ppClone) = 0; // slot 23 = +0xB8
};

class ITfContext
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0;
    virtual int32 GetStart(uint32 ec, ITfRange** ppStart) = 0; // +0x38
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual int32 GetProperty(const void* guidProp, void** ppProp) = 0; // +0x60
};

class IEnumTfRanges
{
public:
    virtual void v0() = 0; virtual void v1() = 0;
    virtual uint32 Release() = 0; // +0x10
    virtual void v3() = 0;
    virtual int32 Next(uint32 ulCount, ITfRange** ppRange, uint32* pcFetched) = 0; // +0x20
};

class ITfProperty
{
public:
    virtual void v0() = 0; virtual void v1() = 0;
    virtual uint32 Release() = 0; // +0x10
    virtual void v3() = 0;
    virtual int32 EnumRanges(uint32 ec, IEnumTfRanges** ppEnum, ITfRange* pTarget) = 0; // +0x20
    virtual int32 GetValue(uint32 ec, ITfRange* pRange, void* pvarValue) = 0;           // +0x28
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0; virtual void v9() = 0;
    virtual int32 Clear(uint32 ec, ITfRange* pRange) = 0;                               // +0x50
};

struct Variant24
{
    uint16 vt;
    uint16 wReserved1;
    uint16 wReserved2;
    uint16 wReserved3;
    int32  lVal;
    uint32 pad0C;
    uint64 pad10;
};
static_assert(sizeof(Variant24) == 0x18, "Variant24 size");

struct ImeTextStore
{
    void*            vtable;            // +0x00
    uint8            m_pad08[0x40];
    IImeCompartment* m_pContext;        // +0x48
    void*            m_pDocumentMgr;    // +0x50
    ITfContext*      m_pTfContext;      // +0x58
    ImeContextSlot   m_CompSlots[1];    // +0x60
    uint8            m_padF4[4];
    int32            m_nEditLen0;       // +0xF8
    uint8            m_padFC[0x16D9];
    uint8            m_nActiveCount;    // +0x17D5
    uint8            m_pad17D6[5];
    uint8            m_nCurrentCompIdx; // +0x17DB
    uint8            m_pad17DC[8];
    uint16           m_nLangId;         // +0x17E4
    uint16           m_pad17E6;
    bool             m_bImeEnabled;     // +0x17E8
    uint8            m_nActiveCandBuf;  // +0x17E9
    uint8            m_pad17EA[4];
    uint8            m_bFlag17EE;       // +0x17EE
    uint8            m_nPendingCount;   // +0x17EF
    uint8            m_pad17F0[3];
    uint8            m_nEditSlotIdx;    // +0x17F3
};

struct ImeTextStoreCandView
{
    ImeCandidateBuf m_CandBufs[2]; // +0x00 .. +0x1170
    uint8           m_pad1170[0x679];
    uint8           m_nActiveCandBuf; // +0x17E9
};

struct ImeEditCmdView
{
    uint8          m_pad00[0x58];
    ITfContext*    m_pTfContext; // +0x58
    uint8          m_pad60[0x98];
    ImeContextSlot m_EditSlots[2]; // starts at +0xF8 so +0xF8 + idx*0x94
};

struct ImeEditStateRaw
{
    uint8       m_pad00[0x58];
    ITfContext* m_pTfContext;    // +0x58
    uint8       m_pad60[0x98];
    uint8       m_SlotsRaw[0x16F6]; // +0xF8
    uint8       m_bFlag17EE;     // +0x17EE
    uint8       m_nPendingCount; // +0x17EF
    uint8       m_pad17F0[3];
    uint8       m_nEditSlotIdx;  // +0x17F3
};

class IDisplayScaler
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3)
    VPAD16(4) VPAD16(5) VPAD16(6) VPAD16(7)
    VPAD16(8)
    virtual void vp_144() = 0; virtual void vp_145() = 0; virtual void vp_146() = 0;
    virtual void ScaleCursorPos(int32* pX, int32* pY) = 0; // slot 147 = +0x498
};

class IInputMatHelper
{
public:
    VPAD16(0) VPAD4(1a) VPAD4(1b)
    virtual void vp_24() = 0;
    virtual void FlushEvents() = 0; // slot 25 = +0xC8
};

class IInputWindowObj
{
public:
    virtual void v0() = 0;
    virtual void Release08() = 0; // +0x08
    virtual void v2() = 0; virtual void v3() = 0;
    VPAD4(0b) VPAD4(0c) VPAD4(0d)
    VPAD16(1) VPAD16(2) VPAD16(3) VPAD16(4) VPAD16(5) VPAD16(6) VPAD16(7)
    VPAD4(8a) VPAD4(8b)
    virtual void vp_136() = 0; virtual void vp_137() = 0;
    virtual void SetCursorTime(double t) = 0; // slot 138 = +0x450
};

class IInputEngineService
{
public:
    VPAD16(0) VPAD16(1) VPAD16(2) VPAD16(3) VPAD16(4) VPAD16(5) VPAD16(6)
    VPAD4(7a) VPAD4(7b) VPAD4(7c)
    virtual void vp_124() = 0; virtual void vp_125() = 0;
    virtual IInputWindowObj* GetWindow() = 0; // slot 126 = +0x3F0
};

struct InputSystemState
{
    void*  vtable;         // +0x00
    uint8  m_pad08[8];
    void*  m_hAttachedWnd; // +0x10
    uint8  m_pad18[0xCD4];
    int32  m_nWorkerCount; // +0xCEC
    uint8  m_padCF0[0x394];
    bool   m_bEnabled;     // +0x1084
    uint8  m_pad1085[0x4F];
    bool   m_bFlagA;       // +0x10D4
    bool   m_bFlagB;       // +0x10D5
    uint8  m_pad10D6[0x6B2];
    uint8  m_MouseCS[0x28]; // +0x1788
    int32  m_nMouseDeltaX;  // +0x17B0
    int32  m_nMouseDeltaY;  // +0x17B4
    double m_flMouseTime;   // +0x17B8
    void*  m_hCaptureWnd;   // +0x17C0
};

struct InputWorkerThreadBlock
{
    uint8  m_CS[0x55];   // +0x00
    uint8  m_bStop;      // +0x55
    uint8  m_pad56[0xAA];
    void*  m_hThreadA;   // +0x100
    void*  m_hThreadB;   // +0x108
};

struct InputDeviceEntry
{
    int32                  m_nDeviceId; // +0x00
    uint8                  m_bFlag04;   // +0x04
    uint8                  m_pad05[0x50];
    uint8                  m_bActive;   // +0x55
    uint8                  m_pad56[0x2A];
    InputWorkerThreadBlock m_Worker;    // +0x80
};

struct InputDeviceStateCopy
{
    uint64 m_q00;
    uint64 m_q08;
    uint64 m_q10;
    uint64 m_q18;
    uint64 m_q20;
    uint32 m_d[26];
};
static_assert(sizeof(InputDeviceStateCopy) == 0x90, "InputDeviceStateCopy size");

struct InputStackContext
{
    void* m_hCursor;        // +0x00
    bool  m_bEnabled;       // +0x08
    bool  m_bCursorVisible; // +0x09
    bool  m_bCursorClipped; // +0x0A
};

class IInputStackSystem
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
    virtual bool IsTopmostEnabledContext(InputStackContext* ctx) = 0; // +0x78

    InputStackContext** m_pContexts; // +0x08
    uint8               m_pad10[0x10];
    int32               m_nCount;    // +0x20
};

class IInputSystemCursor
{
public:
    VPAD16(0) VPAD4(1a) VPAD4(1b) VPAD4(1c)
    virtual void vp_28() = 0; virtual void vp_29() = 0;
    virtual void SetCursorPos(int x, int y) = 0; // +0xF0
};

class IBaseFileSystemV32
{
public:
    VPAD16(0) VPAD16(1)
    virtual void vp_32() = 0; virtual void vp_33() = 0;
    virtual void vp_34() = 0; virtual void vp_35() = 0;
    virtual void OpenEx(const char* name, int32 flags, const char* pathId) = 0; // slot 36 = +0x120
};

class IStdioFileObj
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void Forward48(void* a, void* b) = 0; // slot 9 = +0x48
};

struct FsHandleCheck
{
    uint8 m_pad00[0x18];
    int32 m_nVpkIndex; // +0x18
};

struct CZipRaw
{
    uint8  m_pad00[8];
    uint32 m_nFlags; // +0x08
    uint32 m_nSize;  // +0x0C
    uint8  m_bReady; // +0x10
};

struct FsBufRange
{
    uint8* m_pStart; // +0x00
    uint8* m_pEnd;   // +0x08
    uint8  m_pad10[0x94];
    int32  m_nFlag;  // +0xA4
};

struct FsPathTableObj
{
    uint8        m_pad00[0x298];
    const char** m_ppEntries; // +0x298
};

struct FsConVarRaw
{
    uint8 m_pad00[0x6C];
    int32 m_nValue; // +0x6C
};

struct LocalizeEntry32
{
    uint8 m_pad00[0x1C];
    int32 m_nStrOffset; // +0x1C
};
static_assert(sizeof(LocalizeEntry32) == 0x20, "LocalizeEntry32 size");

struct CLocalizeRaw
{
    uint8            m_pad00[0x50];
    LocalizeEntry32* m_pEntries; // +0x50
    uint8            m_pad58[0x28];
    const char*      m_pStrings; // +0x80
};

struct FsPriorityItem
{
    uint64 m_pad00;
    uint32 m_nPriority; // +0x08
};

struct FsReadSlice
{
    const uint8* m_pBase;   // +0x00
    void*        m_pOwner;  // +0x08
    const uint8* m_pEnd;    // +0x10
    size_t       m_nLength; // +0x18
    uint8        m_bFlag;   // +0x20
};

struct FsSearchPathV106
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0; virtual void v5() = 0;
    virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0; virtual void v9() = 0;
    virtual int32 GetId() = 0;                                         // +0x50
    virtual bool QueryPath(int32 a, void* b, void* c) = 0;             // +0x58

    uint8 m_pad08[0x60];
    uint8 m_bDisabled; // +0x68
};

struct SearchPathSlot48
{
    uint8             m_pad00[0x20];
    FsSearchPathV106* m_pPath; // +0x20
    uint64            m_pad28;
};
static_assert(sizeof(SearchPathSlot48) == 0x30, "SearchPathSlot48 size");

struct BaseFileSystemSearch106
{
    uint8             m_pad00[0x50];
    uint8             m_Mutex[0x30]; // +0x50
    SearchPathSlot48* m_pPaths;      // +0x80
    uint8             m_pad88[0x10];
    int32             m_nCount;      // +0x98
};

struct UtlLinkedNode536
{
    uint8  m_Data[0x210];
    uint16 m_Previous; // +0x210
    uint16 m_Next;     // +0x212
    uint32 m_pad214;
};
static_assert(sizeof(UtlLinkedNode536) == 0x218, "UtlLinkedNode536 size");

struct UtlLinkedList536
{
    UtlLinkedNode536* m_pMemory;    // +0x00
    uint16            m_nAllocCount; // +0x08
    uint8             m_pad0A[0x0E];
    uint16            m_Head;       // +0x18
    uint16            m_Tail;       // +0x1A
    uint16            m_FirstFree;  // +0x1C
    uint16            m_ElementCount; // +0x1E
    uint16            m_nTotalElements; // +0x20
    uint16            m_MaxElement; // +0x22
};

struct UtlLinkedNode16
{
    uint64 m_Data;     // +0x00
    uint16 m_Previous; // +0x08
    uint16 m_Next;     // +0x0A
    uint32 m_pad0C;
};
static_assert(sizeof(UtlLinkedNode16) == 0x10, "UtlLinkedNode16 size");

class IVoiceFrameCodec
{
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void DecodeFrame(const uint8* inBuf, uint8* outBuf) = 0; // +0x20
};

struct VoiceCodecFrameRaw
{
    uint8             m_pad00[0x810];
    IVoiceFrameCodec* m_pCodec;          // +0x810
    int32             m_nRawFrameBytes;  // +0x818
    int32             m_pad81C;
    int32             m_nEncFrameBytes;  // +0x820
};

struct Point2D
{
    int32 x;
    int32 y;
};

struct Rect4D
{
    int32 left;
    int32 top;
    int32 right;
    int32 bottom;
};

struct ImeStatus16
{
    uint32 dwDynamicFlags;
    uint32 dwStaticFlags;
    uint32 dwExtra0;
    uint32 dwExtra1;
};

#undef VPAD16
#undef VPAD4

// ============================================================================
// External Globals
// ============================================================================

extern "C" uint32 g_nFsTlsIndex;
extern "C" IInputSystemCursor* g_pInputSystemCursor;
extern "C" IDisplayScaler* g_pDisplayScaler;
extern "C" void* g_hActiveFocusWnd;
extern "C" uint8 g_IID_ITfContextOwner[16];
extern "C" uint8 g_GUID_PROP_ATTRIBUTE[16];
extern "C" FsConVarRaw* g_pCvarInputDebug;
extern "C" void* g_pInputDebugTarget;
extern "C" uint32 g_InputKeyMap[256];
extern "C" IInputMatHelper* g_pInputMatHelper;
extern "C" FsConVarRaw* g_pCvarRawMouseSync;
extern "C" IInputEngineService* g_pInputEngineService;
extern "C" UtlLinkedNode16* g_pGlobalListMem;
extern "C" uint16 g_nGlobalListAlloc;
extern "C" uint16 g_nGlobalListHead;
extern "C" uint16 g_nGlobalListTail;
extern "C" uint16 g_nGlobalListCount;
extern "C" uint16 g_nGlobalListMax;

// ============================================================================
// Matched Functions
// ============================================================================

// @decomp va=0x140387d10 symbol=CBaseFileSystem_vfunc_1 status=cleaned name=CBaseFileSystem::vfunc_1 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void* CBaseFileSystem_vfunc_1(void* self, void* a, void* b, void* arg)
{
    if (!arg)
        return NULL;
    return FS_OpenInternal(arg);
}

// @decomp va=0x14038aaa0 symbol=CBaseFileSystem_vfunc_32 status=cleaned name=CBaseFileSystem::vfunc_32 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem_vfunc_32(IBaseFileSystemV32* self, const char* name, const char* pathId)
{
    self->OpenEx(name, 0, pathId);
}

// @decomp va=0x14039ca00 symbol=ImeTextStore_vfunc_5 status=cleaned name=ImeTextStore::vfunc_5 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool ImeTextStore_vfunc_5(const ImeTextStore* self)
{
    return self->m_nLangId != 0x411;
}

// @decomp va=0x14037ca70 symbol=FS_GetBufferDeltaAndReset status=cleaned name=sub_14037ca70 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE ptrdiff_t FS_GetBufferDeltaAndReset(FsBufRange* self)
{
    ptrdiff_t diff = self->m_pEnd - self->m_pStart;
    self->m_nFlag = 0;
    return diff;
}

// @decomp va=0x14038e310 symbol=CFileSystem_Stdio_vfunc_117 status=cleaned name=CFileSystem_Stdio::vfunc_117 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CFileSystem_Stdio_vfunc_117(void* self, IStdioFileObj* obj, void* a, void* b)
{
    obj->Forward48(a, b);
}

// @decomp va=0x14039e7b0 symbol=CInputStackSystem_vfunc_12 status=cleaned name=CInputStackSystem::vfunc_12 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputStackSystem_vfunc_12(void* self, InputStackContext* ctx, void* hCursor)
{
    if (ctx && ctx->m_hCursor != hCursor)
    {
        ctx->m_hCursor = hCursor;
        CInputStackSystem_UpdateCursorState(self);
    }
}

// @decomp va=0x14039e790 symbol=CInputStackSystem_vfunc_11 status=cleaned name=CInputStackSystem::vfunc_11 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputStackSystem_vfunc_11(void* self, InputStackContext* ctx, bool bVisible)
{
    if (ctx && ctx->m_bCursorVisible != bVisible)
    {
        ctx->m_bCursorVisible = bVisible;
        CInputStackSystem_UpdateCursorState(self);
    }
}

// @decomp va=0x14039e7d0 symbol=CInputStackSystem_vfunc_13 status=cleaned name=CInputStackSystem::vfunc_13 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputStackSystem_vfunc_13(void* self, InputStackContext* ctx, bool bClipped)
{
    if (ctx && ctx->m_bCursorClipped != bClipped)
    {
        ctx->m_bCursorClipped = bClipped;
        CInputStackSystem_UpdateCursorState(self);
    }
}

// @decomp va=0x140384310 symbol=CBaseFileSystem_vfunc_74 status=cleaned name=CBaseFileSystem::vfunc_74 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem_vfunc_74(FsPathTableObj* self, int32 idx)
{
    FS_UnpackPathName(self, self->m_ppEntries[idx] + 5);
}

// @decomp va=0x14038e400 symbol=CFileSystem_Stdio_vfunc_125 status=cleaned name=CFileSystem_Stdio::vfunc_125 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CFileSystem_Stdio_vfunc_125(void* self, const char* path)
{
    return CreateDirectoryA(path) != 0;
}

// @decomp va=0x1403a5da0 symbol=CLocalize_vfunc_20 status=cleaned name=CLocalize::vfunc_20 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE const char* CLocalize_vfunc_20(const CLocalizeRaw* self, uint32 idx)
{
    return self->m_pStrings + self->m_pEntries[idx].m_nStrOffset;
}

// @decomp va=0x14038e360 symbol=CFileSystem_Stdio_vfunc_122 status=cleaned name=CFileSystem_Stdio::vfunc_122 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 CFileSystem_Stdio_vfunc_122(void* self, void* f, int32 offset)
{
    if (!f)
        return -1;
    return crt_fseek(f, offset);
}

// @decomp va=0x140391ee0 symbol=CZip_vfunc_17 status=cleaned name=CZip::vfunc_17 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CZip_vfunc_17(CZipRaw* self, bool bEnable)
{
    uint32 v = bEnable ? 1u : 0u;
    self->m_nFlags = (self->m_nFlags & ~2u) | (v << 1);
    self->m_nFlags = (self->m_nFlags & ~1u) | v;
}

// @decomp va=0x14039f440 symbol=CInputSystem_vfunc_28 status=cleaned name=CInputSystem::vfunc_28 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 CInputSystem_vfunc_28(void* self, uint32 code)
{
    if (code <= 0xFF)
        return g_InputKeyMap[(int32)code];
    return 0;
}

// @decomp va=0x1403874d0 symbol=CBaseFileSystem_vfunc_4 status=cleaned name=CBaseFileSystem::vfunc_4 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CBaseFileSystem_vfunc_4(void* self, void* handle, void* a, int32 b)
{
    if (handle)
        FS_ForwardClose(handle, a, b);
}

// @decomp va=0x14039cb60 symbol=ImeTextStore_vfunc_11 status=cleaned name=ImeTextStore::vfunc_11 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 ImeTextStore_vfunc_11(const ImeTextStoreCandView* self)
{
    return self->m_CandBufs[self->m_nActiveCandBuf ^ 1].m_nCount;
}

// @decomp va=0x14039cc10 symbol=ImeTextStore_vfunc_15 status=cleaned name=ImeTextStore::vfunc_15 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 ImeTextStore_vfunc_15(const ImeTextStoreCandView* self)
{
    return self->m_CandBufs[self->m_nActiveCandBuf ^ 1].m_nPageSize;
}

// @decomp va=0x14039cc30 symbol=ImeTextStore_vfunc_14 status=cleaned name=ImeTextStore::vfunc_14 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 ImeTextStore_vfunc_14(const ImeTextStoreCandView* self)
{
    return self->m_CandBufs[self->m_nActiveCandBuf ^ 1].m_nPageStart;
}

// @decomp va=0x14039cc50 symbol=ImeTextStore_vfunc_13 status=cleaned name=ImeTextStore::vfunc_13 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE uint32 ImeTextStore_vfunc_13(const ImeTextStoreCandView* self)
{
    return self->m_CandBufs[self->m_nActiveCandBuf ^ 1].m_nSelection;
}

// @decomp va=0x14039cfd0 symbol=ImeTextStore_GetWndStatus status=cleaned name=ImeTextStore::vfunc_6 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int32 ImeTextStore_GetWndStatus(void* self, uint32* outStatus)
{
    if (!outStatus)
        return (int32)0x80070057u;
    outStatus[0] = 0;
    outStatus[1] = 4;
    return 0;
}

// @decomp va=0x1403695a0 symbol=FS_InitReadSlice status=cleaned name=sub_1403695a0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void FS_InitReadSlice(FsReadSlice* self, const uint8* base, size_t len, void* owner, uint8 flag)
{
    self->m_pBase = base;
    self->m_pEnd = base + len;
    self->m_bFlag = flag;
    self->m_pOwner = owner;
    self->m_nLength = len;
}

// @decomp va=0x1403a0170 symbol=CInputSystem_vfunc_15 status=cleaned name=CInputSystem::vfunc_15 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CInputSystem_vfunc_15(const InputSystemState* self)
{
    if (!self->m_bEnabled)
        return 0;
    if (self->m_bFlagB)
        return 3;
    return self->m_bFlagA ? 1 : 2;
}

// @decomp va=0x1403836a0 symbol=CBaseFileSystem_vfunc_73 status=cleaned name=CBaseFileSystem::vfunc_73 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CBaseFileSystem_vfunc_73(void* self)
{
    int val = (g_nFsTlsIndex != 0xFFFFFFFFu) ? TlsGetValue(g_nFsTlsIndex) : 0;
    return val == 0;
}

// @decomp va=0x14038cc60 symbol=CBaseFileSystem_vfunc_69 status=cleaned name=CBaseFileSystem::vfunc_69 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CBaseFileSystem_vfunc_69(void* self, void* unused, uint64* pA, uint64* pB, uint64* pC)
{
    if (pA)
        *pA = 1;
    if (pB)
        *pB = 1;
    if (pC)
        *pC = 1;
    return false;
}

// @decomp va=0x14039d1d0 symbol=ImeTextStore_vfunc_3 status=cleaned name=ImeTextStore::vfunc_3 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ImeTextStore_vfunc_3(ImeTextStore* self, void* pDocMgr, int32* pOutFlag)
{
    self->m_pDocumentMgr = pDocMgr;
    *pOutFlag = 1;
    self->m_nActiveCount++;
    uint8 idx = self->m_nCurrentCompIdx;
    ImeContextSlot& slot = self->m_CompSlots[idx];
    slot.m_szComp[0] = 0;
    slot.m_nCompLen = 0;
}

// @decomp va=0x1403a15e0 symbol=CInputSystem_vfunc_38 status=cleaned name=CInputSystem::vfunc_38 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputSystem_vfunc_38(InputSystemState* self)
{
    if (self->m_hCaptureWnd)
    {
        ClipCursor(NULL);
        ReleaseCapture();
        self->m_hCaptureWnd = NULL;
    }
}

// @decomp va=0x14039e7f0 symbol=CInputStackSystem_vfunc_14 status=cleaned name=CInputStackSystem::vfunc_14 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputStackSystem_vfunc_14(IInputStackSystem* self, InputStackContext* ctx, int x, int y)
{
    if (self->IsTopmostEnabledContext(ctx))
        g_pInputSystemCursor->SetCursorPos(x, y);
}

// @decomp va=0x1403a6190 symbol=CLocalize_vfunc_13 status=cleaned name=CLocalize::vfunc_13 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int64 CLocalize_vfunc_13(void* self, const char* ansi, uint16* unicode, uint64 unicodeBufferSizeInBytes)
{
    uint64 chars = unicodeBufferSizeInBytes >> 1;
    int res = MultiByteToWideChar(65001, 0, ansi, -1, unicode, (int)chars);
    unicode[chars - 1] = 0;
    return (int64)res;
}

// @decomp va=0x14039daf0 symbol=ImeTextStore_EnableIme status=cleaned name=ImeTextStore::EnableIme subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ImeTextStore_EnableIme(ImeTextStore* self)
{
    if (!self->m_bImeEnabled && self->m_pContext)
    {
        self->m_bImeEnabled = true;
        IImeCompartment* pComp;
        if (self->m_pContext->QueryInterface(g_IID_ITfContextOwner, reinterpret_cast<void**>(&pComp)) >= 0 && pComp)
        {
            pComp->Enable();
            pComp->Release();
        }
    }
}

// @decomp va=0x14039db50 symbol=ImeTextStore_DisableIme status=cleaned name=ImeTextStore::DisableIme subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ImeTextStore_DisableIme(ImeTextStore* self)
{
    if (self->m_bImeEnabled && self->m_pContext)
    {
        self->m_bImeEnabled = false;
        IImeCompartment* pComp;
        if (self->m_pContext->QueryInterface(g_IID_ITfContextOwner, reinterpret_cast<void**>(&pComp)) >= 0 && pComp)
        {
            pComp->Disable();
            pComp->Release();
        }
    }
}

// @decomp va=0x1403a1480 symbol=CInputSystem_SetCaptureWindow status=cleaned name=sub_1403a1480 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void CInputSystem_SetCaptureWindow(InputSystemState* self, void* hWnd)
{
    void* prev = self->m_hCaptureWnd;
    if (prev == hWnd)
        return;

    bool bFocused = (hWnd == g_hActiveFocusWnd);
    if (prev || !bFocused)
    {
        ClipCursor(NULL);
        ReleaseCapture();
    }

    self->m_hCaptureWnd = hWnd;
    if (hWnd && bFocused)
    {
        Rect4D rc;
        GetWindowRect(hWnd, &rc);
        ClipCursor(&rc);
        SetCapture(hWnd);
    }
}
