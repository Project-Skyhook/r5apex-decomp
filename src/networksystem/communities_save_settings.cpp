// @decomp-ltcg
// Network system: HTTP POST helper for saving community settings.
#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace NetworkCommunitiesSaveSettings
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

struct alignas(16) CUtlBuffer;
extern "C" bool Engine_ReturnFalse_1401F9930(CUtlBuffer*, ptrdiff_t);
extern "C" bool CUtlBuffer_EnsurePutCapacity_14047F000(CUtlBuffer*, ptrdiff_t);

struct alignas(16) CUtlBuffer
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
extern const char* g_Categories_14171A4F0[];
extern const char* g_Types_14171A520[];
extern const char* g_Mics_14171A540[];
extern const char* g_Public_14171A560[];
extern const char* g_Open_14171A580[];
extern ConVarRef g_EnvCvar_1418710F8;
extern ConVarRef g_SecTokenCvar_1418708D8;
extern ConVarRef g_HostCvar_141870838;
extern ConVarIntParent* g_UgcRestricted_1418455E8;
extern ConVarIntParent* g_TextRestrictedCvar_141845C28;
extern ConVarIntParent* g_RepCvar_14173A2B8;
extern u8 g_DefaultRestricted_1634F16A1;
extern u32 g_SaveSettingsHandle_14184639C;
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
    (void)unusedCb;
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
} // namespace NetworkCommunitiesSaveSettings

using namespace NetworkCommunitiesSaveSettings;

extern "C" __declspec(dllexport) void Keep_HttpSendRequest_14032A310_Ref(
    u32* handle, void (*unusedCb)(void*), const char* host, int unused2,
    const char* method, const char* unused3, const char* url,
    int flags, const char* headers, const void* body, int bodyLen,
    int isMultipart, void (*callback)(void*), void* userData,
    void* userData2, int priority, u64 unused4, int timeout)
{
    NetworkCommunitiesSaveSettings::HttpSendRequest_14032A310(
        handle, unusedCb, host, unused2, method, unused3, url, flags,
        headers, body, bodyLen, isMultipart, callback, userData,
        userData2, priority, unused4, timeout);
}

// @decomp va=0x14031fb00 symbol=SendCommunitiesSaveSettings_14031FB00 status=cleaned name=sub_14031fb00 subsys=network
extern "C" __declspec(dllexport) DECOMP_NOINLINE void SendCommunitiesSaveSettings_14031FB00(const u8* settings)
{
    const char* hardware = g_Hardware_141302DD0;

    CUtlBuffer buf(5);

    EnterCriticalSection(g_LangLock_1641E4900);
    const char* language = EbisuSDK_GetLanguage_140465100();
    LeaveCriticalSection(g_LangLock_1641E4900);

    AppendMultipartField_140328590(&buf, "language", language);
    AppendMultipartField_140328590(&buf, "name", reinterpret_cast<const char*>(settings + 0x05));
    AppendMultipartField_140328590(&buf, "clantag", reinterpret_cast<const char*>(settings + 0x45));
    AppendMultipartField_140328590(&buf, "motd", reinterpret_cast<const char*>(settings + 0x55));
    AppendMultipartField_140328590(&buf, "type", g_Types_14171A520[settings[0x156]]);
    AppendMultipartField_140328590(&buf, "public", g_Public_14171A560[settings[0x157]]);
    AppendMultipartField_140328590(&buf, "open", g_Open_14171A580[settings[0x158]]);
    AppendMultipartField_140328590(&buf, "type", g_Types_14171A520[settings[0x156]]);
    AppendMultipartField_140328590(&buf, "category", g_Categories_14171A4F0[settings[0x155]]);
    AppendMultipartField_140328590(&buf, "mics", g_Mics_14171A540[settings[0x159]]);
    AppendMultipartField_140328590(&buf, "language1", reinterpret_cast<const char*>(settings + 0x15A));
    AppendMultipartField_140328590(&buf, "language2", reinterpret_cast<const char*>(settings + 0x19A));
    AppendMultipartField_140328590(&buf, "language3", reinterpret_cast<const char*>(settings + 0x1DA));
    AppendMultipartField_140328590(&buf, "region1", reinterpret_cast<const char*>(settings + 0x21A));
    AppendMultipartField_140328590(&buf, "region2", reinterpret_cast<const char*>(settings + 0x25A));
    AppendMultipartField_140328590(&buf, "region3", reinterpret_cast<const char*>(settings + 0x29A));
    AppendMultipartField_140328590(&buf, "region4", reinterpret_cast<const char*>(settings + 0x2DA));
    AppendMultipartField_140328590(&buf, "region5", reinterpret_cast<const char*>(settings + 0x31A));
    int happyHourStart = *reinterpret_cast<const int*>(settings + 0x35C);
    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY\r\n");
    CUtlBuffer_Printf_14047EEA0(&buf, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "happyHourStart");
    CUtlBuffer_Printf_14047EEA0(&buf, "%lld\r\n", static_cast<long long>(happyHourStart));
    AppendMultipartField_140328590(&buf, "env", GetConVarString(g_EnvCvar_1418710F8, ""));
    AppendMultipartField_140328590(&buf, "3pToken", "");
    AppendMultipartField_140328590(&buf, "NucleusToken", g_NucleusToken_1634F31D8);
    AppendMultipartField_140328590(&buf, "securityToken", GetConVarString(g_SecTokenCvar_1418708D8, ""));
    CUtlBuffer_Printf_14047EEA0(&buf, "--------------0xKhTmLbOuNdArY--\r\n\r\n\r\n");

    u8 ugcRestricted;
    if (g_UgcRestricted_1418455E8->m_nValue >= 0)
        ugcRestricted = g_UgcRestricted_1418455E8->m_nValue != 0;
    else
        ugcRestricted = g_DefaultRestricted_1634F16A1;
    u8 textRestricted;
    if (g_TextRestrictedCvar_141845C28->m_nValue < 0)
        textRestricted = g_DefaultRestricted_1634F16A1;
    else
        textRestricted = g_TextRestrictedCvar_141845C28->m_nValue != 0;
    int tz = GetTimezoneOffsetMinutes_14031E980();
    int rep = g_RepCvar_14173A2B8->m_nValue;

    EnterCriticalSection(g_LangLock_1641E4900);
    const char* lang2 = EbisuSDK_GetLanguage_140465100();
    LeaveCriticalSection(g_LangLock_1641E4900);

    char url[512];
    Format_14047CBE0(
        url, sizeof(url),
        "communities.php?qt=communities-savesettings&hardware=%s&uid=%s&language=%s&id=%i&submit=1&timezoneOffset=%i&dst=0&ugc=%i&textAllowed=%i&rep=%i",
        hardware, g_Uid_16710A748, lang2, *reinterpret_cast<const int*>(settings),
        tz, !ugcRestricted, !textRestricted, rep != 0);

    const char* host = GetConVarString(g_HostCvar_141870838, "");

    HttpSendRequest_14032A310(
        &g_SaveSettingsHandle_14184639C, ResponseCallback_140329F50, host, 0,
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
