// Server AI set enemy from script entity, select enemy condition schedule, and select schedule strafe dodge.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Entity
{
    byte base[0x230];
    unsigned flags;
    byte pad[0x450 - 0x234];
    float origin[3];
};
struct NPC
{
    byte base[0x5a34];
    unsigned reactionConditions;
    unsigned conditions;
    byte state[0x5b40 - 0x5a3c];
    int settings;
    byte pad[0x5bf8 - 0x5b44];
    byte flags;
    byte reactionState[0x5cd8 - 0x5bf9];
    byte reactionFlags;
    byte damageState[0x5cf0 - 0x5cd9];
    int damageReset;
};
struct Settings
{
    byte pad[0x1990];
    float range;
    byte reserved[0x1e10 - 0x1994];
};
}
extern "C" Settings* g_AI_EnemySettings;
extern "C" void CalcAbsolutePosition_140D00790(Entity*);
extern "C" void SetEnemyTarget_140E94180(NPC*, Entity*, const float*, int, void*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" bool CheckEnemySchedule_140E91650(NPC*);

// @decomp va=0x140ec0e90 symbol=SetEnemyFromScriptEntity status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetEnemyFromScriptEntity(NPC* self, Entity* entity)
{
    if (!entity)
    {
        Error_1408DDB70("SetEnemy: argument is not a valid entity");
        return;
    }

    if (static_cast<byte>(entity->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(entity);
    SetEnemyTarget_140E94180(self, entity, entity->origin, 7, nullptr);
}

// @decomp va=0x140ed8c90 symbol=SelectEnemyConditionSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectEnemyConditionSchedule(NPC* self)
{
    if (CheckEnemySchedule_140E91650(self) && (static_cast<byte>(self->conditions >> 1) & 1))
    {
        if (g_AI_EnemySettings[self->settings].range > 0.0f && (self->flags & 4))
            return 85;
        return 84;
    }
    return 0;
}


// @decomp va=0x140ed8c00 symbol=SelectSchedule_StrafeDodge_140ED8C00 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_StrafeDodge_140ED8C00(NPC* self)
{
    const bool canDodge = (static_cast<byte>(self->reactionConditions >> 18) & 1) && CheckEnemySchedule_140E91650(self);
    if (!(static_cast<byte>(self->conditions >> 22) & 1) && !canDodge)
        return 0;

    const bool waiting = (self->reactionFlags & 2) != 0;
    self->damageReset = 0;
    if (waiting)
        return 0;
    return (self->flags & 4) && g_AI_EnemySettings[self->settings].range > 0.0f ? 85 : 84;
}
