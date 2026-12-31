#include "tier0/index_bits.h"
#include <string.h>
// @decomp-ltcg
// Network system: HTTP POST helper for sending a community admin message.
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace CommunitySendAdminMessage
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

struct CommunityInfo
{
    int m_nId;
    u8 pad04[0x498];
    char m_szRole[6];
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
extern CommunityInfo* g_Community_141845ED8;
extern const char* g_Hardware_141302DD0;
extern ConVarRef g_EnvCvar_1418710F8;
extern ConVarRef g_SecTokenCvar_1418708D8;
extern ConVarRef g_HostCvar_141870838;
extern ConVarIntParent* g_TextRestrictedCvar_141845C28;
extern u8 g_DefaultTextRestricted_1634F16A1;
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

static FORCEINLINE bool RoleEquals(const char* a, const char* b)
{
    for (int i = 0; i < 6; ++i)
        if (a[i] != b[i])
            return false;
    return true;
}
} // namespace CommunitySendAdminMessage

using namespace CommunitySendAdminMessage;

extern "C" __declspec(dllexport) void Keep_HttpSendRequest_14032A310_Ref(
    u32* handle, void (*unusedCb)(void*), const char* host, int unused2,
    const char* method, const char* unused3, const char* url,
    int flags, const char* headers, const void* body, int bodyLen,
    int isMultipart, void (*callback)(void*), void* userData,
    void* userData2, int priority, u64 unused4, int timeout)
{
    CommunitySendAdminMessage::HttpSendRequest_14032A310(
        handle, unusedCb, host, unused2, method, unused3, url, flags,
        headers, body, bodyLen, isMultipart, callback, userData,
        userData2, priority, unused4, timeout);
}

// @decomp va=0x1403211a0 symbol=SendCommunityAdminMessage_1403211A0 status=cleaned name=sub_1403211a0 subsys=network
extern "C" __declspec(dllexport) DECOMP_NOINLINE void SendCommunityAdminMessage_1403211A0(
    int expiresHours, const char* type, const char* text)
{
    CommunityInfo* info = g_Community_141845ED8;
    const char* hardware = g_Hardware_141302DD0;

    if (!info || !info->m_nId)
        return;

    if (!(strcmp(info->m_szRole, "admin") == 0 || strcmp(info->m_szRole, "owner") == 0))
        return;

    CUtlBuffer buf(5);

    long long cid = static_cast<long long>(g_Community_141845ED8->m_nId);
    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY\r\n");
    CUtlBuffer_Printf_14047EEA0(&buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "communityId");
    CUtlBuffer_Printf_14047EEA0(&buf, "%lld\r\n", cid);
    AppendMultipartField_140328590(&buf, "type", type);
    AppendMultipartField_140328590(&buf, "audience", "members");
    AppendMultipartField_140328590(&buf, "text", text);
    AppendMultipartField_140328590(&buf, "env", GetConVarString(g_EnvCvar_1418710F8, ""));
    AppendMultipartField_140328590(&buf, "3pToken", "");
    AppendMultipartField_140328590(&buf, "NucleusToken", g_NucleusToken_1634F31D8);
    AppendMultipartField_140328590(&buf, "securityToken", GetConVarString(g_SecTokenCvar_1418708D8, ""));
    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY--\r\n\r\n\r\n");

    int rawRestricted = g_TextRestrictedCvar_141845C28->m_nValue;
    u8 textRestricted = (rawRestricted >= 0) ? static_cast<u8>(rawRestricted != 0) : g_DefaultTextRestricted_1634F16A1;

    EnterCriticalSection(g_LangLock_1641E4900);
    const char* language = EbisuSDK_GetLanguage_140465100();
    LeaveCriticalSection(g_LangLock_1641E4900);
    int tr = IndexOps::ThroughCarry(textRestricted == 0 ? 1 : 0);

    int tz = GetTimezoneOffsetMinutes_14031E980();

    char url[512];
    Format_14047CBE0(
        url, sizeof(url),
        "messages.php?qt=messages-sendadmin&send=1&hardware=%s&uid=%s&language=%s&expires=%i&timezoneOffset=%i&textAllowed=%i",
        hardware, g_Uid_16710A748, language, expiresHours * 60, tz, tr);

    const char* host = GetConVarString(g_HostCvar_141870838, "");

    u32 handle;
    HttpSendRequest_14032A310(
        &handle, ResponseCallback_140329F50, host, 0,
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
