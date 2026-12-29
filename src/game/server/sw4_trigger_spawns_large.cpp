// Server spawn trigger hurt, spawn trigger location, touch location, and related helpers.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace TriggerSpawns
{
struct Physics
{
    struct Methods
    {
        void* reserved[9];
        void (*enable)(Physics*, bool);
    }* methods;
};
struct Collision
{
    byte pad[0x28];
    unsigned flags;
};
struct Entity
{
    struct Methods
    {
        void* reserved[253];
        void (*changed)(Entity*, byte*);
        void* pad[27];
        bool (*passes)(Entity*, Entity*);
        void* gap[5];
        void (*touch)(Entity*, Entity*);
    }* methods;
    byte pad0[0x30];
    void* think;
    byte pad1[0x18];
    short index;
    byte pad2[14];
    const char* model;
    byte pad3[0x328 - 0x70];
    Collision collision;
    byte pad4[0x3b8 - 0x354];
    Physics* physics;
    byte pad5[0x490 - 0x3c0];
    void (*touch)(Entity*, Entity*);
    byte reserved, mode;
    byte pad6[0xb18 - 0x49a];
    float interval;
    byte pad7[0xb90 - 0xb1c];
    bool disabled;
    byte pad8[0xce0 - 0xb91];
    float damage, originalDamage;
};
struct Globals { byte reserved[0x78]; short* flags; };
extern Globals* globals_14D4EC368;
extern const char* defaultModel_165C4EAC8;
extern void SpawnProp_140DF8720(Entity*);
extern void SpawnBase_140CFA810(Entity*);
extern void InitTrigger_140E271F0(Entity*);
extern void SetThink_140B5CEC0(Entity*, float, void*);
extern void SetSolidFlags_140B72A90(Collision*, unsigned);
extern void Update_140B5E900(Entity*, int);
extern void Activate_140CFAA40(Entity*);
extern void Finish_140D649B0(Entity*);
}
using namespace TriggerSpawns;
extern "C" void TouchLocation_140E298C0(Entity*, Entity*);

// @decomp va=0x140e28d00 symbol=SpawnTriggerHurt_140E28D00 status=cleaned name=CTriggerHurt::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnTriggerHurt_140E28D00(Entity* entity)
{
    SpawnBase_140CFA810(entity);
    InitTrigger_140E271F0(entity);
    entity->damage = entity->originalDamage;
    SetThink_140B5CEC0(entity, -1.0f, nullptr);
    entity->think = nullptr;
}

// @decomp va=0x140e29810 symbol=SpawnTriggerLocation_140E29810 status=cleaned name=CTriggerLocationSP::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnTriggerLocation_140E29810(Entity* entity)
{
    SpawnBase_140CFA810(entity);
    InitTrigger_140E271F0(entity);
    entity->touch = TouchLocation_140E298C0;
    if (entity->interval == 0.0f)
        entity->interval = 0.2f;
}

// @decomp va=0x140e298c0 symbol=TouchLocation_140E298C0 status=cleaned name=TouchLocation subsys=server_and_world
extern "C" DECOMP_NOINLINE void TouchLocation_140E298C0(Entity* entity, Entity* other)
{
    if (entity->methods->passes(entity, other))
        entity->methods->touch(entity, other);
}

// @decomp va=0x140e318e0 symbol=ActivateHeavyCylinder_140E318E0 status=cleaned name=CTriggerCylinderHeavy::vfunc_21 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ActivateHeavyCylinder_140E318E0(Entity* entity)
{
    Activate_140CFAA40(entity);
    _InterlockedAnd16(globals_14D4EC368->flags + 32 + entity->index, -49);
    Finish_140D649B0(entity);
}

// @decomp va=0x140e26ee0 symbol=EnableTrigger_140E26EE0 status=cleaned name=EnableTrigger subsys=server_and_world
extern "C" DECOMP_NOINLINE void EnableTrigger_140E26EE0(Entity* entity)
{
    entity->disabled = false;
    if (entity->physics)
        entity->physics->methods->enable(entity->physics, true);
    if (!(byte(entity->collision.flags >> 3) & 1))
    {
        auto collision = &entity->collision;
        SetSolidFlags_140B72A90(collision, collision->flags | 8u);
        Update_140B5E900(entity, 0);
    }
}

// @decomp va=0x140e26f40 symbol=DisableTrigger_140E26F40 status=cleaned name=DisableTrigger subsys=server_and_world
extern "C" DECOMP_NOINLINE void DisableTrigger_140E26F40(Entity* entity)
{
    entity->disabled = true;
    if (entity->physics)
        entity->physics->methods->enable(entity->physics, false);
    if ((byte(entity->collision.flags >> 3) & 1))
    {
        auto collision = &entity->collision;
        SetSolidFlags_140B72A90(collision, collision->flags & ~8u);
        Update_140B5E900(entity, 0);
    }
}
