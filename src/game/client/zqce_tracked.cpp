// Allocates and initializes a client tracked entity with base, renderable, networkable, and thinkable vtables.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace ClientEntityFactory6DE7F0
{
struct TrackedEntity
{
    void** methods;
    u32 handle, reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* unknown;
    byte data[0x780 - 0x30];
    bool active;
    byte pad[0x1304 - 0x781];
    int index, reserved2;
    int handles[4];
    byte pad2[0x1344 - 0x131c];
    int links[2];
    byte pad3[0x138c - 0x134c];
    int last;
    byte pad4[0x13c0 - 0x1390];
};

extern "C" void* g_Methods_1413ECA30[];
extern "C" byte g_Render_1413F5820[], g_Network_1413F9F20[], g_Think_1413F4F60[], g_Unknown_1413FB630[];
extern "C" void InitBase_1405EB5A0(TrackedEntity*);
struct TrackedEntityList
{
    TrackedEntity** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(TrackedEntityList& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<TrackedEntity**>(Memory()->Realloc(list.entries, list.capacity * sizeof(TrackedEntity*)));
    else
    {
        size_t bytes = list.capacity * sizeof(TrackedEntity*);
        list.entries = static_cast<TrackedEntity**>(Memory()->Alloc(bytes));
    }
}


extern "C" TrackedEntityList g_Entities_1422D22B8;

// @decomp va=0x1406de7f0 symbol=CreateTrackedEntity_1406DE7F0 status=cleaned name=CreateTrackedEntity subsys=client_entities
extern "C" void* CreateTrackedEntity_1406DE7F0(int indexIn, int serial)
{
    auto* self = static_cast<TrackedEntity*>(Memory()->Alloc(sizeof(TrackedEntity)));
    memset(self, 0, sizeof(TrackedEntity));
    if (self)
    {
        InitBase_1405EB5A0(self);
        auto* result = &self->networkable;
        self->methods = g_Methods_1413ECA30;
        self->renderable = g_Render_1413F5820;
        *result = g_Network_1413F9F20;
        self->thinkable = g_Think_1413F4F60;
        self->unknown = g_Unknown_1413FB630;
        self->index = -1;
        self->handles[0] = -1;
        self->handles[1] = -1;
        self->handles[2] = -1;
        self->handles[3] = -1;
        self->links[0] = -1;
        self->links[1] = -1;
        self->last = -1;
        self->active = true;
        auto& list = g_Entities_1422D22B8;
        s64 index = list.count;
        u64 difference;
        _subborrow_u64(0, u64(s64(int(_mm_cvtsi128_si64(_mm_cvtsi64_si128(index))) + 1)), u64(list.capacity), &difference);
        s64 extra = s64(difference);
        if (extra > 0)
            Grow(list, extra);
        ++list.count;
        reinterpret_cast<TrackedEntity**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(list.entries))))[index] = self;
        using InitFn = void(*)(TrackedEntity*, int, int, bool);
        reinterpret_cast<InitFn>(self->methods[32])(self, indexIn, serial, true);
        if (!_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(self))))
            result = nullptr;
        return result;
    }
    return nullptr;
}
}
