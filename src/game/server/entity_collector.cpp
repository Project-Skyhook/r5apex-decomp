#include "tier0/pointer_bits.h"
#include "game/server/entity_slot_handle.h"

namespace
{
struct HandleSource
{
    u8 pad[8];
    ServerHandles::SlotHandle handle;
};

struct EntityCollector
{
    void* methods;
    u8* entities[512];
    int count;
};
}

// @decomp va=0x140fd40c0 size=73 status=cleaned symbol=CollectEntity_140FD40C0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int CollectEntity_140FD40C0(EntityCollector* collector, HandleSource* source)
{
    auto* result = PointerOps::ThroughCarry(collector);
    auto* entity = PointerOps::ThroughCarry(source->handle.Resolve<false>());
    if (entity)
    {
        collector->entities[collector->count] = entity;
        ++result->count;
    }
    return 0;
}
