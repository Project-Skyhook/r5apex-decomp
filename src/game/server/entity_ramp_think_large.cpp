// Server entity ramp interpolation think helper.
// @decomp-flags /fp:precise
#include <intrin.h>

namespace
{
struct ChangeList
{
    char pad[64];
    short flags[1];
};
struct Globals
{
    char pad[16];
    float time;
    char pad14[0x78 - 0x14];
    ChangeList* changes;
};
struct Entity
{
    char pad[0x38];
    void* think;
    char pad40[24];
    short index;
    char pad5a[0xb10 - 0x5a];
    float target, speed, value;
};
}
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void SetNextThink_140B5CEC0(Entity*, float, const char*);

extern "C" void ServerDefaultThink_140CC8F20(void* self);

// @decomp va=0x140e3e6e0 symbol=CPlayerVehicle_StartThink status=cleaned name=CPlayerVehicle::vfunc_293 subsys=server_and_world
extern "C" __declspec(noinline) void CPlayerVehicle_StartThink(Entity* self)
{
    self->think = reinterpret_cast<void*>(&ServerDefaultThink_140CC8F20);
    SetNextThink_140B5CEC0(self, g_Globals_14D4EC368->time, nullptr);
}

// @decomp va=0x140de99d0 symbol=RampThink_140DE99D0 status=cleaned name=RampThink subsys=server_and_world
extern "C" void RampThink_140DE99D0(Entity* self)
{
    SetNextThink_140B5CEC0(self, (float)(g_Globals_14D4EC368->time + 0.05), nullptr);
    float next = (float)(self->speed * 0.05 + self->value);
    if (self->speed < 0)
    {
        if (!(next <= self->target))
            goto update;
    }
    else if (!(next >= self->target))
        goto update;

    self->think = nullptr;
    next = self->target;

update:
    if (self->value != next)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_Globals_14D4EC368->changes->flags[self->index], 0x200);
        self->value = next;
    }
}
