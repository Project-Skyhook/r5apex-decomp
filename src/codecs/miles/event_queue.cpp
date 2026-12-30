#include "tier0/platform.h"

namespace
{
struct Event
{
    u64 reserved;
    u64 id;
    byte state[10];
    u16 next;
    byte tail[4];
};
static_assert(sizeof(Event) == 32, "Event stride");

struct SoundSystem
{
    byte header[0xf8];
    void* queue;
    byte pad[0x2a380 - 0x100];
    Event events[1536];
    byte gap[0x2c];
    u16 buckets[2048];
};

extern "C" SoundSystem g_SoundSystem_1655B9600;
extern "C" __declspec(dllimport) void MilesQueueUpdateEventVolume(void*, u64, float);
extern "C" __declspec(dllimport) void MilesQueueEventSignal(void*, u64, const char*);

static FORCEINLINE u16 FindEvent(u64 id)
{
    u16 index = g_SoundSystem_1655B9600.buckets[id & 0x7ff];
    for (;;)
    {
        Event* e = index ? &g_SoundSystem_1655B9600.events[index] : nullptr;
        if (!e || e->id == id)
            break;
        index = e->next;
    }
    return index;
}
}

// @decomp va=0x14095b7f0 symbol=SetEventVolume_14095B7F0 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SetEventVolume_14095B7F0(u64 id, float volume)
{
    u16 index = FindEvent(id);
    Event* e = index ? &g_SoundSystem_1655B9600.events[index] : nullptr;
    if (e)
        MilesQueueUpdateEventVolume(g_SoundSystem_1655B9600.queue, e->id, volume);
}

// @decomp va=0x14095b860 symbol=SignalEvent_14095B860 status=cleaned subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SignalEvent_14095B860(u64 id)
{
    if (u16 index = FindEvent(id))
        MilesQueueEventSignal(g_SoundSystem_1655B9600.queue, g_SoundSystem_1655B9600.events[index].id, "signal");
}
