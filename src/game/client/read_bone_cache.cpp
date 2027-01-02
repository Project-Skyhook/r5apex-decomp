#include "mathlib/vector.h"

namespace
{
struct Rotation { float x, y, z, w; };
struct Pose
{
    bool valid;
    byte pad[7];
    int count;
    Vector positions[256];
    Rotation rotations[256];
};
struct Entity
{
    byte pad[0xe80];
    bool useCache;
    Pose* cache;
};
}

// @decomp va=0x1405edab0 symbol=ReadBoneCache_1405EDAB0 status=cleaned name=ReadBoneCache subsys=client_entities
extern "C" DECOMP_NOINLINE bool ReadBoneCache_1405EDAB0(Entity* self, Vector* positions, Rotation* rotations)
{
    if (!self->useCache || !self->cache || !self->cache->valid)
        return false;
    for (s32 i = 0; i < self->cache->count; ++i)
    {
        const Vector& source = self->cache->positions[i];
        positions[i].x = source.x;
        positions[i].y = source.y;
        positions[i].z = source.z;
        rotations[i] = self->cache->rotations[i];
    }
    return true;
}
