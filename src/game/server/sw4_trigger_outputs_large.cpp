// Server fire start touch all, fire end touch all, fire trigger output, and related helpers.
#include "tier0/platform.h"

namespace TriggerSignals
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
using namespace TriggerSignals;


struct TriggerSignals::Entity
{
    char pad[0xb90];
    bool disabled;
    char reserved[7];
    Output startTouch;
    Output startTouchAll;
    Output endTouch;
    Output endTouchAll;
    Output touching;
    Output notTouching;
    char data[0x18];
    int touchCount;
};

// @decomp va=0x140e27550 symbol=FireStartTouchAll_140E27550 status=cleaned name=FireStartTouchAll subsys=server_and_world
extern "C" DECOMP_NOINLINE void FireStartTouchAll_140E27550(Entity* self, Entity* other)
{
    Variant value;
    Fire_140D0D140(&self->startTouchAll, value, other, self, 0.0f);
}

// @decomp va=0x140e275b0 symbol=FireEndTouchAll_140E275B0 status=cleaned name=FireEndTouchAll subsys=server_and_world
extern "C" DECOMP_NOINLINE void FireEndTouchAll_140E275B0(Entity* self, Entity* other)
{
    Variant value;
    Fire_140D0D140(&self->endTouchAll, value, other, self, 0.0f);
}

// @decomp va=0x140e29860 symbol=FireTriggerOutput_140E29860 status=cleaned name=FireTriggerOutput subsys=server_and_world
extern "C" DECOMP_NOINLINE void FireTriggerOutput_140E29860(Entity* self, Input* input)
{
    Variant value;
    auto output = reinterpret_cast<Output*>(reinterpret_cast<char*>(self) + 0xce0);
    Fire_140D0D140(output, value, input->activator, self, 0.0f);
}

// @decomp va=0x140e26d50 symbol=TestTriggerTouch_140E26D50 status=cleaned name=TestTriggerTouch subsys=server_and_world
extern "C" DECOMP_NOINLINE void TestTriggerTouch_140E26D50(Entity* self)
{
    if (self->disabled)
        return;
    if (self->touchCount)
    {
        Variant value;
        Fire_140D0D140(&self->touching, value, self, self, 0.0f);
    }
    else
    {
        Variant value;
        Fire_140D0D140(&self->notTouching, value, self, self, 0.0f);
    }
}
