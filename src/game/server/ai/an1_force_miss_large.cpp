// Server AI force AI miss player.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Weapon
{
    byte pad[0x2214];
    bool allowMiss;
};
struct Entity
{
    struct Methods
    {
        void* slots[93];
        bool (*IsPlayer)(Entity*);
        void* pad[127 - 94];
        Entity* (*GetEnemy)(Entity*);
    }* methods;
};
struct Variant
{
    union
    {
        void* handle;
        bool result;
    };
    int extra;
    short flags, type;

    Variant() : flags(0), type(0) { handle = nullptr; }
    Variant(void* h) : flags(0), type(35) { handle = h; }
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void* g_ForceMiss_1417293E8;
extern "C" void* g_VM_14D4EA680;
extern "C" float LastTime_140EA47B0(Entity*);
extern "C" void* ScriptHandle_140B5EB70(Entity*);
extern "C" void Invoke_141055BF0(void*, void*, Variant*, int, Variant*, void*);
extern "C" void Warning_1408DDC70(const char*, ...);
}

// @decomp va=0x140ea2df0 symbol=ForceAIMissPlayer_140EA2DF0 status=cleaned name=ForceAIMissPlayer subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ForceAIMissPlayer_140EA2DF0(Entity* npc, Entity* target, Weapon* weapon)
{
    float now = gpGlobals_14D4EC368->curtime;
    if (now - LastTime_140EA47B0(npc) < 1.0f &&
        target->methods->IsPlayer(target) && (!weapon || weapon->allowMiss))
    {
        void* callback = g_ForceMiss_1417293E8;
        if (callback)
        {
            Variant result;
            Entity* enemy = npc->methods->GetEnemy(npc);
            void* enemyHandle = enemy ? ScriptHandle_140B5EB70(enemy) : nullptr;
            Variant args[] = { ScriptHandle_140B5EB70(npc), enemyHandle };
            Invoke_141055BF0(g_VM_14D4EA680, callback, args, 2, &result, nullptr);
            if (result.type != 6)
                Warning_1408DDC70("CodeCallback_ForceAIMissPlayer expecting bool return value\n");
            else
                return result.result;
        }
    }
    return false;
}
