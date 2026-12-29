// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include <immintrin.h>
#include <intrin.h>
#include <float.h>
#include "tier0/platform.h"
#include "tier1/utl_buffer_purge.h"
#include <string.h>

// --- Merged from c99d_projectquad.cpp ---
namespace src_m0 {
namespace
{
extern "C" __m128 TwoOverPi_1415BD5A0, HalfPiHi_1415BD8E0, HalfPiMid_1415BDD50, HalfPiLo_1415BDD40;
extern "C" __m128i LowBit_1415BCD60, SecondBit_1415BCDB0;
extern "C" __m128 Cos8_1415BD1F0, Cos6_1415BDD70, Cos4_1415BD2D0, Cos2_1415BDE00, One_141312BB0;
extern "C" __m128 Sin7_1415BDD60, Sin5_1415BD280, Sin3_1415BDDD0;


static FORCEINLINE __m128 Sine(__m128 x)
{
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(TwoOverPi_1415BD5A0, x));
    __m128 q = _mm_cvtepi32_ps(quadrant);
    __m128 even = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(LowBit_1415BCD60, quadrant), _mm_setzero_si128()));
    __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(SecondBit_1415BCDB0, quadrant), 30));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiHi_1415BD8E0, q));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiMid_1415BDD50, q));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiLo_1415BDD40, q));
    __m128 x2 = _mm_mul_ps(x, x);
    __m128 c = _mm_add_ps(_mm_mul_ps(Cos8_1415BD1F0, x2), Cos6_1415BDD70);
    c = _mm_add_ps(_mm_mul_ps(c, x2), Cos4_1415BD2D0);
    c = _mm_add_ps(_mm_mul_ps(c, x2), Cos2_1415BDE00);
    c = _mm_add_ps(_mm_mul_ps(c, x2), One_141312BB0);
    __m128 s = _mm_add_ps(_mm_mul_ps(Sin7_1415BDD60, x2), Sin5_1415BD280);
    s = _mm_add_ps(_mm_mul_ps(s, x2), Sin3_1415BDDD0);
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, x)), x);
    return _mm_xor_ps(_mm_or_ps(_mm_and_ps(s, even), _mm_andnot_ps(even, c)), sign);
}
}

static DECOMP_NOINLINE __m128 ProjectSin_1403183F0(__m128 x)
{
    return Sine(x);
}

namespace
{
struct Projection
{
    float unitSize, inverseSize, width, height;
    float xScale, yScale, xRange, xGain, yRange, yGain, depth;
};
struct Vector { float x, y, z; };

static FORCEINLINE float Remap(float v, float a, float b, float c, float d)
{
    if (a == b)
        return v - b >= 0.0f ? d : c;
    return c + (d - c) * (v - a) / (b - a);
}
static FORCEINLINE float RemapEdge(float v, float a, float b, float c, float d)
{
    if (a == b)
        return v - b >= 0.0f ? d : c;
    return c + (d - c) * (v - a) / (b - a);
}
}

static DECOMP_NOINLINE void ProjectPoint_14053E8C0(Projection* __restrict view, const Vector& point, Vector& out)
{
    const float halfPi = 1.5707963267948966f;
    float width = view->width, height = view->height;
    float xRange = view->xRange, yRange = view->yRange;
    float x = Remap(point.x, 0, width, xRange, -xRange) + halfPi;
    float y = Remap(point.y, 0, height, yRange, -yRange) + halfPi;
    __m128 angles;
    angles.m128_f32[0] = y;
    angles.m128_f32[1] = y + halfPi;
    angles.m128_f32[2] = x;
    angles.m128_f32[3] = x + halfPi;

    __m128 trig = ProjectSin_1403183F0(angles);
    float ratio = (trig.m128_f32[2] * trig.m128_f32[0] + view->depth) / (view->depth + 1);
    float py = trig.m128_f32[1] * view->yGain / (ratio * view->yScale);
    out.y = (py + 1) * 0.5f * (height - 0.0f) + 0.0f;
    float px = trig.m128_f32[3] * trig.m128_f32[0] * view->xGain / (ratio * view->xScale);
    out.x = (px + 1) * 0.5f * (width - 0.0f) + 0.0f;
    out.z = point.z;
}
namespace {
struct Vertex {
    Vector point;
    u32 color;
    float u, v;
};

struct Point { float x, y; };
extern "C" float Floor_141201848(float);
FORCEINLINE void Write(Vertex* dst, Projection* view, float x, float y, float z, const u32* color, float u, float v, bool last = false)
{
    dst->point.x = x;
    dst->point.y = y;
    dst->point.z = z;
    ProjectPoint_14053E8C0(view, dst->point, dst->point);
    dst->color = *color;
    if (last)
        _ReadWriteBarrier();
    dst->u = u;
    dst->v = v;
}
}

// @decomp va=0x14053eb80 symbol=ProjectQuad_14053EB80 status=cleaned name=ProjectQuad subsys=vgui_and_input
extern "C" DECOMP_NOINLINE Vertex* ProjectQuad_14053EB80(Vertex* dst, Projection* view,
    const Point& lo, const Point& hi, float z, const Point& uv0, const Point& uv1, const u32* color)
{
    float unit = view->unitSize, scale = view->inverseSize;
    int left = int(Floor_141201848(lo.x * scale));
    u32 width = int(Floor_141201848(hi.x * scale)) - left + 1;
    float top = lo.y;
    int bottom = int(Floor_141201848(hi.y * scale));
    float y = top;
    u32 height = bottom - int(Floor_141201848(y * scale)) + 1;
    for (u32 j = 0; j < height; ++j) {
        float y0 = y;
        float maxY = hi.y;
        float edge = (Floor_141201848(y * scale) + 1) * unit;
        y = maxY < edge ? maxY : edge;
        float minY = lo.y;
        float v0 = RemapEdge(y0, minY, maxY, uv0.y, uv1.y);
        float v1 = Remap(y, lo.y, maxY, uv0.y, uv1.y);
        float x = lo.x;
        for (u32 i = 0; i < width; ++i) {
            float x0 = x;
            float maxX = hi.x;
            float end = (Floor_141201848(x * scale) + 1) * unit;
            x = maxX < end ? maxX : end;
            float u0 = Remap(x0, lo.x, maxX, uv0.x, uv1.x);
            float u1 = Remap(x, lo.x, maxX, uv0.x, uv1.x);
            Write(dst++, view, x0, y0, z, color, u0, v0);
            Write(dst++, view, x, y0, z, color, u1, v0);
            Write(dst++, view, x, y, z, color, u1, v1);
            Write(dst++, view, x0, y, z, color, u0, v1, true);
        }
    }
    return dst;
}
} // namespace src_m0

// --- Merged from zqsl_destroypanel.cpp ---
namespace src_m1 {
namespace
{
struct Object { void** methods; };
template<int Offset, class R, class... Args>
static FORCEINLINE R Call(Object* obj, Args... args)
{
    return reinterpret_cast<R (*)(Object*, Args...)>(obj->methods[Offset / 8])(obj, args...);
}
struct Vector
{
    BufferCleanup::Buffer memory;
    int count;

    FORCEINLINE void Clear()
    {
        count = 0;
        BufferCleanup::Purge(memory);
        BufferCleanup::Purge(memory);
    }
};

struct List
{
    BufferCleanup::Buffer memory;
    s64 count;
    void* pad;

    FORCEINLINE void Clear()
    {
        count = 0;
        BufferCleanup::Purge(memory);
    }
};

struct Extra
{
    byte pad[2];
    bool active;
    byte reserved[0x18 - 3];
    Vector targets, actions;
    byte tail[0x80 - 0x58];
};

struct Panel : Object
{
    byte gap[0x30 - 8];
    Extra* extra;
    void* unused;
    Object* tooltip;
    bool shared;
    byte gap2[0x60 - 0x49];
    int group;
    void* handle;
    List list;
    int flags;
    int pad;
    Vector first, second;
    byte gap3[0x110 - 0xe0];
    void* name;
    byte gap4[0x150 - 0x118];
    Object* images[2];
    List lists[4];
    byte gap5[0x238 - 0x200];
    Object* observer;
    Object* resource;
    u16 ids[4];
    int count;
    List events;
};
struct Group
{
    void* pad;
    Panel** data;
    u64 capacity, grow;
    int count;
};
extern "C"
{
    extern void* g_Methods_141382708[];
    extern Object* g_Panels_14D40B358;
    extern Object* g_VGui_14D40B3C0;
    void Detach_1404D0540(Panel*, int, int, bool);
    void SetParent_1404C49B0(Panel*, void*);
    void Delete_14117FCF0(Extra*, size_t);
    Group* GetPanelGroup_1404BF040(const char*, int);
}

static FORCEINLINE int Find(Group* group, Panel* panel)
{
    for (int i = 0; i < group->count; ++i)
        if (group->data[i] == panel) return i;
    return -1;
}
}

// The panel group lookup consumes the group ID in EDX and ignores the first argument.
static DECOMP_NOINLINE Group* Lookup_1404BF040(Panel*, int id)
{
    return GetPanelGroup_1404BF040(nullptr, id);
}

// @decomp va=0x1404c3050 symbol=DestroyPanel_1404C3050 status=cleaned name=DestroyPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DestroyPanel_1404C3050(Panel* panel)
{
    panel->methods = g_Methods_141382708;
    for (int i = 0; i < 2; ++i)
        if (auto* image = panel->images[i]) Call<0x20, void>(image);
    if (!panel->shared)
    {
        if (panel->tooltip)
            Call<0, void>(panel->tooltip, 1);
        panel->tooltip = nullptr;
    }
    if (Call<0x3c0, int>(panel) != -1)
    {
        if (Group* group = Lookup_1404BF040(panel, panel->group))
        {
            int i = Find(group, panel);
            if (i != -1)
            {
                s64 move = group->count - i - 1;
                if (move > 0)
                    memmove(group->data + i, group->data + (i + 1), move * sizeof(Panel*));
                --group->count;
            }
        }
    }
    if (panel->extra->active)
        Detach_1404D0540(panel, 0, -1, false);
    panel->flags &= ~64;
    panel->flags |= 1;
    SetParent_1404C49B0(panel, nullptr);
    while (Call<0x108, int>(g_Panels_14D40B358, panel->handle))
    {
        void* child = Call<0x110, void*>(g_Panels_14D40B358, panel->handle, 0);
        if (Call<0x190, bool>(g_Panels_14D40B358, child))
            Call<0x198, void>(g_Panels_14D40B358, child);
        else
            Call<0x100, void>(g_Panels_14D40B358, child, nullptr);
    }
    if (panel->observer)
    {
        for (int i = 0; i < panel->count; ++i)
            Call<0x768, void>(panel->observer, panel->ids[i], panel->handle);
        panel->count = 0;
    }
    Call<0x70, void>(g_VGui_14D40B3C0, panel->handle);
    void* name = panel->name;
    if (!BufferCleanup::g_pMemAlloc)
        BufferCleanup::g_pMemAlloc = BufferCleanup::CreateGlobalMemAlloc();
    BufferCleanup::g_pMemAlloc->Free(name);
    panel->name = nullptr;
    panel->handle = nullptr;
    if (Extra* extra = panel->extra)
    {
        extra->actions.Clear();
        extra->targets.Clear();
        Delete_14117FCF0(extra, sizeof(Extra));
    }
    panel->extra = nullptr;
    if (panel->resource)
        Call<0, void>(panel->resource, 1);
    panel->resource = nullptr;
    panel->events.Clear();
    panel->lists[3].Clear();
    panel->lists[2].Clear();
    panel->lists[1].Clear();
    panel->lists[0].Clear();
    panel->second.Clear();
    panel->first.Clear();
    panel->list.Clear();
}
} // namespace src_m1

// --- Merged from zqsl_splitpoly.cpp ---
namespace src_m2 {
namespace
{
extern "C" __m128 TwoOverPi_1415BD5A0, HalfPiHi_1415BD8E0, HalfPiMid_1415BDD50, HalfPiLo_1415BDD40;
extern "C" __m128i LowBit_1415BCD60, SecondBit_1415BCDB0;
extern "C" __m128 Cos8_1415BD1F0, Cos6_1415BDD70, Cos4_1415BD2D0, Cos2_1415BDE00, One_141312BB0;
extern "C" __m128 Sin7_1415BDD60, Sin5_1415BD280, Sin3_1415BDDD0;


static FORCEINLINE __m128 Sine(__m128 x)
{
    __m128i quadrant = _mm_cvtps_epi32(_mm_mul_ps(TwoOverPi_1415BD5A0, x));
    __m128 q = _mm_cvtepi32_ps(quadrant);
    __m128 even = _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(LowBit_1415BCD60, quadrant), _mm_setzero_si128()));
    __m128 sign = _mm_castsi128_ps(_mm_slli_epi32(_mm_and_si128(SecondBit_1415BCDB0, quadrant), 30));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiHi_1415BD8E0, q));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiMid_1415BDD50, q));
    x = _mm_sub_ps(x, _mm_mul_ps(HalfPiLo_1415BDD40, q));
    __m128 x2 = _mm_mul_ps(x, x);
    __m128 c = _mm_add_ps(_mm_mul_ps(Cos8_1415BD1F0, x2), Cos6_1415BDD70);
    c = _mm_add_ps(_mm_mul_ps(c, x2), Cos4_1415BD2D0);
    c = _mm_add_ps(_mm_mul_ps(c, x2), Cos2_1415BDE00);
    c = _mm_add_ps(_mm_mul_ps(c, x2), One_141312BB0);
    __m128 s = _mm_add_ps(_mm_mul_ps(Sin7_1415BDD60, x2), Sin5_1415BD280);
    s = _mm_add_ps(_mm_mul_ps(s, x2), Sin3_1415BDDD0);
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, x)), x);
    return _mm_xor_ps(_mm_or_ps(_mm_and_ps(s, even), _mm_andnot_ps(even, c)), sign);
}
}

static DECOMP_NOINLINE __m128 ProjectSin_1403183F0(__m128 x)
{
    return Sine(x);
}

namespace
{
struct Projection
{
    float unitSize, inverseSize, width, height;
    float xScale, yScale, xRange, xGain, yRange, yGain, depth;
};
struct Vector { float x, y, z; };

static FORCEINLINE float Remap(float v, float a, float b, float c, float d)
{
    if (a == b)
        return v - b >= 0.0f ? d : c;
    return c + (d - c) * (v - a) / (b - a);
}
}

static DECOMP_NOINLINE void ProjectPoint_14053E8C0(Projection* __restrict view, const Vector& point, Vector& out)
{
    const float halfPi = 1.5707963267948966f;
    float width = view->width, height = view->height;
    float xRange = view->xRange, yRange = view->yRange;
    float x = Remap(point.x, 0, width, xRange, -xRange) + halfPi;
    float y = Remap(point.y, 0, height, yRange, -yRange) + halfPi;
    __m128 angles;
    angles.m128_f32[0] = y;
    angles.m128_f32[1] = y + halfPi;
    angles.m128_f32[2] = x;
    angles.m128_f32[3] = x + halfPi;

    __m128 trig = ProjectSin_1403183F0(angles);
    float ratio = (trig.m128_f32[2] * trig.m128_f32[0] + view->depth) / (view->depth + 1);
    float py = trig.m128_f32[1] * view->yGain / (ratio * view->yScale);
    out.y = (py + 1) * 0.5f * (height - 0.0f) + 0.0f;
    float px = trig.m128_f32[3] * trig.m128_f32[0] * view->xGain / (ratio * view->xScale);
    out.x = (px + 1) * 0.5f * (width - 0.0f) + 0.0f;
    out.z = point.z;
}
namespace {
struct Vertex {
    Vector point;
    u32 color;
    float u, v;
};
struct Range { u32 start, count; };
struct Batch {
    Projection* view;
    u64 reserved;
    u32 pending, size, written, polygons, triangles;
    Range stack[64];
    byte counts[0x2d0 - 0x224];
    Vertex* data;
    Vertex* output;
    u32 capacity, outputCapacity;
};
extern "C" void Flush_14053FEC0(Batch*);
extern "C" void ClipPolygon_140540030(Batch*,float,float,float,const Vertex*,u32,Range*);
extern "C" float Floor_141201848(float);
extern "C" void* memcpy(void*, const void*, size_t);
FORCEINLINE float Min(float x, float y) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(x), _mm_set_ss(y))); }
FORCEINLINE float Max(float x, float y) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(x), _mm_set_ss(y))); }
}

// @decomp va=0x140540320 symbol=SplitPolygon_140540320 status=cleaned name=SplitPolygon subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void SplitPolygon_140540320(Batch* b)
{
    float scale = b->view->inverseSize;
    u32 count = b->size;
    for (u32 i = 0; i != count; ++i) {
        b->data[i].point.x *= scale;
        b->data[i].point.y *= scale;
    }
    b->pending = 1;
    b->stack[0].start = 0;
    b->stack[0].count = count;
    while (b->pending) {
        u32 index = b->pending - 1;
        u32 n = b->stack[index].count;
        // Each individual polygon must fit in an empty output buffer.
        if (n > b->outputCapacity)
            continue;
        if (n + b->written > b->outputCapacity)
            Flush_14053FEC0(b);
        Vertex* dst = b->output + b->written;
        memcpy(dst, b->data + b->stack[index].start, n * sizeof(Vertex));
        --b->pending;
        b->size -= n;
        u32 pending = b->pending;
        if (!n)
            continue;
        Vector low = {FLT_MAX,FLT_MAX,FLT_MAX};
        Vector high = {-FLT_MAX,-FLT_MAX,-FLT_MAX};
        for (u32 i = 0; i != n; ++i) {
            const Vector& v = dst[i].point;
            low.x = Min(low.x, v.x);
            low.y = Min(low.y, v.y);
            low.z = Min(low.z, v.z);
            high.x = Max(high.x, v.x);
            high.y = Max(high.y, v.y);
            high.z = Max(high.z, v.z);
        }
        int x0 = int(Floor_141201848(low.x + .01f));
        int y0 = int(Floor_141201848(low.y + .01f));
        int x1 = int(Floor_141201848(high.x - .01f));
        int y1 = int(Floor_141201848(high.y - .01f));
        if (x1 <= x0 && y1 <= y0) {
            float factor = b->view->unitSize;
            for (u32 i = 0; i != n; ++i) {
                Vector& v = dst[i].point;
                v.x *= factor;
                v.y *= factor;
                ProjectPoint_14053E8C0(b->view, v, v);
            }
            b->written += n;
            b->counts[b->polygons++] = byte(n);
            b->triangles += n - 2;
            continue;
        }
        float nx, ny, plane;
        if (x1 - x0 > y1 - y0) {
            nx = 1; ny = 0;
            plane = float((x0 + 1 + x1) / 2);
        } else {
            nx = 0; ny = 1;
            plane = float(y0 + 1 + y1) * .5f;
        }
        // Clip both sides and push each piece back onto the pending stack.
        for (int i = 0; i != 2; ++i) {
            if (pending == 64)
                break;
            ClipPolygon_140540030(b, nx, ny, plane, dst, n, &b->stack[pending]);
            pending = ++b->pending;
            nx = -nx; ny = -ny; plane = -plane;
        }
    }
}
} // namespace src_m2

// --- Merged from zqui_scrollbar.cpp ---
namespace src_m3 {
namespace
{
struct Arrow;
struct ScrollBarSlider;
struct ScrollBar
{
    struct Methods
    {
        void* (*Handle)(ScrollBar*);
    }* methods;
    byte base[0x30 - 8];
    struct State
    {
        byte reserved[0x78];
        bool active;
    }* state;
    byte pad[0x98 - 0x38];
    volatile int flags;
    byte reserved[0x280 - 0x9c];
    Arrow* buttons[2];
    ScrollBarSlider* slider;
    int speed, delay;
    bool enabled, selected, hideButtons, padding, hideSelf;
    void* images[4];
};
struct PanelManager
{
    struct Methods
    {
        void* slots[11];
        void (*SetSize)(PanelManager*, void*, int, int);
        void (*GetSize)(PanelManager*, void*, int&, int&);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" PanelManager* PanelManager_14D40B358;
extern "C" void PanelInit_1404C1920(void*, void*, const char*);
extern "C" void SetSlider_1404E4940(ScrollBar*, ScrollBarSlider*);
struct Messages;
struct Handler
{
    void (*invoke)();
    int offset, index, delta;
};
struct Message
{
    const char* name;
    int symbol;
    Handler handler;
    int count;
    int type;
    const char* argument;
    int argumentSymbol;
    int padding;
    const char* argument2;
    size_t argumentSymbol2;
    int type2;
};
extern "C" void OnMoved_1404E1C78();
extern "C" void OnReleased_1404BA758();
extern "C" void RegisterMessage_1402227B0(Messages*, const Message&);
static bool g_MovedRegistered_1696CCB08;
static bool g_ReleasedRegistered_1696CCB20;
extern "C" ScrollBar::Methods Methods_14138A7F0;

using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

extern "C" const char* ClassName_1404E3580();
static bool g_MessagesRegistered_1696CCB28;
static bool g_AnimationsRegistered_1696CCB09;
static bool g_VariablesRegistered_1696CCB11;

struct ScrollBarSlider;
struct Methods
{
    void* slots[5];
    void (*Repaint)(ScrollBarSlider*);
    void* slots2[75];
    void (*Size)(ScrollBarSlider*, int&, int&);
    void* unused[159];
    bool (*Vertical)(ScrollBarSlider*);
    void* remaining[7];
    void (*SetButtonSize)(ScrollBarSlider*, int);
};
struct Color
{
    byte r, g, b, a;
    Color& operator=(const Color& src)
    {
        *reinterpret_cast<unsigned*>(this) = *reinterpret_cast<const unsigned*>(&src);
        return *this;
    }
};
struct Drag
{
    byte pad[0x78];
    bool enabled;
};
struct ScrollBarSlider
{
    Methods* methods;
    byte pad[0x28];
    Drag* drag;
    byte pad2[0x243];
    bool vertical, dragging, active;
    int thumb[2];
    byte pad3[0x10];
    int range[2];
    int value, window, offset, step;
    void* track;
    void* knob;
    void* border;
    Color colors[2];
};
extern "C" Methods g_Methods_14138B118;
extern "C" const char* ClassName_1404E50D0();
static bool g_MessagesRegistered_1696CCB44;
static bool g_AnimationsRegistered_1696CCB29;
static bool g_VariablesRegistered_1696CCB30;
}

static DECOMP_NOINLINE ScrollBarSlider* ScrollBarSlider_Init_1404E50E0(ScrollBarSlider* self, void*, const char* name, bool vertical)
{
    PanelInit_1404C1920(self, nullptr, name);
    self->methods = &g_Methods_14138B118;
    if (!g_MessagesRegistered_1696CCB44)
    {
        g_MessagesRegistered_1696CCB44 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ScrollBarSlider");
        entry->className = ClassName_1404E50D0;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCB29)
    {
        g_AnimationsRegistered_1696CCB29 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ScrollBarSlider");
        entry->className = ClassName_1404E50D0;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCB30)
    {
        g_VariablesRegistered_1696CCB30 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ScrollBarSlider");
        entry->className = ClassName_1404E50D0;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    *reinterpret_cast<unsigned*>(&self->colors[0]) = 0;
    *reinterpret_cast<unsigned*>(&self->colors[1]) = 0;
    self->dragging = false;
    self->active = false;
    self->vertical = vertical;
    self->range[1] = 0;
    self->value = 0;
    self->range[0] = 0;
    self->window = 0;
    self->offset = 0;
    self->track = nullptr;
    self->knob = nullptr;
    self->border = nullptr;
    union { int wide; Color white; };
    int tall;
    self->methods->Size(self, wide, tall);
    int width = wide - 1;
    int height = tall - 1;
    float span = float(self->range[1] - self->range[0]);
    float window = float(self->window);
    float fraction = span == window ? 0.f : (self->value - self->range[0]) / (span - window);
    if (window > 0.f)
    {
        if (span <= 0.f)
            span = 1.f;
        float length = float(!self->vertical ? width : height);
        float minimum = float(!self->vertical ? height : width);
        float size = window / span * length;
        if (size < minimum)
            size = minimum;
        float maximum = length - size;
        float start = maximum * fraction;
        self->thumb[0] = int(start);
        self->thumb[1] = int(start + size);
        if (self->thumb[1] > length)
        {
            self->thumb[0] = int(maximum);
            self->thumb[1] = int(length);
        }
    }
    self->methods->Repaint(self);
    auto drag = self->drag;
    white.r = 255; white.g = 255; white.b = 255; white.a = 255;
    drag->enabled = true;
    self->colors[0] = white;
    self->colors[1] = Color{255, 255, 255, 255};
    self->step = 1;
    return self;
}

namespace
{
struct Property
{
    const char* name;
    const char* member;
    const char* type;
    const char* initial;
    bool proportional;
    void (*get)();
};
extern "C" void AddProperty_1404A8040(Animations*, Property*);
extern "C" void HideButtons_1404E3590();
extern "C" void HideSelf_1404E35A0();
static bool buttons_1696CCB0A;
static bool self_1696CCB10;
struct Arrow
{
    struct Table
    {
        void* (*Handle)(Arrow*);
        void* reserved[4];
        void (*Repaint)(Arrow*);
        void* gap[33];
        bool (*Visible)(Arrow*);
        void* tail[203];
        void (*Offset)(Arrow*, int, int);
    }* methods;
    byte pad[0x278];
    int alignment;
    byte gap[0xac];
    int activate;
};
extern "C" Arrow::Table arrows_141389DE0;
extern "C" void (*RepaintArrow_141389E08)(Arrow*);
extern "C" void InitButton_140496FF0(Arrow*, void*, const char*, const char*, void*, void*);
extern "C" void SetButton_1404E4860(ScrollBar*, Arrow*, int);

static FORCEINLINE Allocator* Memory()
{
    if (!Memory_14D40B538)
        Memory_14D40B538 = CreateAllocator_140462930();
    return Memory_14D40B538;
}

static FORCEINLINE Arrow* Button(const char* name, const char* text)
{
    Arrow* arrow = static_cast<Arrow*>(Memory()->Alloc(0x468));
    if (arrow)
    {
        InitButton_140496FF0(arrow, nullptr, name, text, nullptr, nullptr);
        arrow->methods = &arrows_141389DE0;
        arrow->activate = 1;
        arrow->alignment = 4;
        RepaintArrow_141389E08(arrow);
    }
    else
        arrow = nullptr;
    return arrow;
}
}

// @decomp va=0x1404E39A0 symbol=ConstructScrollBar_1404E39A0 status=cleaned name=ScrollBar_Ctor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE ScrollBar* ConstructScrollBar_1404E39A0(ScrollBar* self, void* parent, const char* name, bool vertical)
{
    PanelInit_1404C1920(self, parent, name);
    self->methods = &Methods_14138A7F0;

    if (!g_MessagesRegistered_1696CCB28)
    {
        g_MessagesRegistered_1696CCB28 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "ScrollBar");
        entry->className = ClassName_1404E3580;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Panel");
    }

    if (!g_AnimationsRegistered_1696CCB09)
    {
        g_AnimationsRegistered_1696CCB09 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ScrollBar");
        entry->className = ClassName_1404E3580;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Panel");
    }

    if (!g_VariablesRegistered_1696CCB11)
    {
        g_VariablesRegistered_1696CCB11 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "ScrollBar");
        entry->className = ClassName_1404E3580;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Panel");
    }

    alignas(16) Message msg;
    union { Handler handler; Property prop; };
    if (!g_MovedRegistered_1696CCB08)
    {
        g_MovedRegistered_1696CCB08 = true;
        handler.invoke = OnMoved_1404E1C78;
        handler.offset = 0;
        handler.index = 0;
        handler.delta = 0;
        auto map = FindMessages_1404D4190(GetMessages_1404D4770(), "ScrollBar");
        msg.name = "ScrollBarSliderMoved";
        msg.handler = handler;
        msg.count = 1;
        msg.type = 2;
        msg.argument = "position";
        msg.argumentSymbol = 0;
        msg.argument2 = nullptr;
        msg.argumentSymbol2 = 0;
        msg.type2 = 0;
        RegisterMessage_1402227B0(map, msg);
    }

    if (!g_ReleasedRegistered_1696CCB20)
    {
        g_ReleasedRegistered_1696CCB20 = true;
        handler.invoke = OnReleased_1404BA758;
        handler.offset = 0;
        handler.index = 0;
        handler.delta = 0;
        auto map = FindMessages_1404D4190(GetMessages_1404D4770(), "ScrollBar");
        msg.name = "ScrollBarSliderReleased";
        msg.handler = handler;
        msg.count = 1;
        msg.type = 2;
        msg.argument = "position";
        msg.argumentSymbol = 0;
        msg.argument2 = nullptr;
        msg.argumentSymbol2 = 0;
        msg.type2 = 0;
        RegisterMessage_1402227B0(map, msg);
    }


    if (!buttons_1696CCB0A)
    {
        buttons_1696CCB0A = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ScrollBar");
        prop.name = "autohide_buttons";
        prop.member = "m_bAutoHideButtons";
        prop.type = "bool";
        prop.initial = "0";
        prop.proportional = false;
        prop.get = HideButtons_1404E3590;
        AddProperty_1404A8040(entry, &prop);
    }
    if (!self_1696CCB10)
    {
        self_1696CCB10 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "ScrollBar");
        prop.name = "autohide_self";
        prop.member = "m_bAutoHideSelf";
        prop.type = "bool";
        prop.initial = "0";
        prop.proportional = false;
        prop.get = HideSelf_1404E35A0;
        AddProperty_1404A8040(entry, &prop);
    }
    self->hideButtons = false;
    self->hideSelf = false;
    self->slider = nullptr;
    self->buttons[0] = nullptr;
    self->buttons[1] = nullptr;
    self->delay = 400;
    self->enabled = true;
    self->images[0] = nullptr;
    self->images[1] = nullptr;
    self->images[2] = nullptr;
    self->images[3] = nullptr;
    if (vertical)
    {
        auto storage = static_cast<ScrollBarSlider*>(Memory()->Alloc(0x2d0));
        auto slider = storage ? ScrollBarSlider_Init_1404E50E0(storage, nullptr, "vslider", true) : nullptr;
        SetSlider_1404E4940(self, slider);
        SetButton_1404E4860(self, Button("top", "t"), 0);
        SetButton_1404E4860(self, Button("bottom", "u"), 1);
        self->buttons[0]->methods->Offset(self->buttons[0], 0, 1);
        self->buttons[1]->methods->Offset(self->buttons[1], 0, -1);
        auto manager = PanelManager_14D40B358;
        manager->methods->SetSize(manager, self->methods->Handle(self), 17, 64);
    }
    else
    {
        auto storage = static_cast<ScrollBarSlider*>(Memory()->Alloc(0x2d0));
        auto slider = storage ? ScrollBarSlider_Init_1404E50E0(storage, nullptr, "hslider", false) : nullptr;
        SetSlider_1404E4940(self, slider);
        SetButton_1404E4860(self, Button("left", "w"), 0);
        SetButton_1404E4860(self, Button("right", "4"), 1);
        self->buttons[0]->methods->Offset(self->buttons[0], 0, 0);
        self->buttons[1]->methods->Offset(self->buttons[1], 0, 0);
        auto manager = PanelManager_14D40B358;
        manager->methods->SetSize(manager, self->methods->Handle(self), 64, 17);
    }
    self->flags = (self->flags & ~8) | 0x14;
    _WriteBarrier();
    self->speed = 20;
    self->state->active = true;
    if (self->slider)
    {
        int total = 0;
        for (int i = 0; i < 2; ++i)
        {
            Arrow*& button = self->buttons[i];
            if (!button || !button->methods->Visible(button))
                continue;
            if (self->slider->methods->Vertical(self->slider))
            {
                int width, height;
                auto manager = PanelManager_14D40B358;
                manager->methods->GetSize(manager, button->methods->Handle(button), width, height);
                total += height;
            }
            else
            {
                int width, height;
                auto manager = PanelManager_14D40B358;
                manager->methods->GetSize(manager, button->methods->Handle(button), width, height);
                total += width;
            }
        }
        self->slider->methods->SetButtonSize(self->slider, total);
    }
    return self;
}
} // namespace src_m3

// --- Merged from zqui_slider_press.cpp ---
namespace src_m4 {
namespace {
struct Slider {
    struct Methods {
        void* (*Handle)(Slider*);
        void* slots1[14];
        void (*Focus)(Slider*, int);
        void* slots16[47];
        bool (*Enabled)(Slider*);
        void* slots64[175];
        void (*SetValue)(Slider*, int, bool);
        void* slots240[2];
        void (*Range)(Slider*, int&, int&);
        void* slots243[11];
        bool (*DragOnClick)(Slider*);
        void* slots255[6];
        void (*Track)(Slider*, int&, int&, int&, int&);
        void* slots262[4];
        void (*Start)(Slider*);
    }* methods;
    byte pad[0x273];
    bool dragging;
    int left, right;
    int startLeft, startRight;
    int startX, startY;
    byte pad2[8];
    int low, high;
    byte pad3[0x4c];
    byte flags;
};
struct PanelSystem {
    struct Methods {
        void* slots[19];
        void (*Absolute)(PanelSystem*, void*, int&, int&);
    }* methods;
};
struct Input {
    struct Methods {
        void* slots[2];
        void (*Capture)(Input*, void*);
        void* slots3[21];
        void (*Cursor)(Input*, int&, int&);
    }* methods;
};
extern "C" PanelSystem* panels_14D40B358;
extern "C" Input* input_14D40B3B8;

static FORCEINLINE void Local(Slider* self, int& x, int& y)
{
    int dx, dy;
    auto panels = panels_14D40B358;
    panels->methods->Absolute(panels, self->methods->Handle(self), dx, dy);
    x -= dx;
    y -= dy;
}
}

// @decomp va=0x1404edbf0 symbol=Slider_Pressed_1404EDBF0 status=cleaned name=vgui::Slider::OnMousePressed subsys=vgui_and_input
extern "C" void Slider_Pressed_1404EDBF0(Slider* self, int)
{
    if (!self->methods->Enabled(self))
        return;
    int x, y;
    input_14D40B3B8->methods->Cursor(input_14D40B3B8, x, y);
    Local(self, x, y);
    self->methods->Focus(self, 0);
    bool thumb = false;
    if (x >= self->left && x < self->right)
        thumb = true;
    else
    {
        int low, high;
        self->methods->Range(self, low, high);
        if (self->flags & 2)
        {
            low = self->low;
            high = self->high;
        }
        int tx, ty, w, h;
        self->methods->Track(self, tx, ty, w, h);
        if (w <= 0)
            return;
        float delta = float(high - low);
        float t = float(x - tx) / float(w - 1);
        t = 0.0f > t ? 0.0f : 1.0f < t ? 1.0f : t;
        float value = low + t * delta;
        bool drag = self->methods->DragOnClick(self);
        if (drag)
        {
            self->dragging = true;
            self->methods->Start(self);
        }
        self->methods->SetValue(self, int(value + 0.5f), true);
        if (!drag)
            return;
    }
    self->dragging = true;
    auto input = input_14D40B3B8;
    input->methods->Capture(input, self->methods->Handle(self));
    self->startLeft = self->left;
    self->startRight = self->right;
    self->startX = x;
    self->startY = y;
    if (thumb)
        self->methods->Start(self);
}
} // namespace src_m4
