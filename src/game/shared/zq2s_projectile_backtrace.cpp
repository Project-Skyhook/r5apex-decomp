// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
namespace
{
struct Vector
{
    float x, y, z;
    FORCEINLINE Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    FORCEINLINE Vector operator+(const Vector& b) const
    {
        return {x + b.x, y + b.y, z + b.z};
    }
    FORCEINLINE Vector operator-(const Vector& b) const
    {
        return {x - b.x, y - b.y, z - b.z};
    }
};
struct Entity
{
};
struct Hit
{
    byte pad[12];
    float time;
    Vector point;
    byte skip[12];
    float normalTime;
    Vector normal;
    Entity* entity;
    int flags;
};
struct alignas(16) Trace
{
    Vector start;
    float startW;
    Vector end;
    float endW;
    Vector normal;
    float distance;
    float fraction;
    int flags;
    byte pad[0x28];
    Entity* entity;
    byte tail[0x118];
};
struct alignas(16) Filter
{
    void** table;
    byte data[0xe0];
    int index;
    bool ignore, extra;
};
#pragma pack(push, 4)
struct alignas(16) Ray
{
    Vector start;
    int pad;
    Vector delta;
    s64 clear[2];
    float a, b, c, d, e;
    __m128 axis;
    void* transform;
    int flags;
    bool isRay, isSwept;
    short reserved;
    int type, mode;
};
#pragma pack(pop)
struct Engine
{
    virtual void R0() = 0;
    virtual void R1() = 0;
    virtual void R2() = 0;
    virtual void TraceRay(Ray*, int, Filter*, Trace*) = 0;
};
struct Overlay
{
    virtual void R0() = 0;
    virtual void R1() = 0;
    virtual void R2() = 0;
    virtual void R3() = 0;
    virtual void R4() = 0;
    virtual void Line(const Vector*, const Vector*, int, int, int, bool, float) = 0;
};
extern "C" void InitFilter_1408AE380(Filter*, Entity*, int);
extern "C" void InitFilter_140C41730(Filter*, Entity*, int);
extern "C" void DestroyFilter_140716530(Filter*);
extern "C" void TraceMarker_140B76E70(Trace*, float, int, int, int, bool, float);
extern "C" void *g_Methods_1414A9800, *g_Methods_1415A69B8;
extern "C" Engine *g_ClientTrace_14D413E80, *g_ServerTrace_14D4EC380;
extern "C" Overlay* g_Overlay_14D4ECC50;
extern "C" byte *g_Debug_14232E468, *g_Debug_142394A18, *g_Time_14232DEE8, *g_Time_142394AB8;
static FORCEINLINE void Line(const Vector& a, const Vector& b, int red, int green, float duration,
                             Overlay* overlay)
{
    if (overlay)
        overlay->Line(&a, &b, red, green, 0, true, duration);
}
static FORCEINLINE Overlay* TraceLine(const Vector& a, const Vector& b, int red, int green, float duration,
                                      Overlay* overlay, Vector& hit, Trace& trace)
{
    if (overlay)
    {
        overlay->Line(&a, &b, red, green, 0, true, duration);
        hit.z = trace.end.z;
        hit.y = trace.end.y;
        hit.x = trace.end.x;
        _ReadBarrier();
        overlay = g_Overlay_14D4ECC50;
    }
    return overlay;
}
} // namespace

// @decomp va=0x1409e9db0 symbol=BackTrace_1409E9DB0 status=cleaned name=ClientBackTrace subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void BackTrace_1409E9DB0(Entity* owner, int index, bool ignore,
                                                    const Vector* start, const Vector* delta, float time,
                                                    Hit* out)
{
    Vector end = *start - *delta;
    Filter filter;
    InitFilter_1408AE380(&filter, owner, 15);
    filter.table = &g_Methods_1414A9800;
    filter.ignore = ignore;
    filter.index = index;
    filter.extra = false;
    Ray ray;
    Trace tr;
    float x = ray.delta.x = end.x - start->x;
    float y = ray.delta.y = end.y - start->y;
    float z = ray.delta.z = end.z - start->z;
    ray.isSwept = x * x + y * y + z * z != 0.f;
    Engine*& engine = g_ClientTrace_14D413E80;
    using TraceFn = void (*)(Engine*, Ray*, int, Filter*, Trace*);
    auto& __restrict table = *reinterpret_cast<TraceFn**>(engine);
    ray.b = ray.c = ray.d = 0.f;
    ray.a = 0.f;
    ray.e = 0.f;
    ray.axis = _mm_set_ps(0, 1, 0, 0);
    ray.transform = nullptr;
    ray.isRay = true;
    ray.type = 0;
    ray.clear[1] = 0;
    ray.clear[0] = 0;
    ray.pad = 0;
    ray.mode = 2;
    ray.flags = 0;
    ray.start = *start;
    table[3](engine, &ray, 0x4640400b, &filter, &tr);
    if (*reinterpret_cast<int*>((g_Debug_14232E468) + 0x6c))
    {
        float duration = *reinterpret_cast<float*>((g_Time_14232DEE8) + 0x68);
        Vector offset = {0, 0, .1f};
        Overlay* overlay;
        Vector hit = tr.end;
        overlay = TraceLine(tr.start + offset, tr.end + offset, 0, 255, duration, g_Overlay_14D4ECC50, hit, tr);
        if (tr.fraction < 1.f)
            Line(hit + offset, end + offset, 255, 0, duration, overlay);
        TraceMarker_140B76E70(&tr, 2.f, 0, 255, 0, true, duration);
    }
    if (tr.fraction < 1.f)
    {
        out->time = time;
        out->point = tr.end;
        out->normalTime = time;
        out->normal = tr.normal;
        out->entity = tr.entity;
        out->flags = tr.flags;
        if (tr.entity)
            out->flags |=
                *reinterpret_cast<int*>(reinterpret_cast<byte*>(tr.entity) + (0x4dc));
    }
    DestroyFilter_140716530(&filter);
}

// @decomp va=0x140fafbc0 symbol=BackTrace_140FAFBC0 status=cleaned name=ServerBackTrace subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void BackTrace_140FAFBC0(Entity* owner, int index, bool ignore,
                                                    const Vector* start, const Vector* delta, float time,
                                                    Hit* out)
{
    Vector end = *start - *delta;
    Filter filter;
    InitFilter_140C41730(&filter, owner, 15);
    filter.table = &g_Methods_1415A69B8;
    filter.ignore = ignore;
    filter.index = index;
    filter.extra = false;
    Ray ray;
    Trace tr;
    float x = ray.delta.x = end.x - start->x;
    float y = ray.delta.y = end.y - start->y;
    float z = ray.delta.z = end.z - start->z;
    ray.isSwept = x * x + y * y + z * z != 0.f;
    Engine*& engine = g_ServerTrace_14D4EC380;
    using TraceFn = void (*)(Engine*, Ray*, int, Filter*, Trace*);
    auto& __restrict table = *reinterpret_cast<TraceFn**>(engine);
    ray.b = ray.c = ray.d = 0.f;
    ray.a = 0.f;
    ray.e = 0.f;
    ray.axis = _mm_set_ps(0, 1, 0, 0);
    ray.transform = nullptr;
    ray.isRay = true;
    ray.type = 0;
    ray.clear[1] = 0;
    ray.clear[0] = 0;
    ray.pad = 0;
    ray.mode = 2;
    ray.flags = 0;
    ray.start = *start;
    table[3](engine, &ray, 0x4640400b, &filter, &tr);
    if (*reinterpret_cast<int*>((g_Debug_142394A18) + 0x6c))
    {
        float duration = *reinterpret_cast<float*>((g_Time_142394AB8) + 0x68);
        Vector offset = {0, 0, .1f};
        Overlay* overlay;
        Vector hit = tr.end;
        overlay = TraceLine(tr.start + offset, tr.end + offset, 0, 255, duration, g_Overlay_14D4ECC50, hit, tr);
        if (tr.fraction < 1.f)
            Line(hit + offset, end + offset, 255, 0, duration, overlay);
        TraceMarker_140B76E70(&tr, 2.f, 0, 255, 0, true, duration);
    }
    if (tr.fraction < 1.f)
    {
        out->time = time;
        out->point = tr.end;
        out->normalTime = time;
        out->normal = tr.normal;
        out->entity = tr.entity;
        out->flags = tr.flags;
        if (tr.entity)
            out->flags |=
                *reinterpret_cast<int*>(reinterpret_cast<byte*>(tr.entity) + (0x3a8));
    }
    DestroyFilter_140716530(&filter);
}
