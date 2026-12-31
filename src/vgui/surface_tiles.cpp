#include "tier0/wide_bits.h"
#include "tier0/index_bits.h"
#include "tier0/pointer_bits.h"
#include "surface_projection.h"
#include <math.h>
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Mesh
{
    u64 format;
    unsigned stride;
    unsigned offset;
    int offsetBytes;
    int count;
};

struct Context
{
    struct Methods
    {
        void* slot0;
        void (*Release)(Context*);
        void* slots2[17];
        void (*Bind)(Context*, void*, void*);
        void* slots20[37];
        void (*RestoreMatrix)(Context*, int);
        void* slots58[25];
        void* (*Lock)(Context*, int, Mesh*, int);
        void* slot84;
        void (*Unlock)(Context*, int);
        void* slots86[10];
        void (*Draw)(Context*, Mesh*, int);
        void* slots97[47];
        void (*PopTarget)(Context*);
    }* methods;

    void Release() { methods->Release(this); }
};

struct MaterialSystem
{
    struct Methods
    {
        void* slots[126];
        Context* (*GetContext)(MaterialSystem*);
    }* methods;
};
extern "C" MaterialSystem* g_Materials_14D40B320;

struct ContextRef
{
    Context* p;
    ContextRef(Context* ctx) : p(ctx) {}
    ~ContextRef() { p->Release(); }
    Context* operator->() const { return p; }
    operator Context*() const { return p; }
};

static FORCEINLINE Context* GetContext()
{
    return g_Materials_14D40B320->methods->GetContext(g_Materials_14D40B320);
}

using SurfaceProjection::Projection;
using SurfaceProjection::Point;
using SurfaceProjection::ProjectQuad_14053EB80;

struct TileVertex
{
    Point point;
    Point tex;
};

extern "C" Projection g_Current_167F507C0;
extern "C" Projection g_Draw_167F507F8;

template <Projection& state>
static FORCEINLINE void DrawTiles(int count, const TileVertex* pairs, unsigned& color, float z)
{
    s64 left = WideOps::ThroughCarry<s64>(count);
    int tiles = 0;
    if (count > 0)
    {
        float scale = state.inverseSize;
        int i = 0;
        do
        {
            const TileVertex& a = pairs[2 * i];
            const TileVertex& b = pairs[2 * i + 1];
            int y0 = int(floorf(scale * a.point.y));
            int y1 = int(floorf(scale * b.point.y));
            int height = y1 - y0 + 1;
            int x0 = int(floorf(scale * a.point.x));
            int x1 = int(floorf(scale * b.point.x));
            tiles += (x1 - x0 + 1) * IndexOps::ThroughSimd(height);
            ++i;
        } while (--left);
    }
    ContextRef ctx = GetContext();
    Mesh mesh = {0x2000011, 24, 0, 0, 0};
    void* buffer = ctx->methods->Lock(ctx, tiles * 4, &mesh, 9);
    if (PointerOps::ThroughCarry(buffer) != nullptr)
    {
        for (int i = 0; i < count; ++i)
        {
            const TileVertex& a = pairs[2 * i];
            const TileVertex& b = pairs[2 * i + 1];
            buffer = ProjectQuad_14053EB80(static_cast<SurfaceProjection::Vertex*>(buffer), &state, a.point, b.point, z, a.tex, b.tex, &color);
        }
        ctx->methods->Unlock(ctx, mesh.count);
        if (mesh.count)
            ctx->methods->Draw(ctx, &mesh, 0);
    }
}
}

// @decomp va=0x14054a340 symbol=DrawTiles_14054A340 size=431 status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE void DrawTiles_14054A340(int count, const TileVertex* pairs, unsigned color, float z)
{
    DrawTiles<g_Current_167F507C0>(count, pairs, color, z);
}

// @decomp va=0x14054aa10 symbol=DrawTiles_14054AA10 size=431 status=cleaned subsys=physics
extern "C" DECOMP_NOINLINE void DrawTiles_14054AA10(int count, const TileVertex* pairs, unsigned color, float z)
{
    DrawTiles<g_Draw_167F507F8>(count, pairs, color, z);
}
