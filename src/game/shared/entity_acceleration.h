#pragma once
#include "tier0/platform.h"

namespace
{
template<size_t Stride>
struct EntityEntry
{
    u8* entity;
    u32 serial;
    byte pad[Stride - 12];
};

extern "C" u32 g_nOffset_142386148;

template<class Entry>
static FORCEINLINE u8* ResolveHandle(Entry* entries, u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& slot = entries[static_cast<u16>(handle)];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

template<class Entry>
static FORCEINLINE float ReadDistance(u8* self, Entry* entries, size_t enabled, size_t target, size_t distance, size_t fallback)
{
    if (self[enabled])
    {
        u32 handle = *reinterpret_cast<u32*>(self + target);
        if (ResolveHandle(entries, handle))
            return *reinterpret_cast<float*>(ResolveHandle(entries, handle) + distance);
    }
    u8* sub = *reinterpret_cast<u8**>(self + fallback);
    return *reinterpret_cast<float*>(sub + g_nOffset_142386148);
}
}
