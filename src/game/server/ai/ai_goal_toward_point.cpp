// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <cfloat>

namespace
{
struct Vector { float x, y, z; };
extern "C" float g_MinLength_163FEA524;
}

static DECOMP_NOINLINE float DirectionBetweenPoints_140F055F0(unsigned flags, const Vector* start, const Vector* end, Vector* output)
{
    if (flags & ~4u)
    {
        float x = end->x - start->x;
        output->x = x;
        float y = end->y - start->y;
        output->y = y;
        float z = end->z - start->z;
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x + z*z)));
        float inverse = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
        output->x = x * inverse;
        output->y = y * inverse;
        output->z = z * inverse;
        return length;
    }

    float x = end->x - start->x;
    output->x = x;
    float y = end->y - start->y;
    output->z = 0.0f;
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x)));
    float inverse = 1.0f / (length + FLT_MIN);
    output->x = x * inverse;
    output->y = y * inverse;
    return length;
}

namespace
{
struct Actor { byte reserved[0x554]; Vector origin; };
struct Navigator { void* methods; Actor* owner; byte reserved[8]; unsigned hull; };
extern "C" bool SetDirectionalGoal_140F0E7A0(Navigator*, const Vector&, float, float);
}

// @decomp va=0x140f0e890 symbol=SetGoalTowardPoint_140F0E890 status=cleaned name=SetGoalTowardPoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool SetGoalTowardPoint_140F0E890(Navigator* self, const Vector& target, float radius)
{
    Vector direction = target;
    const float distance = DirectionBetweenPoints_140F055F0(self->hull, &self->owner->origin, &target, &direction);
    return SetDirectionalGoal_140F0E7A0(self, direction, distance, radius);
}
