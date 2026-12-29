// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace ClientScreenSpace
{
struct Vector { union { struct { float x,y,z; }; struct { unsigned xy[2],zBits; }; }; };
struct Matrix;
struct Settings
{
    byte pad[0x78];
    int input, output;
    float limit;
};
struct Control
{
    Vector current, previous, forward, up, right;
    byte pad[0x34];
};
struct Context
{
    byte pad[0x40];
    int flags;
    byte gap[12];
    float time;
    byte pad2[0x18];
    float step;
    byte pad3[0xdc];
    int count;
    Control* volatile controls;
    FORCEINLINE Control& Point(int i)
    {
        i = i < count-1 ? i : count-1;
        return controls[i < 0 ? 0 : i];
    }

};
struct Renderer
{
    struct Methods
    {
        void* pad[28];
        void (*dimensions)(Renderer*, float*, float*);
        Matrix* (*projection)(Renderer*, bool);
    }* methods;
};
struct Manager
{
    byte pad[0x1a0];
    Renderer* renderer;
};
extern "C" Manager* g_Manager_14D4E6D68;
extern "C" bool Project_140F4F6F0(const Vector*, Vector*, const Matrix*);
extern "C" void SetPoint_140AAEE10(Context*, int, const Vector*);

FORCEINLINE float Maximum(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b)));
}
FORCEINLINE float Minimum(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b)));
}

// @decomp va=0x140abc440 symbol=ProjectParticlePoint_140ABC440 status=cleaned name=ProjectParticlePoint subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectParticlePoint_140ABC440(Settings* self, Context* ctx, float, void*)
{
    if (self->output < 0)
        return;
    const Vector& point = ctx->Point(self->input).current;
    bool useView = (ctx->flags >> 25) & 1;
    Vector source;
    __m128d xy = _mm_load_sd((const double*)point.xy);
    source.zBits = point.zBits;
    _mm_store_sd((double*)source.xy,xy);
    Renderer* renderer = g_Manager_14D4E6D68->renderer;
    Vector out;
    Matrix* projection = renderer->methods->projection(renderer, useView);
    bool behind = Project_140F4F6F0(&source,&out,projection);
    float width,height;
    renderer->methods->dimensions(renderer,&width,&height);
    float factor = 100.f / Maximum(Maximum(width,height),1.f);
    width *= factor;
    height *= factor;
    out.x *= width;
    out.y *= height;
    out.z = behind ? -self->limit : 0.f;
    if (self->limit > 0.f)
    {
        out.x = Minimum(Maximum(out.x,-self->limit),self->limit);
        out.y = Minimum(Maximum(out.y,-self->limit),self->limit);
    }
    SetPoint_140AAEE10(ctx,self->output,&out);
}
}


