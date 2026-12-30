// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Slot
{
    byte reserved[0x38c];
    float time;
    bool active, pending;
    byte pad392[2];
    float elapsed;
    byte pad398[4];
    bool paused;
    byte pad39d[0x4a4bc - 0x39d];
    u32 sequence;
};
struct Server
{
    byte reserved[0x3ec];
    Slot clients[128];
};
extern "C" Server g_Server_16073AE00;
extern "C" bool* g_Enabled_1634DE408;
}

// @decomp va=0x140314f00 symbol=Network_UpdateClientTimer status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void Network_UpdateClientTimer(void*, int index, float time, bool active, bool paused)
{
    if (!g_Enabled_1634DE408 || *g_Enabled_1634DE408)
    {
        Slot& slot = g_Server_16073AE00.clients[index - 1];
        slot.time = time;
        slot.active = active;
        slot.paused = paused;
        if (time == 0.0f)
            slot.elapsed = 0.0f;
        else if (!active)
            slot.pending = false;
        ++slot.sequence;
    }
}
