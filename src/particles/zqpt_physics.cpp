// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

struct VecZQ { float x, y, z; };

extern "C" void RecomputeTransform_140d00790(u8* self);
extern "C" void RecomputeVelocity_140d00f10(u8* self);
extern "C" void AdjustVelocity_140bf7bf0(u8*, VecZQ*, bool);
extern "C" void SetVelocity_140d01d90(u8*, VecZQ*);
extern "C" float DistanceSquared_140b73a80(u8*, const VecZQ*);
struct ITriggerCheckStub;
extern "C" ITriggerCheckStub* CreatePhysics_140f64230(u8*, const VecZQ*, const VecZQ*);
extern "C" void CBaseEntity_SetTriggerCallback(u8*, ITriggerCheckStub*);
extern "C" void EntBf0_Forward(u8*, void*, void*, void*, float);
extern VecZQ g_ZeroVector_167215060;
extern u8* g_pNetGlobals_14d4ec368;

static __forceinline VecZQ* TransformVector(u8* self, int offset)
{
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 11) & 1)
        RecomputeTransform_140d00790(self);
    return reinterpret_cast<VecZQ*>(self + offset);
}

static __forceinline VecZQ* VelocityVector(u8* self)
{
    if (static_cast<u8>(*reinterpret_cast<u32*>(self + 0x230) >> 12) & 1)
        RecomputeVelocity_140d00f10(self);
    return reinterpret_cast<VecZQ*>(self + 0x3dc);
}

static __forceinline void CopyVector(VecZQ* dst, const VecZQ* src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

// @decomp va=0x140b59b30 symbol=CopyAbsAngles status=cleaned name=sub_140b59b30 subsys=particles
extern "C" DECOMP_NOINLINE VecZQ* CopyAbsAngles(u8* self, VecZQ* out)
{
    VecZQ temp = *TransformVector(self, 0x45c);
    *out = temp;
    return out;
}

// @decomp va=0x140b72cd0 symbol=OwnerAbsOrigin status=cleaned name=sub_140b72cd0 subsys=particles
extern "C" DECOMP_NOINLINE VecZQ* OwnerAbsOrigin(u8* self)
{
    return TransformVector(*reinterpret_cast<u8**>(self + 8), 0x450);
}

// @decomp va=0x140bf7f30 symbol=UpdateAbsVelocity status=cleaned name=sub_140bf7f30 subsys=particles
extern "C" DECOMP_NOINLINE void UpdateAbsVelocity(u8* self)
{
    VecZQ velocity = *VelocityVector(self);
    AdjustVelocity_140bf7bf0(self, &velocity, true);
    SetVelocity_140d01d90(self, &velocity);
}

// @decomp va=0x140f7fe10 symbol=CopyOwnerVelocity status=cleaned name=sub_140f7fe10 subsys=particles
extern "C" DECOMP_NOINLINE void CopyOwnerVelocity(u8* self, VecZQ* out)
{
    CopyVector(out, VelocityVector(*reinterpret_cast<u8**>(self + 0x1c0)));
}

// @decomp va=0x140b68cc0 symbol=ReadPhysicsVelocity status=cleaned name=sub_140b68cc0 subsys=particles
extern "C" DECOMP_NOINLINE void ReadPhysicsVelocity(u8* self, VecZQ* linear, VecZQ* angular)
{
    void* physics = *reinterpret_cast<void**>(self + 0x3b8);
    if (physics)
    {
        typedef void (*ReadFn)(void*, VecZQ*, VecZQ*);
        return (*reinterpret_cast<ReadFn**>(physics))[0x148 / 8](physics, linear, angular);
    }
    if (linear)
        CopyVector(linear, VelocityVector(self));
    if (angular)
        angular->z = angular->y = angular->x = 0.0f;
}

// @decomp va=0x140be4d00 symbol=WithinEntityRange status=cleaned name=sub_140be4d00 subsys=particles
extern "C" DECOMP_NOINLINE bool WithinEntityRange(u8* self, u8* other, float distance, const VecZQ* point)
{
    float limit = distance * distance;
    if (DistanceSquared_140b73a80(other + 0x328, point) > limit &&
        DistanceSquared_140b73a80(other + 0x328, TransformVector(self, 0x450)) > limit)
        return false;
    return true;
}

// @decomp va=0x140b5db50 symbol=CreateEntityPhysics status=cleaned name=sub_140b5db50 subsys=particles
extern "C" DECOMP_NOINLINE void* CreateEntityPhysics(u8* self)
{
    if (*reinterpret_cast<short*>(self + 0x58) != -1 && !(self[0x230] & 1))
    {
        typedef void (*InitFn)(u8*);
        (*reinterpret_cast<InitFn**>(self))[0x570 / 8](self);
        ITriggerCheckStub* physics = CreatePhysics_140f64230(self, TransformVector(self, 0x450), TransformVector(self, 0x45c));
        if (physics)
            CBaseEntity_SetTriggerCallback(self, physics);
    }
    return *reinterpret_cast<void**>(self + 0x3b8);
}

// @decomp va=0x140bf09d0 symbol=ForwardEntityMotion status=cleaned name=sub_140bf09d0 subsys=particles
extern "C" DECOMP_NOINLINE void ForwardEntityMotion(u8* self)
{
    EntBf0_Forward(self, TransformVector(self, 0x450), VelocityVector(self), &g_ZeroVector_167215060,
                   *reinterpret_cast<float*>(g_pNetGlobals_14d4ec368 + 0x30));
}

// @decomp va=0x140b4a6f0 symbol=ResetEntityHeight status=cleaned name=sub_140b4a6f0 subsys=particles
extern "C" DECOMP_NOINLINE void ResetEntityHeight(u8* self)
{
    u32 flags = *reinterpret_cast<u32*>(self + 0x230);
    float* delta = reinterpret_cast<float*>(self + 0xcd0);
    delta[2] = delta[1] = delta[0] = 0.0f;
    if (static_cast<u8>(flags >> 11) & 1)
        RecomputeTransform_140d00790(self);
    delta[3] = *reinterpret_cast<float*>(self + 0x458);
    if (*reinterpret_cast<volatile float*>(self + 0xce0) != 0.0f)
    {
        short index = *reinterpret_cast<short*>(self + 0x58);
        if (index != -1)
        {
            u8* table = *reinterpret_cast<u8**>(g_pNetGlobals_14d4ec368 + 0x78);
            _InterlockedOr16(reinterpret_cast<short*>(table + 0x40) + index, 0x200);
        }
        delta[4] = 0.0f;
    }
}
