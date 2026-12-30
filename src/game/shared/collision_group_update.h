#pragma once
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
template<size_t EnabledOffset>
struct CollisionState
{
    u8 pad[EnabledOffset];
    bool enabled;
    u16 handle;
    s16 group;
};

struct DirtyList
{
    u32 handles[0x4100];
    u16 groups[0x4100];
    u32 boundaries[8];
    volatile s16 masks[8];
    volatile s16 combined;
    u16 reserved;
    s32 boundaryCount;
    volatile long queuedCount;
};
template<class Collision>
static FORCEINLINE void UpdateGroup(DirtyList& list, Collision* self, u16 mask)
{
    if (!self->enabled)
        return;
    s16 idx = static_cast<volatile Collision*>(self)->group;
    while (idx < 0)
        idx = static_cast<volatile Collision*>(self)->group;
    auto* entry = &list.groups[idx];
    u16 added = static_cast<u16>((~(*entry)) & mask);
    *entry = mask;
    if (!added)
        return;
    _InterlockedOr16(&list.combined, mask);
    s32 i = list.boundaryCount - 1;
    while (i >= 0)
    {
        u32 cur = list.boundaries[i];
        if (cur <= static_cast<u32>(self->group))
            break;
        _InterlockedOr16(&list.masks[i], mask);
        i--;
    }
}
}
