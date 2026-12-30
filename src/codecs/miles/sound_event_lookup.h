#pragma once
#include "tier0/platform.h"

namespace SoundEvents
{
struct SoundEvent
{
    u32 next;
    u32 reserved;
    u64 hash;
    u8 data[24];
    float duration;
    u8 tail[4];
};
extern "C" SoundEvent* Events_14D4E4AE8;
extern "C" u32 Heads_14D4E0AE8[4096];
extern "C" u64* g_SelectedEvent_1655B9658;

static FORCEINLINE SoundEvent* Find(const char* name)
{
    u64 hash = 0xcbf29ce484222325ULL;
    for (u8 c = u8(*name); c; c = u8(*++name))
    {
        if (u8(c - 'A') <= 25)
            c += 0x20;
        else if (c == '.')
            c = '_';
        hash = hash * 0x100000001b3ULL ^ c;
    }

    SoundEvent* event = &Events_14D4E4AE8[Heads_14D4E0AE8[hash & 0xfff]];
    while (event->hash != hash)
    {
        if (!event->next)
            return nullptr;
        event = &Events_14D4E4AE8[event->next];
    }
    return event;
}

static FORCEINLINE void SetName(const char* name)
{
    if (!*name)
    {
        g_SelectedEvent_1655B9658 = reinterpret_cast<u64*>(1);
        return;
    }

    SoundEvent* event = Find(name);
    g_SelectedEvent_1655B9658 = event ? &event->hash : reinterpret_cast<u64*>(2);
}
}
