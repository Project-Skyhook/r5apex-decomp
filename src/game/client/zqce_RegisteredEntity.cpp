// Client entities: allocates and initializes a registered client entity instance.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace ClientEntityFactory
{
struct RegisteredEntity
{
    void** methods;
    u32 handle, reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* unknown;
    byte data[0xac0 - 0x30];
};

extern "C" void* g_Methods_1413FCBF8[];
extern "C" byte g_Render_1413FA7A8[], g_Network_1413EBB28[], g_Think_1413FF380[], g_Unknown_141401288[];
extern "C" void InitBase_1405B8F00(RegisteredEntity*);
struct RegisteredEntityList
{
    RegisteredEntity** entries;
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

static FORCEINLINE void Grow(RegisteredEntityList& list, s64 extra)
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
        list.entries = static_cast<RegisteredEntity**>(Memory()->Realloc(list.entries, list.capacity * sizeof(RegisteredEntity*)));
    else
    {
        size_t bytes = list.capacity * sizeof(RegisteredEntity*);
        list.entries = static_cast<RegisteredEntity**>(Memory()->Alloc(bytes));
    }
}


extern "C" RegisteredEntityList g_Entities_16447CAC8;

// @decomp va=0x1408a4630 symbol=CreateRegisteredEntity_1408A4630 status=cleaned name=CreateRegisteredEntity subsys=client_entities
extern "C" void* CreateRegisteredEntity_1408A4630(int indexIn, int serial)
{
    auto* self = static_cast<RegisteredEntity*>(Memory()->Alloc(sizeof(RegisteredEntity)));
    memset(self, 0, sizeof(RegisteredEntity));
    if (self)
    {
        InitBase_1405B8F00(self);
        auto* result = &self->networkable;
        self->methods = g_Methods_1413FCBF8;
        self->renderable = g_Render_1413FA7A8;
        *result = g_Network_1413EBB28;
        self->thinkable = g_Think_1413FF380;
        self->unknown = g_Unknown_141401288;
        auto& list = g_Entities_16447CAC8;
        int index = list.count;
        u64 difference;
        _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
        s64 extra = s64(difference);
        if (extra > 0)
            Grow(list, extra);
        ++list.count;
        reinterpret_cast<RegisteredEntity**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(list.entries))))[index] = self;
        using InitFn = void(*)(RegisteredEntity*, int, int, bool);
        reinterpret_cast<InitFn>(self->methods[32])(self, indexIn, serial, true);
        if (!_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(self))))
            result = nullptr;
        return result;
    }
    return nullptr;
}
}
