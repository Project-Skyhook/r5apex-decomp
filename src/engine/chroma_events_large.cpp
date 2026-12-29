// Source Engine: Ring-buffer enqueue helpers for timed Chroma lighting effect events.

#include "tier0/platform.h"
#include <string.h>

struct ChromaEvent
{
    unsigned time;
    float duration, fadeIn, fadeOut;
    char pad[16];
    void *owner, *start, *end;
    unsigned char data[1024];
};

extern "C" unsigned Time_140466C70();
extern unsigned g_EventIndex_14171A080, g_EventIndex_14171A084;
extern ChromaEvent g_Events_16709E070[4], g_Events_1670A1310[4];

// @decomp va=0x1402b64c0 symbol=QueueChromaEvent_1402B64C0 status=cleaned name=QueueChromaEvent_1402B64C0 subsys=engine_core
extern "C" DECOMP_NOINLINE void QueueChromaEvent_1402B64C0(void *owner, void *effect, const void *__restrict data, float duration, float fade)
{
    ChromaEvent &event = g_Events_16709E070[g_EventIndex_14171A080++ & 3];
    event.time = Time_140466C70();
    event.owner = owner;
    event.end = effect;
    event.start = nullptr;
    event.duration = duration;
    event.fadeOut = fade;
    memcpy(event.data, data, sizeof(event.data));
}

// @decomp va=0x1402b65b0 symbol=QueueChromaEvent_1402B65B0 status=cleaned name=QueueChromaEvent_1402B65B0 subsys=engine_core
extern "C" DECOMP_NOINLINE void QueueChromaEvent_1402B65B0(void *owner, void *effect, const void *__restrict data, float duration, float fade)
{
    ChromaEvent &event = g_Events_1670A1310[g_EventIndex_14171A084++ & 3];
    event.time = Time_140466C70();
    event.owner = owner;
    event.end = nullptr;
    event.start = effect;
    event.duration = duration;
    event.fadeIn = fade;
    memcpy(event.data, data, sizeof(event.data));
}
