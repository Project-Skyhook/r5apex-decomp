// @decomp-flags /fp:precise
#include "mathlib/vector.h"

namespace
{
struct Grenade
{
    u8 pad00[0x128];
    QAngle networkAngles;     // +0x128
    u8 pad134[0x30];
    QAngle angles;           // +0x164
    u8 pad170[0x15d4];
    f32 curTime;             // +0x1744
    f32 prevTime;            // +0x1748
    u8 pad174c[0xda4];
    f32 savedPrev;           // +0x24f0
    f32 savedCur;            // +0x24f4
};

extern "C" void Ent_InvalidatePhysics_1407D7E40(void* self, s32 flags);
}

// @decomp va=0x1407e0840 symbol=C_BaseGrenade_vfunc_267 status=cleaned name=C_BaseGrenade::vfunc_267 subsys=animation
extern "C" DECOMP_NOINLINE void C_BaseGrenade_vfunc_267(Grenade* self)
{
    f32 prev;
    if (self->prevTime > 0.0f)
        self->savedPrev = prev = self->prevTime;
    else
        prev = self->savedPrev;

    f32 cur = self->curTime;
    if (cur > 0.0f)
        self->savedCur = cur;
    else
        cur = self->savedCur;

    if (prev != cur)
    {
        QAngle targetAngles = self->angles;
        targetAngles.x = targetAngles.z = 0.0f;
        if (targetAngles.x != self->angles.x || targetAngles.y != self->angles.y || targetAngles.z != self->angles.z)
        {
            Ent_InvalidatePhysics_1407D7E40(self, 2);
            self->angles.y = targetAngles.y;
            self->angles.x = targetAngles.x;
            self->angles.z = targetAngles.z;
        }
        QAngle network = self->networkAngles;
        network.x = network.z = 0.0f;
        if (network.x != self->networkAngles.x || network.y != self->networkAngles.y || network.z != self->networkAngles.z)
        {
            self->networkAngles.y = network.y;
            self->networkAngles.x = network.x;
            self->networkAngles.z = network.z;
        }
    }
}
