// Server AI AI hint faces entity.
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
    byte directionGap[0x10];
    float facingThreshold;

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


#include <xmmintrin.h>

extern "C" Vector* AI_HintDirection_140EFD320(Entity*, Vector*);
extern "C" float g_NormalizeNumerator_1415BB7F4;
extern "C" float g_MinLength_163FEA524;

// @decomp va=0x140efd5a0 symbol=AI_HintFacesEntity_140EFD5A0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_HintFacesEntity_140EFD5A0(Entity* self, Entity* subject)
{
    struct { Vector origin; Vector scratch; } points;
    points.origin = self->position();
    float startX, startY, startZ;
    if (self->parent.get())
    {
        const Vector& world = *World_140C1C060(&points.scratch, self->parent.get(), points.origin);
        startX = world.x;
        startY = world.y;
        startZ = world.z;
    }
    else
    {
        startZ = points.origin.z;
        startY = points.origin.y;
        startX = points.origin.x;
    }
    const Vector& end = subject->position();
    const float x = end.x - startX;
    const float y = end.y - startY;
    const float z = end.z - startZ;
    const float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x + z*z)));
    const float inverse = g_NormalizeNumerator_1415BB7F4 / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
    const Vector& direction = *AI_HintDirection_140EFD320(self, &points.scratch);
    const float dot = inverse*y*direction.y + inverse*x*direction.x + inverse*z*direction.z;
    return dot > self->facingThreshold;
}
