#include <intrin.h>
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>

namespace
{
struct Vector
{
    float x, y, z;
};
struct NPC
{
    byte base[0x230];
    unsigned entityFlags;
    byte positionState[0x450 - 0x234];
    Vector position;
    byte conditionState[0x5a3c - 0x45c];
    unsigned conditions;
    byte flagsState[0x5bfc - 0x5a40];
    unsigned flags;
};
struct AssaultBehavior
{
    void* methods;
    NPC* npc;
    byte base[0xa4 - 16];
    float radius;
    float height;
    byte pad[6];
    bool atDestination;
    bool hasGoal;
    bool checkingSquad;
    bool waiting;
    byte state[2];
    float waitUntil;
};
struct Globals
{
    byte pad[16];
    float time;
};
}
extern "C" Globals* g_AI_AssaultTime_14D4EC368;
extern "C" bool IsAssaultNPCReady_140ED66E0(NPC*);
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" Vector* AI_UpdateGoalPosition_140EE0210(AssaultBehavior*);
extern "C" bool CheckAssaultSquadStrength_140EE12F0(AssaultBehavior*);
extern "C" bool CheckAssaultDelay_140EE10F0(AssaultBehavior*);

// @decomp va=0x140ee0ee0 symbol=CanStartAssaultSchedule status=cleaned name=CAI_AssaultBehavior::vfunc_12 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanStartAssaultSchedule(AssaultBehavior* self)
{
    NPC* npc = self->npc;
    if ((npc->flags & 0xc00) || !IsAssaultNPCReady_140ED66E0(npc) ||
        (static_cast<byte>(npc->conditions >> 6) & 1) || self->waitUntil > g_AI_AssaultTime_14D4EC368->time)
        return false;

    if (!self->hasGoal)
    {
        self->atDestination = false;
        return false;
    }

    if (self->atDestination)
    {
        if (static_cast<byte>(npc->entityFlags >> 11) & 1)
            CalcAbsolutePosition_140D00790(npc);

        const float height = self->height;
        const float radius = self->radius;
        const Vector& target = *AI_UpdateGoalPosition_140EE0210(self);
        const float dz = float(fabs(double(npc->position.z - target.z)));
        if (height >= dz)
        {
            const float x = npc->position.x;
            const float y = npc->position.y;
            _ReadBarrier();
            const float dx = x - target.x;
            const float dy = y - target.y;
            if (!(radius * radius >= dy * dy + dx * dx))
                self->atDestination = false;
        }
        else
        {
            self->atDestination = false;
        }
    }

    if (CheckAssaultSquadStrength_140EE12F0(self))
        return false;
    if (CheckAssaultDelay_140EE10F0(self))
    {
        self->waiting = true;
        return false;
    }
    if (self->waiting)
        self->waiting = false;
    return true;
}
