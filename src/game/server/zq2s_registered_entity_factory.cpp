// Allocate a server entity and register it before calling its initializer.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace ServerEntityFactory
{
struct RegisteredEntity
{
    struct Methods
    {
        void* reserved;
        void (*Destroy)(RegisteredEntity*, int);
        void* slots[23];
        bool (*Init)(RegisteredEntity*, const char*);
    }* methods;
    byte data[0xb10 - 8];
    int state;
    bool active;
    byte padding[11];
};

extern "C" RegisteredEntity::Methods g_Methods_14150C870;
// Construct the base entity before installing its derived methods.
extern "C" RegisteredEntity* sub_140d03e00(void*);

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
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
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

extern "C" RegisteredEntityList g_Entities_165C4EBD0;

// @decomp va=0x140d122b0 symbol=CreateRegisteredEntity_140D122B0 status=cleaned name=CreateRegisteredEntity subsys=server_and_world
extern "C" RegisteredEntity* CreateRegisteredEntity_140D122B0(void*, const char* name)
{
    auto* storage = static_cast<RegisteredEntity*>(Memory()->Alloc(sizeof(RegisteredEntity)));
    memset(storage, 0, sizeof(RegisteredEntity));
    // Keep the storage pointer distinct from the constructed entity.
    auto* result = reinterpret_cast<RegisteredEntity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(storage))));
    if (storage)
    {
        sub_140d03e00(result);
        result->active = false;
        result->methods = &g_Methods_14150C870;
        result->state = 0;
        auto& list = g_Entities_165C4EBD0;
        int index = list.count;
        u64 difference;
        _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
        s64 extra = s64(difference);
        if (extra > 0)
            Grow(list, extra);
        ++list.count;
        list.entries[index] = result;
    }
    else
        result = nullptr;

    if (!result->methods->Init(result, name))
    {
        result->methods->Destroy(result, 1);
        return nullptr;
    }
    return result;
}
}

