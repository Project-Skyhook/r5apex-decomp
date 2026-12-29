// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
struct Entity
{
    byte reserved[8];
    int handle;
};
struct Globals
{
    byte reserved[16];
    float time;
};
struct Entry
{
    int handle;
    float radiusSquared;
    int highlight;
    float expiration;
    bool active;
};
struct Panel
{
    byte reserved[0x2f0];
    Entry* entries;
    s64 capacity;
    s64 grow;
    int count;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" Entry* Reallocate_140461330(void*, size_t);
extern "C" void ResetHighlight_1408AD630(int*);
extern "C" Globals* g_Globals_14171F448;

static FORCEINLINE void Reserve(Panel* panel, s64 required)
{
    if (required - panel->capacity <= 0)
        return;
    if (panel->grow < 0)
        return;

    unsigned __int64 result;
    long long capacity = panel->capacity;
    if (panel->grow)
    {
        capacity = required - 1;
        capacity = panel->grow - capacity % panel->grow;
        _addcarry_u64(0, capacity, required - 1, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 2;
        if (capacity < required)
        {
            do { capacity *= 2; } while (capacity < required);
            _ReadWriteBarrier();
        }
    }
    if (capacity < required)
    {
        if (!capacity && required < 0)
            capacity = -1;
        else
            while (capacity < required)
                capacity = (capacity + required) / 2;
    }
    panel->capacity = capacity;
    size_t bytes = capacity * sizeof(Entry);

    Entry*& storage = panel->entries;
    if (storage)
        panel->entries = Reallocate_140461330(storage, capacity * sizeof(Entry));
    else
    {
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        panel->entries = static_cast<Entry*>(g_pMemAlloc->Alloc(bytes));
    }
}
}

// @decomp va=0x140976650 symbol=Hud_AddHighlight_140976650 status=cleaned name=Hud_AddHighlight subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_AddHighlight_140976650(Panel* self, Entity* entity, float radius, float duration, bool active)
{
    Entry entry;
    entry.highlight = -1;
    float squared = radius * radius;
    entry.radiusSquared = squared;
    union { u32 handle; struct { u16 indexBits, serial; }; };
    handle = entity ? entity->handle : -1;
    float expiration = duration + g_Globals_14171F448->time;
    entry.handle = handle;
    entry.expiration = expiration;
    entry.active = active;
    int index = self->count;
    Reserve(self, index + 1);
    ++self->count;
    auto& out = self->entries[index];
    out.handle = handle;
    _WriteBarrier();
    out.radiusSquared = squared;
    out.highlight = -1;
    _WriteBarrier();
    out.expiration = expiration;
    out.active = active;
    ResetHighlight_1408AD630(&entry.highlight);
}
