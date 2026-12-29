// Shared melee: PlayerMelee_LungeConeTrace script binding.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Weapon
{
    byte pad[0x1a9c];
    float targetAngle;
};
struct Entity
{
    struct Methods
    {
        void* pad[170];
        Entity* (*GetPlayer)(Entity*);
        void* reserved[22];
        Weapon* (*GetWeapon)(Entity*);
    }* methods;
    byte pad[0x2240 - 8];
    byte* settings;
};
extern "C" unsigned g_RangeOffset_142386148;
extern "C" unsigned g_AngleOffset_142335648;
extern "C" float GetLungeRange_140A5AE80(Weapon*);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" Entity* TraceCone_1409DAF10(Entity*, float, float, int);
}

// @decomp va=0x1409db3c0 symbol=PlayerMelee_LungeConeTrace_1409DB3C0 status=cleaned name=PlayerMelee_LungeConeTrace subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Entity* PlayerMelee_LungeConeTrace_1409DB3C0(Entity* first, Entity* entity, int callback)
{
    Entity* player = first ? first->methods->GetPlayer(first) : nullptr;
    if (!player)
    {
        Warning_1408DDB70("PlayerMelee_LungeConeTrace(): First argument is not a player\n");
        return nullptr;
    }
    if (callback != 33 && callback != 34)
    {
        Warning_1408DDB70("PlayerMelee_LungeConeTrace(): Second argument needs to be either SHARED_CB_IS_VALID_MELEE_EXECUTION_TARGET or SHARED_CB_IS_VALID_MELEE_ATTACK_TARGET\n");
        return nullptr;
    }
    float range = *reinterpret_cast<float*>(player->settings + g_RangeOffset_142386148);
    if (range <= 0)
    {
        Warning_1408DDB70("PlayerMelee_LungeConeTrace(): Player's melee_cone_trace_range must be greater than zero\n");
        return nullptr;
    }
    float angle = *reinterpret_cast<float*>(player->settings + g_AngleOffset_142335648);
    if (angle <= 0)
    {
        Warning_1408DDB70("PlayerMelee_LungeConeTrace(): Player's melee_cone_trace_angle must be greater than zero\n");
        return nullptr;
    }
    if (entity)
    {
        if (Weapon* weapon = entity->methods->GetWeapon(entity))
        {
            range = GetLungeRange_140A5AE80(weapon);
            if (range <= 0)
            {
                Warning_1408DDB70("PlayerMelee_LungeConeTrace(): Melee weapons's melee_lunge_target_range must be greater than zero\n");
                return nullptr;
            }
            angle = weapon->targetAngle;
            if (angle <= 0)
            {
                Warning_1408DDB70("PlayerMelee_LungeConeTrace(): Melee weapons's melee_lunge_target_angle must be greater than zero\n");
                return nullptr;
            }
        }
    }
    return TraceCone_1409DAF10(player, range, angle, callback);
}
