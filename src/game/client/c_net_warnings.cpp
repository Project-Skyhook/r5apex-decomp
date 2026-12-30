// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Variable
{
    byte pad[0x68];
    float value;
    int integer;
};

struct Channel
{
    byte pad[0xd8];
    double lastReceived;
    byte padE0[0x11c];
    float latency;
    byte pad200[0xc3c];
    float loss;
};

struct Globals
{
    byte pad[0x10];
    float curtime;
};

extern "C"
{
    extern Variable* g_ShowWarnings_141808248;
    extern Variable* g_LossLimit_141807DF8;
    extern Variable* g_LatencyLimit_141808F48;
    extern Variable* g_WarningDuration_141738918;
    extern Variable* g_Threshold_14173DF38;
    extern Variable* g_StallCount_14173AA38;
    extern Variable* g_RecentInterval_1422E2E68;
    extern Globals* g_Globals_14171F448;
    extern float g_LastEventTime_1423316DC;
    extern Channel* g_Channel_14180A0F0;
    extern int g_SignonState_14180A128;
    extern double g_Times_1666ECED0[10];
    extern double g_NetTime_14B37C838;
    extern bool g_ForceWarning_168160A56;
}
}

// @decomp va=0x14071c0d0 symbol=ShouldShowCongestion_14071C0D0 status=cleaned name=ShouldShowCongestion subsys=client_entities
extern "C" DECOMP_NOINLINE bool ShouldShowCongestion_14071C0D0()
{
    if (!g_ShowWarnings_141808248->integer || !g_Channel_14180A0F0 || g_SignonState_14180A128 != 8)
        return false;

    const double now = g_NetTime_14B37C838;
    int stalls = 0;
    for (int i = 0; i < 10; ++i)
    {
        if (g_Times_1666ECED0[i] != 0.0 && now - g_Times_1666ECED0[i] < g_WarningDuration_141738918->value)
            ++stalls;
    }
    if (now - g_Channel_14180A0F0->lastReceived > g_Threshold_14173DF38->value)
        ++stalls;

    return stalls >= g_StallCount_14173AA38->integer;
}

// @decomp va=0x14071c090 symbol=ShouldShowLoss_14071C090 status=cleaned name=ShouldShowLoss subsys=client_entities
extern "C" DECOMP_NOINLINE bool ShouldShowLoss_14071C090()
{
    if (!g_ShowWarnings_141808248->integer || !g_Channel_14180A0F0 || g_SignonState_14180A128 != 8)
        return false;

    return g_Channel_14180A0F0->loss >= g_LossLimit_141807DF8->value;
}

// @decomp va=0x14071c2d0 symbol=ShouldShowLatency_14071C2D0 status=cleaned name=ShouldShowLatency subsys=client_entities
extern "C" DECOMP_NOINLINE bool ShouldShowLatency_14071C2D0()
{
    if (!g_ShowWarnings_141808248->integer)
        return false;
    if (g_ForceWarning_168160A56)
        return true;
    if (!g_Channel_14180A0F0 || g_SignonState_14180A128 != 8)
        return false;

    return g_Channel_14180A0F0->latency >= g_LatencyLimit_141808F48->value;
}

// @decomp va=0x14071c320 symbol=IsClientEventRecent_14071C320 status=cleaned name=IsClientEventRecent subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsClientEventRecent_14071C320()
{
    return g_Globals_14171F448->curtime - g_LastEventTime_1423316DC < g_RecentInterval_1422E2E68->value;
}
