// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct RecvData
{
    byte header[0x20];
    union { Vector vector; byte flag; };
};

struct CEntCollisionProp
{
    byte header[0x10];
    Vector mins, maxs;
};
extern "C" void CollisionProp_SetBounds(CEntCollisionProp*, const Vector*, const Vector*);
extern "C" void CollisionChanged_1407F12F0(void*);
}

// @decomp va=0x1407ef2a0 symbol=RecvCollisionMins_1407EF2A0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void RecvCollisionMins_1407EF2A0(const RecvData* data, CEntCollisionProp* prop, void*)
{
    CollisionProp_SetBounds(prop, &data->vector, &prop->maxs);
}

// @decomp va=0x1407ef2c0 symbol=RecvCollisionMaxs_1407EF2C0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void RecvCollisionMaxs_1407EF2C0(const RecvData* data, CEntCollisionProp* prop, void*)
{
    CollisionProp_SetBounds(prop, &prop->mins, &data->vector);
}

// @decomp va=0x1407ef2e0 symbol=RecvCollisionVector_1407EF2E0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void RecvCollisionVector_1407EF2E0(const RecvData* data, CEntCollisionProp* prop, Vector* value)
{
    const float y = _mm_cvtss_f32(_mm_load_ss(&data->vector.y));
    const float z = data->vector.z;
    const float x = data->vector.x;
    if (x != value->x || y != value->y || z != value->z)
    {
        value->x = x;
        value->y = y;
        value->z = z;
        CollisionChanged_1407F12F0(prop);
    }
}

// @decomp va=0x1407ef330 symbol=RecvCollisionFlag_1407EF330 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void RecvCollisionFlag_1407EF330(const RecvData* data, CEntCollisionProp* prop, byte* value)
{
    if (*value != data->flag)
    {
        *value = data->flag;
        CollisionChanged_1407F12F0(prop);
    }
}
