#pragma once
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct EntSlot
{
    u8* ent;
    u32 serial;
    u8 pad[0x14];
};
extern "C" EntSlot g_entList_141f33f58[];

template<bool Barrier = true>
static FORCEINLINE u8* ResolveClientHandle(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    EntSlot* e = &g_entList_141f33f58[static_cast<u16>(h)];
    u8* parent = (e->serial == (h >> 16)) ? e->ent : nullptr;
    if (Barrier)
        _ReadWriteBarrier();
    return parent;
}

static FORCEINLINE u8* FindRootParent(u8* entity)
{
    u8* parent = ResolveClientHandle(*reinterpret_cast<u32*>(entity + 0x118));
    u8* current = entity;
    while (parent)
    {
        current = parent;
        parent = ResolveClientHandle(*reinterpret_cast<u32*>(current + 0x118));
    }
    return current;
}
}
