#include <intrin.h>
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <math.h>

// @decomp va=0x14024cb30 symbol=Engine_CalcBoxMaxRadius status=cleaned name=CalcBoxMaxRadius subsys=engine_core
extern "C" DECOMP_NOINLINE f32 Engine_CalcBoxMaxRadius(const Vector* mins, const Vector* maxs)
{
    f32 ax = static_cast<f32>(fabs(static_cast<f64>(mins->x)));
    f32 bx = static_cast<f32>(fabs(static_cast<f64>(maxs->x)));
    f32 mx = ax;
    if (!(ax > bx)) mx = bx;
    f32 ay = static_cast<f32>(fabs(static_cast<f64>(mins->y)));
    f32 by = static_cast<f32>(fabs(static_cast<f64>(maxs->y)));
    f32 my = ay;
    if (!(ay > by)) my = by;
    f32 az = static_cast<f32>(fabs(static_cast<f64>(mins->z)));
    f32 bz = static_cast<f32>(fabs(static_cast<f64>(maxs->z)));
    f32 mz = az;
    if (!(az > bz)) mz = bz;
    f32 sq = mx * mx;
    sq += my * my;
    sq += mz * mz;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_move_ss(_mm_setzero_ps(), _mm_set_ss(sq))));
}
