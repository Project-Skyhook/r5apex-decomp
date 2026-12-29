#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ClearClientCallbackQueue, ClearSecondaryClientCallbacks.
// ---------------------------------------------------------------------------

namespace
{
struct CallbackEntry
{
    byte data[0xc0];
};

extern "C" bool IsClientActive_14061D440();
extern "C" void* g_ClientVM_14D4D9700;
extern "C" unsigned g_PendingClientCallbacks_168591388;
extern "C" CallbackEntry g_ClientCallbackQueue_1647B57E0[];
extern "C" unsigned g_SecondaryClientCallbackCount_168590DF4;
extern "C" CallbackEntry g_SecondaryClientCallbacks_16447F930[];
extern "C" void ClearClientCallback_140782C20(CallbackEntry*);
}

// @decomp va=0x140771f00 symbol=ClearClientCallbackQueue_140771F00 status=cleaned name=ClearClientCallbackQueue subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearClientCallbackQueue_140771F00()
{
    if (!IsClientActive_14061D440())
        return;
    if (g_ClientVM_14D4D9700)
    {
        const unsigned count = g_PendingClientCallbacks_168591388 < 200 ? g_PendingClientCallbacks_168591388 : 200;
        for (size_t i = 0; i < count; ++i)
            ClearClientCallback_140782C20(&g_ClientCallbackQueue_1647B57E0[i]);
    }
    g_PendingClientCallbacks_168591388 = 0;
}


// @decomp va=0x140782e80 symbol=ClearSecondaryClientCallbacks_140782E80 status=cleaned name=ClearSecondaryClientCallbacks subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearSecondaryClientCallbacks_140782E80()
{
    if (!IsClientActive_14061D440())
        return;
    if (g_ClientVM_14D4D9700)
    {
        const size_t count = g_SecondaryClientCallbackCount_168590DF4;
        for (size_t i = 0; i < count; ++i)
            ClearClientCallback_140782C20(&g_SecondaryClientCallbacks_16447F930[i]);
    }
    g_SecondaryClientCallbackCount_168590DF4 = 0;
}
