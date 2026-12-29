// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Entity;
struct EntityVtable
{
    void* reserved[0x3f8 / sizeof(void*)];
    void (*enable)(Entity*, bool);
};

struct Sample
{
    bool valid;
    byte reserved[3];
    int sequence;
    byte* data;
};

struct History
{
    Sample samples[750];
    byte reserved2EE0[8];
    byte* primary;
    int head, count;
    int bytesPerSample;
    int padding;
    byte* storage;
};

struct Entity
{
    EntityVtable* vtable;
    byte reserved8[0x38 - 8];
    int index;
    byte reserved3C[0x764 - 0x3c];
    int order;
    byte reserved768[0x808 - 0x768];
    int group;
    byte reserved80C[0x8a0 - 0x80c];
    bool initialized;
    byte reserved8A1[7];
    History* history;
};

struct Owner;
struct OwnerVtable
{
    void* reserved[0x550 / sizeof(void*)];
    void* (*player)(Owner*);
};
struct Owner { OwnerVtable* vtable; };

struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
};

struct PendingList
{
    Entity** data;
    s64 capacity, growth;
    int count;
    byte unused[0x1c];
};

extern "C"
{
    extern Allocator* g_Allocator_14D40B538;
    extern byte g_PendingLists_16432C028[];

    Allocator* CreateGlobalMemAlloc_140462930();
    void* ClearMemory_14119FFD0(void*, int, size_t);
    int GetSampleSize_1406226D0(Entity*);
    void Grow_1406B65D0(PendingList*, s64);
    void* Move_14119E100(void*, const void*, size_t);
    void UpdateAnimationSamples(Entity*, int, int);
}

static FORCEINLINE bool Less(const Entity* a, const Entity* b)
{
    int first = a->index, second = b->index;
    if (first < 0)
    {
        if (second < 0)
            return a->order < b->order;
        first = 0x4000;
    }
    if (second < 0)
        second = 0x4000;
    return first < second;
}

template<bool Insert>
static FORCEINLINE int Search(const PendingList* list, Entity* const& entity)
{
    int first = 0, last = list->count - 1;
    while (first <= last)
    {
        int mid = (first + last) >> 1;
        if (Less(list->data[mid], entity))
            first = mid + 1;
        else if (Less(entity, list->data[mid]))
            last = mid - 1;
        else
            return mid;
    }
    return Insert ? last : -1;
}

static DECOMP_NOINLINE int FindPendingEntity_140698620(const PendingList* list, Entity* const& entity)
{
    return Search<false>(list, entity);
}

static DECOMP_NOINLINE int AddPendingEntity_1406984D0(PendingList* list, Entity* const& entity)
{
    const int index = Search<true>(list, entity) + 1;
    const s64 grow = s64(list->count + 1) - list->capacity;
    if (grow > 0)
        Grow_1406B65D0(list, grow);
    ++list->count;
    const s64 toMove = list->count - index - 1;
    if (toMove > 0)
        Move_14119E100(&list->data[index + 1], &list->data[index], toMove * sizeof(Entity*));
    list->data[index] = entity;
    return index;
}

static FORCEINLINE void* Allocate(size_t bytes)
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    return allocator->Alloc(bytes);
}

static DECOMP_NOINLINE void PopOldSamples_1406220D0(Entity* entity, int limit)
{
    if (!entity->initialized)
        return;
    auto* history = entity->history;
    if (!history->storage)
        return;
    auto* sample = &history->samples[history->head];
    while (sample->valid && sample->sequence < limit)
    {
        sample->valid = false;
        --history->count;
        history->head = static_cast<int>((static_cast<u64>(history->head) + 1) % 750);
        sample = &history->samples[history->head];
    }
}

// The shared sample dispatcher reserves unused argument slots.
struct Unused {};
static DECOMP_NOINLINE void UpdateSamples_1406221F0(Entity* entity, void*, int sample, int mode, Unused)
{
    UpdateAnimationSamples(entity, sample, mode);
}
}

// Keep the shared sample controls callable with values provided by the caller.
extern "C" __declspec(dllexport) void DispatchAnimationSamples(Entity* entity, int sample, int mode)
{
    UpdateSamples_1406221F0(entity, nullptr, sample, mode, {});
}

extern "C" __declspec(dllexport) void TrimAnimationSamples(Entity* entity, int limit)
{
    PopOldSamples_1406220D0(entity, limit);
}

// @decomp va=0x1406202f0 symbol=InitializeAnimationHistory_1406202F0 status=matched name=InitializeAnimationHistory subsys=client_entities
extern "C" DECOMP_NOINLINE void InitializeAnimationHistory_1406202F0(Entity* entity, Owner* owner)
{
    if (!entity->initialized)
    {
        auto* history = static_cast<History*>(Allocate(sizeof(History)));
        entity->history = history;
        ClearMemory_14119FFD0(history, 0, sizeof(History));

        const int stride = GetSampleSize_1406226D0(entity);
        history->bytesPerSample = stride;
        history->primary = static_cast<byte*>(Allocate(stride));
        ClearMemory_14119FFD0(history->primary, 0, stride);

        const unsigned storageSize = stride * 750;
        history->storage = static_cast<byte*>(Allocate(storageSize));
        ClearMemory_14119FFD0(history->storage, 0, storageSize);
        auto* sample = &history->samples[1];
        for (unsigned i = 0; i < 750; i += 2, sample += 2)
        {
            sample[-1].data = history->storage + i * stride;
            sample[0].data = history->storage + (i + 1) * stride;
        }
        history->head = 0;
        history->count = 0;
        entity->initialized = true;
    }
    entity->vtable->enable(entity, true);

    void* player = owner ? owner->vtable->player(owner) : nullptr;
    entity->group = int(player != nullptr) - 1;
    auto* list = reinterpret_cast<PendingList*>(reinterpret_cast<uintptr_t>(g_PendingLists_16432C028) + static_cast<s64>(entity->group) * sizeof(PendingList));
    Entity* pending = entity;
    if (FindPendingEntity_140698620(list, pending) == -1)
        AddPendingEntity_1406984D0(list, pending);
    UpdateSamples_1406221F0(entity, nullptr, 0, -1, {});
    UpdateSamples_1406221F0(entity, nullptr, 0, 0, {});
    return PopOldSamples_1406220D0(entity, 0);
}
