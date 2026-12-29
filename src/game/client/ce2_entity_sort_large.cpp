#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: FindEntity, InsertEntity.
// ---------------------------------------------------------------------------

namespace
{
struct Entity
{
    byte pad[0x38];
    int index;
    byte base[0x764 - 0x3c];
    int order;
};
struct List
{
    Entity** data;
    s64 capacity, growth;
    int count;
};

static FORCEINLINE bool Less(const Entity* a, const Entity* b)
{
    int first = a->index;
    int second = b->index;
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
static FORCEINLINE int Search(const List* list, Entity* const& entity)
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
extern "C" void Grow_1406B65D0(List*, s64);
extern "C" void* Move_14119E100(void*, const void*, size_t);
}

// @decomp va=0x140698620 symbol=FindEntity_140698620 status=cleaned name=FindEntity subsys=client_entities
extern "C" DECOMP_NOINLINE int FindEntity_140698620(const List* list, Entity* const& entity)
{
    return Search<false>(list, entity);
}

// @decomp va=0x1406984d0 symbol=InsertEntity_1406984D0 status=cleaned name=InsertEntity subsys=client_entities
extern "C" DECOMP_NOINLINE int InsertEntity_1406984D0(List* list, Entity* const& entity)
{
    int index = Search<true>(list, entity) + 1;
    s64 grow = s64(list->count + 1) - list->capacity;
    if (grow > 0)
        Grow_1406B65D0(list, grow);
    ++list->count;
    s64 move = list->count - index - 1;
    if (move > 0)
        Move_14119E100(&list->data[index + 1], &list->data[index], move * sizeof(Entity*));
    list->data[index] = entity;
    return index;
}
