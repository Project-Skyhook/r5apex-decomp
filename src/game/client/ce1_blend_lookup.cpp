#include "tier0/platform.h"
#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: GetBlend.
// ---------------------------------------------------------------------------

namespace
{
struct BlendEnvelope
{
    float startValue;
    float targetValue;
    float startTime;
    float endTime;
};

struct ClientEntity
{
    byte reserved[0xb98];
    BlendEnvelope original;
    bool overriding;
    BlendEnvelope override;
};

struct Globals
{
    byte reserved[0x10];
    float currentTime;
};

extern "C" Globals* g_Globals_14171F448;
FORCEINLINE float EvaluateBlend(const BlendEnvelope& envelope, float time)
{
    const float fraction = (time - envelope.startTime) / (envelope.endTime - envelope.startTime);
    const __m128 clampedLow = _mm_max_ss(_mm_set_ss(fraction), _mm_setzero_ps());
    const float t = _mm_cvtss_f32(_mm_min_ss(clampedLow, _mm_set_ss(1.0f)));
    return envelope.startValue + t * (envelope.targetValue - envelope.startValue);
}
}

// @decomp va=0x1405f1510 symbol=GetBlend_1405F1510 status=cleaned name=GetBlend subsys=client_entities
extern "C" DECOMP_NOINLINE float GetBlend_1405F1510(const ClientEntity* entity)
{
    const float time = g_Globals_14171F448->currentTime;
    if (entity->overriding)
        return EvaluateBlend(entity->override, time);
    return EvaluateBlend(entity->original, time);
}


