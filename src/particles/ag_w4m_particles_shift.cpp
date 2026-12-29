// @decomp-flags /fp:strict
// @decomp-remove-flag /fp:fast
// Particle entity origin shift helper.
#include "tier0/platform.h"

namespace AgW4mShiftOrigin
{
struct BoundsVec
{
    f32 x;
    f32 y;
    f32 z;
};

struct ShiftEntity
{
    struct Vtbl
    {
        void* pad0[42];
        void (*ShiftOrigin)(ShiftEntity*, const BoundsVec* delta, s32 mode);
        void* pad1[140];
        s32 (*GetChildren)(ShiftEntity*, ShiftEntity** out, s32 maxCount);
    }* vtbl;
    u8 pad08[0x228];
    u32 flags230;
    u8 pad234[0xd4];
    u8 moveType;
    u8 pad309[0xd3];
    BoundsVec origin3dc;
};

extern "C" BoundsVec g_vec3Origin_167215060;
extern "C" void Ent_PreShiftOrigin_140D00F10(ShiftEntity* self);
extern "C" void Ent_SetAbsOrigin_140D01D90(ShiftEntity* self, const BoundsVec* pos);
} // namespace AgW4mShiftOrigin

using namespace AgW4mShiftOrigin;

// @decomp va=0x140b5e6a0 symbol=ParticleEnt_ShiftOrigin_140B5E6A0 status=cleaned name=sub_140b5e6a0 subsys=particles
extern "C" DECOMP_NOINLINE void ParticleEnt_ShiftOrigin_140B5E6A0(ShiftEntity* self, const BoundsVec* delta)
{
    ShiftEntity* children[1024];
    if (g_vec3Origin_167215060.x == delta->x
        && g_vec3Origin_167215060.y == delta->y
        && g_vec3Origin_167215060.z == delta->z)
        return;

    if (self->moveType == 7)
    {
        s32 count = self->vtbl->GetChildren(self, children, 1024);
        for (s32 i = 0; i < count; ++i)
            children[i]->vtbl->ShiftOrigin(children[i], delta, 0);
        return;
    }

    if (static_cast<u8>(self->flags230 >> 12) & 1u)
        Ent_PreShiftOrigin_140D00F10(self);
    BoundsVec next;
    f32 dx = delta->x;
    next.x = dx + self->origin3dc.x;
    next.y = self->origin3dc.y + delta->y;
    next.z = self->origin3dc.z + delta->z;
    Ent_SetAbsOrigin_140D01D90(self, &next);
}
