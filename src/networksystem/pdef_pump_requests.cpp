#include <intrin.h>
// @decomp-ltcg
// Network system: HTTP POST pump for persistence definition downloads/queries/uploads.
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace NetworkPdefPump
{
struct Allocator;
struct AllocatorVTable
{
    void* slot0;
    void* (*Alloc)(Allocator*, size_t);
    void* slot2;
    void* (*Realloc)(Allocator*, void*, size_t);
    void* slot4;
    void (*Free)(Allocator*, void*);
};

struct Allocator { AllocatorVTable* vtable; };

struct ConVarParent
{
    u8 pad00[0x58];
    const char* m_pszString;
};

struct ConVarIntParent
{
    u8 pad00[0x6C];
    int m_nValue;
};

struct ConVarRef
{
    int m_nFlags;
    u8 pad04[0x0c];
    ConVarParent* m_pParent;
};

struct DownloadItem
{
    const char* m_pszName;
    int m_nState;
    u32 m_nHandle;
    u8 pad10[0x20];
    int m_nTimeout;
    u8 pad34[0x0C];
};
static_assert(sizeof(DownloadItem) == 0x40, "DownloadItem size");

struct CUtlBuffer;
extern "C" bool Engine_ReturnFalse_1401F9930(CUtlBuffer*, ptrdiff_t);
extern "C" bool CUtlBuffer_EnsurePutCapacity_14047F000(CUtlBuffer*, ptrdiff_t);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

struct CUtlBuffer
{
    u8* m_pMemory;
    ptrdiff_t m_nAllocationCount;
    ptrdiff_t m_nGrowSize;
    ptrdiff_t m_Get;
    ptrdiff_t m_Put;
    u8 m_Error;
    u8 m_Flags;
    int m_nTab;
    ptrdiff_t m_nMaxPut;
    ptrdiff_t m_nOffset;
    bool (*m_GetOverflowFunc)(CUtlBuffer*, ptrdiff_t);
    bool (*m_PutOverflowFunc)(CUtlBuffer*, ptrdiff_t);
    unsigned m_Swap : 1;
    unsigned m_BigEndian : 1;

    FORCEINLINE CUtlBuffer() {}
    FORCEINLINE void Init()
    {
        m_pMemory = nullptr;
        m_nAllocationCount = 0;
        m_nGrowSize = 0;
        m_Error = 0;
        m_Flags = 0;
        m_Get = 0;
        m_Put = 0;
        m_nTab = 0;
        m_nOffset = 0;
        m_nMaxPut = 0;
        m_GetOverflowFunc = Engine_ReturnFalse_1401F9930;
        m_PutOverflowFunc = CUtlBuffer_EnsurePutCapacity_14047F000;
        m_Swap = false;
        m_BigEndian = false;
    }

    FORCEINLINE void FreeBuf()
    {
        if (m_nGrowSize >= 0 && m_pMemory)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = GetAllocator_140462930();
            g_Allocator_14D40B538->vtable->Free(g_Allocator_14D40B538, m_pMemory);
        }
    }

    static Allocator* GetAlloc();
};

extern "C"
{
extern u8 g_PdefLock_163597600[];
extern ConVarRef g_HostCvar_141740348;
extern ConVarIntParent* g_QueryTimeoutCvar_1418757B8;
extern ConVarIntParent* g_UploadTimeoutCvar_1418758F8;
extern DownloadItem* g_DownloadItems_1634F44D0;
extern int g_DownloadCount_1634F44E8;
extern int g_PdefState_1634F44F0;
extern const char* g_PdefArg_1634F44F8;
extern const void* g_PdefData_1634F4600;
extern int g_PdefDataLen_1634F4618;
extern u32 g_PdefHandle_1634F4620;
extern int g_PdefTimeout_1634F4624;
extern Allocator* g_Allocator_14D40B538;

extern bool Engine_ReturnFalse_1401F9930(CUtlBuffer*, ptrdiff_t);
extern bool CUtlBuffer_EnsurePutCapacity_14047F000(CUtlBuffer*, ptrdiff_t);
extern void Pdef_AppendHeader_14035CBD0(CUtlBuffer*, const char*, const char*);
extern void CUtlBuffer_Printf_14047EEA0(CUtlBuffer*, const char*, ...);
extern void Pdef_DownloadCallback_14035C900(void*);
extern void Pdef_QueryCallback_14035CCF0(void*);
extern Allocator* GetAllocator_140462930();

extern __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
}

extern "C" volatile uintptr_t g_LiveParamSink;
static DECOMP_NOINLINE bool WriteFormContents_140328300(
    CUtlBuffer* buf, const char* unused, const void* data, int bytes)
{
    (void)unused;
    uintptr_t s = 0;
    s ^= reinterpret_cast<uintptr_t>(buf);
    s ^= reinterpret_cast<uintptr_t>(data);
    s ^= static_cast<uintptr_t>(bytes);
    g_LiveParamSink = s;
    return true;
}

static DECOMP_NOINLINE void HttpSendRequest_14032A310(
    u32* handle, void (*unusedCb)(void*), const char* host, int unused2,
    const char* method, const char* unused3, const char* url,
    int flags, const char* headers, const void* body, int bodyLen,
    int isMultipart, void (*callback)(void*), void* userData,
    void* userData2, int priority, u64 unused4, int timeout)
{
    (void)unused2;
    (void)unused3;
    (void)unused4;
    uintptr_t s = 0;
    s ^= reinterpret_cast<uintptr_t>(handle);
    s ^= reinterpret_cast<uintptr_t>(host);
    s ^= reinterpret_cast<uintptr_t>(method);
    s ^= reinterpret_cast<uintptr_t>(url);
    s ^= static_cast<uintptr_t>(flags);
    s ^= reinterpret_cast<uintptr_t>(headers);
    s ^= reinterpret_cast<uintptr_t>(body);
    s ^= static_cast<uintptr_t>(bodyLen);
    s ^= static_cast<uintptr_t>(isMultipart);
    s ^= reinterpret_cast<uintptr_t>(callback);
    s ^= reinterpret_cast<uintptr_t>(userData);
    s ^= reinterpret_cast<uintptr_t>(userData2);
    s ^= static_cast<uintptr_t>(priority);
    s ^= static_cast<uintptr_t>(timeout);
    g_LiveParamSink = s;
}

static FORCEINLINE const char* GetConVarString(const ConVarRef& cv, const char* fallback)
{
    if (cv.m_nFlags & 0x1000)
        return "FCVAR_NEVER_AS_STRING";
    const char* s = cv.m_pParent->m_pszString;
    return s ? s : fallback;
}
} // namespace NetworkPdefPump

using namespace NetworkPdefPump;

extern "C" __declspec(dllexport) bool Keep_WriteFormContents_140328300_Ref(
    CUtlBuffer* buf, const char* unused, const void* data, int bytes)
{
    return NetworkPdefPump::WriteFormContents_140328300(buf, unused, data, bytes);
}

extern "C" __declspec(dllexport) void Keep_HttpSendRequest_14032A310_Ref(
    u32* handle, void (*unusedCb)(void*), const char* host, int unused2,
    const char* method, const char* unused3, const char* url,
    int flags, const char* headers, const void* body, int bodyLen,
    int isMultipart, void (*callback)(void*), void* userData,
    void* userData2, int priority, u64 unused4, int timeout)
{
    NetworkPdefPump::HttpSendRequest_14032A310(
        handle, unusedCb, host, unused2, method, unused3, url, flags,
        headers, body, bodyLen, isMultipart, callback, userData,
        userData2, priority, unused4, timeout);
}

// @decomp va=0x14035cf20 symbol=Pdef_PumpRequests_14035CF20 status=cleaned name=sub_14035cf20 subsys=network
extern "C" __declspec(dllexport) DECOMP_NOINLINE void Pdef_PumpRequests_14035CF20()
{
    AcquireSRWLockExclusive(g_PdefLock_163597600);

    if (*GetConVarString(g_HostCvar_141740348, "") != '\0')
    {
        CUtlBuffer sharedBuf;
        DownloadItem* items = g_DownloadItems_1634F44D0;
        int count = g_DownloadCount_1634F44E8;
        DownloadItem* end = items + count;
        for (DownloadItem* it = items; it != end; ++it)
        {
            if (it->m_nState != 1)
                continue;

            CUtlBuffer& buf = sharedBuf;
            buf.Init();
            Pdef_AppendHeader_14035CBD0(&buf, "download", it->m_pszName);
            CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY--\r\n\r\n\r\n");

            it->m_nState = 2;
            _ReadWriteBarrier();
            int idx = static_cast<int>(it - g_DownloadItems_1634F44D0);
            const char* host = GetConVarString(g_HostCvar_141740348, "");

            HttpSendRequest_14032A310(
                &it->m_nHandle, Pdef_DownloadCallback_14035C900, host, 0,
                "POST", nullptr, "pdef.php?qt=deffile&",
                0, nullptr, buf.m_pMemory, static_cast<int>(buf.m_Put),
                1, Pdef_DownloadCallback_14035C900, nullptr,
                nullptr, idx, 0, it->m_nTimeout);
            buf.FreeBuf();
        }

        if (g_PdefState_1634F44F0 == 1)
        {
            CUtlBuffer& buf = sharedBuf;
            buf.Init();
            Pdef_AppendHeader_14035CBD0(&buf, "query", g_PdefArg_1634F44F8);
            CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY--\r\n\r\n\r\n");

            int timeout = g_QueryTimeoutCvar_1418757B8->m_nValue;
            g_PdefTimeout_1634F4624 = timeout;
            const char* host = GetConVarString(g_HostCvar_141740348, "");

            HttpSendRequest_14032A310(
                &g_PdefHandle_1634F4620, Pdef_QueryCallback_14035CCF0, host, 0,
                "POST", nullptr, "pdef.php?qt=deffile&",
                0, nullptr, buf.m_pMemory, static_cast<int>(buf.m_Put),
                1, Pdef_QueryCallback_14035CCF0, nullptr,
                nullptr, 1, 0, timeout);

            g_PdefState_1634F44F0 = 5;
            buf.FreeBuf();
        }
        else if (g_PdefState_1634F44F0 == 3)
        {
            CUtlBuffer& buf = sharedBuf;
            buf.Init();
            Pdef_AppendHeader_14035CBD0(&buf, "upload", g_PdefArg_1634F44F8);
            int len = *reinterpret_cast<const volatile int*>(&g_PdefDataLen_1634F4618);
            WriteFormContents_140328300(&buf, "upload", g_PdefData_1634F4600, len);
            CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY--\r\n\r\n\r\n");

            int timeout = g_UploadTimeoutCvar_1418758F8->m_nValue;
            g_PdefTimeout_1634F4624 = timeout;
            const char* host = GetConVarString(g_HostCvar_141740348, "");

            HttpSendRequest_14032A310(
                &g_PdefHandle_1634F4620, Pdef_QueryCallback_14035CCF0, host, 0,
                "POST", nullptr, "pdef.php?qt=deffile&",
                0, nullptr, buf.m_pMemory, static_cast<int>(buf.m_Put),
                1, Pdef_QueryCallback_14035CCF0, nullptr,
                nullptr, 0, 0, timeout);

            g_PdefState_1634F44F0 = 4;
            buf.FreeBuf();
        }
    }

    ReleaseSRWLockExclusive(g_PdefLock_163597600);
}
