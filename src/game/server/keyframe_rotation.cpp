#include <emmintrin.h>
// @decomp-ltcg
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include "mathlib/quaternion_align.h"

static DECOMP_NOINLINE void Align_14042D7F0(const Quaternion* p, const Quaternion* q, Quaternion* result)
{
    QuaternionMath::Align(&p->x, &q->x, &result->x);
}

static DECOMP_NOINLINE void MultiplyDistinct_14042E2F0(const Quaternion& p, const Quaternion& q, Quaternion& qt)
{
    Quaternion qc;
    Align_14042D7F0(&p, &q, &qc);
    QuaternionMath::MultiplyAligned(p, qc, qt);
}

namespace
{
struct KeyframeEntity
{
    u8 pad[0xb20];
    u32 count;
    u8 gap[0x30c];
    Quaternion rotations[32];
};
}

// @decomp va=0x140c2e6f0 size=162 symbol=GetRelativeQuat_140C2E6F0 status=cleaned name=GetRelativeQuat subsys=server_and_world
extern "C" DECOMP_NOINLINE Quaternion* GetRelativeQuat_140C2E6F0(KeyframeEntity* self, Quaternion* out)
{
    u32 idx = self->count;
    if (idx == 0)
    {
        *out = Quaternion{ 0.0f, 0.0f, 0.0f, 1.0f };
        return out;
    }
    Quaternion conj;
    conj.x = -self->rotations[0].x;
    conj.y = -self->rotations[0].y;
    conj.z = -self->rotations[0].z;
    conj.w = self->rotations[0].w;
    alignas(16) Quaternion res;
    MultiplyDistinct_14042E2F0(self->rotations[idx - 1], conj, res);
    _mm_storeu_si128(reinterpret_cast<__m128i*>(out), _mm_castps_si128(_mm_load_ps(&res.x)));
    return out;
}
