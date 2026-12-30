#include <intrin.h>
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace ServerCollision
{
struct Vec
{
    float x, y, z;

    FORCEINLINE bool operator==(const Vec& other) const
    {
        return x == other.x && y == other.y && z == other.z;
    }
    FORCEINLINE Vec& operator=(const Vec& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct Entity
{
    u8 pad[0x58];
    short index;
    u8 gap[0x1d6];
    u32 flags;
};
struct Collision;
struct Methods
{
    void* pad[34];
    void (*Changed)(Collision*, Vec*);
};
template<size_t Offset> struct NetworkVector
{
    Vec data;
    FORCEINLINE void Set(const Vec& value);
};

struct Collision
{
    Methods* methods;
    Entity* owner;
    NetworkVector<16> mins;
    NetworkVector<28> maxs;
    u8 gap[8];
    bool dirty;
    u8 pad[11];
    float radius;
};
template<size_t Offset>
FORCEINLINE void NetworkVector<Offset>::Set(const Vec& value)
{
    if (!(value == data))
    {
        auto* owner = reinterpret_cast<Collision*>(reinterpret_cast<u8*>(this) - Offset);
        owner->methods->Changed(owner, &data);
        data = value;
    }
}
extern "C" void MarkSurroundingBoundsDirty_140B75390(Collision*);
}
using namespace ServerCollision;

// @decomp va=0x140b73330 symbol=SetCollisionBounds_140B73330 status=cleaned name=CCollisionProperty__SetCollisionBounds subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetCollisionBounds_140B73330(
    Collision* self, const Vec& mins, const Vec& maxs)
{
    if (Vec(mins) == self->mins.data && Vec(maxs) == self->maxs.data)
        return;
    self->mins.Set(mins);
    self->maxs.Set(maxs);
    Vec delta;
    delta.x = maxs.x - mins.x;
    delta.y = maxs.y - mins.y;
    delta.z = maxs.z - mins.z;

    self->radius = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z))) * 0.5f;
    Entity* owner = self->owner;
    const auto index = owner->index;
    if (index != -1)
    {
        _ReadBarrier();
        if (index) goto dirty;
    }
    if (u8(owner->flags >> 9) & 1)
dirty:
    {
        self->dirty = true;
        MarkSurroundingBoundsDirty_140B75390(self);
    }
}
