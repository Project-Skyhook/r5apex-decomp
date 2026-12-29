#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Slot
{
    u64 marker;
    void* next;
    s32 previousFree;
    s32 first;
    s32 last;
    s32 used;
    s32 reserved;
    bool active;
};

struct SlotStorage
{
    s32 width;
    s32 capacity;
    void* data;
    u64 dataSize;
    Slot* volatile slots;
    s32 first;
    s32 lastFree;
    void* extra;
    s32 extraCount;
    u64 reservedSize;
    s32 count;
    s32 freeCount;
    s32 used;
    s32 stride;
    void* allocation;
};

static FORCEINLINE Slot* Slots(SlotStorage* storage)
{
    u64 result;
    _addcarry_u64(0, u64(storage->slots), 0, &result);
    return reinterpret_cast<Slot*>(result);
}

struct Allocator
{
    struct Table
    {
        void* reserved;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};

static Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_allocator_14D40B538->methods->Allocate(g_allocator_14D40B538, size);
}
}

extern "C" void ResetSlotStorage_140F79C40(SlotStorage*);

// @decomp va=0x140aa2cd0 symbol=InitializeSlotStorage_140AA2CD0 status=cleaned name=InitializeSlotStorage subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitializeSlotStorage_140AA2CD0(SlotStorage* storage)
{
    void* allocation = Allocate(0x6008);
    storage->allocation = allocation;
    ResetSlotStorage_140F79C40(storage);
    storage->capacity = 5;

    auto* slots = static_cast<Slot*>(Allocate(0xc8));
    storage->data = allocation;
    storage->slots = slots;
    storage->dataSize = 0x6008;
    storage->width = 4;

    slots->marker = ~0ull;
    storage->slots[0].next = nullptr;
    storage->slots[0].previousFree = -1;
    storage->slots[0].first = -1;
    storage->slots[0].last = 0;
    storage->slots[0].used = 0;
    storage->slots[0].reserved = 0;
    storage->slots[0].active = false;
    storage->slots[1].marker = reinterpret_cast<uintptr_t>(storage->data);
    storage->slots[1].next = reinterpret_cast<void*>(storage->dataSize | 0x80000000ull);
    storage->slots[1].previousFree = -1;
    storage->slots[1].first = -1;
    storage->slots[1].last = 0;
    storage->slots[1].used = 0;
    storage->slots[1].reserved = 0;
    storage->slots[1].active = false;
    storage->used = 0;
    storage->stride = 1;
    storage->first = 1;
    storage->lastFree = -1;
    for (s32 index = 2; index < storage->capacity; ++index)
    {
        Slots(storage)[index].marker = ~0ull;
        Slots(storage)[index].next = nullptr;
        const s32 previousFree = _mm_cvtsi128_si32(_mm_cvtsi32_si128((volatile s32&)storage->lastFree));
        Slots(storage)[index].previousFree = previousFree;
        Slots(storage)[index].first = -1;
        Slots(storage)[index].last = -1;
        Slots(storage)[index].used = -1;
        Slots(storage)[index].reserved = -1;
        Slots(storage)[index].active = false;
        storage->lastFree = index;
    }
    storage->reservedSize = storage->dataSize;
    storage->freeCount = storage->capacity - 2;
    storage->extra = nullptr;
    storage->extraCount = 0;
    storage->count = 1;
}
