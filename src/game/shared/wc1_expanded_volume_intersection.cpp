// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: IntersectExpandedVolumes implementation.
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};
extern "C" bool ComputeInterval_140318E00(const Vector*, const Vector*, const Vector*, float, float*, float*);

}

// @decomp va=0x1409fcc50 symbol=IntersectExpandedVolumes_1409FCC50 status=cleaned name=IntersectExpandedVolumes subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool IntersectExpandedVolumes_1409FCC50(
    const Vector* start, const Vector* direction, const Vector* center, float radius, float* entry)
{
    float exit;
    if (ComputeInterval_140318E00(start, direction, center, radius, entry, &exit))
    {
        const float fraction = *entry;
        if (!(fraction > 1.0f) && !(0.0f > exit))
        {
            if (fraction < 0.0f)
                *entry = 0.0f;
            return true;
        }
    }
    if (ComputeInterval_140318E00(start, direction, center, radius * 1.25f, entry, &exit))
    {
        const float fraction = *entry;
        if (!(fraction > 1.0f) && !(0.0f > exit))
        {
            if (fraction < 0.0f)
                *entry = 0.0f;
            return true;
        }
    }
    if (ComputeInterval_140318E00(start, direction, center, radius * 1.5f, entry, &exit))
    {
        const float fraction = *entry;
        if (!(fraction > 1.0f) && !(0.0f > exit))
        {
            if (fraction < 0.0f)
                *entry = 0.0f;
            return true;
        }
    }
    return false;
}
