#include "tier0/platform.h"
#include <cfloat>
#include <intrin.h>
#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: CClientShadowMgr::vfunc_23 (GetShadowProjectionBounds).
// ---------------------------------------------------------------------------

namespace
{
struct Vector
{
    float x, y, z;
};
struct Matrix
{
    float elements[16];
};
struct Shadow
{
    byte reserved[0x70];
    Matrix worldToTexture;
    byte reservedB0[0x90];
};
struct ShadowManager
{
    byte reserved[0x1d0];
    Shadow* shadows;
};
extern "C" bool InvertMatrix_140431B00(const Matrix*, Matrix*);
extern "C" void ProjectVector_140432E10(const Matrix*, const Vector*, Vector*);

FORCEINLINE float Minimum(float first, float second)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(first), _mm_set_ss(second)));
}

FORCEINLINE float Maximum(float first, float second)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(first), _mm_set_ss(second)));
}

FORCEINLINE void ExtendBounds(Vector& minimum, Vector& maximum, const Vector& point)
{
    minimum.x = Minimum(minimum.x, point.x);
    minimum.y = Minimum(minimum.y, point.y);
    minimum.z = Minimum(minimum.z, point.z);
    maximum.x = Maximum(maximum.x, point.x);
    maximum.y = Maximum(maximum.y, point.y);
    maximum.z = Maximum(maximum.z, point.z);
}
}

// @decomp va=0x1405d1370 symbol=GetShadowProjectionBounds_1405D1370 status=cleaned name=CClientShadowMgr::vfunc_23 subsys=client_entities
extern "C" DECOMP_NOINLINE void GetShadowProjectionBounds_1405D1370(ShadowManager* manager, u16 id,
                                                                     Vector* minimum, Vector* maximum)
{
    Matrix inverse;
    struct
    {
        alignas(16) Vector worldPoint;
        alignas(16) Vector corner;
    } points;
    auto& worldPoint = points.worldPoint;
    auto& corner = points.corner;
    InvertMatrix_140431B00(&manager->shadows[id].worldToTexture, &inverse);
    minimum->x = FLT_MAX;
    minimum->y = FLT_MAX;
    minimum->z = FLT_MAX;
    maximum->x = -FLT_MAX;
    maximum->y = -FLT_MAX;
    maximum->z = -FLT_MAX;

    worldPoint.x = 0;
    worldPoint.y = 0;
    worldPoint.z = 0;
    ProjectVector_140432E10(&inverse, &worldPoint, &corner);
    ExtendBounds(*minimum, *maximum, corner);

    corner.x = 0;
    corner.y = 0;
    corner.z = 1;
    ProjectVector_140432E10(&inverse, &corner, &worldPoint);
    ExtendBounds(*minimum, *maximum, worldPoint);
    corner.x = 0;
    corner.y = 1;
    corner.z = 0;
    ProjectVector_140432E10(&inverse, &corner, &worldPoint);
    ExtendBounds(*minimum, *maximum, worldPoint);
    corner.x = 1;
    corner.y = 0;
    corner.z = 0;
    ProjectVector_140432E10(&inverse, &corner, &worldPoint);
    ExtendBounds(*minimum, *maximum, worldPoint);
    corner.x = 0;
    corner.y = 1;
    corner.z = 1;
    ProjectVector_140432E10(&inverse, &corner, &worldPoint);
    ExtendBounds(*minimum, *maximum, worldPoint);
    corner.x = 1;
    corner.y = 0;
    corner.z = 1;
    ProjectVector_140432E10(&inverse, &corner, &worldPoint);
    ExtendBounds(*minimum, *maximum, worldPoint);
    corner.x = 1;
    corner.y = 1;
    corner.z = 0;
    ProjectVector_140432E10(&inverse, &corner, &worldPoint);
    ExtendBounds(*minimum, *maximum, worldPoint);
    corner.x = 1;
    corner.y = 1;
    corner.z = 1;
    ProjectVector_140432E10(&inverse, &corner, &worldPoint);
    ExtendBounds(*minimum, *maximum, worldPoint);
}
