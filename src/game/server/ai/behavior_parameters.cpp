// Server AI behavior parameter accessor helpers.
#include "tier0/platform.h"

namespace BehaviorFields
{
struct Follow
{
    byte state[0x12c];
    float parameters[3];
};
struct Assault
{
    byte state[0xa0];
    float parameter;
    byte state2[8];
    int mode;
    bool reserved, flag;
};
extern bool GetFollow_140F36D80(void*, Follow**);
extern bool GetAssault_140D10580(void*, Assault**);
extern const char* Name_140B61E30(void*);
extern void Warning_1408DDB70(const char*, const char*);
template<typename T, bool (*Get)(void*, T**)>
static FORCEINLINE bool Lookup(void* npc, T*& behavior)
{
    T* result;
    if (!Get(npc, &result))
        return false;
    behavior = result;
    return true;
}
}
using namespace BehaviorFields;

// @decomp va=0x140ebd1d0 symbol=AI_BehaviorField_ebd1d0 status=cleaned name=AI_BehaviorField subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_BehaviorField_ebd1d0(void* npc, float value)
{
    Follow* behavior;
    if (!Lookup<Follow, GetFollow_140F36D80>(npc, behavior))
        return Warning_1408DDB70("InitFollowBehavior: AI %s does not support follow behavior\n", Name_140B61E30(npc));
    behavior->parameters[0] = value;
}

// @decomp va=0x140ebd230 symbol=AI_BehaviorField_ebd230 status=cleaned name=AI_BehaviorField subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_BehaviorField_ebd230(void* npc, float value)
{
    Follow* behavior;
    if (!Lookup<Follow, GetFollow_140F36D80>(npc, behavior))
        return Warning_1408DDB70("InitFollowBehavior: AI %s does not support follow behavior\n", Name_140B61E30(npc));
    behavior->parameters[1] = value;
}

// @decomp va=0x140ebd290 symbol=AI_BehaviorField_ebd290 status=cleaned name=AI_BehaviorField subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_BehaviorField_ebd290(void* npc, float value)
{
    Follow* behavior;
    if (!Lookup<Follow, GetFollow_140F36D80>(npc, behavior))
        return Warning_1408DDB70("InitFollowBehavior: AI %s does not support follow behavior\n", Name_140B61E30(npc));
    behavior->parameters[2] = value;
}

// @decomp va=0x140ebe360 symbol=AI_BehaviorField_ebe360 status=cleaned name=AI_BehaviorField subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_BehaviorField_ebe360(void* npc, float value)
{
    Assault* behavior;
    if (!Lookup<Assault, GetAssault_140D10580>(npc, behavior))
        return Warning_1408DDB70("AI %s does not support assault behavior\n", Name_140B61E30(npc));
    behavior->parameter = value;
}

// @decomp va=0x140ebe100 symbol=AI_BehaviorField_ebe100 status=cleaned name=AI_BehaviorField subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_BehaviorField_ebe100(void* npc)
{
    Assault* behavior;
    if (!Lookup<Assault, GetAssault_140D10580>(npc, behavior))
        return Warning_1408DDB70("AI %s does not support assault behavior\n", Name_140B61E30(npc));
    behavior->mode = 0;
}

// @decomp va=0x140ebe440 symbol=AI_BehaviorField_ebe440 status=cleaned name=AI_BehaviorField subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_BehaviorField_ebe440(void* npc, bool value)
{
    Assault* behavior;
    if (!Lookup<Assault, GetAssault_140D10580>(npc, behavior))
        return Warning_1408DDB70("AI %s does not support assault behavior\n", Name_140B61E30(npc));
    behavior->flag = value;
}
