// Server fire trigger result.
#include "tier0/platform.h"

namespace TriggerResult
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace TriggerResult;



struct TriggerResult::Entity
{
    char pad[0x38];
    void (*think)(Entity*);
    char reserved[0x574];
    unsigned flags;
    char data[0x728];
    Output onTrigger;
    char extra[0x14];
    float lookTimeTotal;
    char gap[8];
    bool timeoutFired;
    unsigned activator;
    Output onTimeout;
};
struct Globals { char pad[16]; float curtime; };
extern Globals* gpGlobals_14D4EC368;
extern void SetNextThink_140B5CEC0(Entity*, float, const char*);
extern void Remove_140E0FF80(Entity*);

static FORCEINLINE void RemoveIfOnce(Entity* self)
{
    if (byte(self->flags >> 7) & 1)
    {
        self->think = Remove_140E0FF80;
        SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->curtime, nullptr);
    }
}

// @decomp va=0x140e2a000 symbol=FireTriggerResult_140E2A000 status=cleaned name=FireTriggerResult subsys=server_and_world
extern "C" DECOMP_NOINLINE void FireTriggerResult_140E2A000(Entity* self, Entity* other, bool timeout)
{
    if (timeout)
    {
        Variant value;
        Fire_140D0D140(&self->onTimeout, value, other, self, 0.0f);
        self->timeoutFired = true;
    }
    else
    {
        Variant value;
        Fire_140D0D140(&self->onTrigger, value, other, self, 0.0f);
        self->lookTimeTotal = -1.0f;
        self->think = nullptr;
        SetNextThink_140B5CEC0(self, -1.0f, nullptr);
    }
    RemoveIfOnce(self);
}
