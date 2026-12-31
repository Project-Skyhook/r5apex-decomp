// @decomp-flags /GA
#include "game/client/entity_root_parent.h"

namespace
{
static FORCEINLINE u8* GetDriver(u32 handle)
{
    const unsigned indexBits = _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle));
    const unsigned index = static_cast<u16>(indexBits);
    const unsigned serial = handle >> 16;
    if (handle == ~0u)
        return nullptr;
    return g_entList_141f33f58[index].serial == serial ? g_entList_141f33f58[index].ent : nullptr;
}

struct Entity
{
    struct Methods
    {
        void* slots[0x4b8 / 8];
        bool (*IsPlayer)(Entity*);
        void* gap[(0x550 - 0x4c0) / 8];
        u8* (*Player)(Entity*);
    }* methods;
};
struct Vehicle
{
    byte pad[0x1304];
    u32 driver;
    int reserved;
    u32 passengers[4];
    unsigned count;
};
extern "C" void ReportError_1408DDB70(const char*, ...);
}

// @decomp va=0x1408b0cb0 symbol=HasPassenger_1408B0CB0 status=cleaned name=HasPassenger subsys=client_entities
extern "C" DECOMP_NOINLINE bool HasPassenger_1408B0CB0(Vehicle* self, Entity* entity)
{
    if (entity->methods->IsPlayer(entity))
    {
        u8* player = entity->methods->Player(entity);
        if (player == GetDriver(self->driver))
            return true;
        for (unsigned i = 0; i < self->count; ++i)
            if (ResolveClientHandle<false>(self->passengers[i]) == player)
                return true;
        return false;
    }
    ReportError_1408DDB70("Cannot query about non-player passenger!");
    return false;
}
