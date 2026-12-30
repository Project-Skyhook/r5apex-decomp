// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include <new>
#include "tier0/platform.h"
#include <xmmintrin.h>

// --- Merged from ec2_decal_material.cpp ---
namespace src_u0 {
// Source Engine engine: CVEfx::DecalShootBrushModel_WithMaterial and DrawTransformedBrush helpers.

namespace
{
struct Vector
{
    float x, y, z;
};

struct Matrix
{
    float rows[3][4];
};

extern "C" const __m128i g_QuadrantParity_1415BCD60;
extern "C" const __m128i g_QuadrantSign_1415BCDB0;
extern "C" const __m128 g_AngleScale_1415BD260;
extern "C" const __m128 g_QuarterTurnScale_1415BDA30;
extern "C" const __m128 g_Sine0_1415BDD80;
extern "C" const __m128 g_Sine1_1415BD320;
extern "C" const __m128 g_Sine2_1415BDE10;
extern "C" const __m128 g_Sine3_1415BD560;
extern "C" const __m128 g_Cosine0_1415BD220;
extern "C" const __m128 g_Cosine1_1415BDD90;
extern "C" const __m128 g_Cosine2_1415BD3C0;
extern "C" const __m128 g_Cosine3_1415BDDE0;
extern "C" const __m128 g_One_141312BB0;
extern "C" const __m128 g_MatrixSigns0_141312BE0;
extern "C" const __m128 g_MatrixSigns1_141312C30;

static DECOMP_NOINLINE void AngleMatrix_14042CFC0(const Vector* angles, Matrix* matrix)
{
    __m128 xy = _mm_castsi128_ps(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(angles)));
    __m128 degrees = _mm_movelh_ps(xy, _mm_load_ss(&angles->z));
    __m128 turns = _mm_mul_ps(_mm_mul_ps(degrees, g_AngleScale_1415BD260), g_QuarterTurnScale_1415BDA30);
    __m128i nearest = _mm_cvtps_epi32(turns);
    __m128i sinSign = _mm_slli_epi32(_mm_and_si128(nearest, g_QuadrantSign_1415BCDB0), 30);
    __m128i cosSign = _mm_slli_epi32(_mm_and_si128(_mm_add_epi32(nearest, g_QuadrantParity_1415BCD60),
                                                  g_QuadrantSign_1415BCDB0), 30);
    __m128 mask = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(nearest, g_QuadrantParity_1415BCD60),
                                                  _mm_setzero_si128()));
    __m128 offset = _mm_sub_ps(turns, _mm_cvtepi32_ps(nearest));
    __m128 square = _mm_mul_ps(offset, offset);
    __m128 sin = _mm_add_ps(_mm_mul_ps(g_Sine0_1415BDD80, square), g_Sine1_1415BD320);
    sin = _mm_add_ps(_mm_mul_ps(sin, square), g_Sine2_1415BDE10);
    sin = _mm_add_ps(_mm_mul_ps(sin, square), g_Sine3_1415BD560);
    sin = _mm_add_ps(_mm_mul_ps(sin, offset), offset);
    __m128 cos = _mm_add_ps(_mm_mul_ps(g_Cosine0_1415BD220, square), g_Cosine1_1415BDD90);
    cos = _mm_add_ps(_mm_mul_ps(cos, square), g_Cosine2_1415BD3C0);
    cos = _mm_add_ps(_mm_mul_ps(cos, square), g_Cosine3_1415BDDE0);
    cos = _mm_sub_ps(g_One_141312BB0, _mm_sub_ps(square, _mm_mul_ps(cos, square)));
    __m128 sine = _mm_xor_ps(_mm_or_ps(_mm_and_ps(mask, sin), _mm_andnot_ps(mask, cos)), _mm_castsi128_ps(sinSign));
    __m128 cosine = _mm_xor_ps(_mm_or_ps(_mm_andnot_ps(mask, sin), _mm_and_ps(mask, cos)), _mm_castsi128_ps(cosSign));

    __m128 pitchRoll = _mm_shuffle_ps(sine, cosine, 0x88);
    __m128 axes = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(pitchRoll), 0x82));
    __m128 high = _mm_movehl_ps(cosine, sine);
    __m128 factors = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(high), 0x63));
    __m128 diagonals = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(high), 0x49)),
                                  g_MatrixSigns0_141312BE0);
    __m128 sineYaw = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sine), 0x55));
    __m128 cosineYaw = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(cosine), 0x55));
    __m128 products = _mm_mul_ps(axes, factors);
    _mm_storeu_ps(matrix->rows[0], _mm_sub_ps(_mm_mul_ps(cosineYaw, products), _mm_mul_ps(sineYaw, diagonals)));
    _mm_storeu_ps(matrix->rows[1], _mm_add_ps(_mm_mul_ps(cosineYaw, diagonals), _mm_mul_ps(sineYaw, products)));
    __m128 last = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(axes), 0x4e));
    _mm_storeu_ps(matrix->rows[2], _mm_xor_ps(_mm_mul_ps(last, factors), g_MatrixSigns1_141312C30));
}

static FORCEINLINE void InverseRotate(const Matrix& matrix, const Vector& in, Vector& out)
{
    out.x = in.x * matrix.rows[0][0] + in.y * matrix.rows[1][0] + in.z * matrix.rows[2][0];
    out.y = in.x * matrix.rows[0][1] + in.y * matrix.rows[1][1] + in.z * matrix.rows[2][1];
    out.z = in.x * matrix.rows[0][2] + in.y * matrix.rows[1][2] + in.z * matrix.rows[2][2];
}

extern "C" void ShootDecal_14027C0B0(void*, int, const void*, const Vector*, const Vector*, void*, int, float);
}

// @decomp va=0x14027e760 symbol=DecalShootBrushModelWithMaterial_14027E760 status=cleaned name=CVEfx::DecalShootBrushModel_WithMaterial subsys=engine_core
extern "C" DECOMP_NOINLINE void DecalShootBrushModelWithMaterial_14027E760(
    void*, void* material, int entity, const void* model, const Vector* origin, const Vector* angles,
    const Vector* position, void* extra, int flags, float scale, const Vector* direction)
{
    Vector localPosition = *position;
    Vector localDirection = *direction;
    if (entity)
    {
        Matrix matrix;
        AngleMatrix_14042CFC0(angles, &matrix);
        const Vector offset = {position->x - origin->x, position->y - origin->y, position->z - origin->z};
        InverseRotate(matrix, offset, localPosition);
        InverseRotate(matrix, *direction, localDirection);
    }
    ShootDecal_14027C0B0(material, entity, model, &localPosition, &localDirection, extra, flags, scale);
}

namespace
{
struct BrushView
{
    byte reserved[0x22];
    byte mode;
};
struct RenderContext
{
    struct Methods
    {
        void* slot0;
        void (*Release)(RenderContext*);
        void (*SetLightingHandle)(RenderContext*, const void*, u16);
        void* slots3[17];
        void (*SetSurfaceHandle)(RenderContext*, int);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved0[29];
        const BrushView* (*GetBrushView)(MaterialSystem*);
        void* reserved1[96];
        RenderContext* (*GetRenderContext)(MaterialSystem*);
    }* methods;
};
struct Surface
{
    byte reserved0[0xe];
    u16 materialIndex;
    byte reserved1[8];
};
struct BrushMaterials
{
    byte reserved0[8];
    short handle;
    byte reserved1[0x16];
};
struct BrushData
{
    byte reserved0[0x78];
    const Surface* surfaces;
    byte reserved1[0x28];
    const u64* active;
    byte reserved2[0xc8];
    const void* lightmap;
};
struct BrushModel
{
    byte reserved[0x140];
    BrushData* brush;
    unsigned firstSurface;
    unsigned surfaceCount;
};
struct RasterizedSurface
{
    const void* methods;
    const Surface* surface;
    byte reserved[0x40];
};
struct SurfaceRenderer
{
    bool (**methods)(SurfaceRenderer*, const void*, const RasterizedSurface*);
};
struct ConVar
{
    byte reserved[0x6c];
    int value;
};
struct MaterialState
{
    Vector origin;
    bool disabled;
};
extern "C" ConVar* g_DrawBrush_14173FDB8;
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" SurfaceRenderer* g_SurfaceRenderer_14B37CA30;
extern "C" BrushMaterials* g_BrushMaterials_14B37DA68;
extern "C" BrushData* g_BrushData_141740D58;
extern "C" float g_BrushTime_14B37D97C;
extern "C" MaterialState* BeginMaterialState_14022EBB0(MaterialState*, const Matrix*, const Vector*, RenderContext*);
extern "C" RasterizedSurface* GetRasterizedSurface_14022E5A0(RasterizedSurface*, const Surface*);
extern "C" void SetSurfaceActive_14027E0C0(unsigned, int);
extern "C" void DrawBrushModel_1401FA5C0(RenderContext*, const void*, const BrushModel*, unsigned);
extern "C" void BeginBrushOverlays_14027C730();
extern "C" void DrawBrushOverlays_14027E050(RenderContext*, int, float);
extern "C" void EndBrushOverlays_14027BB00();
extern "C" void MaterialState_Reset_14022ED10(const MaterialState*);
}

// @decomp va=0x14022edc0 symbol=DrawTransformedBrush_14022EDC0 status=cleaned name=DrawTransformedBrush subsys=engine_core
extern "C" DECOMP_NOINLINE void DrawTransformedBrush_14022EDC0(
    const Vector* view, const void* entity, const BrushModel* model, const Vector* origin, const Vector* angles, unsigned flags)
{
    if (!g_DrawBrush_14173FDB8->value)
        return;

    union
    {
        Matrix transform;
        RasterizedSurface rasterized;
    } scratch;
    Matrix& transform = *new (&scratch.transform) Matrix;
    AngleMatrix_14042CFC0(angles, &transform);
    const float x = origin->x;
    MaterialSystem* materials = g_Materials_14D40B378;
    const float y = origin->y;
    transform.rows[0][3] = x;
    const float z = origin->z;
    const auto methods = materials->methods;
    transform.rows[1][3] = y;
    transform.rows[2][3] = z;
    RenderContext* context = methods->GetRenderContext(materials);
    MaterialState state;
    BeginMaterialState_14022EBB0(&state, &transform, view, context);
    const unsigned skipOverlay = flags & 0x2c000000;
    if (g_SurfaceRenderer_14B37CA30)
    {
        const unsigned first = model->firstSurface;
        _WriteBarrier();
        const Surface* surface = model->brush->surfaces + first;
        for (unsigned index = 0; index < model->surfaceCount; ++index, ++surface)
        {
            const BrushMaterials& material = g_BrushMaterials_14B37DA68[surface->materialIndex];
            const int mode = g_Materials_14D40B378->methods->GetBrushView(g_Materials_14D40B378)->mode;
            const auto setHandle = context->methods->SetSurfaceHandle;
            if (mode == 1)
            {
                setHandle(context, -1);
                context->methods->SetLightingHandle(context, nullptr, 0xffff);
            }
            else
            {
                setHandle(context, material.handle);
                context->methods->SetLightingHandle(context, g_BrushData_141740D58->lightmap, 0);
            }

            RasterizedSurface& rasterized = *new (&scratch.rasterized) RasterizedSurface;
            GetRasterizedSurface_14022E5A0(&rasterized, surface);
            bool active = (*g_SurfaceRenderer_14B37CA30->methods)(g_SurfaceRenderer_14B37CA30, entity, &rasterized);
            const unsigned surfaceIndex = static_cast<unsigned>(surface - g_BrushData_141740D58->surfaces);
            if (active && (g_BrushData_141740D58->active[surfaceIndex >> 6] & (u64(1) << (surfaceIndex & 63))))
                SetSurfaceActive_14027E0C0(surfaceIndex, 1);
        }
    }
    else
    {
        DrawBrushModel_1401FA5C0(context, entity, model, flags);
    }

    if (!skipOverlay)
    {
        BeginBrushOverlays_14027C730();
        DrawBrushOverlays_14027E050(context, 1, g_BrushTime_14B37D97C);
        EndBrushOverlays_14027BB00();
    }

    MaterialState_Reset_14022ED10(&state);
    if (context)
        context->methods->Release(context);
}
// @decomp va=0x14096bfc0 symbol=SetHudCameraTransform_14096BFC0 status=cleaned name=SetHudCameraTransform subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void SetHudCameraTransform_14096BFC0(u8* self, float x, float y, float z, float pitch, float yaw, float roll)
{
    Vector angles{pitch, yaw, roll};
    auto* matrix = reinterpret_cast<Matrix*>(self + 0x1388);
    AngleMatrix_14042CFC0(&angles, matrix);
    matrix->rows[0][3] = x;
    matrix->rows[1][3] = y;
    matrix->rows[2][3] = z;
}
} // namespace src_u0

// --- Merged from ec2_draw_sky.cpp ---
namespace src_u1 {
// Source Engine engine: DrawSkyBox implementation.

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
} // namespace src_u1
