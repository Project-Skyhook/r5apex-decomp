// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

namespace
{
struct Vector3 { float x, y, z; };
struct Range { float start, end; };
struct Element
{
    byte pad[0x40];
    Element* parent;
    byte gap[0x60];
    unsigned flags;
    byte reserved[20];
    Range cone, focus, distance;
    Range coneScale, focusScale, distanceScale;
    byte spare[44];
    bool spatial;
};
extern "C" void Origin_140983DB0(Element*, Vector3*);
static FORCEINLINE float Lerp(const Range& range, float t)
{
    return range.start + (range.end - range.start) * t;
}
static FORCEINLINE float Square(float n) { return n * n; }
}

// @decomp va=0x140984160 symbol=Hud_Scale_140984160 status=cleaned name=HudElement::ComputeScale subsys=hud_and_rui
extern "C" float Hud_Scale_140984160(Element* self, const Vector3* eye, const Vector3* forward, float blend)
{
    if (!self->spatial && (!self->parent || !self->parent->spatial))
        return Lerp(self->coneScale, 1.0f - blend);

    Vector3 pos;
    Origin_140983DB0(self, &pos);
    float x = pos.x - eye->x, y = pos.y - eye->y, z = pos.z - eye->z;
    float dot = y * forward->y + x * forward->x + z * forward->z;
    float lengthSquared = y * y + x * x + z * z;
    float cosineSquared = dot * dot / lengthSquared;
    float scale = 1.0f;
    if (self->flags & 2)
    {
        float t = 1.0f;
        if (blend != 0.0f)
        {
            float low = Square(self->cone.start), high = Square(self->cone.end);
            if (cosineSquared > low && dot > 0.0f)
            {
                t = high > cosineSquared ? (cosineSquared - high) / (low - high) : 0.0f;
                t = t * blend + (1.0f - blend);
            }
            scale = Lerp(self->coneScale, t);
        }
    }
    if (self->flags & 4)
    {
        float t = 1.0f;
        float low = Square(self->focus.start), high = Square(self->focus.end);
        if (cosineSquared > low && dot > 0.0f)
        {
            if (high > cosineSquared)
                t = (cosineSquared - low) / (high - low);
        }
        else
            t = 0.0f;
        scale *= Lerp(self->focusScale, t);
    }
    if (self->flags & 8)
    {
        float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(lengthSquared)));
        float a = self->distance.start, b = self->distance.end;
        float fade;
        float end = self->distanceScale.end;
        float start = self->distanceScale.start;
        if (a == b)
            fade = distance - b >= 0 ? end : start;
        else
        {
            float fraction = (distance - a) / (b - a);
            fade = Lerp({start, end}, _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_set_ss(fraction), _mm_setzero_ps()), _mm_set_ss(1.0f))));
        }
        scale *= fade;
    }
    return scale;
}
