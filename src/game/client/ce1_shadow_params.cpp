#include "tier0/platform.h"
#include <emmintrin.h>

// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

// ---------------------------------------------------------------------------
// Source Engine client entities: CClientShadowMgr::vfunc_25 (GetShadowParams).
// ---------------------------------------------------------------------------

namespace
{
struct Vector
{
    float x, y, z;
};

struct Matrix
{
    float m[16];
};

struct ShadowParams
{
    Matrix projection;
    Vector minimum;
    Vector maximum;
    float falloff;
    byte reserved5C[4];
    float textureBounds[4];
};

struct Shadow
{
    byte reserved00[0x28];
    unsigned tile;
    Vector minimum;
    Vector maximum;
    byte reserved44[4];
    float falloff;
    byte reserved4C[0x24];
    Matrix projection;
    byte reservedB0[0x90];
};

struct ShadowManager
{
    byte reserved[8];
    unsigned atlas;
    byte reserved0C[0x1c4];
    Shadow* shadows;
};

struct ShadowAtlas
{
    unsigned width;
    unsigned height;
    byte reserved[0x8020];
};

extern "C" ShadowAtlas g_Atlases_164734D00[];
extern "C" void GetTileRect_1407453A0(ShadowAtlas*, unsigned, unsigned*, unsigned*, unsigned*);
}

// @decomp va=0x1405d2790 symbol=GetShadowParams_1405D2790 status=cleaned name=CClientShadowMgr::vfunc_25 subsys=client_entities
extern "C" DECOMP_NOINLINE void GetShadowParams_1405D2790(ShadowManager* manager, u16 handle, ShadowParams* out)
{
    const Shadow& shadow = manager->shadows[handle];
    _mm_storeu_ps(&out->projection.m[0], _mm_loadu_ps(&shadow.projection.m[0]));
    _mm_storeu_ps(&out->projection.m[4], _mm_loadu_ps(&shadow.projection.m[4]));
    _mm_storeu_ps(&out->projection.m[8], _mm_loadu_ps(&shadow.projection.m[8]));
    _mm_storeu_ps(&out->projection.m[12], _mm_loadu_ps(&shadow.projection.m[12]));
    out->falloff = shadow.falloff;
    __m128 bounds;
    if (manager->atlas != 0xffffffff && shadow.tile != 0xffffffff)
    {
        ShadowAtlas& atlas = g_Atlases_164734D00[manager->atlas & 15];
        unsigned x, y, size;
        GetTileRect_1407453A0(&atlas, shadow.tile, &x, &y, &size);
        const float width = static_cast<float>(atlas.width);
        const float height = static_cast<float>(atlas.height);
        const float pixels = static_cast<float>(size - 1);
        const float x0 = static_cast<float>(x) / width + 0.5f / width;
        const float y0 = static_cast<float>(y) / height + 0.5f / height;
        bounds = _mm_setr_ps(x0, y0, pixels / width, pixels / height);
    }
    else
    {
        bounds = _mm_setzero_ps();
    }

    _mm_storeu_si128(reinterpret_cast<__m128i*>(out->textureBounds), _mm_castps_si128(bounds));
    out->minimum.x = shadow.minimum.x;
    out->minimum.y = shadow.minimum.y;
    out->minimum.z = shadow.minimum.z;
    out->maximum.x = shadow.maximum.x;
    out->maximum.y = shadow.maximum.y;
    out->maximum.z = shadow.maximum.z;
}

