#include "game/client/entity_root_parent.h"

namespace
{
struct LinkOwner
{
    byte pad[0x2a44];
    u32 link;
};

struct LinkedEntity
{
    byte pad[0xde0];
    u32 target;
};

static FORCEINLINE u8* Lookup(u32 h)
{
    if (h == ~0u)
        return nullptr;
    u32 index = u16(h);
    if (g_entList_141f33f58[index].serial == (h >> 16))
        return g_entList_141f33f58[index].ent;
    return nullptr;
}

extern "C" void ClearLink_1406207F0(LinkedEntity*);
}

// @decomp va=0x140a1a790 size=124 status=cleaned symbol=ClearMatchingLink_140A1A790 name=ClearMatchingLink subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClearMatchingLink_140A1A790(LinkOwner* self, void* match)
{
    auto* entity = reinterpret_cast<LinkedEntity*>(Lookup(self->link));
    if (!entity)
        return;
    if (!match || Lookup(entity->target) == match)
    {
        ClearLink_1406207F0(entity);
        self = reinterpret_cast<LinkOwner*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
        self->link = ~0u;
    }
}
