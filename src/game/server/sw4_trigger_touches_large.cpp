// Server trigger look start touch, trigger look end touch, trigger proximity start touch, and related helpers.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace TriggerTouches
{
struct Body;
struct Controller;
struct Entity;
struct Methods
{
    void* first[0x2e8 / 8];
    bool (*IsPlayer)(Entity*);
    void* entries[(0x8c8 - 0x2f0) / 8];
    bool (*PassesFilter)(Entity*, Entity*);
};
struct BodyMethods
{
    void* entries[0xb8 / 8];
    void (*Wake)(Body*);
};
struct Body { BodyMethods* methods; };
struct ControllerMethods
{
    void* entries[2];
    void (*Attach)(Controller*, Body*, bool);
    void (*Detach)(Controller*, Body*);
};
struct Controller { ControllerMethods* methods; };
struct Entity
{
    Methods* methods;
    unsigned handle;
    char pad[0x2c];
    void (*think)(Entity*);
    char state[0x378];
    Body* body;
    char more[0x790];
    Controller* controller;
    char trigger[0x19c];
    int touching;
    char data[0x24];
    float lookTime;
    float reserved;
    float timeout;
    bool timeoutFired;
    unsigned activator;
};
struct Globals { char pad[16]; float curtime; };
extern Globals* gpGlobals_14D4EC368;
extern void SetNextThink_140B5CEC0(Entity*, float, const char*);
extern void StartTouch_140E27610(Entity*, Entity*);
extern void EndTouch_140E27840(Entity*, Entity*);
extern void LookTimeout_140E29C20(Entity*);
extern void MeasureDistance_140E2FBF0(Entity*);
extern bool PassesFilter_140E31690(Entity*, Entity*);
}
using namespace TriggerTouches;

// @decomp va=0x140e29ba0 symbol=TriggerLookStartTouch_140E29BA0 status=cleaned name=CTriggerLook::vfunc_129 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerLookStartTouch_140E29BA0(Entity* self, Entity* other)
{
    StartTouch_140E27610(self, other);
    if (other->methods->IsPlayer(other) && *static_cast<const volatile float*>(&self->timeout) != 0.0f)
    {
        self->timeoutFired = false;
        self->activator = other->handle;
        self->think = LookTimeout_140E29C20;
        SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->curtime + self->timeout, nullptr);
    }
}

// @decomp va=0x140e29ce0 symbol=TriggerLookEndTouch_140E29CE0 status=cleaned name=CTriggerLook::vfunc_131 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerLookEndTouch_140E29CE0(Entity* self, Entity* other)
{
    EndTouch_140E27840(self, other);
    if (other->methods->IsPlayer(other))
    {
        self->think = nullptr;
        SetNextThink_140B5CEC0(self, -1.0f, nullptr);
        self->lookTime = -1.0f;
    }
}

// @decomp va=0x140e2fb30 symbol=TriggerProximityStartTouch_140E2FB30 status=cleaned name=CTriggerProximity::vfunc_129 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerProximityStartTouch_140E2FB30(Entity* self, Entity* other)
{
    StartTouch_140E27610(self, other);
    if (self->methods->PassesFilter(self, other))
    {
        ++self->touching;
        self->think = MeasureDistance_140E2FBF0;
        SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->curtime, nullptr);
    }
}

// @decomp va=0x140e2fb90 symbol=TriggerProximityEndTouch_140E2FB90 status=cleaned name=CTriggerProximity::vfunc_131 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerProximityEndTouch_140E2FB90(Entity* self, Entity* other)
{
    EndTouch_140E27840(self, other);
    if (self->methods->PassesFilter(self, other) && --self->touching == 0)
    {
        self->think = nullptr;
        SetNextThink_140B5CEC0(self, -1.0f, nullptr);
    }
}

// @decomp va=0x140e30760 symbol=TriggerWindStartTouch_140E30760 status=cleaned name=CTriggerWind::vfunc_129 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerWindStartTouch_140E30760(Entity* self, Entity* other)
{
    if (!PassesFilter_140E31690(self, other) || other->methods->IsPlayer(other))
        return;
    Body* body = other->body;
    if (body)
    {
        self->controller->methods->Attach(self->controller, body, false);
        body->methods->Wake(body);
    }
}

// @decomp va=0x140e307c0 symbol=TriggerWindEndTouch_140E307C0 status=cleaned name=CTriggerWind::vfunc_131 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerWindEndTouch_140E307C0(Entity* self, Entity* other)
{
    if (!PassesFilter_140E31690(self, other) || other->methods->IsPlayer(other))
        return;
    Body* body = other->body;
    if (body && self->controller)
        self->controller->methods->Detach(self->controller, body);
}
