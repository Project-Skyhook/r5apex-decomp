// Engine client: reports whether the Origin client interface is ready.
#include "tier0/platform.h"

namespace
{
struct CommandLine
{
    struct Methods
    {
        void *pad[4];
        const char *(*ParmValue)(CommandLine *, const char *, const char *);
    } *methods;
};
extern "C" bool g_OriginInitDone_1696A9B98;
extern "C" bool g_OriginEnabled_1696A9BEB;
extern "C" bool g_CommandLineReady_167208B0D;
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" int g_OriginDisabled_1634F16A8;
extern "C" bool g_OriginReady_1634F1690;
extern "C" void *g_OriginClient_1634F16B0;
extern "C" bool g_OriginOnline_1634F1695;
extern "C" int g_OriginMode_141809DDC;
extern "C" bool g_FriendReady_1634F30D8;
extern "C" bool g_OverlayReady_1634F31D8;
extern "C" int g_SignonState_14180A128;

static FORCEINLINE bool OriginEnabled()
{
    if (!g_OriginInitDone_1696A9B98)
    {
        g_OriginInitDone_1696A9B98 = true;
        CommandLine *line = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
        g_OriginEnabled_1696A9BEB = !line->methods->ParmValue(line, "-noorigin", nullptr);
    }
    return g_OriginEnabled_1696A9BEB;
}
}

// @decomp va=0x1401fedd0 symbol=OriginClientReady_1401FEDD0 status=cleaned name=CEngineClient::OriginClientReady subsys=engine_core
extern "C" NOINLINE bool OriginClientReady_1401FEDD0(void *)
{
    return OriginEnabled() && !g_OriginDisabled_1634F16A8 && g_OriginReady_1634F1690 &&
        g_OriginClient_1634F16B0 && g_OriginOnline_1634F1695 &&
        (g_OriginMode_141809DDC != 1 || (g_FriendReady_1634F30D8 && g_OverlayReady_1634F31D8)) &&
        g_SignonState_14180A128 == 8 && (g_OriginMode_141809DDC == 1 || g_OriginMode_141809DDC == 2);
}
