// @decomp-ltcg
// Engine core: format and submit an EA PIN error telemetry event, flushing on crash.
#include "tier0/platform.h"
#include <string.h>

namespace EnginePinReportError
{
struct ConVarParent
{
    u8 pad00[0x58];
    const char* m_pszString;
};

struct ConVarRef
{
    int m_nFlags;
    u8 pad04[0x0C];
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

struct PendingEntry
{
    u32 m_nHandle;
    u8 pad04[0x7C];
};

extern "C"
{
extern u8 g_PinLock_160697CC8[];
extern u8 g_CrashReported_14B3800D4;
extern int g_SessionState_1634DE458;
extern u8 g_HasSessionHeader_16069BDC8;
extern ConVarRef g_NucleusCvar_141742E58;
extern ConVarRef g_PidCvar_141742478;
extern ConVarRef g_UidCvar_141840448;
extern char g_SessionId_16705B8B0[];
extern u8 g_AutoFlush_16709DDDD;
extern PendingEntry g_PendingSlots_16069BDFC[2];
extern HttpRequestSlot g_HttpSlots_14C064490[];
extern HttpHandleTable g_HttpTable_14C113490[];
extern u8 g_TimeInit_16721506D;
extern s64 g_PerfFreq_167EDD938;
extern s64 g_PerfFreqMs_167EDD930;
extern s64 g_PerfBase_167F4F4C0;
extern u8 g_FakeTime_14D40BAD6;
extern double g_FakeTimeSec_14D40BAE8;
extern const double g_Increment_1415BB848;

__declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern void (*LeaveCriticalSection_1412969B0)(void*);
__declspec(dllimport) int __stdcall QueryPerformanceFrequency(s64*);
__declspec(dllimport) int __stdcall QueryPerformanceCounter(s64*);

extern void Pin_CreateSessionHeader_1402730D0(int, int, int, const char*);
extern int FormatCore_14022F1C0(char*, size_t, const char*, ...);
extern int FormatErr_140270660(char*, size_t, void*, const char*, ...);
extern void LogEvent_140273F70(int, const char*, const char*, const char*);
extern void Pin_FlushEvents_140274200(int);
extern u32 Plat_MSTime_140466C70();
extern void Http_WaitSlot_14032A050(HttpHandleTable*);
}

static FORCEINLINE const char* GetConVarString(const ConVarRef& cv, const char* fallback)
{
    if (cv.m_nFlags & 0x1000)
        return "FCVAR_NEVER_AS_STRING";
    const char* s = cv.m_pParent->m_pszString;
    return s ? s : fallback;
}

static FORCEINLINE void EscapeJsonString(char* dst, size_t maxLen, const char* src)
{
    char* dest = dst;
    for (; *src; ++src)
    {
        char c = *src;
        if (c == '\\' || c == '"')
        {
            if (dest >= dst + maxLen - 2) break;
            *dest++ = '\\';
        write:
            *dest++ = c;
        }
        else if (c == '\r')
        {
            if (dest >= dst + maxLen - 2) break;
            dest[0] = '\\';
            dest[1] = 'r';
            dest += 2;
        }
        else if (c == '\n')
        {
            if (dest >= dst + maxLen - 2) break;
            dest[0] = '\\';
            dest[1] = 'n';
            dest += 2;
        }
        else
        {
            if (dest == dst + maxLen - 1) break;
            goto write;
        }
    }
    *dest = 0;
}

static FORCEINLINE u32 GetCurrentMSTime(s64* pNow)
{
    if (!g_TimeInit_16721506D)
    {
        g_TimeInit_16721506D = 1;
        QueryPerformanceFrequency(&g_PerfFreq_167EDD938);
        g_PerfFreqMs_167EDD930 = g_PerfFreq_167EDD938 / 1000;
        QueryPerformanceCounter(&g_PerfBase_167F4F4C0);
    }
    if (g_FakeTime_14D40BAD6)
    {
        g_FakeTimeSec_14D40BAE8 += g_Increment_1415BB848;
        return static_cast<u32>(static_cast<s64>(g_FakeTimeSec_14D40BAE8 * 1000.0));
    }
    QueryPerformanceCounter(pNow);
    return static_cast<u32>((*pNow - g_PerfBase_167F4F4C0) / g_PerfFreqMs_167EDD930);
}

static FORCEINLINE HttpHandleTable* LookupRequest(u32 h)
{
    u32 idx = h & 0xFFFFu;
    if (idx <= 0x200u && g_HttpSlots_14C064490[idx].m_nHandle == h)
        return &g_HttpTable_14C113490[idx];
    return nullptr;
}
} // namespace EnginePinReportError

using namespace EnginePinReportError;

// @decomp va=0x140275220 symbol=Pin_ReportError_140275220 status=cleaned name=sub_140275220 subsys=engine_core
extern "C" __declspec(dllexport) DECOMP_NOINLINE void Pin_ReportError_140275220(const char* errId, const char* errType)
{
    EnterCriticalSection(g_PinLock_160697CC8);
    if (!g_CrashReported_14B3800D4)
    {
        if (strcmp(errId, "crash") == 0)
            g_CrashReported_14B3800D4 = 1;

        if (g_SessionState_1634DE458 == 0)
            g_SessionState_1634DE458 = 2;

        if (!g_HasSessionHeader_16069BDC8)
            Pin_CreateSessionHeader_1402730D0(0, 2, 0, "");

        const char* nucleus = GetConVarString(g_NucleusCvar_141742E58, "");
        const char* pid = GetConVarString(g_PidCvar_141742478, "");
        const char* uid = GetConVarString(g_UidCvar_141840448, "");

        char coreBuf[0x100];
        FormatCore_14022F1C0(
            coreBuf, sizeof(coreBuf),
            "\"pid\":\"%s\",\"pidm\":{\"nucleus\":\"%s\",\"uid\":\"%s\"},\"pidt\":\"persona\",\"game_type\":\"online\",\"mode_type\":\"multiplayer\"",
            pid, nucleus, uid);

        u64 pad = 0;
        struct { char errId[0x80]; char sid[0x80]; char type[0x80]; } esc;
        EscapeJsonString(esc.errId, sizeof(esc.errId), errId);
        EscapeJsonString(esc.sid, sizeof(esc.sid), g_SessionId_16705B8B0);
        EscapeJsonString(esc.type, sizeof(esc.type), errType);

        char errBuf[0x400];
        FormatErr_140270660(
            errBuf, sizeof(errBuf), &pad,
            "\"errid\":\"%s\",\"sid\":\"%s\",\"type\":\"%s\"",
            esc.type, esc.sid, esc.errId);

        LogEvent_140273F70(0, "error", coreBuf, errBuf);

        if (g_AutoFlush_16709DDDD)
        {
            Pin_FlushEvents_140274200(0);

            if (strcmp(errId, "crash") == 0)
            {
                u32 startMs = Plat_MSTime_140466C70();
                for (int i = 0; i < 2; ++i)
                {
                    for (;;)
                    {
                        HttpHandleTable* entry = LookupRequest(g_PendingSlots_16069BDFC[i].m_nHandle);
                        if (!entry || entry->m_pState->m_nState == 2)
                            break;
                        if (GetCurrentMSTime(reinterpret_cast<s64*>(&pad)) - startMs >= 3000)
                            break;
                        u32 h = g_PendingSlots_16069BDFC[i].m_nHandle;
                        u32 idx = h & 0xFFFFu;
                        if (idx > 0x200u)
                            Http_WaitSlot_14032A050(nullptr);
                        else if (g_HttpSlots_14C064490[idx].m_nHandle != h)
                            Http_WaitSlot_14032A050(nullptr);
                        else
                            Http_WaitSlot_14032A050(&g_HttpTable_14C113490[idx]);
                    }
                }
            }
        }
    }
    LeaveCriticalSection_1412969B0(g_PinLock_160697CC8);
}
