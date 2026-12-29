// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include <malloc.h>
#include "tier0/platform.h"

namespace
{
struct Context
{
    struct Methods
    {
        void* slot0;
        void (*Release)(Context*);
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
    ~ContextRef() { if (p) p->Release(); }
    operator Context*() const { return p; }
};

static FORCEINLINE Context* GetContext()
{
    return g_Materials_14D40B320->methods->GetContext(g_Materials_14D40B320);
}

struct Color { unsigned value; };
struct Vec2
{
    float data[2];
    FORCEINLINE Vec2& operator=(const Vec2& src)
    {
        const float* p = src.data;
        data[0] = p[0];
        data[1] = p[1];
        return *this;
    }
};
struct Vertex
{
    struct Pos
    {
        float x, y, z;
        FORCEINLINE void Init(float a, float b, float c)
        {
            x = a;
            y = b;
            z = c;
        }
    } pos;
    unsigned color;
    Vec2 uv;
    FORCEINLINE void Init(float a, float b, float c, unsigned col, const Vec2& tex)
    {
        pos.Init(a, b, c);
        color = col;
        uv = tex;
    }
};

struct Batch;
extern "C" byte g_DrawState_167F507C0[];
extern "C" void Submit_140540320(Batch*);
extern "C" void Flush_14053FEC0(Batch*);

struct Batch
{
    void* state;
    Context* context;
    int count, primitive;
    u32 pending, polygonCount, indices;
    byte reserved[0x200];
    byte sizes[0x2d0 - 0x224];
    Vertex *first, *second;
    int firstSize, secondSize;
    ~Batch()
    {
        if (pending)
            Flush_14053FEC0(this);
    }
};

struct Point
{
    Vec2 pos;
    Vec2 uv;
};
}

// @decomp va=0x14054abc0 symbol=DrawPolygonXY_14054ABC0 status=cleaned name=DrawPolygonXY subsys=physics
extern "C" DECOMP_NOINLINE void DrawPolygonXY_14054ABC0(const Point* __restrict points, u32 count, Color packed, int x, int y, float z)
{
    ContextRef ctx = GetContext();
    Batch batch;
    auto vertices = static_cast<Vertex*>(_alloca(512 * sizeof(Vertex)));
    auto scratch = static_cast<Vertex*>(_alloca(512 * sizeof(Vertex)));
    batch.first = vertices;
    batch.second = scratch;
    batch.firstSize = 512;
    batch.secondSize = 512;
    batch.count = 0;
    batch.polygonCount = 0;
    batch.primitive = 0;
    batch.pending = 0;
    batch.indices = 0;
    batch.state = g_DrawState_167F507C0;
    batch.context = ctx;
    if (count < 3 || count > 255)
        return;
    batch.primitive = count;
    Vertex* output = vertices;
    if (!output)
        return;
    for (int i = 0; i < int(count); ++i)
    {
        float px = float(x) + points[i].pos.data[0];
        float py = float(y) + points[i].pos.data[1];
        output->Init(px, py, z, packed.value, points[i].uv);
        ++output;
    }
    Submit_140540320(&batch);
}
