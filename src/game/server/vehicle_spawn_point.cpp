#include "tier0/platform.h"
#include <intrin.h>

namespace SpawnPoints
{
struct Entity
{
    void** methods;
    u8 pad[0x230 - 8];
    u32 flags;
    u8 pad2[0x450 - 0x234];
    float origin[3];
};

struct Enumerator
{
    const void* methods;
    Entity** entries;
    int capacity;
    int flags;
    int count;
    const char* name;
};

struct SphereQuery
{
    __m128 sphere[4];
    int current;
    int count;
    Entity* entries[512];
};

extern "C" void CalculatePosition_140D00790(Entity*);
extern "C" const u8 g_Enumerator_1414F0398[];
extern "C" u8 g_Partition_14C01BB10[];
extern "C" void EnumerateSphere_1402F12B0(u8*, int, __m128*, bool, Enumerator*);

template<bool vehicle>
static FORCEINLINE bool IsClear(Entity* self, Entity* player)
{
    if (u8(self->flags >> 11) & 1)
        CalculatePosition_140D00790(self);
    SphereQuery query;
    query.current = 0;
    Enumerator list = {g_Enumerator_1414F0398, query.entries, 512, 0, 0, vehicle ? "VehicleSpawnPoint IsValid" : "SpawnPoint IsValid"};
    query.sphere[0] = _mm_set1_ps(self->origin[0]);
    query.sphere[1] = _mm_set1_ps(self->origin[1]);
    query.sphere[2] = _mm_set1_ps(self->origin[2]);
    query.sphere[3] = _mm_set1_ps(16384.0f);
    EnumerateSphere_1402F12B0(g_Partition_14C01BB10, 8, query.sphere, false, &list);
    query.count = list.count;
    int count = query.count;
    int index = query.current;
    for (;;)
    {
        Entity* entity = index < count ? query.entries[index] : nullptr;
        if (!entity)
            return true;
        using IsPlayer = bool (*)(Entity*);
        if (reinterpret_cast<IsPlayer>(entity->methods[93])(entity) && (vehicle || entity != player))
            return false;
        count = query.count;
        index = query.current + 1;
        query.current = index;
    }
}

// @decomp va=0x140e18ee0 size=294 symbol=VehicleSpawnPoint_IsValid status=cleaned name=CTeamVehicleSpawnPoint::vfunc_275 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool VehicleSpawnPoint_IsValid(Entity* self)
{
    return IsClear<true>(self, nullptr);
}

// @decomp va=0x140e16090 size=327 symbol=SpawnPoint_IsValid status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool SpawnPoint_IsValid(Entity* self, Entity* player)
{
    return IsClear<false>(self, player);
}
}
