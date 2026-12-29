// @decomp-ltcg
// Network system: community and message report HTTP POST helpers.
#include "tier0/platform.h"

namespace NetworkReport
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

struct Allocator
{
    AllocatorVTable* vtable;
};

struct ConVarParent
{
    u8 pad00[0x58];
    const char* m_pszString;
};

struct ConVarRef
{
    int m_nFlags;
    u8 pad04[0x0c];
    ConVarParent* m_pParent;
};

struct CUtlBuffer;
extern "C" bool Engine_ReturnFalse_1401F9930(CUtlBuffer*, ptrdiff_t);
extern "C" bool CUtlBuffer_EnsurePutCapacity_14047F000(CUtlBuffer*, ptrdiff_t);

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

    FORCEINLINE CUtlBuffer(int flags)
    {
        m_pMemory = nullptr;
        m_nAllocationCount = 0;
        m_nGrowSize = 0;
        m_nTab = 0;
        m_GetOverflowFunc = Engine_ReturnFalse_1401F9930;
        m_PutOverflowFunc = CUtlBuffer_EnsurePutCapacity_14047F000;
        m_Swap = false;
        m_BigEndian = false;
        m_Error = 0;
        m_Flags = static_cast<u8>(flags);
        m_Get = 0;
        m_Put = 0;
        m_nOffset = 0;
        m_nMaxPut = -1;
        Terminate(0);
    }

    FORCEINLINE bool CheckPut(ptrdiff_t size)
    {
        if ((m_Error & 1) || (m_Flags & 8))
            return false;
        if (m_Put < m_nOffset || m_nAllocationCount < m_Put - m_nOffset + size)
        {
            if (!m_PutOverflowFunc(this, size))
            {
                m_Error |= 1;
                return false;
            }
        }
        return true;
    }

    FORCEINLINE void Terminate(ptrdiff_t end)
    {
        if (end > m_nMaxPut)
        {
            if (!(m_Flags & 8) && !(m_Error & 1))
            {
                if (CheckPut(1))
                    m_pMemory[end - m_nOffset] = 0;
                else
                    m_Error &= ~1;
            }
            m_nMaxPut = end;
        }
    }
};

extern "C"
{
extern const char* g_Hardware_141302DD0;
extern ConVarRef g_EnvCvar_1418710F8;
extern ConVarRef g_SecTokenCvar_1418708D8;
extern ConVarRef g_HostCvar_141870838;
extern char g_NucleusToken_1634F31D8[];
extern char g_Uid_16710A748[];
extern u8 g_LangLock_1641E4900[];
extern Allocator* g_Allocator_14D40B538;

extern bool Engine_ReturnFalse_1401F9930(CUtlBuffer*, ptrdiff_t);
extern bool CUtlBuffer_EnsurePutCapacity_14047F000(CUtlBuffer*, ptrdiff_t);
extern void AppendMultipartField_140328590(CUtlBuffer*, const char*, const char*);
extern void CUtlBuffer_Printf_14047EEA0(CUtlBuffer*, const char*, ...);
extern const char* EbisuSDK_GetLanguage_140465100();
extern int GetTimezoneOffsetMinutes_14031E980();
extern int Format_14047CBE0(char*, size_t, const char*, ...);
extern void ResponseCallback_140329F50(void*);
extern Allocator* GetAllocator_140462930();

extern __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
}

// Non-annotated callee stub mirroring live parameters under LTCG.
extern "C" volatile uintptr_t g_LiveParamSink;
static DECOMP_NOINLINE void HttpSendRequest_14032A310(
    u32* handle, int unused1, const char* host, int unused2,
    const char* method, const char* unused3, const char* url,
    int flags, const char* headers, const void* body, int bodyLen,
    int isMultipart, void (*callback)(void*), void* userData,
    void* userData2, int priority, u64 unused4, int timeout)
{
    (void)unused1;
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

static FORCEINLINE void SendReport(int id, int severity, const char* urlFmt)
{
    const char* hardware = g_Hardware_141302DD0;

    CUtlBuffer buf(5);

    AppendMultipartField_140328590(&buf, "env", GetConVarString(g_EnvCvar_1418710F8, ""));
    AppendMultipartField_140328590(&buf, "3pToken", "");
    AppendMultipartField_140328590(&buf, "NucleusToken", g_NucleusToken_1634F31D8);
    AppendMultipartField_140328590(&buf, "securityToken",
        (g_SecTokenCvar_1418708D8.m_nFlags & 0x1000) ? "FCVAR_NEVER_AS_STRING" :
        (g_SecTokenCvar_1418708D8.m_pParent->m_pszString ? g_SecTokenCvar_1418708D8.m_pParent->m_pszString : ""));
    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY--\r\n\r\n\r\n");

    EnterCriticalSection(g_LangLock_1641E4900);
    const char* language = EbisuSDK_GetLanguage_140465100();
    LeaveCriticalSection(g_LangLock_1641E4900);

    int tz = GetTimezoneOffsetMinutes_14031E980();

    char url[512];
    Format_14047CBE0(url, sizeof(url), urlFmt, severity, id, hardware, g_Uid_16710A748, language, 7, 0x39, tz);

    const char* host = (g_HostCvar_141870838.m_nFlags & 0x1000) ? "FCVAR_NEVER_AS_STRING" :
        (g_HostCvar_141870838.m_pParent->m_pszString ? g_HostCvar_141870838.m_pParent->m_pszString : "");

    u32 handle;
    HttpSendRequest_14032A310(
        &handle, 0, host, 0,
        "POST", nullptr, url,
        0, nullptr, buf.m_pMemory, static_cast<int>(buf.m_Put),
        1, ResponseCallback_140329F50, nullptr,
        nullptr, 0, 0, -1);

    if (buf.m_nGrowSize >= 0 && buf.m_pMemory)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = GetAllocator_140462930();
        g_Allocator_14D40B538->vtable->Free(g_Allocator_14D40B538, buf.m_pMemory);
    }
}
} // namespace NetworkReport

// External anchor preserving ABI stack layout for the LTCG callee stub.
extern "C" __declspec(dllexport) void Keep_HttpSendRequest_14032A310_Ref(
    u32* handle, int unused1, const char* host, int unused2,
    const char* method, const char* unused3, const char* url,
    int flags, const char* headers, const void* body, int bodyLen,
    int isMultipart, void (*callback)(void*), void* userData,
    void* userData2, int priority, u64 unused4, int timeout)
{
    NetworkReport::HttpSendRequest_14032A310(
        handle, unused1, host, unused2, method, unused3, url, flags,
        headers, body, bodyLen, isMultipart, callback, userData,
        userData2, priority, unused4, timeout);
}

// @decomp va=0x140326f20 symbol=SendCommunitiesReport_140326F20 status=cleaned name=SendCommunitiesReport subsys=network
extern "C" __declspec(dllexport) DECOMP_NOINLINE void SendCommunitiesReport_140326F20(int id, int severity)
{
    NetworkReport::SendReport(
        id, severity,
        "communities.php?qt=communities-report&report=1&severity=%i&id=%i&hardware=%s&uid=%s&language=%s&cprot=%i&ver=%i&timezoneOffset=%i");
}

// @decomp va=0x140327230 symbol=SendMessagesReport_140327230 status=cleaned name=SendMessagesReport subsys=network
extern "C" __declspec(dllexport) DECOMP_NOINLINE void SendMessagesReport_140327230(int id, int severity)
{
    NetworkReport::SendReport(
        id, severity,
        "messages.php?qt=messages-report&report=1&severity=%i&id=%i&hardware=%s&uid=%s&language=%s&cprot=%i&ver=%i&timezoneOffset=%i");
}
