#include "tier0/pointer_bits.h"
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <stddef.h>

namespace HitQuery
{
struct Vector
{
    float x, y, z;
};

struct Entity
{
    byte pad[0x230];
    u32 flags;
    byte gap[0x408 - 0x234];
    float axis[3][4];
};

struct Hit
{
    Entity* entity;
    Vector position;
    float distance;

    FORCEINLINE void Reset()
    {
        entity = nullptr;
        distance = -1.f;
    }
};

struct Query
{
    const void* methods;
    Entity* entity;
    Vector origin, direction, up, right;
    float length, width, height;
    Hit hits[64];
    int count;
    bool active;
};

static_assert(sizeof(Hit) == 24, "Hit record layout");
static_assert(offsetof(Query, hits) == 0x50, "Hit buffer offset");
static_assert(offsetof(Query, active) == 0x654, "Query state offset");

extern "C" const byte g_QueryMethods_1414EDD40;
extern "C" void UpdateTransform_140D00790(Entity*);
extern "C" float g_MinLength_163FEA524;

// @decomp va=0x140be4d80 symbol=InitHitQuery_140BE4D80 status=cleaned name=InitHitQuery subsys=particles
extern "C" DECOMP_NOINLINE Query* InitHitQuery_140BE4D80(Query* self, Entity& entity,
    const Vector& origin, const Vector& direction, float length, float width, float height)
{
    self->entity = &entity;
    self->methods = &g_QueryMethods_1414EDD40;
    PointerOps::ThroughSimd(self)->origin = origin;
    self->direction = direction;
    self->length = length;
    self->width = width;
    self->height = height;
    // Clear the hit records in groups of eight.
#define RESET_HIT_GROUP(base) \
    self->hits[base + 0].Reset(); self->hits[base + 1].Reset(); \
    self->hits[base + 2].Reset(); self->hits[base + 3].Reset(); \
    self->hits[base + 4].Reset(); self->hits[base + 5].Reset(); \
    self->hits[base + 6].Reset(); self->hits[base + 7].Reset()

    RESET_HIT_GROUP(0);
    RESET_HIT_GROUP(8);
    RESET_HIT_GROUP(16);
    RESET_HIT_GROUP(24);
    RESET_HIT_GROUP(32);
    RESET_HIT_GROUP(40);
    RESET_HIT_GROUP(48);
    RESET_HIT_GROUP(56);
#undef RESET_HIT_GROUP
    self->count = 0;

    // Build the local basis from the current entity transform.
    Entity* owner = static_cast<volatile Query*>(self)->entity;
    if (static_cast<byte>(owner->flags >> 11) & 1)
        UpdateTransform_140D00790(owner);
    float z = static_cast<const volatile float&>(owner->axis[2][0]);
    float y = static_cast<const volatile float&>(owner->axis[1][0]);
    float x = static_cast<const volatile float&>(owner->axis[0][0]);
    static_cast<volatile float&>(self->up.x) = x;
    static_cast<volatile float&>(self->up.y) = y;
    static_cast<volatile float&>(self->up.z) = z;
    Vector& right = self->right;
    const Vector& forward = self->direction;
    const Vector& up = self->up;
    right.x = z * forward.y - y * forward.z;
    right.y = _mm_cvtss_f32(_mm_mul_ss(_mm_load_ss(&forward.z), _mm_load_ss(&up.x))) - up.z * forward.x;
    __m128 left = _mm_mul_ss(_mm_set_ss(up.y), _mm_load_ss(&forward.x));
    __m128 axisZ = _mm_sub_ss(left, _mm_mul_ss(_mm_set_ss(forward.y), _mm_load_ss(&up.x)));
    float rz = _mm_cvtss_f32(axisZ);
    float magnitude = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(right.y * right.y + right.x * right.x + rz * rz)));
    float scale = 1.f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(magnitude), _mm_load_ss(&g_MinLength_163FEA524)));
    right.x *= scale;
    right.y *= scale;
    _mm_store_ss(&right.z, _mm_mul_ss(axisZ, _mm_load_ss(&scale)));
    self->active = true;
    return self;
}

}
