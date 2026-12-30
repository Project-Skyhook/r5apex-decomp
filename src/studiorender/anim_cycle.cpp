// @decomp-flags /fp:precise
#include <xmmintrin.h>
#include "tier0/platform.h"

namespace
{
struct Renderable
{
    struct VTable
    {
        void* reserved[11];
        void* (*GetModel)(Renderable*);
    }* methods;
};

struct AnimEntity
{
    u8 pad00[0x10];
    Renderable renderable;
    u8 pad18[0xf00];
    f32 animTime;
    f32 cycle;
    f32 rate;
    u8 padF24[8];
    s32 seq;
    u8 padF30[0x1b0];
    void* hdr;
};

extern "C" void Anim_LockStudioHdr_1407CA870(void*);
extern "C" f32 Anim_GetSeqDuration_1407C8930(AnimEntity*, s32);
extern "C" u8 Seq_IsLooping_140B416E0(void*, s32);
}

// @decomp va=0x1407c3970 symbol=ComputeCycle_1407C3970 status=cleaned name=ComputeCycle subsys=animation
extern "C" DECOMP_NOINLINE f32 ComputeCycle_1407C3970(AnimEntity* self, f32 time)
{
    f32 dt = time - self->animTime;
    f32 adv = Anim_GetSeqDuration_1407C8930(self, self->seq) * dt * self->rate;
    s32 seq = self->seq;
    if (!self->hdr && self->renderable.methods->GetModel(&self->renderable))
        Anim_LockStudioHdr_1407CA870(self);
    if (Seq_IsLooping_140B416E0(self->hdr, seq) & 1)
    {
        f64 d = (f64)adv;
        f32 frac = (f32)(d - (f64)(s32)d);
        if (frac < 0.0f)
            frac += 1.0f;
        return frac;
    }

    const __m128 cycle = _mm_set_ss(adv + self->cycle);
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(cycle, _mm_setzero_ps()), _mm_set_ss(1.0f)));
}
