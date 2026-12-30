// @decomp-ltcg
// Network system: HTTP POST helper for creating a party.
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace PartyCreateParty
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
extern const char* g_InviteTypes_141301138[];
extern ConVarRef g_PidCvar_141742478;
extern ConVarRef g_EnvCvar_1418710F8;
extern ConVarRef g_NameCvar_1418404E8;
extern ConVarRef g_DcCvar_14173D188;
extern ConVarRef g_SecTokenCvar_1418708D8;
extern ConVarRef g_PrivacyCvar_1418729C8;
extern ConVarRef g_HostCvar_141870798;
extern ConVarIntParent* g_DurationCvar_1418726B8;
extern u32 g_PartyHandle_1418604B8;
extern char g_InviteRoom_14C198A40[];
extern char g_NucleusToken_1634F31D8[];
extern char g_Uid_16710A748[];
extern u8 g_LangLock_1641E4900[];
extern Allocator* g_Allocator_14D40B538;

extern bool Engine_ReturnFalse_1401F9930(CUtlBuffer*, ptrdiff_t);
extern bool CUtlBuffer_EnsurePutCapacity_14047F000(CUtlBuffer*, ptrdiff_t);
extern void AppendMultipartField_140328590(CUtlBuffer*, const char*, const char*);
extern void CUtlBuffer_Printf_14047EEA0(CUtlBuffer*, const char*, ...);
extern void HttpCancelRequest_14032A670(u32 handle);
extern const char* EbisuSDK_GetLanguage_140465100();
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
} // namespace PartyCreateParty

using namespace PartyCreateParty;

extern "C" __declspec(dllexport) void Keep_HttpSendRequest_14032A310_Ref(
    u32* handle, void (*unusedCb)(void*), const char* host, int unused2,
    const char* method, const char* unused3, const char* url,
    int flags, const char* headers, const void* body, int bodyLen,
    int isMultipart, void (*callback)(void*), void* userData,
    void* userData2, int priority, u64 unused4, int timeout)
{
    PartyCreateParty::HttpSendRequest_14032A310(
        handle, unusedCb, host, unused2, method, unused3, url, flags,
        headers, body, bodyLen, isMultipart, callback, userData,
        userData2, priority, unused4, timeout);
}

// @decomp va=0x140332c40 symbol=Party_CreateParty_140332C40 status=cleaned name=sub_140332c40 subsys=network
extern "C" __declspec(dllexport) DECOMP_NOINLINE void Party_CreateParty_140332C40(const u8* pParty)
{
    HttpCancelRequest_14032A670(g_PartyHandle_1418604B8);

    const char* pid = GetConVarString(g_PidCvar_141742478, "");
    const char* hardware = g_Hardware_141302DD0;

    CUtlBuffer buf(5);

    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY\r\n");
    CUtlBuffer_Printf_14047EEA0(&buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "ver");
    CUtlBuffer_Printf_14047EEA0(&buf, "%lld\r\n", 57LL);
    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY\r\n");
    CUtlBuffer_Printf_14047EEA0(&buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "nprot");
    CUtlBuffer_Printf_14047EEA0(&buf, "%lld\r\n", 529LL);
    int numSlots = *reinterpret_cast<const int*>(pParty + 0xEFE0);
    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY\r\n");
    CUtlBuffer_Printf_14047EEA0(&buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "numSlots");
    CUtlBuffer_Printf_14047EEA0(&buf, "%lld\r\n", static_cast<long long>(numSlots));
    AppendMultipartField_140328590(&buf, "env", GetConVarString(g_EnvCvar_1418710F8, ""));
    AppendMultipartField_140328590(&buf, "name", GetConVarString(g_NameCvar_1418404E8, ""));
    AppendMultipartField_140328590(&buf, "dc", GetConVarString(g_DcCvar_14173D188, ""));

    EnterCriticalSection(g_LangLock_1641E4900);
    const char* language = EbisuSDK_GetLanguage_140465100();
    LeaveCriticalSection(g_LangLock_1641E4900);

    AppendMultipartField_140328590(&buf, "language", language);
    int inviteType = *reinterpret_cast<const int*>(pParty + 0x110);
    AppendMultipartField_140328590(&buf, "inviteType", g_InviteTypes_141301138[inviteType]);
    AppendMultipartField_140328590(&buf, "3pToken", "");
    AppendMultipartField_140328590(&buf, "NucleusToken", g_NucleusToken_1634F31D8);
    AppendMultipartField_140328590(&buf, "securityToken", GetConVarString(g_SecTokenCvar_1418708D8, ""));

    if (*reinterpret_cast<const int*>(pParty + 0x110) == 0)
    {
        AppendMultipartField_140328590(&buf, "room", reinterpret_cast<const char*>(pParty + 0xEFE4));
    }
    else
    {
        AppendMultipartField_140328590(&buf, "playlist", reinterpret_cast<const char*>(pParty + 0xF024));
        AppendMultipartField_140328590(&buf, "inviteRoom", g_InviteRoom_14C198A40);
        int duration = g_DurationCvar_1418726B8->m_nValue;
        CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY\r\n");
        CUtlBuffer_Printf_14047EEA0(&buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "duration");
        CUtlBuffer_Printf_14047EEA0(&buf, "%lld\r\n", static_cast<long long>(duration));
    }

    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY--\r\n\r\n\r\n");

    const char* privacy = GetConVarString(g_PrivacyCvar_1418729C8, "");
    char url[512];
    Format_14047CBE0(
        url, sizeof(url),
        "party.php?qt=party-create&type=createParty&numSlots=%i&hardware=%s&uid=%s&pid=%s&change=%i&cprot=%i&privacy=%s",
        *reinterpret_cast<const int*>(pParty + 0xEFE0), hardware, g_Uid_16710A748, pid,
        *reinterpret_cast<const int*>(pParty + 0xEE10), 7, privacy);

    const char* host = GetConVarString(g_HostCvar_141870798, "");

    HttpSendRequest_14032A310(
        &g_PartyHandle_1418604B8, ResponseCallback_140329F50, host, 0,
        "POST", nullptr, url,
        0, nullptr, buf.m_pMemory, static_cast<int>(buf.m_Put),
        1, ResponseCallback_140329F50, nullptr,
        nullptr, 0, 0, 100);

    if (buf.m_nGrowSize >= 0 && buf.m_pMemory)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = GetAllocator_140462930();
        g_Allocator_14D40B538->vtable->Free(g_Allocator_14D40B538, buf.m_pMemory);
    }
}
