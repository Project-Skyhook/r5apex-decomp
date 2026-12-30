#include "mathlib/vector.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[94];
        bool (*IgnoreHeightLimit)(Entity*);
        void* more[62];
        Vector* (*GetBoundingSize)(Entity*, Vector*);
        void* remaining[10];
        Vector* (*GetOrigin)(Entity*, Vector*);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
        void* more[40];
        Vector* (*GetOrigin)(NPC*, Vector*);
    }* methods;
    byte base[0x5b40 - 8];
    int settings;
};
struct Settings
{
    byte pad[0xbbc];
    float minimumHeight;
    byte heightState[0x1a5b - 0xbc0];
    bool checkEnemyHeight;
    byte reserved[0x1e10 - 0x1a5c];
};
extern "C" Settings* g_AI_EnemyHeightSettings_165e4b850;
}

// @decomp va=0x140ecdce0 symbol=CheckEnemyHeight status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckEnemyHeight(NPC* self)
{
    const Settings& settings = g_AI_EnemyHeightSettings_165e4b850[self->settings];
    if (!settings.checkEnemyHeight)
        return false;

    Entity* enemy = self->methods->GetEnemy(self);
    if (!enemy)
        return false;
    if (enemy->methods->IgnoreHeightLimit(enemy))
        return true;

    Vector temporary;
    float height = enemy->methods->GetOrigin(enemy, &temporary)->z;
    height += enemy->methods->GetBoundingSize(enemy, &temporary)->z * 0.25f;
    const float selfHeight = self->methods->GetOrigin(self, &temporary)->z;
    return height > selfHeight + settings.minimumHeight;
}
