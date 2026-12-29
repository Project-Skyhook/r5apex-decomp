// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

extern "C" float Sqrt_141203A58(float);
extern "C" float Atan2_1412003A4(float, float);
extern "C" float Floor_141201848(float);

static FORCEINLINE unsigned Noise(unsigned key)
{
    unsigned hash = _rotl(key * 0xcc9e2d51u, 15) * 0x1b873593u;
    hash = _rotl(hash, 13) * 5 + 0xe6546b64u;
    hash ^= 4;
    hash ^= hash >> 16;
    hash *= 0x85ebca6bu;
    hash ^= hash >> 13;
    hash *= 0xc2b2ae35u;
    return (hash ^ (hash >> 16)) & 1023;
}

// @decomp va=0x1402b49c0 symbol=ChromaRadialNoise_1402B49C0 status=matched name=sub_1402b49c0 subsys=engine_core
extern "C" float ChromaRadialNoise_1402B49C0(const float* point, float time)
{
    float x = point[0] - 10.0f;
    float y = (point[1] - 12.0f) * 2.0f;
    float distance = Sqrt_141203A58(x * x + y * y) / 15.f;
    float radius = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(distance)));
    float angle = Atan2_1412003A4(y, x) * 5.0f;
    radius = radius * 2.5f - time * 10.0f;
    int ring = int(Floor_141201848(radius));
    if (ring & 1)
        angle += 0.5f;
    angle += Noise(ring) * 0.3f / 1024.0f;
    int sector = int(Floor_141201848(angle));
    float dy = Noise((unsigned(sector) << 10) | ring) * 0.2f / 1024.0f - 0.1f;
    float dx = Noise((unsigned(ring) << 10) | sector) * 0.2f / 1024.0f - 0.1f;
    if (float(fabs(double(dx + angle - sector - 0.5f))) > 0.2f)
        return 0.0f;
    if (float(fabs(double(dy + radius - ring - 0.5f))) > 0.4f)
        return 0.0f;
    return 1.0f;
}
