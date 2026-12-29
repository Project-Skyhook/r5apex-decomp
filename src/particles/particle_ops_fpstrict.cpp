// @decomp-flags /fp:strict
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from particle_ops_fpstrict.cpp ---
namespace ag_u0 {
// Particle entity origin shift helper.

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
} // namespace ag_u0

// --- Merged from particle_ops_fpstrict_2.cpp ---
namespace ag_u1 {
// Source Engine particles: entity origin offset helper.

namespace AgW4nPartB5E7C0
{
struct Vector
{
    f32 x, y, z;
};

struct EntB5E
{
    void** vtbl;
    u8 pad08[0x308 - 0x08];
    u8 moveType308;     // +0x308
    u8 pad309[0x3E8 - 0x309];
    Vector origin3E8;   // +0x3E8
};

extern "C"
{
    extern Vector g_VecOrigin_167215060;
    void SetAbsOrigin_140D026B0(EntB5E* self, const Vector* pos);
}
} // namespace AgW4nPartB5E7C0

using namespace AgW4nPartB5E7C0;

// @decomp va=0x140b5e7c0 size=251 status=cleaned symbol=Ent_OffsetOrigin_140B5E7C0 name=sub_140b5e7c0 subsys=particles
extern "C" DECOMP_NOINLINE void Ent_OffsetOrigin_140B5E7C0(EntB5E* self, const Vector* delta)
{
    if (g_VecOrigin_167215060.x == delta->x &&
        g_VecOrigin_167215060.y == delta->y &&
        g_VecOrigin_167215060.z == delta->z)
        return;

    if (self->moveType308 == 7)
    {
        EntB5E* children[1024];
        s32 count = reinterpret_cast<s32 (*)(EntB5E*, EntB5E**, s32)>(
            self->vtbl[0x5B8 / 8])(self, children, 1024);
        for (s32 i = 0; i < count; ++i)
        {
            EntB5E* c = children[i];
            reinterpret_cast<void (*)(EntB5E*, s32, const Vector*)>(
                c->vtbl[0x150 / 8])(c, 0, delta);
        }
        return;
    }

    Vector newPos;
    f32 dy = delta->y;
    f32 oy = self->origin3E8.y;
    newPos.x = dy + self->origin3E8.x;
    newPos.y = oy + delta->z;
    newPos.z = delta->x + self->origin3E8.z;
    SetAbsOrigin_140D026B0(self, &newPos);
}
} // namespace ag_u1
