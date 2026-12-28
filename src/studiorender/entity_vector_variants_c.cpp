// @decomp-flags /fp:precise
#include "tier0/platform.h"

struct EntityVector
{
    f32 x, y, z;
};

struct EntityMotion
{
    EntityVector GetVectorSum();
};

struct AIActorMotion
{
    EntityVector GetVector();
};

// @decomp va=0x1407d4b30 symbol=?GetVectorSum@EntityMotion@@QEAA?AUEntityVector@@XZ status=matched name=shared_vfunc_7d4b30 subsys=animation
DECOMP_NOINLINE EntityVector EntityMotion::GetVectorSum()
{
    auto* self = reinterpret_cast<u8*>(this);
    volatile auto* base = reinterpret_cast<EntityVector*>(self + 0xb8);
    auto* offset = reinterpret_cast<EntityVector*>(self + 0x3bc);
    EntityVector sum;
    sum.x = base->x + offset->x;
    sum.y = base->y + offset->y;
    sum.z = base->z + offset->z;
    return sum;
}

extern "C" void AI_UpdateVector_140E830F0(u8*);

// @decomp va=0x140e840e0 symbol=?GetVector@AIActorMotion@@QEAA?AUEntityVector@@XZ status=matched name=shared_vfunc_e840e0 subsys=ai_and_nav
DECOMP_NOINLINE EntityVector AIActorMotion::GetVector()
{
    auto* self = reinterpret_cast<u8*>(this);
    AI_UpdateVector_140E830F0(self);
    return *reinterpret_cast<EntityVector*>(self + 0x6674);
}
