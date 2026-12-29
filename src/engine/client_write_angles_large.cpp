// Source Engine: Records pending view angles on CEngineClient (vfunc_56).
#include "tier0/platform.h"

namespace
{
struct Angles
{
    float x, y, z;
};

struct ClientState
{
    struct Methods
    {
        void* pad[5];
        int (*slot)(ClientState*);
    }* methods;

    byte reserved[0x18d18];
    struct Slot
    {
        Angles previous;
        int sequence;
        Angles pending;
        int mode, client, tick;
        byte reserved[0x34a00];
    } slots[1];
};

extern "C" ClientState g_Client_14180A080;
extern "C" int g_ClientTicks_14B3A3750[];
}

// @decomp va=0x140203f40 symbol=SetPendingAngles_140203F40 status=cleaned name=CEngineClient::vfunc_56 subsys=engine_core

extern "C" DECOMP_NOINLINE void SetPendingAngles_140203F40(void*, const Angles* angles, int mode, int client, int sequence, int tick)
{
    auto& state = g_Client_14180A080;
    auto& slot = state.slots[state.methods->slot(&state)];
    if (sequence < slot.sequence || (sequence == slot.sequence && mode))
        return;
    slot.sequence = sequence;
    slot.pending.x = angles->x;
    slot.pending.y = angles->y;
    slot.pending.z = angles->z;
    slot.tick = tick;
    slot.mode = mode;
    slot.client = client;
}
