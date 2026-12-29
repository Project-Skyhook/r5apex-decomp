// CPhysicsSurfaceProps surface name lookup and index query helpers
#include <intrin.h>
// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct PhysicsData
{
    float friction;
    float elasticity;
    float density;
    float thickness;
    float dampening;
};
struct Surface
{
    u8 reserved[16];
    u16 name;
    u16 flags;
    PhysicsData physics;
    u8 other[80];
};
struct Properties
{
    void* methods;
    u8 names[0x68];
    Surface* entries;
    u8 reserved[16];
    int count;
    u8 gap[0x140];
    int shadow;
};

static FORCEINLINE Surface* Lookup(Properties* self, int index)
{
    if (index > 127)
    {
        if (index != 0xf000)
            index = 0;
        else
            index = self->shadow;
    }
    if (index < 0 || index > self->count - 1)
        return nullptr;
    return self->entries + index;
}
}

extern "C" const char Shadow_1413A9658[];

// @decomp va=0x14058ffd0 symbol=PhysicsSurface_SpecialName status=cleaned name=CPhysicsSurfaceProps::vfunc_15 subsys=physics
extern "C" DECOMP_NOINLINE const char* PhysicsSurface_SpecialName(Properties* self, int index)
{
    if (index != 0xf000)
        return nullptr;
    return Shadow_1413A9658;
}

// @decomp va=0x14058fff0 symbol=PhysicsSurface_Find status=cleaned name=CPhysicsSurfaceProps::vfunc_11 subsys=physics
extern "C" DECOMP_NOINLINE Surface* PhysicsSurface_Find(Properties* self, int index)
{
    return Lookup(self, index);
}

// @decomp va=0x140590030 symbol=PhysicsSurface_Index status=cleaned name=CPhysicsSurfaceProps::vfunc_12 subsys=physics
extern "C" DECOMP_NOINLINE int PhysicsSurface_Index(Properties* self, Surface* surface)
{
    int index = int(surface - self->entries);
    return index >= 0 && index < self->count ? index : -1;
}

// @decomp va=0x14058fe10 symbol=PhysicsSurface_GetParameters status=cleaned name=CPhysicsSurfaceProps::vfunc_4 subsys=physics
extern "C" DECOMP_NOINLINE void PhysicsSurface_GetParameters(Properties* self, int index, float* density, float* thickness, float* friction, float* elasticity)
{
    u64 address = reinterpret_cast<u64>(Lookup(self, index));
    if (!address)
        _addcarry_u64(0, reinterpret_cast<u64>(Lookup(self, 0)), 0, &address);
    auto* surface = reinterpret_cast<Surface*>(address);
    if (!surface)
        return;
    if (friction)
        *friction = surface->physics.friction;
    if (elasticity)
        *elasticity = surface->physics.elasticity;
    if (density)
        *density = surface->physics.density;
    if (thickness)
        *thickness = surface->physics.thickness;
}
