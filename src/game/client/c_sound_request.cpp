#include "tier0/platform.h"

#include <float.h>
#include <string.h>

namespace
{
struct Request
{
    int type, flags, owner;
    u8 priority;
    u8 pad[11];
    u64 event;
    u8 reserved[28];
    float distance, volume;
};
static_assert(sizeof(Request) == 72, "Sound request size");
extern "C" Request g_Request_1655B9640;
extern "C" u64 Dispatch_140954C60(Request*);
}

// @decomp va=0x140956660 symbol=CommitSound_140956660 status=cleaned name=CommitSound subsys=hud_and_rui
extern "C" DECOMP_NOINLINE u64 CommitSound_140956660(u16 type)
{
    Request& sound = g_Request_1655B9640;
    u64 handle;
    if (sound.event == 1)
        handle = 0x11cb22cb33cb4402ull;
    else if (sound.event == 2)
        handle = 0x11cb22cb33cb4401ull;
    else
    {
        sound.type = type;
        handle = Dispatch_140954C60(&sound);
    }
    memset(&sound, 0, sizeof(sound));
    sound.distance = FLT_MAX;
    sound.volume = 1.0f;
    sound.priority = 50;
    return handle;
}
