// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>
#include <intrin.h>

namespace
{
struct Position
{
    float x, y, z;
};
struct NavigationHull
{
    byte base[0x14];
    float lowerZ;
    Position extent;
    byte tail[0x40 - 0x24];
};
}
extern "C" const NavigationHull g_navigationHulls_1427C2860[];
extern "C" unsigned ClosestPointOnPoly_140F47300(void*, unsigned, const Position*, Position*, bool*, float*);
extern "C" unsigned FindNearestPoly_140F483F0(void*, const Position*, const Position*, void*, unsigned*, Position*);

// @decomp va=0x140ef9380 symbol=FindNavigationArea_140EF9380 status=cleaned name=FindNavigationArea subsys=ai_and_nav
extern "C" DECOMP_NOINLINE unsigned FindNavigationArea_140EF9380(void* mesh, void* query, int navigationIndex, unsigned preferred, const Position* position, Position* result, unsigned* area)
{
    result->x = position->x;
    result->y = position->y;
    result->z = position->z;
    union
    {
        bool overPolygon;
        unsigned nearest;
    } queryResult;
    Position closest;
    if (preferred)
    {
        float horizontal;
        ClosestPointOnPoly_140F47300(mesh, preferred, position, &closest, &queryResult.overPolygon, &horizontal);
        if (horizontal == 0.0f)
        {
            const float difference = float(fabs(double(const_cast<volatile float&>(position->z) - closest.z)));
            const float height = g_navigationHulls_1427C2860[navigationIndex].extent.z - g_navigationHulls_1427C2860[navigationIndex].lowerZ;
            if (height > difference)
            {
                result->z = closest.z;
                *area = preferred;
                return 0x40000000u;
            }
        }
    }

    queryResult.nearest = 0;
    Position extent = g_navigationHulls_1427C2860[navigationIndex].extent;
    extent.z *= 0.5f;
    extent.x += 64.0f;
    extent.y += 64.0f;
    unsigned status = FindNearestPoly_140F483F0(mesh, position, &extent, query, &queryResult.nearest, &closest);
    u32 nearest = _mm_cvtsi128_si32(_mm_cvtsi32_si128(queryResult.nearest));
    if (!nearest)
        status |= 0x80u;

    const float x = const_cast<volatile float&>(closest.x);
    unsigned* outArea = const_cast<unsigned* volatile&>(area);
    const float y = closest.y;
    result->x = x;
    const float z = closest.z;
    result->z = z;
    *outArea = nearest;
    result->y = y;
    return status;
}
