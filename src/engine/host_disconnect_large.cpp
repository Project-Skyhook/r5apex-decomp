// Source Engine: COM_ExplainDisconnection formats disconnect reason, logs telemetry, and ends active load/game.

#include "tier0/platform.h"
#include <stdio.h>
#include <stdarg.h>
#include <ctype.h>
#include <intrin.h>
#include <string.h>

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

extern "C" char g_reason_14B383430[256];
extern "C" int g_signOn_14180A128;
extern "C" char g_clientState_14180A090[];
extern "C" void Log_140275220(const char*, const char*);
extern "C" void Metric_140234980(const char*, ...);
extern "C" void Reset_1402D4790(void*);

// @decomp va=0x140210590 symbol=COM_ExplainDisconnection_140210590 status=cleaned name=COM_ExplainDisconnection subsys=engine_core
extern "C" DECOMP_NOINLINE void COM_ExplainDisconnection_140210590(bool, const char* fmt, ...)
{
    char text[1024];
    va_list args;
    va_start(args, fmt);
    int length = _vsnprintf(text, sizeof(text), fmt, args);
    va_end(args);
    if (unsigned(length) > sizeof(text) - 1)
        text[sizeof(text) - 1] = 0;
    strncpy(g_reason_14B383430, text, sizeof(g_reason_14B383430));
    g_reason_14B383430[255] = 0;
    g_loading_14B383391 = true;
    const char* reason = text;
    if (text[0] != '#')
    {
        const char* p = text;
        const char* prefix = "Disconnect: ";
        char c;
        do
        {
            c = *prefix;
            _ReadWriteBarrier();
            if (!c)
                break;
            ++prefix;
        } while (tolower(*p++) == tolower(c));
        if (!c && p)
            reason = p;
    }
    Log_140275220("disconnect", reason);
    Metric_140234980("disconnect.%s:1|c\n", reason);
    if (g_signOn_14180A128 < 2)
    {
        if (g_inGame_14B37D96B)
        {
            g_pending_1666ED024 = false;
            g_hostCallbacks_141741310.methods->endGame(&g_hostCallbacks_141741310);
        }
        else if (g_loading_14B383391)
        {
            g_hostCallbacks_141741310.methods->cancelLoad(&g_hostCallbacks_141741310);
        }
    }
    Reset_1402D4790(g_clientState_14180A090);
}
