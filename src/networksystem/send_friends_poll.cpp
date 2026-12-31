// @decomp-flags: /fp:precise
// @decomp-ltcg
// Network system: HTTP POST helper for fetching friends list.
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace NetworkFriendsPoll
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

struct ConVarFloatParent
{
    u8 pad00[0x68];
    float m_flValue;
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

extern "C"
{
extern const char* g_Hardware_141302DD0;
extern ConVarRef g_CheckCvar_141874308;
extern ConVarFloatParent* g_IntervalCvar_141874278;
extern ConVarRef g_EnvCvar_1418710F8;
extern ConVarRef g_SecTokenCvar_1418708D8;
extern ConVarRef g_HostCvar_141870838;
extern u32 g_FriendsHandle_1699EDCEC;
extern float g_LastPollTime_1696A9E74;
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
extern double Plat_FloatTime_140466C00();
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
} // namespace NetworkFriendsPoll

using namespace NetworkFriendsPoll;

extern "C" __declspec(dllexport) void Keep_HttpSendRequest_14032A310_Ref(
    u32* handle, void (*unusedCb)(void*), const char* host, int unused2,
    const char* method, const char* unused3, const char* url,
    int flags, const char* headers, const void* body, int bodyLen,
    int isMultipart, void (*callback)(void*), void* userData,
    void* userData2, int priority, u64 unused4, int timeout)
{
    NetworkFriendsPoll::HttpSendRequest_14032A310(
        handle, unusedCb, host, unused2, method, unused3, url, flags,
        headers, body, bodyLen, isMultipart, callback, userData,
        userData2, priority, unused4, timeout);
}

// @decomp va=0x14033d030 symbol=SendFriendsPoll_14033D030 status=cleaned name=sub_14033d030 subsys=network
extern "C" __declspec(dllexport) DECOMP_NOINLINE void SendFriendsPoll_14033D030()
{
    float now = static_cast<float>(Plat_FloatTime_140466C00());

    if (*GetConVarString(g_CheckCvar_141874308, "") == '\0')
        return;

    u32 h = g_FriendsHandle_1699EDCEC;
    u32 idx = h & 0xFFFFu;
    if (idx <= 0x200u && g_HttpSlots_14C064490[idx].m_nHandle == h)
    {
        HttpHandleTable* entry = &g_HttpTable_14C113490[idx];
        if (entry && entry->m_pState->m_nState != 2)
            return;
    }

    if (now - g_LastPollTime_1696A9E74 < g_IntervalCvar_141874278->m_flValue)
        return;

    g_LastPollTime_1696A9E74 = now;

    const char* hardware = g_Hardware_141302DD0;

    CUtlBuffer buf(5);

    AppendMultipartField_140328590(&buf, "env", GetConVarString(g_EnvCvar_1418710F8, ""));
    AppendMultipartField_140328590(&buf, "3pToken", "");
    AppendMultipartField_140328590(&buf, "NucleusToken", g_NucleusToken_1634F31D8);
    AppendMultipartField_140328590(&buf, "securityToken", GetConVarString(g_SecTokenCvar_1418708D8, ""));
    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY--\r\n\r\n\r\n");

    EnterCriticalSection(g_LangLock_1641E4900);
    const char* language = EbisuSDK_GetLanguage_140465100();
    LeaveCriticalSection(g_LangLock_1641E4900);

    char url[512];
    Format_14047CBE0(
        url, sizeof(url),
        "user.php?qt=friends&friends=1&hardware=%s&uid=%s&language=%s&ver=%i",
        hardware, g_Uid_16710A748, language, 57);

    const char* host = GetConVarString(g_HostCvar_141870838, "");

    HttpSendRequest_14032A310(
        &g_FriendsHandle_1699EDCEC, ResponseCallback_140329F50, host, 0,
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
