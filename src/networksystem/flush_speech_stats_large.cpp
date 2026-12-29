// @decomp-flags /fp:precise
// Source Engine networksystem: FlushSpeechStats implementation.
#include "tier0/platform.h"

namespace SpeechStats
{
struct ConVar
{
    byte pad[0x68];
    float value;
};

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
extern "C" void* g_Lock_141873828;
extern "C" ConVar* g_Interval_141873B98;
extern "C" bool g_Pending_14187321B;
extern "C" double g_LastTime_141873200;
extern "C" unsigned g_AudioMS_141873210;
extern "C" unsigned g_Requests_141873214;
extern "C" unsigned short g_Dropped_141873218;
extern "C" volatile byte g_Active_14187321A;
extern "C" const char* g_Platform_141302DD0;
extern "C" double Time_140466C00();
extern "C" void SendStat_140234980(const char*, ...);
}
using namespace SpeechStats;

// @decomp va=0x14033c650 symbol=FlushSpeechStats_14033C650 status=cleaned name=FlushSpeechStats subsys=network
extern "C" DECOMP_NOINLINE void FlushSpeechStats_14033C650(bool force)
{
    if (!g_Pending_14187321B)
        return;
    float interval = g_Interval_141873B98->value;
    if (Time_140466C00() - g_LastTime_141873200 < interval && !force)
        return;

    AcquireSRWLockExclusive(&g_Lock_141873828);
    if (g_AudioMS_141873210)
    {
        SendStat_140234980("speechtotext.stats_highres.%s.msaudio:%u|c\n", g_Platform_141302DD0, g_AudioMS_141873210);
        g_AudioMS_141873210 = 0;
    }
    unsigned active = g_Active_14187321A;
    g_Active_14187321A = active > 0 ? 0 : active;
    if (g_Requests_141873214)
    {
        SendStat_140234980("speechtotext.stats_highres.%s.requests:%u|c\n", g_Platform_141302DD0, g_Requests_141873214);
        g_Requests_141873214 = 0;
    }
    if (g_Dropped_141873218)
    {
        SendStat_140234980("speechtotext.stats_highres.%s.errors.msgdrops:%u|c\n", g_Platform_141302DD0, g_Dropped_141873218);
        g_Dropped_141873218 = 0;
    }
    g_LastTime_141873200 = Time_140466C00();
    g_Pending_14187321B = false;
    ReleaseSRWLockExclusive(&g_Lock_141873828);
}
