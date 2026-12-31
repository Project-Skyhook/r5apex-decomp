#include "game/server/entity_handle_lookup.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Motor
{
    byte reserved[0xe0];
    u32 target;
    bool active;
};

struct NPC
{
    byte reserved[0x5a84];
    int state;
    byte gap[0x5a97 - 0x5a88];
    bool alert;
    byte gap2[0x5c28 - 0x5a98];
    Motor* motor;
    byte gap3[0x5c50 - 0x5c30];
    u32 target;
};

struct PatrolBehavior
{
    void** methods;
    NPC* npc;
    byte reserved[0x49 - 0x10];
    bool active;
};

struct Entity
{
    void** methods;
    u32 handle;
};

static FORCEINLINE Entity* ResolveTarget(const u32& handle)
{
    if (!ServerHandles::IsAssigned(handle))
        return nullptr;
    const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    if (entry.serial != (handle >> 16))
        return nullptr;
    return reinterpret_cast<Entity*>(entry.entity);
}
}

// @decomp va=0x140eebb70 symbol=CAI_PatrolBehavior_vfunc_8 status=cleaned name=CAI_PatrolBehavior::vfunc_8 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_PatrolBehavior_vfunc_8(PatrolBehavior* behavior)
{
    auto* self = PointerOps::ThroughSimd(behavior);
    Entity* target = ResolveTarget(self->npc->target);
    if (!target)
        return false;
    self->active = true;
    self->npc->motor->target = target->handle;
    self->npc->motor->active = true;
    NPC* npc = self->npc;
    if (npc->state == 2)
        npc->state = npc->alert ? 2 : 1;
    return true;
}
