// @decomp-ltcg
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise

#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>
namespace
{
struct Vertex {
    float x, y;
    float u, v;
};
extern "C" int g_Left_167F50700;
extern "C" int g_Top_167F50704;
extern "C" int g_Right_167F50708;
extern "C" int g_Bottom_167F5070C;
extern "C" bool g_ClippingEnabled_14D4108BE;
extern "C" bool g_KeepTexcoords_14D4108BF;

static __declspec(noinline) float ClipRemap_14053B8B0(float pos, float lo, float hi, float from, float to)
{
    if (lo == hi)
        return from + (to - from) * 0.5f;
    return from + (to - from) * ((pos - lo) / (hi - lo));
}

__forceinline float Maximum(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }
__forceinline float Minimum(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
}

static __declspec(noinline) bool ClipTextureRect_14053B900(const Vertex& first, const Vertex& second, Vertex& clippedFirst, Vertex& clippedSecond)
{
    const auto x = first.x;
    if (g_ClippingEnabled_14D4108BE) {
        const auto y = first.y;
        const auto right = second.x;
        const auto bottom = second.y;
        const auto x0 = Maximum(x, float(g_Left_167F50700));
        const auto y0 = Maximum(y, float(g_Top_167F50704));
        const auto x1 = Minimum(right, float(g_Right_167F50708));
        const auto y1 = Minimum(bottom, float(g_Bottom_167F5070C));
        if (x0 >= x1 || y0 >= y1)
            return false;
        clippedFirst.x = x0;
        clippedFirst.y = y0;
        clippedSecond.x = x1;
        clippedSecond.y = y1;
        if (!g_KeepTexcoords_14D4108BF) {
            const auto endU = second.u;
            const auto u = static_cast<const volatile Vertex&>(first).u;
            const auto v = first.v;
            const auto endV = second.v;
            clippedFirst.u = ClipRemap_14053B8B0(x0, x, right, u, endU);
            clippedSecond.u = ClipRemap_14053B8B0(x1, x, right, u, endU);
            clippedFirst.v = ClipRemap_14053B8B0(y0, y, bottom, v, endV);
            clippedSecond.v = ClipRemap_14053B8B0(y1, y, bottom, v, endV);
            return true;
        } else {
            clippedFirst.u = first.u;
            clippedFirst.v = first.v;
        }
    } else {
        clippedFirst.x = x;
        clippedFirst.y = first.y;
        clippedFirst.u = first.u;
        clippedFirst.v = first.v;
        clippedSecond.x = second.x;
        clippedSecond.y = second.y;
    }
    clippedSecond.u = second.u;
    clippedSecond.v = second.v;
    return true;
}

namespace
{
struct Surface
{
    byte pad[0x18];
    int x, y;
    byte pad2[0x18];
    u32 color;
    byte pad3[0x14];
    void* material;
    byte pad4[0x10248 - 0x58];
    float z;
};
struct Rect { int x0, y0, x1, y1; };
struct Output
{
    float x, y, z;
    u32 color;
    FORCEINLINE void Set(float a, float b, float depth)
    {
        x = a;
        y = b;
        z = depth;
    }
};
struct Layout { u64 format; u32 stride, reserved, first, count; };
struct Context
{
    struct Methods
    {
        void* slot;
        void (*Release)(Context*);
        void* pad[17];
        void (*Bind)(Context*, void*, void*);
        void* pad2[63];
        Output* (*Begin)(Context*, int, Layout*, int);
        void* slot2;
        void (*End)(Context*, int);
        void* pad3[10];
        void (*Draw)(Context*, Layout*, int);
    }* table;
};
struct Materials
{
    struct Methods
    {
        void* pad[126];
        Context* (*GetContext)(Materials*);
    }* table;
};
extern "C" Materials* g_Materials_14D40B320;
static FORCEINLINE Context* Acquire()
{
    return g_Materials_14D40B320->table->GetContext(g_Materials_14D40B320);
}
}

// @decomp va=0x140540f40 symbol=DrawSolidRects_140540F40 status=cleaned name=CMatSystemSurface__DrawFilledRectArray subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DrawSolidRects_140540F40(Surface* s, Rect* rects, int count)
{
    if (!reinterpret_cast<byte*>(&s->color)[3])
        return;
    void* material = s->material;
    Context* context = Acquire();
    context = reinterpret_cast<Context*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)context)));
    context->table->Bind(context, material, nullptr);
    context->table->Release(context);
    Context* next = Acquire();
    context = reinterpret_cast<Context*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)next)));
    Layout layout = { 0x11, 16, 0, 0, 0 };
    Output* out = context->table->Begin(context, count * 4, &layout, 9);
    if (out)
    {
        for (int i = 0; i < count; ++i)
        {
            Rect& rect = rects[i];
            Vertex input[2] = {
                {float(s->x + rect.x0), float(s->y + rect.y0), 0, 0},
                {float(s->x + rect.x1), float(s->y + rect.y1), 0, 0}
            };
            Vertex result[2];
            // This path expects each rectangle to intersect the active clip region.
            ClipTextureRect_14053B900(input[0], input[1], result[0], result[1]);
            out->Set(result[0].x, result[0].y, s->z);
            out->color = s->color;
            ++out;
            out->Set(result[1].x, result[0].y, s->z);
            out->color = s->color;
            ++out;
            out->Set(result[1].x, result[1].y, s->z);
            out->color = s->color;
            ++out;
            out->Set(result[0].x, result[1].y, s->z);
            out->color = s->color;
            ++out;
        }
        context->table->End(context, layout.count);
        context->table->Draw(context, &layout, 0);
    }
    context->table->Release(context);
}
