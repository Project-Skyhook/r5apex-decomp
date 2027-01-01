#include "tier0/pointer_bits.h"

namespace
{
struct alignas(16) TraceRay
{
    byte prefix[0xd9];
    byte hit;
    byte tail[0x110 - 0xda];
};

struct alignas(16) TraceContext
{
    byte bytes[0x1a40];
};

struct TraceCollector
{
    byte prefix[8];
    float point[3];
    s32 count;
    u32 handles[16];
};

struct Entity
{
    struct Methods
    {
        void* slots[0x2c0 / 8];
        bool (*Collectible)(Entity*);
    }* methods;
    u32 handle;
    void* collision;
};

extern "C" void RayInit1_140258CD0(TraceRay*, const float*, const float*, u32);
extern "C" void TracePrep_1402DC940(TraceContext*, TraceRay*, u32);
extern "C" void TraceDo_140220070(TraceContext*, void*);
}

// @decomp va=0x140c03090 symbol=TraceFilter_CollectEntity_140C03090 status=cleaned name=SlipTriggerEnumerator::Collect subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 TraceFilter_CollectEntity_140C03090(TraceCollector* collector, Entity* entity)
{
    Entity* candidate = PointerOps::ThroughCarry(entity);
    if (candidate->methods->Collectible(candidate))
    {
        TraceRay ray;
        TraceContext trace;
        const float* point = collector->point;
        RayInit1_140258CD0(&ray, PointerOps::ThroughCarry(point), point, 0x200420b);
        TracePrep_1402DC940(&trace, PointerOps::ThroughCarry(&ray), 0);
        TraceDo_140220070(&trace, PointerOps::ThroughCarry(entity)->collision);
        if (ray.hit)
        {
            const s32 index = collector->count;
            if (static_cast<u32>(index) < 16u)
            {
                auto* handle = &collector->handles[index];
                *handle = entity ? entity->handle : ~0u;
                ++collector->count;
            }
        }
    }
    return 0;
}
