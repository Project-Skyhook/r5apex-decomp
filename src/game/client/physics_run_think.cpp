#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "tier0/platform.h"

#include "tier0/vcall_thunk_table.h"

namespace ClientThink
{
struct Entity;
using ThinkFn = void (Entity::*)();
static_assert(sizeof(ThinkFn) == 24, "Unexpected member pointer size");

struct Context
{
    ThinkFn think;
    byte data[8];
    bool beforeBase;
    byte pad[15];
};

struct Entity : CVCallThunkTable
{
    byte data[0x50];
    unsigned eFlags;
    byte pad[0x788 - 0x5c];
    Context* contexts;
    s64 capacity, growSize;
    int count;
};
enum ThinkMethod { FireAll, BaseOnly, AllButBase };
extern "C" bool PhysicsRunSpecificThink_14084ECE0(Entity*, int, ThinkFn);

// @decomp va=0x14084eb00 symbol=PhysicsRunThink_14084EB00 status=cleaned name=PhysicsRunThink subsys=client_entities
extern "C" DECOMP_NOINLINE bool PhysicsRunThink_14084EB00(Entity* selfInput, ThinkMethod method)
{
    Entity* self = PointerOps::ThroughCarry(selfInput);
    if (static_cast<byte>(self->eFlags >> 22) & 1)
        return true;
    bool alive = true;
    if (self->count == 0 || method == BaseOnly)
    {
        if (method == AllButBase)
            return true;
        return PhysicsRunSpecificThink_14084ECE0(self, -1, static_cast<ThinkFn>(&CVCallThunkTable::Slot_136));
    }
    for (int i = 0; i < self->count; ++i)
    {
        Context& ctx = self->contexts[i];
        if (ctx.beforeBase)
        {
            alive = PhysicsRunSpecificThink_14084ECE0(self, i, self->contexts[i].think);
            if (!alive)
                return false;
        }
    }
    if (method != AllButBase)
    {
        alive = PhysicsRunSpecificThink_14084ECE0(self, -1, static_cast<ThinkFn>(&CVCallThunkTable::Slot_136));
        if (!alive)
            return false;
    }
    for (int i = 0; i < self->count; ++i)
    {
        Context& ctx = self->contexts[i];
        if (!ctx.beforeBase)
        {
            alive = PhysicsRunSpecificThink_14084ECE0(self, i, self->contexts[i].think);
            if (!alive)
                return false;
        }
    }
    return alive;
}
}
