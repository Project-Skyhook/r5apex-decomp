#include "tier0/platform.h"

extern "C" void RecomputeTransform_140d00790(u8* self);
extern "C" void RecomputeVelocity_140d00f10(u8* self);

// @decomp va=0x140b38600 symbol=Entity_AbsOrigin status=cleaned name=sub_140b38600 subsys=particles
extern "C" DECOMP_NOINLINE float* Entity_AbsOrigin(u8* self)
{
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        RecomputeTransform_140d00790(self);
    return reinterpret_cast<float*>(self + 0x450);
}

// @decomp va=0x140b38640 symbol=Entity_AbsAngles status=cleaned name=sub_140b38640 subsys=particles
extern "C" DECOMP_NOINLINE float* Entity_AbsAngles(u8* self)
{
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        RecomputeTransform_140d00790(self);
    return reinterpret_cast<float*>(self + 0x45c);
}

// @decomp va=0x140b38820 symbol=Entity_AbsVelocity status=cleaned name=sub_140b38820 subsys=particles
extern "C" DECOMP_NOINLINE float* Entity_AbsVelocity(u8* self)
{
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 12) & 1)
        RecomputeVelocity_140d00f10(self);
    return reinterpret_cast<float*>(self + 0x3dc);
}

// @decomp va=0x140b68dd0 symbol=Entity_BeginTracking status=cleaned name=sub_140b68dd0 subsys=particles
extern "C" DECOMP_NOINLINE void Entity_BeginTracking(u8* self)
{
    self[0x2401] = 1;
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        RecomputeTransform_140d00790(self);
    float* origin = reinterpret_cast<float*>(self + 0x450);
    float* saved = reinterpret_cast<float*>(self + 0x24d0);
    saved[0] = origin[0];
    saved[1] = origin[1];
    saved[2] = origin[2];
}

// @decomp va=0x140b68e20 symbol=Entity_EndTracking status=cleaned name=sub_140b68e20 subsys=particles
extern "C" DECOMP_NOINLINE void Entity_EndTracking(u8* self)
{
    self[0x2401] = 0;
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        RecomputeTransform_140d00790(self);
    float* origin = reinterpret_cast<float*>(self + 0x450);
    float* saved = reinterpret_cast<float*>(self + 0x24d0);
    saved[0] = origin[0];
    saved[1] = origin[1];
    saved[2] = origin[2];
}
