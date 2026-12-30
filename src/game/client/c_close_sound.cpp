// @decomp-flags /fp:precise
#include <intrin.h>
#include "mathlib/vector.h"

namespace
{
struct Range { u8 pad[0x68]; float value; };
extern "C" Range* g_Range_142336358;
extern "C" Vector g_Origin_1655B9BB0;
extern "C" Vector g_Direction_1655B9BBC;
extern "C" float Sqrt_141203A58(float);
}

// @decomp va=0x1409523f0 symbol=AdjustCloseSound_1409523F0 status=cleaned name=AdjustCloseSound subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool AdjustCloseSound_1409523F0(Vector* point)
{
    Vector pos = *point;
    float x = pos.x - g_Origin_1655B9BB0.x;
    float range = g_Range_142336358->value;
    float y = pos.y - g_Origin_1655B9BB0.y;
    float z = pos.z - g_Origin_1655B9BB0.z;
    float distance = x * x + y * y + z * z;
    if (distance >= range * range)
        return false;
    float scale = distance <= 1.0f ? 1.0f : Sqrt_141203A58(distance);
    _ReadBarrier();
    float dz = g_Direction_1655B9BBC.z * scale + g_Origin_1655B9BB0.z;
    float dx = g_Direction_1655B9BBC.x * scale + g_Origin_1655B9BB0.x;
    float dy = g_Direction_1655B9BBC.y * scale + g_Origin_1655B9BB0.y;
    point->z = dz;
    point->x = dx;
    point->y = dy;
    return true;
}
