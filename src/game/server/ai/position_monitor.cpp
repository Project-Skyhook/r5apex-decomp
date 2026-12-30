#include <intrin.h>
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct Monitor
{
    volatile float origin[3];
    float toleranceSquared;
    int sequence;
    bool active;
};
struct Entity
{
    u8 pad[0x230];
    u32 flags;
    u8 state[0x450 - 0x234];
    float origin[3];
};
extern "C" void CalculateAbsPosition_140D00790(Entity*);
}

// @decomp va=0x140e80f20 symbol=SetMonitor_140E80F20 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetMonitor_140E80F20(Monitor* self, Entity* entity, float tolerance)
{
    if (!entity)
        return;

    if (u8(entity->flags >> 11) & 1)
        CalculateAbsPosition_140D00790(entity);
    self->origin[0] = entity->origin[0];
    self->origin[1] = entity->origin[1];
    self->origin[2] = entity->origin[2];

    tolerance = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(tolerance), _mm_set_ss(1.0f)));
    const __m128i address = _mm_cvtsi64_si128(reinterpret_cast<s64>(self));
    self = reinterpret_cast<Monitor*>(_mm_cvtsi128_si64(address));
    self->toleranceSquared = tolerance * tolerance;
    ++self->sequence;
    self->active = true;
}
