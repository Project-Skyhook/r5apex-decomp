// Source Engine: Enumerates entities stored in a CEngineTrace trace data list.
#include "tier0/platform.h"
namespace TraceDebug
{
struct Entity;
struct Enumerator
{
    virtual void Reserved() = 0;
    virtual bool EnumEntity(Entity*) = 0;
};
struct Item { Entity* entity; void* collision; };
struct TraceData
{
    void* methods;
    Item* items;
    u8 reserved[0x418];
    s64 count;
};
}
using namespace TraceDebug;

// @decomp va=0x140221ab0 symbol=EngineTrace_EnumerateTraceData status=cleaned name=CEngineTrace::EnumerateEntitiesInTraceData subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineTrace_EnumerateTraceData(void*, TraceData* data, Enumerator* visitor)
{
    for (int i = 0; i < data->count; ++i)
    {
        const Item& item = data->items[i];
        if (item.entity && item.collision)
            visitor->EnumEntity(item.entity);
    }
}
