#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Vector { float x, y, z; };
struct alignas(16) Ray
{
    byte pad[0x50];
    void* transform;
    byte pad58[8];
    int flags;
    byte pad64[12];
};
struct Surface { void* name; int data[2]; };
struct Trace
{
    byte pad[0x30];
    float fraction;
    byte pad34[12];
    Surface surface;
    int fractionLeft;
    byte pad54[0x12c];
};
struct Entity;
struct List
{
    Entity** entries;
    s64 capacity, grow;
    s64 reserved;
    Entity* local[16];
    s64 count;
};
struct Filter
{
    struct Methods
    {
        void* reserved[6];
        void (*Ignore)(Filter*, Entity*);
    }* methods;
    int group;
    void* first;
    void* ignore;
    int flags;
    List excluded;
    Entity* owner;
    void** link;
};
struct Engine
{
    struct Methods
    {
        void* pad[3];
        void (*Cast)(Engine*, Ray*, int, Filter*, Trace*);
        void* pad20[3];
        void (*CastList)(Engine*, Ray*, void*, int, Filter*, Trace*);
    }* methods;
};
struct Options
{
    Entity* entity;
    byte pad[12];
    int flags;
    Vector mins, maxs, axis;
    int mask, group;
    Filter* custom;
    void* list;
};
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" Engine* g_Engine_14D413E80;
extern "C" Filter::Methods g_Filter_141446210;
extern "C" Surface g_DefaultSurface_14131BA60;
extern "C" void InitHullRay_140229510(Ray*, Vector*, Vector*, Vector*, Vector*, Vector*);
extern "C" void Add_1408FE730(List*);
extern "C" void DestroyVectorOwner_140716530(Filter*);

static FORCEINLINE void Cast(Ray* ray, int mask, Filter* filter, Trace* result, void* list)
{
    if (list)
        g_Engine_14D413E80->methods->CastList(g_Engine_14D413E80, ray, list, mask, filter, result);
    else
        g_Engine_14D413E80->methods->Cast(g_Engine_14D413E80, ray, mask, filter, result);
}
}

// @decomp va=0x14082a7c0 symbol=TraceFilteredHull_14082A7C0 status=cleaned name=TraceFilteredHull subsys=client_entities
extern "C" DECOMP_NOINLINE void TraceFilteredHull_14082A7C0(Options* self, Vector* start, Vector* end, Trace* result)
{
    int flags = self->flags;
    int group = self->group;
    Entity* entity = self->entity;
    void* list = self->list;
    int mask = self->mask;
    Ray ray;
    ray.transform = nullptr;
    InitHullRay_140229510(&ray, start, end, &self->mins, &self->maxs, &self->axis);
    size_t bytes;
    _addcarry_u64(0, sizeof(Trace), 0, &bytes);
    int fill = 0;
    ray.flags = flags;
    Clear_14119FFD0(result, fill, bytes);
    result->surface = g_DefaultSurface_14131BA60;
    result->fraction = 1.0f;
    result->fractionLeft = 0;
    if (self->custom)
        Cast(&ray, mask, self->custom, result, list);
    else
    {
        alignas(16) Filter filter;
        filter.excluded.entries = filter.excluded.local;
        filter.excluded.capacity = 16;
        filter.excluded.grow = -1;
        filter.methods = &g_Filter_141446210;
        filter.group = 0;
        filter.first = nullptr;
        filter.flags = group;
        filter.ignore = nullptr;
        filter.excluded.reserved = 0;
        filter.excluded.count = 0;
        filter.owner = entity;
        filter.link = nullptr;
        Add_1408FE730(&filter.excluded);
        *filter.excluded.entries = entity;
        filter.methods->Ignore(&filter, entity);
        Cast(&ray, mask, &filter, result, list);
        filter.methods = &g_Filter_141446210;
        if (filter.link)
            *filter.link = nullptr;
        DestroyVectorOwner_140716530(&filter);
    }
}
