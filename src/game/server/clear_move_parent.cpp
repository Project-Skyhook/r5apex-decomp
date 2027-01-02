#include "tier0/index_bits.h"
#include <cstring>
// @decomp-flags /fp:precise
#include <intrin.h>
namespace ClearParent
{
struct Vector { float x, y, z; };
struct Object
{
    struct Methods { void* gap[0x118/8]; void (*SetPosition)(Object*, const Vector&, const Vector&, bool); };
    Methods* methods;
};
struct Entity;
struct Entry { Entity* entity; unsigned serial; char gap[36]; };
extern "C" Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        const unsigned h = IndexOps::ThroughCarry(value);
        if (h == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[IndexOps::ThroughCarry(h & 65535)];
        return entry.serial == h >> 16 ? entry.entity : nullptr;
    }
};

struct Entity
{
    struct Methods
    {
        void* gap[0x230/8];
        bool (*IsNPC)(Entity*);
        void* gap2[(0x2e8 - 0x238)/8];
        bool (*IsPlayer)(Entity*);
    };
    Methods* methods;
    char gap[0x230 - 8];
    unsigned flags;
    char gap2[0x310 - 0x234];
    Handle parent;
    char gap3[0x3b8 - 0x314];
    Object* physics;
    char gap4[0x3dc - 0x3c0];
    Vector velocity;
    char gap5[0x450 - 0x3e8];
    Vector origin, angles;
};
extern "C" void CalcAbsolute_140D00790(Entity*);
extern "C" void CalcVelocity_140D00F10(Entity*);
extern "C" void Unlink_140D64C30(Entity*, Entity*);
extern "C" void SetTransform_140D02400(Entity*, const Vector&, const Vector&);
extern "C" void SetVelocity_140D025E0(Entity*, const Vector&);
inline bool Dirty(unsigned flags, unsigned shift)
{
    unsigned bits = flags >> shift;
    return bits & 1;
}
inline void Clamp(float& x, const __m128 lower)
{
    if (x > 65535.98828125f)
        x = 65535.98828125f;
    else if (_mm_cvtss_f32(lower) > x)
        x = -65536.0f;
}
}
using namespace ClearParent;

// @decomp va=0x140d655e0 symbol=ClearMoveParent status=cleaned name=ClearMoveParent subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearMoveParent(Entity* self)
{
    Entity* parent = self->parent.Get();
    if (!parent)
        return;
    unsigned flags = self->flags;
    if (Dirty(flags, 11))
    {
        CalcAbsolute_140D00790(self);
        flags = self->flags;
    }
    Vector origin = self->origin;
    if (Dirty(flags, 11))
    {
        CalcAbsolute_140D00790(self);
        flags = self->flags;
    }
    Vector angles = self->angles;
    if (Dirty(flags, 12))
        CalcVelocity_140D00F10(self);
    Vector velocity;
    std::memcpy(&velocity, &self->velocity, sizeof(velocity));
    const __m128 lower = _mm_set_ss(_mm_cvtss_f32(_mm_set_ss(-65536.0f)));
    Clamp(origin.x, lower);
    Clamp(origin.y, lower);
    Clamp(origin.z, lower);
    Unlink_140D64C30(parent, self);
    if (self->methods->IsPlayer(self) || self->methods->IsNPC(self))
    {
        angles.x = 0;
        angles.z = 0;
    }
    SetTransform_140D02400(self, origin, angles);
    SetVelocity_140D025E0(self, velocity);
    if (self->physics)
        self->physics->methods->SetPosition(self->physics, origin, angles, true);
}
