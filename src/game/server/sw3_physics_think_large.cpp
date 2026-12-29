// Server physics think tick.
// @decomp-flags /fp:precise
#include <intrin.h>
namespace PhysicsThink
{
struct Edicts { char pad[0x40]; short flags[16384]; };
struct Globals
{
    char pad[0x10];
    float time;
    char gap[0x30 - 0x14];
    float frameTime;
    char gap2[0x40 - 0x34];
    int tick;
    float interval;
    char gap3[0x78 - 0x48];
    Edicts* edicts;
};
extern Globals* gpGlobals_14D4EC368;
struct Entity
{
    struct Methods { void* pad[0x5b0/8]; void (*Simulate)(Entity*, float); };
    Methods* methods;
    char pad[0x50];
    short index;
    char pad1[0x84 - 0x5a];
    float time;
    int reserved, lastTick;
    char pad2[0xc4 - 0x90];
    int nextTick;
    char pad3[0x230 - 0xc8];
    unsigned flags;

    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
extern void Prepare_140BCEA50(Entity*, int);
extern void Calculate_140D00790(Entity*);
extern void Advance_140D817D0(Entity*, float);
extern void Move_140D82010(Entity*, float);
extern void Finish_140CF8A70(Entity*, float);
}
using namespace PhysicsThink;

// @decomp va=0x140d819e0 symbol=PhysicsThinkTick status=cleaned name=PhysicsThinkTick subsys=server_and_world
extern "C" void PhysicsThinkTick(Entity* self)
{
    self->Changed();
    self->Changed();
    self->Changed();
    self->Changed();
    self->Changed();
    self->time = gpGlobals_14D4EC368->time;
    Prepare_140BCEA50(self, 2);
    int tick = self->nextTick == -1 ? -1 : self->nextTick;
    float next = float(tick) * gpGlobals_14D4EC368->interval;
    if (next <= 0.0f || next - gpGlobals_14D4EC368->time > 0.5f)
    {
        Move_140D82010(self, gpGlobals_14D4EC368->frameTime);
        Globals* globals = gpGlobals_14D4EC368;
        float now = globals->time;
        self->lastTick = now == -1.0f ? -1 : int(now / globals->interval + 0.5f);
        self->methods->Simulate(self, globals->frameTime);
        Finish_140CF8A70(self, gpGlobals_14D4EC368->frameTime);
    }
    else
    {
        if (static_cast<unsigned char>(self->flags >> 11) & 1)
            Calculate_140D00790(self);
        if (tick <= gpGlobals_14D4EC368->tick)
        {
            float now = gpGlobals_14D4EC368->time;
            float delay = (now > next ? now : next) - self->lastTick * gpGlobals_14D4EC368->interval;
            Advance_140D817D0(self, delay);
            Finish_140CF8A70(self, delay);
        }
    }
}
