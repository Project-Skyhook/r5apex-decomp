// @decomp-ltcg
// Network system: HTTP POST helper for reporting client disconnect diagnostics.
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace NetworkUserDisconnect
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

struct ConVarRef
{
    int m_nFlags;
    u8 pad04[0x0c];
    ConVarParent* m_pParent;
};

struct NetChan
{
    u8 pad00[0xD8];
    double m_flLastRecv;
    double m_flConnectTime;
    u8 padE8[0x84];
    float m_flTimeout;
    u8 pad170[0x1940];
    u8 m_RemoteAddr[1];
};

struct ClientState
{
    u8 pad00[0x60];
    NetChan* m_pNetChan;
    double m_flChallengeTime;
    int m_nChallengeTry;
    u8 pad74[0x08];
    u8 m_ServerAddr[0x1C];
    int m_nSignonState;
    u8 pad9C[0x274];
    int m_nChallenge;
    u8 m_ChallengeAddr[1];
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
extern ConVarRef g_UidCvar_141840588;
extern ConVarRef g_HostCvar_141739D08;
extern double g_NetTime_14B37C838;
extern Allocator* g_Allocator_14D40B538;

extern bool Engine_ReturnFalse_1401F9930(CUtlBuffer*, ptrdiff_t);
extern bool CUtlBuffer_EnsurePutCapacity_14047F000(CUtlBuffer*, ptrdiff_t);
extern void AppendMultipartField_140328590(CUtlBuffer*, const char*, const char*);
extern void CUtlBuffer_Printf_14047EEA0(CUtlBuffer*, const char*, ...);
extern const char* NetAdr_ToString_140479A80(const void*, int);
extern const u8* LookupServerEntry_140263DD0(const void*);
extern void ResponseCallback_140329F50(void*);
extern Allocator* GetAllocator_140462930();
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

static FORCEINLINE void AppendIntField(CUtlBuffer* buf, const char* name, int value)
{
    CUtlBuffer_Printf_14047EEA0(buf, "--------------0xKhTmLbOuNdArY\r\n");
    CUtlBuffer_Printf_14047EEA0(buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", name);
    CUtlBuffer_Printf_14047EEA0(buf, "%lld\r\n", static_cast<long long>(value));
}

static FORCEINLINE void AppendFloatField(CUtlBuffer* buf, const char* name, float value)
{
    CUtlBuffer_Printf_14047EEA0(buf, "--------------0xKhTmLbOuNdArY\r\n");
    CUtlBuffer_Printf_14047EEA0(buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", name);
    CUtlBuffer_Printf_14047EEA0(buf, "%f\r\n", value);
}
} // namespace NetworkUserDisconnect

using namespace NetworkUserDisconnect;

extern "C" __declspec(dllexport) void Keep_HttpSendRequest_14032A310_Ref(
    u32* handle, void (*unusedCb)(void*), const char* host, int unused2,
    const char* method, const char* unused3, const char* url,
    int flags, const char* headers, const void* body, int bodyLen,
    int isMultipart, void (*callback)(void*), void* userData,
    void* userData2, int priority, u64 unused4, int timeout)
{
    NetworkUserDisconnect::HttpSendRequest_14032A310(
        handle, unusedCb, host, unused2, method, unused3, url, flags,
        headers, body, bodyLen, isMultipart, callback, userData,
        userData2, priority, unused4, timeout);
}

// @decomp va=0x1402d4790 symbol=SendUserDisconnect_1402D4790 status=cleaned name=sub_1402d4790 subsys=network
extern "C" __declspec(dllexport) DECOMP_NOINLINE void SendUserDisconnect_1402D4790(const ClientState* self)
{
    CUtlBuffer buf(5);

    AppendMultipartField_140328590(&buf, "hw", g_Hardware_141302DD0);
    AppendMultipartField_140328590(&buf, "uid", GetConVarString(g_UidCvar_141840588, ""));
    AppendMultipartField_140328590(&buf, "addr", NetAdr_ToString_140479A80(self->m_ServerAddr, 0));

    const u8* serverEntry = LookupServerEntry_140263DD0(self->m_ServerAddr);
    const char* key = serverEntry ? reinterpret_cast<const char*>(serverEntry + 0x12D0) : "";
    AppendMultipartField_140328590(&buf, "key", key);

    AppendIntField(&buf, "signonState", self->m_nSignonState);
    AppendFloatField(&buf, "netTime", static_cast<float>(g_NetTime_14B37C838));
    AppendMultipartField_140328590(&buf, "challengeAddr", NetAdr_ToString_140479A80(self->m_ChallengeAddr, 0));
    AppendIntField(&buf, "challenge", self->m_nChallenge);
    AppendIntField(&buf, "challengeTry", self->m_nChallengeTry);
    AppendFloatField(&buf, "challengeTime", static_cast<float>(self->m_flChallengeTime));

    if (self->m_pNetChan)
    {
        AppendMultipartField_140328590(&buf, "netchanAddr", NetAdr_ToString_140479A80(self->m_pNetChan->m_RemoteAddr, 0));
        AppendFloatField(&buf, "netchanConnectTime", static_cast<float>(self->m_pNetChan->m_flConnectTime));
        AppendFloatField(&buf, "netchanLastRecv", static_cast<float>(self->m_pNetChan->m_flLastRecv));
        AppendFloatField(&buf, "netchanTimeout", self->m_pNetChan->m_flTimeout);
    }

    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY--\r\n\r\n\r\n");

    const char* host = GetConVarString(g_HostCvar_141739D08, "");

    u32 handle;
    HttpSendRequest_14032A310(
        &handle, ResponseCallback_140329F50, host, 0,
        "POST", nullptr, "/matchhistory/?qt=user-disconnect",
        0, nullptr, buf.m_pMemory, static_cast<int>(buf.m_Put),
        1, ResponseCallback_140329F50, nullptr,
        nullptr, 0, 0, 0);

    if (buf.m_nGrowSize >= 0 && buf.m_pMemory)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = GetAllocator_140462930();
        g_Allocator_14D40B538->vtable->Free(g_Allocator_14D40B538, buf.m_pMemory);
    }
}
