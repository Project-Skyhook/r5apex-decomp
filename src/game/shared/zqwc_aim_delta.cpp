// Weapons and combat: computes the aim delta vector between source and target entities.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
using Test = bool(*)(byte*);
using Center = Vector*(*)(byte*, Vector*);
}

extern "C" Vector* Combat_GetAimPoint_Server_140F9EEF0(Vector*, byte*, byte*, bool);
extern "C" void UpdatePosition_140D00790(byte*);
extern "C" void Server_ComputeHitOrigin_140BE1970(byte*, Vector*, int);
extern "C" byte* g_AimOffset_142315318;

static FORCEINLINE bool Check(byte* entity, int offset)
{
    return (*reinterpret_cast<Test**>(entity))[offset / 8](entity);
}

// @decomp va=0x140f9efc0 symbol=ComputeAimDelta_140F9EFC0 status=cleaned name=ComputeAimDelta subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* ComputeAimDelta_140F9EFC0(Vector* result, byte* source, byte* target, bool adjust)
{
    Vector point, origin;
    Combat_GetAimPoint_Server_140F9EEF0(&point, source, target, adjust);
    if (adjust && Check(source, 0x2e8) &&
        (!target || (!Check(target, 0x2e8) && !Check(target, 0x230) && !Check(target, 0x310))))
    {
        if (byte(*reinterpret_cast<u32*>(source + 0x230) >> 11) & 1)
            UpdatePosition_140D00790(source);
        const Vector& pos = *reinterpret_cast<Vector*>(source + 0x450);
        origin = {pos.x, pos.y, *reinterpret_cast<float*>(source + 0x5b00) + 1.f + pos.z};
    }
    else if (Check(source, 0x2e8))
    {
        Vector tmp;
        Server_ComputeHitOrigin_140BE1970(Check(source, 0x2e8) ? source : nullptr, &tmp, 0);
        origin = tmp;
    }
    else
    {
        Vector tmp;
        const Vector* value = (*reinterpret_cast<Center**>(source))[0x4a8 / 8](source, &tmp);
        origin = {value->x, value->y, value->z};
    }
    result->x = point.x - origin.x;
    result->y = point.y - origin.y;
    result->z = point.z - origin.z;
    if (adjust && (!target || (!Check(target, 0x2e8) && !Check(target, 0x230))))
        result->z += *reinterpret_cast<float*>(g_AimOffset_142315318 + 0x68);
    return result;
}
