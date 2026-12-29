// Source Engine: Updates engine client state when the application window focus changes.
#include "tier0/platform.h"

struct WindowClient
{
    struct Methods
    {
        void* pad[18];
        void (*set)(WindowClient*, int);
        void (*reset)(WindowClient*);
    }* methods;
};
extern "C" WindowClient* g_client_14B37C3C0;
extern "C" bool g_active_141741E88;
extern "C" bool g_ready_141741E89;
extern "C" bool g_connected_14B37D969;
extern "C" void (*g_onActivate_14C1DF330)();
extern "C" unsigned TimeMS_140466C70();
extern "C" unsigned g_activationTime_14B37C994;
extern "C" void Refresh_14024AE00();

// @decomp va=0x140298070 symbol=SetWindowActive_140298070 status=cleaned name=SetWindowActive subsys=engine_core
extern "C" DECOMP_NOINLINE void SetWindowActive_140298070(bool active)
{
    if (g_active_141741E88 == active)
        return;
    if (active)
        g_onActivate_14C1DF330();
    g_ready_141741E89 = false;
    if (g_connected_14B37D969)
    {
        if (active)
        {
            g_activationTime_14B37C994 = TimeMS_140466C70();
            if (g_client_14B37C3C0)
                g_client_14B37C3C0->methods->reset(g_client_14B37C3C0);
            Refresh_14024AE00();
        }
        else if (g_client_14B37C3C0)
        {
            g_client_14B37C3C0->methods->reset(g_client_14B37C3C0);
            if (g_client_14B37C3C0)
                g_client_14B37C3C0->methods->set(g_client_14B37C3C0, 0);
        }
    }
    g_active_141741E88 = active;
    g_ready_141741E89 = true;
}
