// @decomp-ltcg
// Network system: HTTP POST helper for user trackinfo.
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace NetworkUserTrackInfo
{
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

struct CUtlBuffer
{
    u8* m_pMemory;
    ptrdiff_t m_nAllocationCount;
    ptrdiff_t m_nGrowSize;
    ptrdiff_t m_Get;
    ptrdiff_t m_Put;
};

extern "C"
{
extern const char* g_Hardware_141302DD0;
extern ConVarRef g_EnvCvar_1418710F8;
extern ConVarRef g_SecTokenCvar_1418708D8;
extern ConVarRef g_HostCvar_141736868;
extern char g_NucleusToken_1634F31D8[];
extern char g_Uid_16710A748[];
extern u8 g_LangLock_1641E4900[];

extern void AppendMultipartField_140328590(CUtlBuffer*, const char*, const char*);
extern void CUtlBuffer_Printf_14047EEA0(CUtlBuffer*, const char*, ...);
extern const char* EbisuSDK_GetLanguage_140465100();
extern int GetTimezoneOffsetMinutes_14031E980();
extern int Format_14047CBE0(char*, size_t, const char*, ...);
extern void ResponseCallback_140329F50(void*);

extern __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
}

extern "C" volatile uintptr_t g_LiveParamSink;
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
} // namespace NetworkUserTrackInfo

using namespace NetworkUserTrackInfo;

extern "C" __declspec(dllexport) void Keep_HttpSendRequest_14032A310_Ref(
    u32* handle, void (*unusedCb)(void*), const char* host, int unused2,
    const char* method, const char* unused3, const char* url,
    int flags, const char* headers, const void* body, int bodyLen,
    int isMultipart, void (*callback)(void*), void* userData,
    void* userData2, int priority, u64 unused4, int timeout)
{
    NetworkUserTrackInfo::HttpSendRequest_14032A310(
        handle, unusedCb, host, unused2, method, unused3, url, flags,
        headers, body, bodyLen, isMultipart, callback, userData,
        userData2, priority, unused4, timeout);
}

// @decomp va=0x140327bc0 symbol=SendUserTrackInfo_140327BC0 status=cleaned name=sub_140327bc0 subsys=network
extern "C" __declspec(dllexport) DECOMP_NOINLINE void SendUserTrackInfo_140327BC0(CUtlBuffer* buf)
{
    const char* hardware = g_Hardware_141302DD0;

    AppendMultipartField_140328590(buf, "env", GetConVarString(g_EnvCvar_1418710F8, ""));
    AppendMultipartField_140328590(buf, "3pToken", "");
    AppendMultipartField_140328590(buf, "NucleusToken", g_NucleusToken_1634F31D8);
    AppendMultipartField_140328590(buf, "securityToken", GetConVarString(g_SecTokenCvar_1418708D8, ""));
    CUtlBuffer_Printf_14047EEA0(buf, "--------------0xKhTmLbOuNdArY--\r\n\r\n\r\n");

    EnterCriticalSection(g_LangLock_1641E4900);
    const char* language = EbisuSDK_GetLanguage_140465100();
    LeaveCriticalSection(g_LangLock_1641E4900);

    int tz = GetTimezoneOffsetMinutes_14031E980();

    char url[512];
    Format_14047CBE0(
        url, sizeof(url),
        "user.php?qt=user-trackinfo&trackInfo=1&hardware=%s&uid=%s&language=%s&ver=%i&timezoneOffset=%i",
        hardware, g_Uid_16710A748, language, 57, tz);

    const char* host = GetConVarString(g_HostCvar_141736868, "");

    int bodyLen = 0;
    const void* body = nullptr;
    if (buf)
    {
        bodyLen = static_cast<int>(buf->m_Put);
        body = buf->m_pMemory;
    }

    u32 handle;
    HttpSendRequest_14032A310(
        &handle, ResponseCallback_140329F50, host, 0,
        "POST", nullptr, url,
        0, nullptr, body, bodyLen,
        1, ResponseCallback_140329F50, nullptr,
        nullptr, 0, 0, -1);
}
