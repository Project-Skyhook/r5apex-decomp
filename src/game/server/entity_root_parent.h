#pragma once
#include "game/server/entity_handle_lookup.h"

namespace
{
static FORCEINLINE u8* ResolveParent(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    auto* e = &ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(h)];
    u8* parent = (e->serial == (h >> 16)) ? e->entity : nullptr;
    _ReadWriteBarrier();
    return parent;
}

static FORCEINLINE u8* FindRootParent(u8* entity)
{
    u8* parent = ResolveParent(*reinterpret_cast<u32*>(entity + 0x310));
    u8* current = entity;
    while (parent)
    {
        current = parent;
        parent = ResolveParent(*reinterpret_cast<u32*>(current + 0x310));
    }
    return current;
}
}
