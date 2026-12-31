#include "tier0/memalloc.h"

namespace
{
struct PhysicsAllocation
{
    void* vtbl;
    u64 f08;
    s32 f10;
    s32 pad14;
    u64 f18;
    u64 f20;
    u64 f28;
    u64 f30;
    u64 f38;
};

static_assert(sizeof(PhysicsAllocation) == 0x40, "Physics allocation size");
extern "C" u8 g_VTable_1413CF108;
}

// @decomp va=0x1405b46e0 size=100 status=cleaned subsys=physics symbol=AllocatePhysicsObject_1405B46E0
extern "C" DECOMP_NOINLINE PhysicsAllocation* AllocatePhysicsObject_1405B46E0()
{
    PhysicsAllocation* p = static_cast<PhysicsAllocation*>(MemAlloc_Get()->AllocImpl(sizeof(PhysicsAllocation)));
    if (p)
    {
        auto* const firstField = &p->f08;
        *firstField = 0;

        p->vtbl = &g_VTable_1413CF108;
        p->f10 = -1;
        p->f20 = 0;
        p->f28 = 0;
        p->f30 = 0;
        p->f38 = 0;
    }
    else
    {
        p = nullptr;
    }
    return p;
}
