#include "tier0/index_bits.h"
// @decomp-ltcg
// Network system: HTTP POST helper for updating party state on the server.
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace PartyUpdatePartyOnServer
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

    FORCEINLINE ~CUtlBuffer()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                if (!GetGlobalAllocator())
                    SetGlobalAllocator(GetAllocator_140462930());
                GetGlobalAllocator()->vtable->Free(GetGlobalAllocator(), m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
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

    static Allocator* GetGlobalAllocator();
    static void SetGlobalAllocator(Allocator*);
};

extern "C"
{
extern const char* g_Hardware_141302DD0;
extern const char* g_VoiceChannels_141300AB8[];
extern ConVarRef g_PidCvar_141742478;
extern ConVarRef g_SecTokenCvar_1418708D8;
extern ConVarRef g_HostCvar_141870798;
extern ConVarIntParent* g_TrackCvar_141871068;
extern u32 g_PartyHandle_1418604B8;
extern char g_NucleusToken_1634F31D8[];
extern char g_Uid_16710A748[];
extern Allocator* g_Allocator_14D40B538;

extern bool Engine_ReturnFalse_1401F9930(CUtlBuffer*, ptrdiff_t);
extern bool CUtlBuffer_EnsurePutCapacity_14047F000(CUtlBuffer*, ptrdiff_t);
extern void AppendMultipartField_140328590(CUtlBuffer*, const char*, const char*);
extern void CUtlBuffer_Printf_14047EEA0(CUtlBuffer*, const char*, ...);
extern const char* FormatKey_1403280D0(char*, const char*, int);
extern int Format_14047CBE0(char*, size_t, const char*, ...);
extern void TrackPartyEvent_140327BC0(CUtlBuffer*);
extern void ResponseCallback_140329F50(void*);
extern Allocator* GetAllocator_140462930();
}

Allocator* CUtlBuffer::GetGlobalAllocator() { return g_Allocator_14D40B538; }
void CUtlBuffer::SetGlobalAllocator(Allocator* a) { g_Allocator_14D40B538 = a; }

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
} // namespace PartyUpdatePartyOnServer

using namespace PartyUpdatePartyOnServer;

extern "C" __declspec(dllexport) void Keep_HttpSendRequest_14032A310_Ref(
    u32* handle, void (*unusedCb)(void*), const char* host, int unused2,
    const char* method, const char* unused3, const char* url,
    int flags, const char* headers, const void* body, int bodyLen,
    int isMultipart, void (*callback)(void*), void* userData,
    void* userData2, int priority, u64 unused4, int timeout)
{
    PartyUpdatePartyOnServer::HttpSendRequest_14032A310(
        handle, unusedCb, host, unused2, method, unused3, url, flags,
        headers, body, bodyLen, isMultipart, callback, userData,
        userData2, priority, unused4, timeout);
}

// @decomp va=0x1403319c0 symbol=Party_UpdatePartyOnServer_1403319C0 status=cleaned name=sub_1403319c0 subsys=network
extern "C" __declspec(dllexport) DECOMP_NOINLINE void Party_UpdatePartyOnServer_1403319C0(const u8* pParty)
{
    const char* pid = GetConVarString(g_PidCvar_141742478, "");
    const char* hardware = g_Hardware_141302DD0;

    CUtlBuffer buf(5);

    AppendMultipartField_140328590(&buf, "room", reinterpret_cast<const char*>(pParty + 0xF2B8));
    AppendMultipartField_140328590(&buf, "playlist", reinterpret_cast<const char*>(pParty + 0xF024));
    int numSlots = *reinterpret_cast<const int*>(pParty + 0xEFE0);
    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY\r\n");
    CUtlBuffer_Printf_14047EEA0(&buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "numSlots");
    CUtlBuffer_Printf_14047EEA0(&buf, "%lld\r\n", static_cast<long long>(numSlots));
    int voiceChannel = *reinterpret_cast<const int*>(pParty + 0xF064);
    AppendMultipartField_140328590(&buf, "voiceChannel", g_VoiceChannels_141300AB8[voiceChannel]);
    AppendMultipartField_140328590(&buf, "serverAddr", reinterpret_cast<const char*>(pParty + 0xF068));
    u16 s2sPort = *reinterpret_cast<const u16*>(pParty + 0xF0E0);
    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY\r\n");
    CUtlBuffer_Printf_14047EEA0(&buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "s2sPort");
    CUtlBuffer_Printf_14047EEA0(&buf, "%lld\r\n", static_cast<long long>(s2sPort));
    AppendMultipartField_140328590(&buf, "serverKey", reinterpret_cast<const char*>(pParty + 0xF0AC));
    int reservation = *reinterpret_cast<const int*>(pParty + 0xF0A8);
    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY\r\n");
    CUtlBuffer_Printf_14047EEA0(&buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "reservation");
    CUtlBuffer_Printf_14047EEA0(&buf, "%lld\r\n", static_cast<long long>(reservation));
    int instanceType = *reinterpret_cast<const int*>(pParty + 0xF0DC);
    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY\r\n");
    CUtlBuffer_Printf_14047EEA0(&buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "instanceType");
    CUtlBuffer_Printf_14047EEA0(&buf, "%lld\r\n", static_cast<long long>(instanceType));
    AppendMultipartField_140328590(&buf, "searchStatus", reinterpret_cast<const char*>(pParty + 0xEE1D));

    char keyBuf[32];
    for (int i = 0; static_cast<unsigned>(i) < 6u; ++i)
    {
        const char* key = FormatKey_1403280D0(keyBuf, "searchParam%i", i + 1);
        AppendMultipartField_140328590(&buf, key, reinterpret_cast<const char*>(pParty + 0xEE5D) + (static_cast<ptrdiff_t>(i) << 6));
    }

    AppendMultipartField_140328590(&buf, "3pToken", "");
    AppendMultipartField_140328590(&buf, "NucleusToken", g_NucleusToken_1634F31D8);
    AppendMultipartField_140328590(&buf, "securityToken", GetConVarString(g_SecTokenCvar_1418708D8, ""));
    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY--\r\n\r\n\r\n");

    char url[512];
    Format_14047CBE0(
        url, sizeof(url),
        "party.php?qt=party-update&type=updateParty&hardware=%s&uid=%s&pid=%s&searching=%i&change=%i&loadidx=%i",
        hardware, g_Uid_16710A748, pid,
        static_cast<int>(pParty[0xEE1C]),
        *reinterpret_cast<const int*>(pParty + 0xEE14),
        *reinterpret_cast<const int*>(pParty + 0xEE18));

    const char* host = GetConVarString(g_HostCvar_141870798, "");

    HttpSendRequest_14032A310(
        &g_PartyHandle_1418604B8, ResponseCallback_140329F50, host, 0,
        "POST", nullptr, url,
        0, nullptr, buf.m_pMemory, static_cast<int>(buf.m_Put),
        1, ResponseCallback_140329F50, nullptr,
        nullptr, 0, 0, -1);

    if (g_TrackCvar_141871068->m_nValue != IndexOps::ThroughCarry(0))
    {
        CUtlBuffer tbuf(5);
        AppendMultipartField_140328590(&tbuf, "trackingContext", "client:Party_UpdatePartyOnServer");
        int changeNum = *reinterpret_cast<const int*>(pParty + 0xEE10);
        CUtlBuffer_Printf_14047EEA0(&tbuf, "--------------0xKhTmLbOuNdArY\r\n");
        CUtlBuffer_Printf_14047EEA0(&tbuf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "t_changeNum");
        CUtlBuffer_Printf_14047EEA0(&tbuf, "%lld\r\n", static_cast<long long>(changeNum));
        if (g_TrackCvar_141871068->m_nValue != 0)
            TrackPartyEvent_140327BC0(&tbuf);
    }
}
