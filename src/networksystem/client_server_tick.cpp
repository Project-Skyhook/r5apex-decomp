#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Channel_14028E400 {
    u8 pad[0x1a4];
    s32 timing;
    f32 frameTime;
    u8 flags;
};

struct ClientState_14028E400 {
    u8 reserved[0x50];
    Channel_14028E400* channel;
    u8 pad[0x30];
    s32 signonState;
    u8 reserved2[0x18];
    u8 clock[0x250];
    f32 currentTime;
    f32 lastTime;
};

struct ServerTick_14028E400 {
    u8 reserved[0x24];
    s32 tick;
    s32 timing;
    f32 frameTime;
    u8 pad;
    u8 flags;
};

extern "C" f32 g_TickInterval_141740D60;                // 0x141740d60
extern "C" void AdvanceClock_14020D030(void*, s32);     // 0x14020d030
}

// @decomp va=0x14028e400 symbol=ProcessServerTick_14028E400 status=cleaned name=CClientState::ProcessServerTick subsys=network
extern "C" DECOMP_NOINLINE bool __fastcall ProcessServerTick_14028E400(ClientState_14028E400* state, const ServerTick_14028E400* message)
{
    if (state->signonState >= 2)
    {
        s32 tick = message->tick;
        u8 flags = message->flags;
        float frameTime = message->frameTime;
        s32 timing = message->timing;
        Channel_14028E400* channel = state->channel;
        channel->timing = timing;
        channel->frameTime = frameTime;
        channel->flags = flags;
        AdvanceClock_14020D030(state->clock, tick);
        state->lastTime = state->currentTime;
        state->currentTime = tick * g_TickInterval_141740D60;
    }
    return true;
}
