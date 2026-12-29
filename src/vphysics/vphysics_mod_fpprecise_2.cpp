// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <math.h>
#include <malloc.h>

// --- Merged from zqrd_det.cpp ---
namespace src_m0 {
// Physics (QHull): qh_determinate — computes a matrix determinant via Gaussian elimination and flags near-zero results.

extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" void GaussianElimination_14055C4F0(double**, int, int, int*, int*);
extern "C" void* qh_buffer_14D411200;

// @decomp va=0x14055e140 symbol=qh_determinate status=cleaned name=qh_determinate subsys=physics
extern "C" DECOMP_NOINLINE double qh_determinate(double** rows, int dim, int* nearZero)
{
    int sign = 0;
    *nearZero = 0;
    double det;
    if (dim < 2)
    {
        QHullPrint_14058a1c0("qhull internal error (qh_determinate): only implemented for dimension >= 2\n");
        QHullError_140588280(5, nullptr, nullptr);
        det = 0;
    }
    else if (dim == 2)
    {
        det = rows[0][0] * rows[1][1] - rows[0][1] * rows[1][0];
        if (fabs(det) < static_cast<const double*>(qh_buffer_14D411200)[1])
            *nearZero = 1;
    }
    else if (dim == 3)
    {
        det = rows[0][0] * (rows[1][1] * rows[2][2] - rows[1][2] * rows[2][1])
            - rows[1][0] * (rows[0][1] * rows[2][2] - rows[0][2] * rows[2][1])
            + rows[2][0] * (rows[0][1] * rows[1][2] - rows[0][2] * rows[1][1]);
        if (fabs(det) < static_cast<const double*>(qh_buffer_14D411200)[2])
            *nearZero = 1;
    }
    else
    {
        GaussianElimination_14055C4F0(rows, dim, dim, &sign, nearZero);
        det = 1;
        for (int k = dim; k--; )
            det *= rows[k][k];
        if (sign) det = -det;
    }
    return det;
}
} // namespace src_m0

// --- Merged from zqrd_drawfan.cpp ---
namespace src_m1 {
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

// @decomp va=0x14054b380 symbol=DrawFan_14054B380 status=cleaned name=DrawFan subsys=physics
extern "C" DECOMP_NOINLINE void DrawFan_14054B380(const Point* __restrict points, int count, Color packed, int x, int y, float z)
{
    ContextRef ctx = GetContext();
    Batch batch;
    auto vertices = static_cast<Vertex*>(_alloca(16 * sizeof(Vertex)));
    auto scratch = static_cast<Vertex*>(_alloca(16 * sizeof(Vertex)));
    batch.first = vertices;
    batch.second = scratch;
    batch.firstSize = 16;
    batch.secondSize = 16;
    batch.pending = 0;
    batch.count = 0;
    batch.polygonCount = 0;
    batch.primitive = 0;
    batch.indices = 0;
    batch.state = nullptr;
    batch.context = ctx;
    if (unsigned(count) > 16)
        Flush_14053FEC0(&batch);
    Vertex* output = batch.second + batch.pending;
    batch.pending += count;
    batch.sizes[batch.polygonCount++] = byte(count);
    batch.indices += count - 2;
    if (!output)
        return;
    for (int i = 0; i < count; ++i)
    {
        float px = 0.0f + points[i].pos.data[0];
        float py = 0.0f + points[i].pos.data[1];
        output->Init(px, py, z, packed.value, points[i].uv);
        ++output;
    }
    if (batch.state)
        Submit_140540320(&batch);
}
} // namespace src_m1

// --- Merged from zqrd_drawfanxy.cpp ---
namespace src_m2 {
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

// @decomp va=0x14054ae40 symbol=DrawFanXY_14054AE40 status=cleaned name=DrawFanXY subsys=physics
extern "C" DECOMP_NOINLINE void DrawFanXY_14054AE40(const Point* __restrict points, int count, Color packed, int x, int y, float z)
{
    ContextRef ctx = GetContext();
    Batch batch;
    auto vertices = static_cast<Vertex*>(_alloca(16 * sizeof(Vertex)));
    auto scratch = static_cast<Vertex*>(_alloca(16 * sizeof(Vertex)));
    batch.first = vertices;
    batch.second = scratch;
    batch.firstSize = 16;
    batch.secondSize = 16;
    batch.pending = 0;
    batch.count = 0;
    batch.polygonCount = 0;
    batch.primitive = 0;
    batch.indices = 0;
    batch.state = nullptr;
    batch.context = ctx;
    if (unsigned(count) > 16)
        Flush_14053FEC0(&batch);
    Vertex* output = batch.second + batch.pending;
    batch.pending += count;
    batch.sizes[batch.polygonCount++] = byte(count);
    batch.indices += count - 2;
    if (!output)
        return;
    for (int i = 0; i < count; ++i)
    {
        float px = float(x) + points[i].pos.data[0];
        float py = float(y) + points[i].pos.data[1];
        output->Init(px, py, z, packed.value, points[i].uv);
        ++output;
    }
    if (batch.state)
        Submit_140540320(&batch);
}
} // namespace src_m2

// --- Merged from zqrd_drawpoly.cpp ---
namespace src_m3 {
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
} // namespace src_m3

// --- Merged from zqrd_polygon.cpp ---
namespace src_m4 {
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
extern "C" byte g_DrawState_167F507F8[];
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

// @decomp va=0x14054b110 symbol=DrawPolygon_14054B110 status=cleaned name=DrawPolygon subsys=physics
extern "C" DECOMP_NOINLINE void DrawPolygon_14054B110(const Point* __restrict points, u32 count, Color packed, int x, int y, float z)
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
    batch.state = g_DrawState_167F507F8;
    batch.context = ctx;
    if (count < 3 || count > 255)
        return;
    batch.primitive = count;
    Vertex* output = vertices;
    if (!output)
        return;
    for (int i = 0; i < int(count); ++i)
    {
        float px = 0.0f + points[i].pos.data[0];
        float py = 0.0f + points[i].pos.data[1];
        output->Init(px, py, z, packed.value, points[i].uv);
        ++output;
    }
    Submit_140540320(&batch);
}
} // namespace src_m4
