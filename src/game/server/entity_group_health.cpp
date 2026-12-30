#include "game/server/entity_handle_lookup.h"

namespace
{
struct Entity;

static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    auto& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return slot.serial == (handle >> 16) ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
}

struct Entity
{
    byte pad[0x48c];
    int health;
};

struct EntityGroup
{
    byte pad[0x10];
    u32 members[16];
    int count;
};
}

// @decomp va=0x140ca6560 size=362 symbol=EntityGroup_TotalHealth status=cleaned subsys=server_and_world
extern "C" float EntityGroup_TotalHealth(const EntityGroup* group)
{
    float health = 0.0f;
    for (int i = 0; i < group->count; ++i)
        health += float(Resolve(group->members[i])->health);
    return health;
}
