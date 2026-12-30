#include "tier0/platform.h"

namespace CollisionBounds
{
struct Vector
{
    float x, y;
    union { u32 bits; float z; };
    FORCEINLINE Vector& operator=(const Vector& src)
    {
        x = src.x;
        y = src.y;
        bits = src.bits;
        return *this;
    }
};

struct Bounds
{
    Vector mins;
    Vector maxs;
};

template<int Query, int BaseOffset, int PlayerOffset>
static FORCEINLINE float Height(u8* entity)
{
    using Predicate = bool(*)(u8*);
    u8* player = nullptr;
    if ((*reinterpret_cast<Predicate**>(entity))[Query / 8](entity))
        player = entity;
    const Bounds& base = *reinterpret_cast<const Bounds*>(entity + BaseOffset);
    Vector mins;
    Vector maxs;
    mins = base.mins;
    maxs = base.maxs;
    if (player)
    {
        const Bounds& overrideBounds = *reinterpret_cast<const Bounds*>(player + PlayerOffset);
        mins = overrideBounds.mins;
        maxs = overrideBounds.maxs;
    }
    return maxs.z - mins.z;
}
}

// @decomp va=0x140fd01a0 symbol=ServerCollisionHeight_140FD01A0 status=cleaned name=ServerCollisionHeight subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float ServerCollisionHeight_140FD01A0(u8* entity)
{
    return CollisionBounds::Height<0x2e8, 0x338, 0x65fc>(entity);
}

// @decomp va=0x140a0cba0 symbol=ClientCollisionHeight_140A0CBA0 status=cleaned name=ClientCollisionHeight subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float ClientCollisionHeight_140A0CBA0(u8* entity)
{
    return CollisionBounds::Height<0x4b8, 0x468, 0x2638>(entity);
}
