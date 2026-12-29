// Server AI is valid enemy.
#include "tier0/platform.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[61];
        int (*Category)(Entity*);
        void* slots2[8];
        bool (*IsNPC)(Entity*);
        void* slots3[358];
        bool (*CanBeEnemyOf)(Entity*, Entity*);
    }* methods;
    byte pad[0x594 - 8];
    int team;
    byte pad2[0x638 - 0x598];
    bool targetable;
};
extern "C" bool Friendly_140BB6A40(int, int);
extern "C" bool Hostile_140BB6920(int, int);
}

// @decomp va=0x140e9a500 symbol=IsValidEnemy_140E9A500 status=cleaned name=IsValidEnemy subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool IsValidEnemy_140E9A500(Entity* self, Entity* target)
{
    if (!target->targetable)
        return false;
    Entity* npc = target->methods->IsNPC(target) ? target : nullptr;
    if (self->team < 2 || target->team < 2 || Friendly_140BB6A40(target->team, self->team))
        return false;
    if (npc && !npc->methods->CanBeEnemyOf(npc, self))
        return false;
    if (target->methods->Category(target) != 3 && target->team >= 2 && !Hostile_140BB6920(self->team, target->team))
        return false;
    return true;
}
