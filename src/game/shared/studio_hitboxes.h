#pragma once

#include "tier0/pointer_bits.h"

namespace StudioHitboxes
{
struct Hitbox { int bone, group; byte pad[0x24]; };
struct HitboxSet { int name, count, offset; };
struct Header { byte pad[0xb4]; int offset; };
struct Wrapper { void* table; Header* header; };

static FORCEINLINE int GetGroup(Wrapper* wrapper, int index)
{
    Header* header = wrapper->header;
    auto* set = reinterpret_cast<HitboxSet*>(reinterpret_cast<byte*>(header) + static_cast<const volatile Header*>(header)->offset);
    if (index >= (set ? set->count : 0))
        return -1;
    Hitbox* box = nullptr;
    if (set)
        box = reinterpret_cast<Hitbox*>(reinterpret_cast<byte*>(set) + set->offset) + index;
    return PointerOps::ThroughCarry(box)->group;
}
}
