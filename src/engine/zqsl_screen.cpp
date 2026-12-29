// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector
{
    float x, y, z;
    Vector(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct View
{
    float basis[3][4];
    Vector angles, origin;
    float width, height;
    float projection[4][4];
    byte reserved[0x70];
};
struct Context
{
    struct Methods
    {
        void* unused;
        void (*Release)(Context*);
        void* pad[133];
        void (*GetSize)(Context*, int*, int*);
    }* methods;
};
struct Materials
{
    struct Methods
    {
        void* pad[126];
        Context* (*Acquire)(Materials*);
    }* methods;
};
struct Viewport
{
    View* view;
    byte pad[0x14];
    float scale, width, height, invWidth, invHeight;
    u64 offset;
    byte reserved[16];
    int mode;
    byte unused[12];
};
extern "C" {
extern int g_Pending_16705BA70;
extern Viewport g_Viewport_16705BA68;
extern __m128 g_Basis_16705BAC0[3];
extern __m128i g_Previous_16705BAF0[3];
extern View g_DefaultView_14C05F400;
extern Materials* g_Materials_14D40B378;
extern View* (*g_Allocate_14C1DF350)(int, byte);
extern const __m128 g_AxisX_141312B00, g_AxisY_141312B10, g_AxisZ_141312B20;
extern const __m128 g_UnitW_1415BD720;
void ReleasePending_14045BF20(int, int, s64);
}

static FORCEINLINE void Clear(Vector& v)
{
    v = Vector(0, 0, 0);
}

static FORCEINLINE void Project(View* v, float width, float height)
{
    v->width = width;
    v->height = height;
    float x = 1.0f / (0.0f - width);
    auto& p = v->projection;
    p[0][0] = -2.0f*x; p[0][1] = 0; p[0][2] = 0; p[0][3] = (width+0.0f)*x;
    float y = 1.0f / (height - 0.0f);
    p[1][0] = 0; p[1][1] = -2.0f*y; p[1][2] = 0; p[1][3] = (height+0.0f)*y;
    p[2][0] = 0; p[2][1] = 0; p[2][2] = 0.5f; p[2][3] = 0.5f;
    p[3][0] = 0; p[3][1] = 0; p[3][2] = 0; p[3][3] = 1;
}
}

// @decomp va=0x14027ac00 symbol=InitScreenView_14027AC00 status=cleaned name=InitScreenView subsys=engine_core
extern "C" DECOMP_NOINLINE void InitScreenView_14027AC00()
{
    ReleasePending_14045BF20(g_Pending_16705BA70, 0, -1);
    View* view = g_Allocate_14C1DF350(256, 0x82);
    *view = g_DefaultView_14C05F400;
    Materials* materials = g_Materials_14D40B378;
    Clear(view->angles);
    Clear(view->origin);
    *reinterpret_cast<__m128 __unaligned*>(view->basis[0]) = g_AxisX_141312B00;
    *reinterpret_cast<__m128 __unaligned*>(view->basis[1]) = g_AxisY_141312B10;
    *reinterpret_cast<__m128 __unaligned*>(view->basis[2]) = g_AxisZ_141312B20;
    Context* context = (Context*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)materials->methods->Acquire(materials)));
    int w, h;
    context->methods->GetSize(context, &w, &h);
    float width = float(w);
    float height = float(h);
    Project(view, width, height);
    Viewport& vp = g_Viewport_16705BA68;
    vp.view = view;
    vp.width = width;
    vp.height = height;
    vp.scale = 1.0f;
    vp.offset = 0;
    vp.mode = 0;
    vp.invWidth = 1.0f / width;
    vp.invHeight = 1.0f / height;
    g_Basis_16705BAC0[1] = _mm_set_ps(1, 0, 0, width);
    g_Basis_16705BAC0[2] = _mm_set_ps(1, 0, height, 0);
    g_Basis_16705BAC0[0] = g_UnitW_1415BD720;
    g_Previous_16705BAF0[1] = _mm_castps_si128(g_Basis_16705BAC0[1]);
    g_Previous_16705BAF0[0] = _mm_castps_si128(g_Basis_16705BAC0[0]);
    g_Previous_16705BAF0[2] = _mm_castps_si128(g_Basis_16705BAC0[2]);
    context->methods->Release(context);
}
