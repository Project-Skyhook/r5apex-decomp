// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <math.h>
#include <intrin.h>

namespace
{
struct NPC
{
    byte pad[0x230];
    unsigned flags;
    byte state[0x450 - 0x234];
    Vector position;
};
struct Assault
{
    void* methods;
    NPC* owner;
    byte pad[0x39];
    bool enabled;
    byte parameters[0xa4 - 0x4a];
    float radius, height;
    byte reserved[5];
    bool finalDestination;
};
struct Combatant
{
    byte base[0x67a8];
    Assault assault;
};
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" const Vector& AssaultPosition_140EE0210(Assault*);
extern "C" bool CheckAssault_140EE10F0(Assault*);

static FORCEINLINE bool AtGoal(Assault* behavior)
{
    NPC* npc = behavior->owner;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(npc->flags >> 11)) & 1)
        CalcAbsolutePosition_140D00790(npc);
    float height = behavior->height;
    float radius = behavior->radius;
    const Vector& target = AssaultPosition_140EE0210(behavior);
    if (!(height >= float(fabs(double(npc->position.z - target.z)))))
        return false;
    float dx = static_cast<const volatile NPC*>(npc)->position.x - target.x;
    float dy = npc->position.y - target.y;
    return dy * dy + dx * dx <= radius * radius;
}
}

// @decomp va=0x140ef35b0 symbol=CombatantCheckAssault_140EF35B0 status=cleaned name=CombatantCheckAssault subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CombatantCheckAssault_140EF35B0(Combatant* self)
{
    if (self->assault.enabled)
    {
        return (self->assault.finalDestination && AtGoal(&self->assault)) ? true : CheckAssault_140EE10F0(&self->assault);
    }
    return true;
}
