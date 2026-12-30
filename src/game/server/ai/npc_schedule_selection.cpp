#include <intrin.h>
#include "tier0/platform.h"

namespace NPCSchedule
{
struct NPC
{
    byte base[0x59a0];
    int currentSchedule;
    byte current[0x5a34 - 0x59a4];
    u32 conditions;
    u32 extraConditions;
    u32 pendingEvents;
    byte state[0x5a96 - 0x5a40];
    bool scripted;
    byte tasks[0x5bfc - 0x5a97];
    u32 combatFlags;
    byte timers[0x5f18 - 0x5c00];
    float eventTime;
    byte reaction[0x63fc - 0x5f1c];
    byte desiredStance, currentStance;
};

struct Globals
{
    byte base[0x10];
    float curtime;
};

extern "C" Globals* gpGlobals_14D4EC368;

// @decomp va=0x140edc380 symbol=SelectSchedule_ReactJumpedOver_140EDC380 status=cleaned name=SelectSchedule_ReactJumpedOver subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_ReactJumpedOver_140EDC380(NPC* self)
{
    if (static_cast<byte>(self->pendingEvents >> 1) & 1)
    {
        self->eventTime = gpGlobals_14D4EC368->curtime;
        return 91;
    }
    return 0;
}

// @decomp va=0x140edc420 symbol=SelectSchedule_ReactSurprised_140EDC420 status=cleaned name=SelectSchedule_ReactSurprised subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_ReactSurprised_140EDC420(NPC* self)
{
    self = reinterpret_cast<NPC*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));

    if (!(static_cast<byte>(self->conditions >> 16) & 1) && (static_cast<byte>(self->pendingEvents >> 4) & 1))
    {
        self->eventTime = gpGlobals_14D4EC368->curtime;
        return 94;
    }
    return 0;
}

// @decomp va=0x140edc460 symbol=SelectSchedule_ReactBullet_140EDC460 status=cleaned name=SelectSchedule_ReactBullet subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_ReactBullet_140EDC460(NPC* self)
{
    if (!(self->conditions & 0x18000) && (static_cast<byte>(self->pendingEvents >> 5) & 1) && !self->currentStance)
    {
        self->eventTime = gpGlobals_14D4EC368->curtime;
        return 95;
    }
    return 0;
}

// @decomp va=0x140ed99e0 symbol=SelectSchedule_MeleeAttackWait_140ED99E0 status=cleaned name=SelectSchedule_MeleeAttackWait subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_MeleeAttackWait_140ED99E0(NPC*)
{
    return 49;
}

// @decomp va=0x140ed99f0 symbol=SelectSchedule_MeleeAttack_140ED99F0 status=cleaned name=SelectSchedule_MeleeAttack subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_MeleeAttack_140ED99F0(NPC* self)
{
    if (static_cast<byte>(self->conditions >> 22) & 1)
        return 47;
    return (static_cast<byte>(self->conditions >> 23) & 1) ? 48 : 0;
}

// @decomp va=0x140ed9fa0 symbol=SelectSchedule_RangeAttackEvasive_140ED9FA0 status=cleaned name=SelectSchedule_RangeAttackEvasive subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_RangeAttackEvasive_140ED9FA0(NPC* self)
{
    if (!self->scripted && !self->currentStance &&
        (static_cast<byte>(self->conditions >> 20) & 1) &&
        (static_cast<byte>(self->extraConditions >> 1) & 1) &&
        !(static_cast<byte>(self->conditions >> 12) & 1) &&
        self->currentSchedule != 51)
        return 51;
    return 0;
}

// @decomp va=0x140ed9ff0 symbol=SelectSchedule_RangeAttack2_140ED9FF0 status=cleaned name=SelectSchedule_RangeAttack2 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_RangeAttack2_140ED9FF0(NPC* self)
{
    if ((static_cast<byte>(self->conditions >> 21) & 1) &&
        !(static_cast<byte>(self->extraConditions >> 6) & 1))
        return 53;
    return 0;
}

// @decomp va=0x140edbcd0 symbol=SelectSchedule_RodeoAttack_140EDBCD0 status=cleaned name=SelectSchedule_RodeoAttack subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_RodeoAttack_140EDBCD0(NPC* self)
{
    return (self->combatFlags & 0x1000000) ? 57 : 0;
}

// @decomp va=0x140edbcf0 symbol=SelectSchedule_ChangeToDesiredStance_140EDBCF0 status=cleaned name=SelectSchedule_ChangeToDesiredStance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_ChangeToDesiredStance_140EDBCF0(NPC* self)
{
    if (self->desiredStance == self->currentStance)
        return 0;
    return self->desiredStance ? 17 : 16;
}
} // namespace NPCSchedule
