// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Texture
{
    struct Methods
    {
        void* slots[3];
        int (*Width)(Texture*);
        int (*Height)(Texture*);
    }* methods;
};
struct Frame { Texture* target; byte pad[152]; };
struct Context { byte pad[88]; Frame* frames; byte reserved[16]; int count; };
struct Vertex
{
    float x, y, z;
    float nx, ny, nz;
    // Keep UV writes after the position and normal in the mapped stream.
    volatile float u, v;
    float tx, ty, tz;
    float bx, by, bz;
};
static_assert(sizeof(Vertex) == 56, "Quad vertex stride");
struct Format { u64 flags, stride, reserved; };
struct Matrix { __m128 columns[4]; };
struct Renderer
{
    byte pad[0x574];
    u32 dirty, depth[3];
    byte rest[8];
    Matrix stack[3][16];
};
extern "C" int g_Width_14D3F7F50, g_Height_14D3F7F54;
extern "C" Renderer g_Renderer_141989BE0;
extern "C" Matrix g_Identity_141312B00;
extern "C" Vertex* LockQuad_140408D00(int, Format*, int);
extern "C" void BindMaterial_1403D3C90(Context*, void*, void*);
extern "C" void UnlockDynamicBuf_140408E20(u32);
extern "C" void Call410080_140410080(void*, void*, u32, u8);

static FORCEINLINE void SetVertex(Vertex& vertex, float x, float y, float u, float v)
{
    vertex.x = x;
    vertex.y = y;
    vertex.z = 0;
    vertex.nx = 0;
    vertex.ny = 0;
    vertex.nz = 1;
    vertex.u = u;
    vertex.v = v;
    vertex.tx = 0;
    vertex.ty = 1;
    vertex.tz = 0;
    vertex.bx = 1;
    vertex.by = 0;
    vertex.bz = 0;
}
}

// @decomp va=0x1403d3860 symbol=DrawFullscreen_1403D3860 status=cleaned name=DrawFullscreen subsys=rendering
extern "C" DECOMP_NOINLINE void DrawFullscreen_1403D3860(Context* context, void* material)
{
    Texture* target = context->frames[context->count - 1].target;
    int width, height;
    if (target)
    {
        width = target->methods->Width(target);
        height = target->methods->Height(target);
    }
    else
    {
        width = g_Width_14D3F7F50;
        height = g_Height_14D3F7F54;
    }
    if (!width || !height)
        return;

    // Sample the centers of the outermost texels.
    float w = float(width);
    float du = w ? 1.0f / w : 0;
    float h = float(height);
    float dv = h ? 1.0f / h : 0;
    float left = du * 0.5f, top = dv * 0.5f;
    float right = (w - 0.5f) * du, bottom = (h - 0.5f) * dv;

    Format format = {0x2000d01, sizeof(Vertex), 0};
    Vertex* vertices = LockQuad_140408D00(4, &format, 20);
    if (vertices)
    {
        BindMaterial_1403D3C90(context, material, nullptr);
        Renderer& renderer = g_Renderer_141989BE0;
        renderer.dirty |= 2;
        renderer.stack[1][++renderer.depth[1]] = g_Identity_141312B00;
        renderer.dirty |= 4;
        renderer.stack[2][++renderer.depth[2]] = g_Identity_141312B00;
        SetVertex(vertices[0], -1, -1, left, bottom);
        SetVertex(vertices[1], -1, 1, left, top);
        SetVertex(vertices[2], 1, 1, right, top);
        SetVertex(vertices[3], 1, -1, right, bottom);
        UnlockDynamicBuf_140408E20(4);
        Call410080_140410080(&format, nullptr, 0xffffffffu, 0);
        --renderer.depth[1];
        renderer.dirty |= 6;
        --renderer.depth[2];
    }
}
