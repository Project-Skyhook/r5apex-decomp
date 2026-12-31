// @decomp-flags /d2SSAOptimizer-
#include "game/client/entity_root_parent.h"

namespace
{
struct Entity;
static FORCEINLINE Entity* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    return g_entList_141f33f58[u16(handle)].serial == handle >> 16 ? reinterpret_cast<Entity*>(g_entList_141f33f58[u16(handle)].ent) : nullptr;
}

struct Entity
{
    byte reserved[0x3dc];
    u32 parent;
    byte gap[0x27b9 - 0x3e0];
    bool active;
    byte gap2[0x2800 - 0x27ba];
    bool enabled;
    byte gap3[0x2998 - 0x2801];
    u32 target;
};
extern "C" u8* Client_GetActiveHandleEnt_w3l(Entity*);
}

// @decomp va=0x140861860 symbol=CheckEntityState_140861860 status=cleaned name=CheckEntityState subsys=client_entities
extern "C" DECOMP_NOINLINE bool CheckEntityState_140861860(Entity* self)
{
    if (Resolve(self->parent))
        return true;
    Entity* target = Resolve(self->target);
    if (target && Client_GetActiveHandleEnt_w3l(target))
        return true;
    if (self->enabled && self->active)
        goto active;
    return false;
active:
    return true;
}
