// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

namespace
{
struct Vector
{
    float x, y, z;
};

struct Cone
{
    Vector origin, direction;
    float reserved, distance, cosine;
};

struct Query
{
    Cone* cone;
    byte pad[8];
    int attempts;
    byte gap[0x30c];
    Vector directions[7];
    int count;
    bool found;
};

extern "C" float g_Epsilon_163FEA524;
extern "C" bool TestPoint_140C4AA80(Vector*, Query*, int);

static DECOMP_NOINLINE bool InCone_1403190E0(Vector* point, Vector* origin, Vector* direction, float cosine, float limit)
{
    float x = point->x - origin->x;
    float y = point->y - origin->y;
    float z = point->z - origin->z;
    float projection = x * direction->x + y * direction->y + z * direction->z;
    if (projection > limit || projection <= 0.0f)
        return false;
    return projection * projection > (x * x + y * y + z * z) * (cosine * cosine);
}
}

// @decomp va=0x140c4ae50 symbol=TryConePoint_140C4AE50 status=cleaned name=TryConePoint subsys=server_and_world
extern "C" DECOMP_NOINLINE int TryConePoint_140C4AE50(Vector* point, Query* query)
{
    Cone* cone = query->cone;
    if (!InCone_1403190E0(point, &cone->origin, &cone->direction, cone->cosine, cone->distance))
        return 0;
    float x = point->x - cone->origin.x;
    float y = point->y - cone->origin.y;
    float z = point->z - cone->origin.z;
    float squared = y * y + x * x + z * z;
    if (float(fabs(double(squared - 0.0f))) <= 0.001f)
        return 0;
    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(squared)));
    float inverse = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(distance), _mm_load_ss(&g_Epsilon_163FEA524)));
    Vector dir = {inverse * x, inverse * y, inverse * z};
    for (int i = 0; i < query->count; ++i)
    {
        Vector& v = query->directions[i];
        float d = dir.y * v.y;
        d += dir.x * v.x;
        d += dir.z * v.z;
        if (d > 0.999762f)
            return 0;
    }
    Vector& out = query->directions[query->count];
    out.x = dir.x;
    out.y = dir.y;
    out.z = dir.z;
    ++query->count;
    if (TestPoint_140C4AA80(point, query, 0))
    {
        query->found = true;
        return 1;
    }
    if (query->attempts == 10 || query->count == 7)
        return 2;
    return 0;
}
