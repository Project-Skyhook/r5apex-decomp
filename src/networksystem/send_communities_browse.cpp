// @decomp-ltcg
// Network system: HTTP POST helper for browsing communities.
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace NetworkCommunitiesBrowse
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

struct HttpRequestSlot
{
    u8 pad00[0x04];
    u32 m_nHandle;
    u8 pad08[0x570];
};

struct HttpSlotState
{
    u32 m_nState;
};

struct HttpHandleTable
{
    u8 pad00[0x08];
    HttpSlotState* m_pState;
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

struct BrowseFilter
{
    char m_szName[0x40];
    char m_szClanTag[0x10];
    u8 m_nCategory;
    u8 m_nCompetitive;
    u8 m_nOpen;
    u8 m_nMicPref;
    char m_szPlaytime[0x20];
    int m_nPage;
    int m_nMinMembers;
};

extern "C"
{
extern const char* g_Hardware_141302DD0;
extern const char* g_Categories_14171A4F0[];
extern const char* g_Types_14171A520[];
extern const char* g_Mics_14171A540[];
extern const char* g_Open_14171A580[];
extern ConVarRef g_DcCvar_14173D188;
extern ConVarRef g_EnvCvar_1418710F8;
extern ConVarRef g_SecTokenCvar_1418708D8;
extern ConVarRef g_HostCvar_141870838;
extern ConVarIntParent* g_UgcRestricted_1418455E8;
extern ConVarIntParent* g_RepCvar_14173A2B8;
extern ConVarIntParent* g_NotMineCvar_14186FFB8;
extern volatile bool g_DefaultUgcRestricted_1634F16A1;
extern int g_BrowseHandle_1418465C8;
extern HttpRequestSlot g_HttpSlots_14C064490[];
extern HttpHandleTable g_HttpTable_14C113490[];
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
extern void ResponseCallback_140329F50();
extern Allocator* GetAllocator_140462930();

extern __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
}

struct Unused {};
using Callback = void (*)();
extern "C" {
// The request dispatcher consumes RCX, R8 and stack slots 5, 7-16 and 18.
void HttpSendRequest_14032A310(int*, Unused, const char*, Unused, const char*, Unused,
    const char*, int, const char*, const void*, int, int, Callback, char*, char*, int, Unused, int);

static DECOMP_NOINLINE void Request_14032A310(int* handle, Unused, const char* host, Unused,
    const char* method, Unused, const char* path, int mode, const char* headers, const void* body,
    int length, int flags, Callback callback, char* modified, char* etag, int priority, Unused, int timeout)
{
    HttpSendRequest_14032A310(handle, {}, host, {}, method, {}, path, mode, headers,
        body, length, flags, callback, modified, etag, priority, {}, timeout);
}
}

// Keep the general request entry point available for callers with a body.
extern "C" __declspec(dllexport) DECOMP_NOINLINE void Communities_SubmitForm(int* handle, const char* host, const char* method,
    const char* path, int mode, const char* headers, const void* body, int length, int flags,
    Callback callback, char* modified, char* etag, int priority, int timeout)
{
    Request_14032A310(handle, {}, host, {}, method, {}, path, mode, headers, body, length, flags,
        callback, modified, etag, priority, {}, timeout);
}

static FORCEINLINE const char* GetConVarString(const ConVarRef& cv, const char* fallback)
{
    if (cv.m_nFlags & 0x1000)
        return "FCVAR_NEVER_AS_STRING";
    const char* s = cv.m_pParent->m_pszString;
    return s ? s : fallback;
}
static FORCEINLINE bool IsRequestPending(u32 handle)
{
    u32 idx = handle & 0xFFFFu;
    if (idx <= 0x200u && g_HttpSlots_14C064490[idx].m_nHandle == handle)
    {
        HttpHandleTable* entry = &g_HttpTable_14C113490[idx];
        if (entry && entry->m_pState->m_nState != 2)
            return true;
    }
    return false;
}
} // namespace NetworkCommunitiesBrowse

using namespace NetworkCommunitiesBrowse;

// @decomp va=0x140325e40 symbol=SendCommunitiesBrowse_140325E40 status=cleaned name=SendCommunitiesBrowse subsys=network
extern "C" __declspec(dllexport) DECOMP_NOINLINE void SendCommunitiesBrowse_140325E40(const BrowseFilter* filter)
{
    if (IsRequestPending(g_BrowseHandle_1418465C8))
        return;

    const char* hardware = g_Hardware_141302DD0;

    CUtlBuffer buf(5);

    EnterCriticalSection(g_LangLock_1641E4900);
    const char* language = EbisuSDK_GetLanguage_140465100();
    LeaveCriticalSection(g_LangLock_1641E4900);

    AppendMultipartField_140328590(&buf, "language", language);
    AppendMultipartField_140328590(&buf, "dc", GetConVarString(g_DcCvar_14173D188, ""));
    AppendMultipartField_140328590(&buf, "category", g_Categories_14171A4F0[filter->m_nCategory]);
    AppendMultipartField_140328590(&buf, "competitive", g_Types_14171A520[filter->m_nCompetitive]);
    AppendMultipartField_140328590(&buf, "open", g_Open_14171A580[filter->m_nOpen]);
    AppendMultipartField_140328590(&buf, "playtime", filter->m_szPlaytime);
    AppendMultipartField_140328590(&buf, "micPref", g_Mics_14171A540[filter->m_nMicPref]);
    AppendMultipartField_140328590(&buf, "name", filter->m_szName);
    AppendMultipartField_140328590(&buf, "clantag", filter->m_szClanTag);
    AppendMultipartField_140328590(&buf, "env", GetConVarString(g_EnvCvar_1418710F8, ""));
    AppendMultipartField_140328590(&buf, "3pToken", "");
    AppendMultipartField_140328590(&buf, "NucleusToken", g_NucleusToken_1634F31D8);
    AppendMultipartField_140328590(&buf, "securityToken", GetConVarString(g_SecTokenCvar_1418708D8, ""));
    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY--\r\n\r\n\r\n");

    int rawUgc = g_UgcRestricted_1418455E8->m_nValue;
    bool ugcRestricted = (rawUgc >= 0) ? (rawUgc != 0) : g_DefaultUgcRestricted_1634F16A1;
    bool rep = (*reinterpret_cast<const volatile int*>(&g_RepCvar_14173A2B8->m_nValue) != 0);

    char url[512];
    Format_14047CBE0(
        url, sizeof(url),
        "communities.php?qt=communities-browse&browseall=1&start=%i&max=%i&hardware=%s&uid=%s&cprot=%i&ver=%i&timezoneOffset=%i&notmine=%i&minMembers=%i&ugc=%i&rep=%i",
        filter->m_nPage * 17, 17, hardware, g_Uid_16710A748,
        7, 57, GetTimezoneOffsetMinutes_14031E980(),
        g_NotMineCvar_14186FFB8->m_nValue != 0, filter->m_nMinMembers,
        !ugcRestricted, rep);

    const char* host = GetConVarString(g_HostCvar_141870838, "");

    Request_14032A310(
        &g_BrowseHandle_1418465C8, {}, host, {},
        "POST", {}, url,
        0, nullptr, buf.m_pMemory, static_cast<int>(buf.m_Put),
        1, ResponseCallback_140329F50, nullptr,
        nullptr, 0, {}, -1);

    if (buf.m_nGrowSize >= 0 && buf.m_pMemory)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = GetAllocator_140462930();
        g_Allocator_14D40B538->vtable->Free(g_Allocator_14D40B538, buf.m_pMemory);
    }
}
