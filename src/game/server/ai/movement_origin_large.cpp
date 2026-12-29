// Server AI hint origin, movement flags, and random approach helpers.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace AIOrigin
{
struct Vector
{
    float x, y, z;
    void copy(const Vector& v) { x = v.x; y = v.y; z = v.z; }
};
struct Movement { byte pad[0x18]; int mode; };
struct Entity;
extern void Update_140D00790(Entity*);
struct Entry { Entity* ptr; unsigned serial; byte pad[36]; };
extern Entry entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = entries_14241F1A8[static_cast<unsigned short>(value)];
        return entry.serial == (value >> 16) ? entry.ptr : nullptr;
    }
};
struct Entity
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
    byte pad3[0xb60 - 0x45c];
    Handle parent;
    byte pad4[0x5bf8 - 0xb64];
    int capabilities;
    byte pad6[0x5c28 - 0x5bfc];
    Movement* movement;

    const Vector& position()
    {
        if (static_cast<byte>(flags >> 11) & 1)
            Update_140D00790(this);
        return origin;
    }
};
extern Vector* World_140C1C060(Vector*, Entity*, const Vector&);
struct Random { void** methods; };
extern Random random_14241D000;
}
using namespace AIOrigin;

// @decomp va=0x140efd270 symbol=AI_HintOrigin_140EFD270 status=cleaned name=AI_HintOrigin subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* AI_HintOrigin_140EFD270(Entity* self, Vector* output, bool local)
{
    *output = self->position();
    Vector temp;
    if (!local && self->parent.get())
        output->copy(*World_140C1C060(&temp, self->parent.get(), *output));
    return output;
}

// @decomp va=0x140f2db40 symbol=AI_MovementFlags_140F2DB40 status=cleaned name=AI_MovementFlags subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int AI_MovementFlags_140F2DB40(Entity* self, const Vector& target)
{
    const Vector& v = self->position();
    if (target.x == v.x && target.y == v.y && target.z == v.z && self->movement->mode == 3)
        return 8;
    int flags = self->capabilities;
    if (flags & 4)
        return 0x84;
    if (flags & 1)
    {
        int result = 0x81;
        if (flags & 2)
            result |= 2;
        if (flags & 16)
            result |= 16;
        return result;
    }
    return 0;
}

// @decomp va=0x140e91540 symbol=AI_RandomApproach_140E91540 status=cleaned name=AI_RandomApproach subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector AI_RandomApproach_140E91540(Entity* self, const Vector& start)
{
    using Uniform = float (*)(Random*, float, float);
    float t = reinterpret_cast<Uniform>(random_14241D000.methods[2])(&random_14241D000, 0.3f, 1.0f);
    const Vector& v = self->position();
    return { (v.x - start.x) * t + start.x,
             (v.y - start.y) * t + start.y,
             (v.z - start.z) * t + start.z };
}
