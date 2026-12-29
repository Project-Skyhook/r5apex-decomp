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
    byte base[0x5a38];
    unsigned conditions;
    byte state[0x5b40 - 0x5a3c];
    int settings;
    byte pad[0x5bf8 - 0x5b44];
    byte flags;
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

// @decomp va=0x140ec0e90 symbol=SetEnemyFromScriptEntity status=matched subsys=ai_and_nav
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

// @decomp va=0x140ed8c90 symbol=SelectEnemyConditionSchedule status=matched subsys=ai_and_nav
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
