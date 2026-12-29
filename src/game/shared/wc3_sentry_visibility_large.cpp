// Source Engine game/shared: CNPC_SentryTurret::SentryVisible implementation.
#include "tier0/platform.h"

namespace
{
struct Blocker
{
    struct Methods
    {
        void* reserved[0x240 / 8];
        void* (*GetCombatCharacter)(Blocker*);
    }* methods;
};
}

extern "C" __declspec(noalias) bool BaseVisible_140CD4190(void*, void*, int, Blocker**);
extern "C" int Relationship_140CDB7F0(void*, Blocker*);

// @decomp va=0x14103b2c0 symbol=SentryVisible_14103B2C0 status=cleaned name=CNPC_SentryTurret::SentryVisible subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool SentryVisible_14103B2C0(void* self, void* target, int mask, Blocker** out)
{
    Blocker* blocker = nullptr;
    if (BaseVisible_140CD4190(self, target, mask, &blocker))
        return true;
    if (blocker && blocker->methods->GetCombatCharacter(blocker) && Relationship_140CDB7F0(self, blocker) == 1)
        return true;
    if (out)
        *out = blocker;
    return false;
}
