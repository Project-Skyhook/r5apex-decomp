#include "tier0/pointer_bits.h"
#include "mathlib/vector.h"

// @decomp-flags /fp:precise

namespace
{
struct Entity
{
    byte reserved[0xd0];
    const char* target;
    byte gap[0x230 - 0xd8];
    u32 flags;
    byte gap2[0x450 - 0x234];
    Vector origin;
};
struct Globals { byte reserved[0x10]; float time; };
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Entity* FindTarget_140D37240(Entity*, void*, const char*, void*, void*, void*);
extern "C" void CalcOrigin_140D00790(Entity*);
extern "C" void VectorAngles_42c5d0(const float*, float*);
extern "C" void SetAbsAngles_140D018F0(Entity*, const Vector&);
extern "C" void EntSetNextThink_140B5CEC0(Entity*, float, const char*);
}

// @decomp va=0x140d33fd0 size=251 symbol=LightThink_140D33FD0 status=cleaned name=DynamicLightThink subsys=server_and_world
extern "C" DECOMP_NOINLINE void LightThink_140D33FD0(Entity* self)
{
    const char* name = self->target;
    if (!name)
        return;
    Entity* target = FindTarget_140D37240(self, nullptr, name, nullptr, nullptr, nullptr);
    if (target)
    {
        if (static_cast<u8>(self->flags >> 11) & 1)
            CalcOrigin_140D00790(self);
        if (static_cast<u8>(target->flags >> 11) & 1)
            CalcOrigin_140D00790(target);
        struct Orientation { byte reserved[16]; Vector delta; float pad; Vector angles; } view;
        view.delta.x = target->origin.x - self->origin.x;
        view.delta.y = target->origin.y - self->origin.y;
        view.delta.z = target->origin.z - self->origin.z;
        VectorAngles_42c5d0(&view.delta.x, &view.angles.x);
        SetAbsAngles_140D018F0(PointerOps::ThroughCarry(self), view.angles);
    }
    EntSetNextThink_140B5CEC0(self, static_cast<float>(static_cast<double>(gpGlobals_14D4EC368->time) + 0.1), nullptr);
}
