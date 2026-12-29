// Source Engine: Host_Error handles recursion guard, formatting, disconnect/end-game, and longjmp abort.

#include "tier0/platform.h"
#include <stdio.h>
#include <stdarg.h>
#include <setjmp.h>

extern "C" int g_hostState_14182E670;
extern "C" bool g_reportError_162C61208;
extern "C" bool g_abortFrame_14B37CA22;
extern "C" jmp_buf g_abortJump_14B37C700;
extern "C" void Disconnect_14023CCA0(bool);
extern "C" void Report_140295820(const char*, ...);
extern "C" bool g_errorActive_1696A9C84;
extern "C" bool g_inGame_14B37D96B;
extern "C" bool g_loading_14B383391;
extern "C" bool g_pending_1666ED024;

struct HostCallbacks
{
    struct Methods
    {
        void* pad[35];
        void (*cancelLoad)(HostCallbacks*);
        void (*endGame)(HostCallbacks*);
    }* methods;
};
extern "C" HostCallbacks g_hostCallbacks_141741310;

// @decomp va=0x14022fab0 symbol=Host_Error_14022FAB0 status=cleaned name=Host_Error subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_Error_14022FAB0(const char* fmt, ...)
{
    if (g_errorActive_1696A9C84)
        Report_140295820("Host_Error: recursively entered");
    g_errorActive_1696A9C84 = true;
    char text[1024];
    va_list args;
    va_start(args, fmt);
    int length = _vsnprintf(text, sizeof(text), fmt, args);
    va_end(args);
    if (unsigned(length) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;

    if (g_reportError_162C61208)
    {
        Report_140295820("Host_Error: %s\n", text);
        return;
    }
    if (g_inGame_14B37D96B)
    {
        g_pending_1666ED024 = false;
        g_hostCallbacks_141741310.methods->endGame(&g_hostCallbacks_141741310);
    }
    else if (g_loading_14B383391)
    {
        g_hostCallbacks_141741310.methods->cancelLoad(&g_hostCallbacks_141741310);
    }
    Disconnect_14023CCA0(true);
    g_hostState_14182E670 = -1;
    g_errorActive_1696A9C84 = false;
    if (g_abortFrame_14B37CA22)
        longjmp(g_abortJump_14B37C700, 1);
}
