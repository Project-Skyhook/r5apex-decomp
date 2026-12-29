// Server trigger once spawn, trigger hurt think, trigger hurt end touch, and related helpers.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace TriggerCallbacks
{
struct Entity;
struct Methods
{
    void* first[0x2e8 / 8];
    bool (*IsPlayer)(Entity*);
    void* skip[(0x418 - 0x2f0) / 8];
    void (*Touch)(Entity*, Entity*);
    void* entries[(0x8c8 - 0x420) / 8];
    bool (*PassesFilter)(Entity*, Entity*);
};
struct Entity
{
    Methods* methods;
    int handle;
    char pad[0x2c];
    void (*think)(Entity*);
    char state[0x450];
    void (*touch)(Entity*, Entity*);
    char rest[0x680];
    float wait;
};
struct Controller;
struct ControllerMethods
{
    void* first;
    void (*SetEventHandler)(Controller*, void*);
};
struct Controller { ControllerMethods* methods; };
struct Wind : Entity
{
    char reserved[0x30];
    Controller* controller;
    char handler[8];
};
struct Hurt : Entity
{
    char reserved[0x1c4];
    float damage;
    char more[0x68];
    char hurtEntities[32];
};
struct Globals { char pad[16]; float curtime; char more[20]; float time; };
extern Globals* gpGlobals_14D4EC368;
extern void SetNextThink_140B5CEC0(Entity*, float, const char*);
extern void EndTouch_140E27840(Entity*, Entity*);
extern int HurtAllTouchers_140E29120(Hurt*, float);
extern int Find_140C7C040(void*, const int*);
extern void HurtEntity_140E28D50(Hurt*, Entity*, float);
extern void Restore_140CF9FD0(Entity*);
extern void Spawn_140CFA810(Entity*);
extern void InitTrigger_140E271F0(Entity*);
extern void MultiTouch_140E298C0(Entity*, Entity*);

static FORCEINLINE void SpawnOnce(Entity* self)
{
    Spawn_140CFA810(self);
    InitTrigger_140E271F0(self);
    if (self->wait == 0.0f)
        self->wait = 0.2f;
    self->touch = MultiTouch_140E298C0;
    self->wait = -1.0f;
}
}
using namespace TriggerCallbacks;

// @decomp va=0x140e29a70 symbol=TriggerOnceSpawn_140E29A70 status=cleaned name=CTriggerOnce::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerOnceSpawn_140E29A70(Entity* self)
{
    SpawnOnce(self);
}

// @decomp va=0x140e29050 symbol=TriggerHurtThink_140E29050 status=cleaned name=TriggerHurtThink subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerHurtThink_140E29050(Hurt* self)
{
    if (HurtAllTouchers_140E29120(self, 0.5f) <= 0)
        self->think = nullptr;
    else
        SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->curtime + 0.5f, nullptr);
}

// @decomp va=0x140e290a0 symbol=TriggerHurtEndTouch_140E290A0 status=cleaned name=CTriggerHurt::vfunc_131 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerHurtEndTouch_140E290A0(Hurt* self, Entity* other)
{
    if (self->methods->PassesFilter(self, other))
    {
        int handle = other ? other->handle : -1;
        if (Find_140C7C040(self->hurtEntities, &handle) < 0)
            HurtEntity_140E28D50(self, other, float(self->damage * 0.5));
    }
    EndTouch_140E27840(self, other);
}

// @decomp va=0x140e30720 symbol=TriggerWindOnRestore_140E30720 status=cleaned name=CTriggerWind::vfunc_40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerWindOnRestore_140E30720(Wind* self)
{
    Restore_140CF9FD0(self);
    if (self->controller)
        self->controller->methods->SetEventHandler(self->controller, self->handler);
}
