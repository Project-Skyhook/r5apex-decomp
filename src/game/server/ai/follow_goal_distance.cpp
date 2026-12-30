#include <intrin.h>
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise /d2SSAOptimizer-
#include "mathlib/vector.h"
#include "game/server/entity_handle_lookup.h"

namespace
{
struct Entity
{
    byte base[0x230];
    unsigned flags;
    byte pad[0x450 - 0x234];
    Vector position;
    byte state[0xb24 - 0x45c];
    unsigned short type;
};

struct NPC
{
    byte base[0x5a6c];
    int state;
    byte pad[0x5e88 - 0x5a70];
    Entity* goal;
};

struct FollowBehavior
{
    void* methods;
    NPC* owner;
    byte base[0x50 - 0x10];
    unsigned target;
    byte pad[0x70 - 0x54];
    float radius;
    byte rangeState[0x130 - 0x74];
    float idleRadius;
    float activeRadius;
};
}
extern "C" void CalcAbsolutePosition_140D00790(Entity*);

static FORCEINLINE Entity* ResolveFollowTarget(unsigned handle)
{
    if (handle != 0xffffffffu)
    {
        const unsigned index = static_cast<unsigned short>(handle);
        const unsigned serial = handle >> 16;
        const auto& slot = ServerHandles::g_EntInfoList_14241F1A8[index];
        return slot.serial == serial ? reinterpret_cast<Entity*>(slot.entity) : nullptr;
    }
    return nullptr;
}

static FORCEINLINE const Vector& GetPosition(Entity* entity)
{
    if (static_cast<byte>(entity->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(entity);
    return entity->position;
}

// @decomp va=0x140ee4040 symbol=CheckFollowGoalDistance status=cleaned name=CheckFollowGoalDistance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckFollowGoalDistance(FollowBehavior* self)
{
    NPC* npc = self->owner;
    _ReadWriteBarrier();
    if (npc->goal && npc->goal->type == 900)
    {
        u64 selfValue;
        _addcarry_u64(0, reinterpret_cast<u64>(self), 0, &selfValue);
        self = reinterpret_cast<FollowBehavior*>(selfValue);
        const float radius = self->radius > (npc->state >= 3 ? self->activeRadius : self->idleRadius)
            ? self->radius : (npc->state >= 3 ? self->activeRadius : self->idleRadius);

        const Vector& target = GetPosition(ResolveFollowTarget(self->target));
        const Vector& goal = GetPosition(self->owner->goal);
        const float x = goal.x - target.x;
        const float y = goal.y - target.y;
        const float z = goal.z - target.z;
        if (radius * radius > y * y + x * x + z * z)
            return true;
    }
    return false;
}
