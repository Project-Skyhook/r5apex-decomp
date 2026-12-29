// Server CBaseHelicopter helper: update helicopter enemy.
#include "tier0/platform.h"

namespace Helicopter
{
struct Entity;
struct Methods
{
    void* reserved[127];
    void* (*getEnemy)(Entity*);
};
struct Entity
{
    Methods* methods;
    byte base[0x5a34 - 8];
    unsigned flags;
    byte reserved[0x6760 - 0x5a38];
    float targetTime, acquiredTime;
};
struct Globals { byte pad[16]; float time; };
extern Globals* g_Globals_14D4EC368;
extern void* ChooseEnemy_140E9A890(Entity*);
extern void SetEnemy_140EA3E40(Entity*, void*, bool);
extern void ChangeState_140E8F860(Entity*, int);
}
using namespace Helicopter;

// @decomp va=0x140d2f640 symbol=UpdateHelicopterEnemy_140D2F640 status=cleaned name=CBaseHelicopter::vfunc_484 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool UpdateHelicopterEnemy_140D2F640(Entity* entity)
{
    void* enemy = ChooseEnemy_140E9A890(entity);
    if (enemy != entity->methods->getEnemy(entity))
    {
        if (enemy)
        {
            SetEnemy_140EA3E40(entity, enemy, true);
            entity->targetTime = entity->acquiredTime = g_Globals_14D4EC368->time;
        }
        else
        {
            SetEnemy_140EA3E40(entity, nullptr, true);
            ChangeState_140E8F860(entity, 2);
        }
        return true;
    }
    entity->flags &= ~0x40000000u;
    return false;
}
