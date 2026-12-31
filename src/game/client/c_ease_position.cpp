#include "tier0/pointer_bits.h"
#include <xmmintrin.h>
// @decomp-flags /fp:precise
#include "mathlib/rotate_z.h"
#include "mathlib/vector.h"

// @decomp va=0x1406b4d60 symbol=EaseClientPosition_1406B4D60 status=cleaned name=EaseClientPosition subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* EaseClientPosition_1406B4D60(Vector* out, const Vector* base, const Vector* delta, float elapsed, float duration)
{
    const float angle = (elapsed / duration) * 1.5707963705062866f;
    const float cosine = _mm_cvtss_f32(RotationMath::FastSinCos(angle));
    const float dx = PointerOps::ThroughCarry(delta)->x, dy = delta->y, dz = delta->z;
    float offsetX = -(dx * cosine);
    offsetX += dx;
    out->x = offsetX + base->x;
    float offsetY = -(dy * cosine);
    offsetY += dy;
    out->y = offsetY + base->y;
    float offsetZ = -(dz * cosine);
    offsetZ += dz;
    out->z = offsetZ + base->z;
    return out;
}
