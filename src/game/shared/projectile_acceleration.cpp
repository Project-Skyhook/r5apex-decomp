// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

// @decomp va=0x1409e92c0 symbol=EvaluateConstantAcceleration_1409E92C0 status=cleaned name=EvaluateConstantAcceleration subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void EvaluateConstantAcceleration_1409E92C0(
    const Vector* origin, const Vector* velocity, float verticalAcceleration, float time,
    Vector* position, Vector* resultVelocity)
{
    float x = origin->x + time * velocity->x;
    u64 originValue;
    _addcarry_u64(0, reinterpret_cast<u64>(origin), 0, &originValue);
    origin = reinterpret_cast<const Vector*>(originValue);
    float y = origin->y + time * velocity->y;
    float z = origin->z + time * velocity->z;
    position->x = x;
    position->y = y;
    position->z = z + 0.5f * verticalAcceleration * time * time;
    if (resultVelocity)
    {
        resultVelocity->x = velocity->x;
        resultVelocity->y = velocity->y;
        resultVelocity->z = velocity->z + verticalAcceleration * time;
    }
}
