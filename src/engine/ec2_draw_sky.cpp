// @decomp-ltcg
// Source Engine engine: DrawSkyBox implementation.
#include <xmmintrin.h>
#include "tier0/platform.h"

namespace
{
struct SkyVertex
{
    float position[3];
    unsigned color;
    float u;
    float v;
};

struct SkyVertexBuffer
{
    unsigned long long format;
    unsigned stride;
    unsigned reserved;
    void* buffer;
};

struct Material;
struct RenderContext;
struct MaterialSystem;
struct RenderContextMethods
{
    void* addRef;
    void (*release)(RenderContext*);
    void* beforeBind[17];
    void (*bind)(RenderContext*, Material*, void*);
    void* beforeLock[63];
    SkyVertex* (*lock)(RenderContext*, int, SkyVertexBuffer*, unsigned);
    void* lockIndexed;
    void (*unlock)(RenderContext*, int);
    void* beforeDraw[10];
    void (*draw)(RenderContext*, SkyVertexBuffer*, unsigned);
};

struct ReleaseContext
{
    RenderContext* value;
    ~ReleaseContext();
};

struct RenderContext
{
    const RenderContextMethods* methods;
};

inline ReleaseContext::~ReleaseContext()
{
    if (value)
        value->methods->release(value);
}

struct MaterialSystemMethods
{
    void* beforeGetContext[126];
    RenderContext* (*getContext)(MaterialSystem*);
};

struct MaterialSystem
{
    const MaterialSystemMethods* methods;
};

extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" Material* g_SkyMaterials_14B37C800[6];
extern "C" const int g_SkyFaceMaterialIndices_1412FF6B0[6];
extern "C" const int g_SkyFaceAxes_1412FF640[6][3];
extern "C" const float g_SkyDistance_1415BC2E4;

static DECOMP_NOINLINE void BuildSkyVertex_14022B3F0(float x, float y, int face, const float* origin,
                                                     float distance, SkyVertex* vertex)
{
    if (x < -1.0f)
        x = -1.0f;
    else
        x = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(1.0f), _mm_set_ss(x)));
    if (y < -1.0f)
        y = -1.0f;
    else
        y = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(1.0f), _mm_set_ss(y)));
    const float extent = distance * 0.5773500204086304f;
    const float axes[] = { extent * x, extent * y, extent };
    const int* mapping = g_SkyFaceAxes_1412FF640[face];
    const int a = mapping[0];
    const float sx = (a < 0 ? -axes[~a] : axes[a - 1]) + origin[0];
    const int b = mapping[1];
    const float sy = (b < 0 ? -axes[~b] : axes[b - 1]) + origin[1];
    const int c = mapping[2];
    const float sz = (c < 0 ? -axes[~c] : axes[c - 1]) + origin[2];
    vertex->position[1] = sy;
    vertex->position[0] = sx;
    vertex->position[2] = sz;
    vertex->color = 0xffffffff;
    vertex->u = static_cast<float>(static_cast<double>(x + 1.0f) * 0.5);
    const float v = static_cast<float>(static_cast<double>(y + 1.0f) * 0.5);
    vertex->v = static_cast<float>(1.0 - static_cast<double>(v));
}
}

// @decomp va=0x14022b540 symbol=DrawSkyBox_14022B540 status=cleaned name=DrawSkyBox subsys=engine_core
extern "C" void DrawSkyBox_14022B540(const float* origin)
{
    MaterialSystem* materials = g_Materials_14D40B378;
    ReleaseContext owner{materials->methods->getContext(materials)};
    RenderContext* context = owner.value;
    const int* materialIndex = g_SkyFaceMaterialIndices_1412FF6B0;
    const float distance = g_SkyDistance_1415BC2E4;
    for (int face = 0; face < 6; ++face, ++materialIndex)
    {
        if (!g_SkyMaterials_14B37C800[*materialIndex])
            continue;
        SkyVertexBuffer buffer = { 0x2000011, sizeof(SkyVertex), 0, nullptr };
        SkyVertex* vertices = context->methods->lock(context, 4, &buffer, 0x13);
        if (!vertices)
            continue;
        BuildSkyVertex_14022B3F0(-1.0f, -1.0f, face, origin, distance, vertices);
        BuildSkyVertex_14022B3F0(-1.0f, 1.0f, face, origin, distance, vertices + 1);
        BuildSkyVertex_14022B3F0(1.0f, 1.0f, face, origin, distance, vertices + 2);
        BuildSkyVertex_14022B3F0(1.0f, -1.0f, face, origin, distance, vertices + 3);
        context->methods->unlock(context, 4);
        context->methods->bind(context, g_SkyMaterials_14B37C800[*materialIndex], nullptr);
        context->methods->draw(context, &buffer, 0);
    }
}
