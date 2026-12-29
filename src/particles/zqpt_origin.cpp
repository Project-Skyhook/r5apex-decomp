// Particles/entity: stores an entity origin vector.
#include "decomp_types.h"

struct OriginSample
{
    float x;
    float y;
    float z;
};

// @decomp va=0x140b599a0 symbol=Entity_StoreOrigin_B599A0 status=cleaned name=Entity_StoreOrigin subsys=particles
extern "C" DECOMP_NOINLINE void Entity_StoreOrigin_B599A0(u8* self, const OriginSample* sample)
{
    auto& result = *reinterpret_cast<OriginSample*>(self + 0x444);
    if (self[0x31d])
    {
        const auto& current = *reinterpret_cast<const OriginSample*>(self + 0x450);
        result.x = current.x;
        result.y = current.y;
        result.z = current.z;
        return;
    }

    self[0x31d] = 1;
    result.x = sample->x;
    result.y = sample->y;
    result.z = sample->z;
}
