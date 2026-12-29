#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: InitTrackedClientEntity, C_Team::vfunc_1 (DestroyTrackedClientEntity).
// ---------------------------------------------------------------------------

namespace {
struct Entity {
    void* primary;
    void* pad08;
    void* interfaces[4];
    byte pad030[0x9d0];
    int count;
    void* memory;
    int reservedSize;
    void* items;
    int64_t itemCapacity;
    int64_t itemGrowSize;
    int itemCount;
    byte padA34[4];
    byte contents[0x100];
};
static_assert(offsetof(Entity, contents) == 0xa38, "");
struct EntityList {
    Entity** items;
    int64_t allocated;
    int64_t growth;
    int count;
};
struct Allocator {
    struct Methods {
        void* operator0;
        void* (*Allocate)(Allocator*, size_t);
        void* operator2;
        void* (*Reallocate)(Allocator*, void*, size_t);
        void* operator4;
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" EntityList g_TrackedEntities_16447CB18;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void BaseCtor_1406161B0(Entity*);
extern "C" char g_EntityPrimaryVtable_1413FE070;
extern "C" char g_EntityVtable_1413F4DB0;
extern "C" char g_EntityVtable_1413FA6A8;
extern "C" char g_EntityVtable_1413FA4C8;
extern "C" char g_EntityVtable_1413F6FF0;

extern "C" void DestroyBaseEntity_140616890(Entity*);
extern "C" void DeleteSized_1401B3280(Entity*, size_t);
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    return allocator;
}
}

// @decomp va=0x1406cddc0 symbol=InitTrackedClientEntity_1406CDDC0 status=cleaned name=InitTrackedClientEntity subsys=client_entities
extern "C" Entity* InitTrackedClientEntity_1406CDDC0(Entity* entity)
{
    BaseCtor_1406161B0(entity);
    entity->primary = &g_EntityPrimaryVtable_1413FE070;
    entity->interfaces[0] = &g_EntityVtable_1413F4DB0;
    entity->interfaces[1] = &g_EntityVtable_1413FA6A8;
    entity->interfaces[2] = &g_EntityVtable_1413FA4C8;
    entity->interfaces[3] = &g_EntityVtable_1413F6FF0;
    entity->items = nullptr;
    entity->itemCapacity = 0;
    entity->itemGrowSize = 0;
    entity->itemCount = 0;
    entity->count = 0;
    entity->memory = nullptr;
    entity->reservedSize = 0;
    memset(entity->contents, 0, sizeof(entity->contents));

    auto& list = g_TrackedEntities_16447CB18;
    const int32_t index = list.count;
    int64_t allocated = list.allocated;
    const int64_t extra = static_cast<int64_t>(index + 1) - allocated;
    Entity** items;
    if (extra > 0 && list.growth >= 0) {
        const uint64_t capacity = _mm_cvtsi128_si64(_mm_cvtsi64_si128(extra)) + allocated;
        const int64_t requested = capacity;
        const int64_t growth = list.growth;
        if (growth != 0) {
            const int64_t base = requested - 1;
            allocated = base - base % growth + growth;
        } else {
            if (!allocated)
                allocated = 4;
            if (allocated >= requested)
                goto assignCapacity;
            do {
                allocated *= 2;
            } while (allocated < requested);
            _ReadWriteBarrier();
        }
        if (allocated < requested) {
            if (allocated == 0 && requested < 0)
                allocated = -1;
            else
                do {
                    unsigned __int64 sum;
                    _addcarry_u64(0, requested, allocated, &sum);
                    allocated = static_cast<int64_t>(sum) / 2;
                } while (allocated < requested);
            _ReadWriteBarrier();
        }
    assignCapacity:
        list.allocated = allocated;
        if (list.items) {
            auto* allocator = GetAllocator();
            items = list.items = static_cast<Entity**>(
                allocator->methods->Reallocate(allocator, list.items, list.allocated * sizeof(Entity*)));
        } else {
            const size_t bytes = allocated * sizeof(Entity*);
            auto* allocator = GetAllocator();
            items = list.items = static_cast<Entity**>(allocator->methods->Allocate(allocator, bytes));
        }
    } else {
        items = list.items;
    }

    ++list.count;
    items[index] = entity;
    return entity;
}


namespace {
FORCEINLINE void PurgeEntityItems(Entity* entity)
{
    if (entity->items) {
        auto* allocator = g_Allocator_14D40B538;
        void* memory = entity->items;
        if (!allocator) {
            allocator = GetAllocator_140462930();
            memory = entity->items;
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, memory);
        entity->items = nullptr;
    }
    entity->itemCapacity = 0;
}
}

// @decomp va=0x1406cdfa0 symbol=DestroyTrackedClientEntity_1406CDFA0 status=cleaned name=C_Team::vfunc_1 subsys=client_entities
extern "C" Entity* DestroyTrackedClientEntity_1406CDFA0(Entity* entity, unsigned flags)
{
    entity->primary = &g_EntityPrimaryVtable_1413FE070;
    entity->interfaces[0] = &g_EntityVtable_1413F4DB0;
    entity->interfaces[1] = &g_EntityVtable_1413FA6A8;
    entity->interfaces[2] = &g_EntityVtable_1413FA4C8;
    entity->interfaces[3] = &g_EntityVtable_1413F6FF0;
    auto& list = g_TrackedEntities_16447CB18;
    int count = list.count;
    int index = 0;
    if (count > 0) {
        Entity** items = list.items;
        Entity** cursor = items;
        do {
            if (*cursor == entity) {
                if (index != -1) {
                    const int64_t remaining = count - index - 1;
                    if (remaining > 0) {
                        MoveBytes_14119E100(items + index, items + (index + 1), remaining * sizeof(Entity*));
                        count = list.count;
                    }
                    unsigned reduced;
                    _addcarry_u32(0, count, -1, &reduced);
                    list.count = static_cast<int>(reduced);
                }
                break;
            }
            ++index;
            ++cursor;
        } while (index < count);
    }

    entity->itemCount = 0;
    if (entity->itemGrowSize >= 0) {
        PurgeEntityItems(entity);
        _ReadWriteBarrier();
        if (entity->itemGrowSize >= 0)
            PurgeEntityItems(entity);
    }
    DestroyBaseEntity_140616890(entity);
    if (flags & 1) {
        if (!(flags & 4)) {
            auto* allocator = GetAllocator();
            allocator->methods->Free(allocator, entity);
            return entity;
        }
        DeleteSized_1401B3280(entity, 0xb80);
    }
    return entity;
}
