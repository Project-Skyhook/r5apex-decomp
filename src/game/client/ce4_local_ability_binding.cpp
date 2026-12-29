#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: SetLocalPlayerAbilityBinding.
// ---------------------------------------------------------------------------

namespace
{
struct Entity;

struct Player
{
    byte prefix[0x3a93];
    bool local;
};

struct EntityMethods
{
    void* reserved[0x4b8 / 8];
    bool (*IsPlayer)(Entity*);
    void* reservedAfterIsPlayer[(0x550 - 0x4c0) / 8];
    Player* (*GetPlayer)(Entity*);
};

struct Entity
{
    EntityMethods* methods;
};

extern "C" void BindingWarning_1408DDB70(const char*, ...);
extern "C" void SetAbilityBinding_140774780(int, int, const char*, const char*, int);
}

// @decomp va=0x140774880 symbol=SetLocalPlayerAbilityBinding_140774880 status=cleaned name=SetLocalPlayerAbilityBinding subsys=client_entities
extern "C" DECOMP_NOINLINE void SetLocalPlayerAbilityBinding_140774880(
    Entity* entity, int index, const char* binding, const char* alternate, const volatile unsigned type)
{
    const unsigned bindType = type;
    if (entity && entity->methods->IsPlayer(entity))
    {
        if (!entity->methods->GetPlayer(entity)->local)
            BindingWarning_1408DDB70("Given player ent is not local player.");
        else if (bindType <= 1)
            SetAbilityBinding_140774780(0, index, binding, alternate, bindType);
        else
            BindingWarning_1408DDB70("Invalid key bind type.");
    }
    else
        BindingWarning_1408DDB70("Given ent is not a player.");
}