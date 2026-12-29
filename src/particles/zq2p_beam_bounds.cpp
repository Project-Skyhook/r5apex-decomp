#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Vector
{
    float x, y, z;
};
struct Beam
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x328 - 0x234];
    byte collision[0x450 - 0x328];
    Vector origin;
};

extern "C" const Vector* GetBeamStart_140B6E9B0(Beam*);
extern "C" const Vector* GetEntityPosition_140B6EA80(Beam*);
extern "C" void UpdateOrigin_140D00790(Beam*);
extern "C" void SetCollisionBounds_140B73330(void*, const Vector*, const Vector*);

static FORCEINLINE __m128 ExtractY(__m128 xy)
{
    const __m128 pair = _mm_castpd_ps(_mm_set_sd(_mm_cvtsd_f64(_mm_castps_pd(xy))));
    return _mm_move_ss(_mm_setzero_ps(), _mm_set1_ps(pair.m128_f32[1]));
}

static FORCEINLINE const Vector& GetOrigin(Beam* self)
{
    if (static_cast<byte>(self->flags >> 11) & 1)
        UpdateOrigin_140D00790(self);
    return self->origin;
}
}

// @decomp va=0x140b6f2d0 symbol=UpdateBeamBounds_140B6F2D0 status=cleaned name=UpdateBeamBounds subsys=particles
extern "C" DECOMP_NOINLINE void UpdateBeamBounds_140B6F2D0(Beam* self)
{
    Vector mins, maxs;
    const auto* start = GetBeamStart_140B6E9B0(self);
    const __m128 startXY = _mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(start)));
    std::memcpy(&mins.z, &start->z, 4);

    const auto* end = GetEntityPosition_140B6EA80(self);
    const __m128 endXY = _mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(end)));
    const __m128 startX = _mm_move_ss(_mm_setzero_ps(), startXY);
    const __m128 startY = ExtractY(startXY);
    std::memcpy(&maxs.z, &end->z, 4);
    const __m128 endY = ExtractY(endXY);
    const __m128 endX = _mm_move_ss(_mm_setzero_ps(), endXY);
    _mm_store_sd(reinterpret_cast<double*>(&mins), _mm_castps_pd(startXY));
    _mm_store_sd(reinterpret_cast<double*>(&maxs), _mm_castps_pd(endXY));

    const float minY = _mm_cvtss_f32(_mm_min_ss(startY, endY));
    const float minX = _mm_cvtss_f32(_mm_min_ss(startX, endX));
    const float minZ = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(mins.z), _mm_set_ss(maxs.z)));
    const float maxX = _mm_cvtss_f32(_mm_max_ss(startX, endX));
    const float maxY = _mm_cvtss_f32(_mm_max_ss(startY, endY));
    const float maxZ = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(mins.z), _mm_set_ss(maxs.z)));
    const auto& origin1 = GetOrigin(self);
    maxs = {maxX - origin1.x, maxY - origin1.y, maxZ - origin1.z};
    const auto& origin2 = GetOrigin(self);
    mins = {minX - origin2.x, minY - origin2.y, minZ - origin2.z};
    SetCollisionBounds_140B73330(self->collision, &mins, &maxs);
}
