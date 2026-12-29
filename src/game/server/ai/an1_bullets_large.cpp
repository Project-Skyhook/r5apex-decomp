// Server AI NPC fire bullets.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Weapon
{
    byte pad[0x1f34];
    float spread;
    byte pad2[0x1f64 - 0x1f38];
    float npcSpread;
};
struct FireBulletsInfo
{
    int shots;
    byte pad[0x1c - 4];
    float spread;
    byte pad2[0x38 - 0x20];
    Weapon* weapon;
    byte pad3[0x78 - 0x40];
};
struct Entity
{
    struct Methods
    {
        void* slots[61];
        int (*Classify)(Entity*);
        void* pad[127 - 62];
        Entity* (*GetEnemy)(Entity*);
    }* methods;
};
struct Bullseye : Entity
{
    byte pad[0x66ac - 8];
    bool perfectAccuracy;
};
extern "C" byte g_BaseEntity_142895798[];
extern "C" byte g_Bullseye_14289DAB8[];
extern "C" Bullseye* DynamicCast_14119FA5C(Entity*, int, void*, void*, int);
extern "C" void FireBullets_140B56520(Entity*, const FireBulletsInfo*);
}

// @decomp va=0x140e88070 symbol=NPCFireBullets_140E88070 status=cleaned name=NPCFireBullets subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void NPCFireBullets_140E88070(Entity* npc, const FireBulletsInfo* info)
{
    FireBulletsInfo burst;
    if (npc->methods->GetEnemy(npc))
    {
        Entity* enemy = npc->methods->GetEnemy(npc);
        if (enemy->methods->Classify(enemy) == 2)
        {
            Bullseye* target = DynamicCast_14119FA5C(npc->methods->GetEnemy(npc), 0,
                g_BaseEntity_142895798, g_Bullseye_14289DAB8, 0);
            if (target && target->perfectAccuracy)
            {
                FireBulletsInfo precise = *info;
                precise.spread = 0.0f;
                FireBullets_140B56520(npc, &precise);
                return;
            }
        }
    }
    burst = *info;
    if (info->shots > 1)
    {
        Weapon* weapon = info->weapon;
        float spread;
        if (weapon)
        {
            spread = weapon->npcSpread;
            if (!(spread >= 0.0f))
                spread = weapon->spread;
        }
        else
            spread = 1.0f;
        burst.spread = spread;
    }
    FireBullets_140B56520(npc, &burst);
}
