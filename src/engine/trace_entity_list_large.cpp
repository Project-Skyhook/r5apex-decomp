// Source Engine: Appends a collideable entity to a CTraceListData enumeration list.
#include "tier0/platform.h"

namespace
{
struct Engine;
struct Collideable
{
    struct Methods
    {
        void* pad[18];
        int (*solid)(Collideable*);
        int (*flags)(Collideable*);
    }* methods;
};
struct Engine
{
    struct Methods
    {
        void* pad[18];
        Collideable* (*collideable)(Engine*, void*);
    }* methods;
};
struct Pair
{
    void* entity;
    Collideable* collision;
};
struct EntityList
{
    Pair* elements;
    s64 capacity;
    u8 pad[0x410];
    s64 count;
};
struct TraceData
{
    void* methods;
    EntityList list;
    Engine* engine;
};
}

extern "C" void GrowList_140223F00(EntityList*, s64);

// @decomp va=0x140220ec0 symbol=TraceListData_EnumEntity status=cleaned name=CTraceListData::EnumEntity subsys=engine_core
extern "C" DECOMP_NOINLINE int TraceListData_EnumEntity(TraceData* self, void* entity)
{
    Engine* engine = self->engine;
    Collideable* collision = engine->methods->collideable(engine, entity);
    int flags = collision->methods->flags(collision);
    if (collision->methods->solid(collision) && !(flags & 0x44))
    {
        EntityList* list = &self->list;
        s64 index = list->count;
        s64 grow = index - list->capacity + 1;
        if (grow > 0)
            GrowList_140223F00(list, grow);
        ++list->count;
        list->elements[int(index)].collision = collision;
        list->elements[int(index)].entity = entity;
    }
    return 0;
}
