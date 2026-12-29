// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace ServerCombatTrace
{
struct Entity
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    FORCEINLINE bool IsPlayer() {return (*reinterpret_cast<bool(***)(Entity*)>(this))[0x2e8/8](this);}
};
struct Vector {float x,y,z;};
struct Ray
{
    byte prefix[0x50];
    void* transform;
    byte reserved[8];
    int type;
    int flags;
    byte tail[8];
};
struct Surface { const char* name; int id; int flags; };
struct alignas(16) Trace
{
    byte prefix[0x30];
    float fraction;
    byte reserved[4];
    bool allSolid, startSolid;
    byte padding[6];
    Surface surface;
    int flags;
    byte tail[0x12c];
};
struct Filter
{
    void** table;
    int group;
    void* first;
    void* ignore;
    int flags;
    Entity** entries;
    s64 capacity, grow;
    s64 reserved;
    Entity* local[16];
    s64 count;
    Entity* skip;
    Entity** link;
};
struct TraceEngine
{
    virtual void Reserved() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, int, void*, Trace*) = 0;
};
extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
extern "C" TraceEngine* g_EngineTrace_14D4EC380;
extern "C" byte* g_Debug_142394A18;
extern "C" void DrawTrace_140B37D60(Trace*, Vector*);
extern "C" void* g_Methods_1414D92B8;
extern "C" void Destroy_140716530(Filter*);
extern "C" Surface g_Surface_14131BA60;

// @decomp va=0x140fcff30 symbol=ClearHull_140FCFF30 status=cleaned name=ClearHull subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClearHull_140FCFF30(Entity* self, Vector* start, Vector* end)
{
    Entity* player = nullptr;
    if (self->IsPlayer()) player = self;
    auto hull = self->IsPlayer() ? self : nullptr;
    Vector mins = self->Field<Vector>(0x338);
    Vector maxs = self->Field<Vector>(0x344);
    if (hull)
    {
        mins = hull->Field<Vector>(0x65fc);
        maxs = hull->Field<Vector>(0x6608);
    }
    int type = self->Field<byte>(0x354);
    int mask = self->IsPlayer() ? self->Field<int>(0x5a74) : (*reinterpret_cast<int(***)(Entity*)>(self))[0x5d0/8](self);
    int group = player ? 8 : self->Field<int>(0x3a4);
    Trace trace;
    memset(&trace,0,sizeof(trace));
    trace.fraction = 1.f;
    Surface surface = g_Surface_14131BA60;
    trace.flags = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0));
    void** methods = &g_Methods_1414D92B8;
    alignas(16) Filter filter;
    trace.surface = surface;
    filter.group = 0;
    filter.first = nullptr;
    filter.ignore = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
    filter.flags = group;
    filter.entries = filter.local;
    filter.capacity = 16;
    filter.grow = -1;
    filter.reserved = 0;
    filter.count = 0;
    filter.table = methods;
    filter.skip = self;
    filter.link = nullptr;
    Vector up = {0.f,0.f,1.f};
    alignas(16) Ray ray;
    ray.transform = nullptr;
    InitHullRay_140229510(&ray,start,end,&mins,&maxs,&up);
    ray.type = type;
    ray.flags = 0;
    g_EngineTrace_14D4EC380->TraceRay(&ray,mask,&filter,&trace);
    if (*reinterpret_cast<int*>(g_Debug_142394A18+0x6c))
        DrawTrace_140B37D60(&trace,end);
    bool clear = !(trace.fraction < 1.f || trace.allSolid || trace.startSolid);
    filter.table = methods;
    if (filter.link)
        *filter.link = nullptr;
    Destroy_140716530(&filter);
    return clear;
}
}
