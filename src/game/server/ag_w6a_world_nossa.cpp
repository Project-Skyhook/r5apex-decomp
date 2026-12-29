// @decomp-flags /fp:precise /d2SSAOptimizer-
// Server entity position updates, spotlight think, vehicle launch, and prop damage.

#include "tier0/platform.h"
#include <intrin.h>

namespace AgW6AWorldNoSSA
{
struct Vector
{
    float x;
    float y;
    float z;
};

struct CEntInfo48
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    u8 pad0c[0x24];
};
static_assert(sizeof(CEntInfo48) == 0x30, "CEntInfo48 stride");

struct DamageInfo16
{
    float scale;        // +0x00
    float x;            // +0x04
    float y;            // +0x08
    float z;            // +0x0c
};

extern "C"
{
    extern CEntInfo48 g_EntList_14241F1A8[];

    void SpotlightUpdate_140DEBD10(u8* self);
    void Warning_1408DDB70(const char* fmt, ...);
    void VehicleLaunch_140C44810(u8* self);
    void NotifyVecChanged_140B5DFD0(u8* self, s32 mode);
    void ApplyVec_140D02180(u8* self, const Vector* v);
    void VecClampA_140D043B0(u8* self, Vector* v);
    void VecClampB_140D04470(Vector* v);
    void SetVecB_140D02300(u8* self, const Vector* v);
    s32 PhysicsPropDamageBase_140DF23A0(u8* self, DamageInfo16* info);
    void PhysicsPropBreak_140DFF080(u8* self);
}

static __forceinline u8* ResolveHandle(u32 handle)
{
    if (handle != 0xffffffffu)
    {
        const CEntInfo48* info = &g_EntList_14241F1A8[static_cast<u16>(handle)];
        if (info->m_SerialNumber == static_cast<s32>(handle >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}

// @decomp va=0x140dec070 symbol=CPointSpotlight_Think_140DEC070 status=cleaned name=CPointSpotlight::vfunc_29 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CPointSpotlight_Think_140DEC070(u8* self)
{
    if (ResolveHandle(*reinterpret_cast<u32*>(self + 0x310)))
    {
        self[0xb11] = 0;
        return;
    }
    if (self[0xb11])
    {
        if (self[0xb10])
            SpotlightUpdate_140DEBD10(self);
        *reinterpret_cast<u64*>(self + 0x38) = 0;
    }
}

// @decomp va=0x140e3ea70 symbol=Vehicle_ForceLaunch_140E3EA70 status=cleaned name=sub_140e3ea70 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Vehicle_ForceLaunch_140E3EA70(u8* self)
{
    if (!ResolveHandle(*reinterpret_cast<u32*>(self + 0x11f0)))
    {
        Warning_1408DDB70("Cannot force launch a vehicle with no driver!");
        return;
    }
    if (*reinterpret_cast<float*>(self + 0x1218) == 0.0f)
    {
        VehicleLaunch_140C44810(self);
        return;
    }
    Warning_1408DDB70("Cannot force launch a vehicle that is already launched!");
}

// @decomp va=0x140d02110 symbol=Entity_SetPosIfChanged_140D02110 status=cleaned name=sub_140d02110 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetPosIfChanged_140D02110(u8* self, const Vector* pos)
{
    Vector copy = *pos;
    if (copy.x != *reinterpret_cast<float*>(self + 0x554) ||
        copy.y != *reinterpret_cast<float*>(self + 0x558) ||
        copy.z != *reinterpret_cast<float*>(self + 0x55c))
    {
        NotifyVecChanged_140B5DFD0(self, 1);
        ApplyVec_140D02180(self, pos);
    }
}

// @decomp va=0x140d0a0d0 symbol=Entity_ClampAndUpdateVecs_140D0A0D0 status=cleaned name=sub_140d0a0d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_ClampAndUpdateVecs_140D0A0D0(u8* self)
{
    Vector a = *reinterpret_cast<Vector*>(self + 0x554);
    Vector b = *reinterpret_cast<Vector*>(self + 0x560);
    VecClampA_140D043B0(self, &a);
    VecClampB_140D04470(&b);
    if (a.x == *reinterpret_cast<float*>(self + 0x554) &&
        a.y == *reinterpret_cast<float*>(self + 0x558) &&
        a.z == *reinterpret_cast<float*>(self + 0x55c))
    {
    }
    else
    {
        NotifyVecChanged_140B5DFD0(self, 1);
        ApplyVec_140D02180(self, &a);
    }
    SetVecB_140D02300(self, &b);
}

// @decomp va=0x140e00260 symbol=CPhysicsProp_OnTakeDamage_140E00260 status=cleaned name=CPhysicsProp::vfunc_63 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 CPhysicsProp_OnTakeDamage_140E00260(u8* self, DamageInfo16* info)
{
    s32 ret = PhysicsPropDamageBase_140DF23A0(self, info);
    float s = info->scale;
    float fx = s * info->x;
    float fy = s * info->y;
    float fz = s * info->z;
    float thresh = *reinterpret_cast<float*>(self + 0x140c);
    if (thresh != 0.0f && (fy * fy + fx * fx + fz * fz) >= thresh * thresh)
    {
        PhysicsPropBreak_140DFF080(self);
        *reinterpret_cast<float*>(self + 0x140c) = 0.0f;
    }
    s32 minHealth = *reinterpret_cast<s32*>(self + 0x1408);
    if (minHealth > 0 && *reinterpret_cast<s32*>(self + 0x48c) < minHealth)
    {
        *reinterpret_cast<s32*>(self + 0x1408) = 0;
        if (*reinterpret_cast<u8**>(self + 0x3b8))
        {
            PhysicsPropBreak_140DFF080(self);
            (*reinterpret_cast<void (**)(u8*, DamageInfo16*)>(*reinterpret_cast<u8**>(self) + 0x588))(self, info);
        }
    }
    return ret;
}

} // namespace AgW6AWorldNoSSA
