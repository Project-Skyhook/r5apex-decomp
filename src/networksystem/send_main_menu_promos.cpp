#include "tier0/pointer_bits.h"
// @decomp-flags: /fp:precise
// @decomp-ltcg
// Network system: HTTP POST helper for fetching main menu promos.
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace NetworkMainMenuPromos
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
extern ConVarRef g_HostCvar_141870838;
extern ConVarRef g_EnvCvar_1418710F8;
extern ConVarRef g_SecTokenCvar_1418708D8;
extern ConVarFloatParent* g_IntervalCvar_1418457C8;
extern ConVarIntParent* g_RpakCvar_141845228;
extern u32 g_PromosHandle_1699EDA58;
extern unsigned g_PromosLoaded_14C063684;
extern float g_LastPromosTime_1427D7CC8;
extern HttpRequestSlot g_HttpSlots_14C064490[];
extern HttpHandleTable g_HttpTable_14C113490[];
extern char g_NucleusToken_1634F31D8[];
extern char g_Uid_16710A748[];
extern Allocator* g_Allocator_14D40B538;

extern bool Engine_ReturnFalse_1401F9930(CUtlBuffer*, ptrdiff_t);
extern bool CUtlBuffer_EnsurePutCapacity_14047F000(CUtlBuffer*, ptrdiff_t);
extern void AppendMultipartField_140328590(CUtlBuffer*, const char*, const char*);
extern void CUtlBuffer_Printf_14047EEA0(CUtlBuffer*, const char*, ...);
extern double Plat_FloatTime_140466C00();
DECOMP_NOINLINE u64 V_atoui64_14047C4B0(const char* text)
{
    u64 value = 0;
    if (text[0] == '0' && (text[1] == 'x' || text[1] == 'X'))
    {
        text += 2;
        for (;;)
        {
            u64 c = *text++;
            if (c >= '0' && c <= '9')
                value = (value << 4) + c - '0';
            else if (c >= 'a' && c <= 'f')
                value = (value << 4) + c - 'a' + 10;
            else if (c >= 'A' && c <= 'F')
                value = (value << 4) + c - 'A' + 10;
            else
                return value;
        }
    }
    if (text[0] == 39)
        return text[1];
    for (;;)
    {
        u64 c = *text++;
        if (c < '0' || c > '9')
            return value;
        value = value * 10 + c - '0';
    }
}

extern int GetTimezoneOffsetMinutes_14031E980();
extern const char* EbisuSDK_GetLanguageAlt_140465220();
extern int Format_14047CBE0(char*, size_t, const char*, const char*, const char*, const char*, int, int, int, int);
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
} // namespace NetworkMainMenuPromos

using namespace NetworkMainMenuPromos;

extern "C" __declspec(dllexport) void Keep_HttpSendRequest_14032A310_Ref(
    u32* handle, void (*unusedCb)(void*), const char* host, int unused2,
    const char* method, const char* unused3, const char* url,
    int flags, const char* headers, const void* body, int bodyLen,
    int isMultipart, void (*callback)(void*), void* userData,
    void* userData2, int priority, u64 unused4, int timeout)
{
    NetworkMainMenuPromos::HttpSendRequest_14032A310(
        handle, unusedCb, host, unused2, method, unused3, url, flags,
        headers, body, bodyLen, isMultipart, callback, userData,
        userData2, priority, unused4, timeout);
}

// @decomp va=0x140327540 symbol=SendMainMenuPromos_140327540 status=cleaned name=sub_140327540 subsys=network
extern "C" __declspec(dllexport) DECOMP_NOINLINE bool SendMainMenuPromos_140327540()
{
    float now = static_cast<float>(Plat_FloatTime_140466C00());

    if (V_atoui64_14047C4B0(PointerOps::ThroughSimd(g_Uid_16710A748)) > 1
        && *GetConVarString(g_HostCvar_141870838, "") != '\0')
    {
        u32 h = g_PromosHandle_1699EDA58;
        u32 idx = h & 0xFFFFu;
        bool pending = false;
        if (idx <= 0x200u && g_HttpSlots_14C064490[idx].m_nHandle == h)
        {
            HttpHandleTable* entry = &g_HttpTable_14C113490[idx];
            if (entry && entry->m_pState->m_nState != 2)
                pending = true;
        }
        if (!pending)
        {
            if (now - g_LastPromosTime_1427D7CC8 < g_IntervalCvar_1418457C8->m_flValue && g_PromosLoaded_14C063684 > 0)
                return false;
            g_LastPromosTime_1427D7CC8 = now;

            const char* hardware = g_Hardware_141302DD0;

            alignas(16) CUtlBuffer buf(5);

            AppendMultipartField_140328590(&buf, "env", GetConVarString(g_EnvCvar_1418710F8, ""));
            AppendMultipartField_140328590(&buf, "3pToken", "");
            AppendMultipartField_140328590(&buf, "NucleusToken", g_NucleusToken_1634F31D8);
            AppendMultipartField_140328590(&buf, "securityToken", GetConVarString(g_SecTokenCvar_1418708D8, ""));
            if (g_RpakCvar_141845228->m_nValue != 0)
                AppendMultipartField_140328590(&buf, "mainMenuPromosRpak", "1");
            CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY--\r\n\r\n\r\n");

            int tz = GetTimezoneOffsetMinutes_14031E980();
            const char* language = EbisuSDK_GetLanguageAlt_140465220();

            char url[512];
            Format_14047CBE0(
                url, sizeof(url),
                "communities.php?qt=communities-mainmenupromos&mainMenuPromos=1&hardware=%s&uid=%s&language=%s&ver=%i&timezoneOffset=%i&isTrial=%i&nprot=%i",
                hardware, g_Uid_16710A748, language, 57, tz, 0, 529);

            const char* host = GetConVarString(g_HostCvar_141870838, "");

            HttpSendRequest_14032A310(
                &g_PromosHandle_1699EDA58, ResponseCallback_140329F50, host, 0,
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

            return true;
        }
    }
    return false;
}
