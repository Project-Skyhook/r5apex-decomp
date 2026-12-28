#include "tier0/platform.h"
#include <intrin.h>

// Secondary interfaces forward the deleting destructor to the owning object.
template<class T>
static FORCEINLINE T* AdjustThis(void* self, u64 offset)
{
    u64 base;
    _subborrow_u64(0, reinterpret_cast<u64>(self), offset, &base);
    return reinterpret_cast<T*>(base);
}

extern "C" void* ScalarDeletingDtor_14096b640(void* self, u32 flags); // 0x14096b640

// @decomp va=0x1409c6a0c symbol=C_Titan_Cockpit_AdjustDtor_1409c6a0c status=matched name=C_Titan_Cockpit::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Titan_Cockpit_AdjustDtor_1409c6a0c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14096b640(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1409c6a18 symbol=C_Titan_Cockpit_AdjustDtor_1409c6a18 status=matched name=C_Titan_Cockpit::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Titan_Cockpit_AdjustDtor_1409c6a18(void* self, u32 flags)
{
    return ScalarDeletingDtor_14096b640(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1409c6a30 symbol=C_Titan_Cockpit_AdjustDtor_1409c6a30 status=matched name=C_Titan_Cockpit::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Titan_Cockpit_AdjustDtor_1409c6a30(void* self, u32 flags)
{
    return ScalarDeletingDtor_14096b640(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1409c6a00 symbol=C_Titan_Cockpit_AdjustDtor_1409c6a00 status=matched name=C_Titan_Cockpit::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Titan_Cockpit_AdjustDtor_1409c6a00(void* self, u32 flags)
{
    return ScalarDeletingDtor_14096b640(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14097a010(void* self, u32 flags); // 0x14097a010

// @decomp va=0x1409c6a24 symbol=CHudScriptElements_AdjustDtor_1409c6a24 status=matched name=CHudScriptElements::vfunc_37 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* CHudScriptElements_AdjustDtor_1409c6a24(void* self, u32 flags)
{
    return ScalarDeletingDtor_14097a010(AdjustThis<void>(self, 0x50), flags);
}

extern "C" void* ScalarDeletingDtor_1409c8210(void* self, u32 flags); // 0x1409c8210

// @decomp va=0x140a23504 symbol=C_PredictedFirstPersonProxy_AdjustDtor_140a23504 status=matched name=C_PredictedFirstPersonProxy::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_PredictedFirstPersonProxy_AdjustDtor_140a23504(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409c8210(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140a23384 symbol=C_PredictedFirstPersonProxy_AdjustDtor_140a23384 status=matched name=C_PredictedFirstPersonProxy::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_PredictedFirstPersonProxy_AdjustDtor_140a23384(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409c8210(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140a23408 symbol=C_PredictedFirstPersonProxy_AdjustDtor_140a23408 status=matched name=C_PredictedFirstPersonProxy::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_PredictedFirstPersonProxy_AdjustDtor_140a23408(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409c8210(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140a2348c symbol=C_PredictedFirstPersonProxy_AdjustDtor_140a2348c status=matched name=C_PredictedFirstPersonProxy::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_PredictedFirstPersonProxy_AdjustDtor_140a2348c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409c8210(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1409c8f70(void* self, u32 flags); // 0x1409c8f70

// @decomp va=0x140a23438 symbol=C_FirstPersonProxy_AdjustDtor_140a23438 status=matched name=C_FirstPersonProxy::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_FirstPersonProxy_AdjustDtor_140a23438(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409c8f70(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140a234c8 symbol=C_FirstPersonProxy_AdjustDtor_140a234c8 status=matched name=C_FirstPersonProxy::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_FirstPersonProxy_AdjustDtor_140a234c8(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409c8f70(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140a2354c symbol=C_FirstPersonProxy_AdjustDtor_140a2354c status=matched name=C_FirstPersonProxy::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_FirstPersonProxy_AdjustDtor_140a2354c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409c8f70(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140a233c0 symbol=C_FirstPersonProxy_AdjustDtor_140a233c0 status=matched name=C_FirstPersonProxy::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_FirstPersonProxy_AdjustDtor_140a233c0(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409c8f70(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1409ce970(void* self, u32 flags); // 0x1409ce970

// @decomp va=0x140a234bc symbol=C_WallrunCurve_AdjustDtor_140a234bc status=matched name=C_WallrunCurve::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_WallrunCurve_AdjustDtor_140a234bc(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409ce970(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140a23540 symbol=C_WallrunCurve_AdjustDtor_140a23540 status=matched name=C_WallrunCurve::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_WallrunCurve_AdjustDtor_140a23540(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409ce970(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140a233b4 symbol=C_WallrunCurve_AdjustDtor_140a233b4 status=matched name=C_WallrunCurve::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_WallrunCurve_AdjustDtor_140a233b4(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409ce970(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140a23444 symbol=C_WallrunCurve_AdjustDtor_140a23444 status=matched name=C_WallrunCurve::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_WallrunCurve_AdjustDtor_140a23444(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409ce970(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1409d70e0(void* self, u32 flags); // 0x1409d70e0

// @decomp va=0x140a2351c symbol=C_GrappleHook_AdjustDtor_140a2351c status=matched name=C_GrappleHook::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_GrappleHook_AdjustDtor_140a2351c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409d70e0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140a23390 symbol=C_GrappleHook_AdjustDtor_140a23390 status=matched name=C_GrappleHook::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_GrappleHook_AdjustDtor_140a23390(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409d70e0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140a23414 symbol=C_GrappleHook_AdjustDtor_140a23414 status=matched name=C_GrappleHook::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_GrappleHook_AdjustDtor_140a23414(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409d70e0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140a23498 symbol=C_GrappleHook_AdjustDtor_140a23498 status=matched name=C_GrappleHook::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_GrappleHook_AdjustDtor_140a23498(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409d70e0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1409e3dd0(void* self, u32 flags); // 0x1409e3dd0

// @decomp va=0x140a23450 symbol=C_Projectile_AdjustDtor_140a23450 status=matched name=C_Projectile::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Projectile_AdjustDtor_140a23450(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409e3dd0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140a234d4 symbol=C_Projectile_AdjustDtor_140a234d4 status=matched name=C_Projectile::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Projectile_AdjustDtor_140a234d4(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409e3dd0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140a23348 symbol=C_FakeProjectileTrail_AdjustDtor_140a23348 status=matched name=C_FakeProjectileTrail::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_FakeProjectileTrail_AdjustDtor_140a23348(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409e3dd0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140a233cc symbol=C_FakeProjectileTrail_AdjustDtor_140a233cc status=matched name=C_FakeProjectileTrail::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_FakeProjectileTrail_AdjustDtor_140a233cc(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409e3dd0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1409ee140(void* self, u32 flags); // 0x1409ee140

// @decomp va=0x140a2342c symbol=C_ScriptTraceVolume_AdjustDtor_140a2342c status=matched name=C_ScriptTraceVolume::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_ScriptTraceVolume_AdjustDtor_140a2342c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409ee140(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140a234b0 symbol=C_ScriptTraceVolume_AdjustDtor_140a234b0 status=matched name=C_ScriptTraceVolume::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_ScriptTraceVolume_AdjustDtor_140a234b0(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409ee140(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140a23534 symbol=C_ScriptTraceVolume_AdjustDtor_140a23534 status=matched name=C_ScriptTraceVolume::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_ScriptTraceVolume_AdjustDtor_140a23534(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409ee140(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140a233a8 symbol=C_ScriptTraceVolume_AdjustDtor_140a233a8 status=matched name=C_ScriptTraceVolume::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_ScriptTraceVolume_AdjustDtor_140a233a8(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409ee140(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1409f9930(void* self, u32 flags); // 0x1409f9930

// @decomp va=0x140a23528 symbol=C_Turret_AdjustDtor_140a23528 status=matched name=C_Turret::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Turret_AdjustDtor_140a23528(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409f9930(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140a2339c symbol=C_Turret_AdjustDtor_140a2339c status=matched name=C_Turret::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Turret_AdjustDtor_140a2339c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409f9930(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140a23420 symbol=C_Turret_AdjustDtor_140a23420 status=matched name=C_Turret::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Turret_AdjustDtor_140a23420(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409f9930(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140a234a4 symbol=C_Turret_AdjustDtor_140a234a4 status=matched name=C_Turret::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Turret_AdjustDtor_140a234a4(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409f9930(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1409fb860(void* self, u32 flags); // 0x1409fb860

// @decomp va=0x140a23378 symbol=C_VortexSphere_AdjustDtor_140a23378 status=matched name=C_VortexSphere::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_VortexSphere_AdjustDtor_140a23378(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409fb860(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140a233fc symbol=C_VortexSphere_AdjustDtor_140a233fc status=matched name=C_VortexSphere::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_VortexSphere_AdjustDtor_140a233fc(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409fb860(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140a23480 symbol=C_VortexSphere_AdjustDtor_140a23480 status=matched name=C_VortexSphere::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_VortexSphere_AdjustDtor_140a23480(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409fb860(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140a23510 symbol=C_VortexSphere_AdjustDtor_140a23510 status=matched name=C_VortexSphere::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_VortexSphere_AdjustDtor_140a23510(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409fb860(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1409fecf0(void* self, u32 flags); // 0x1409fecf0

// @decomp va=0x140a23354 symbol=C_CrossbowBolt_AdjustDtor_140a23354 status=matched name=C_CrossbowBolt::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_CrossbowBolt_AdjustDtor_140a23354(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409fecf0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140a233d8 symbol=C_CrossbowBolt_AdjustDtor_140a233d8 status=matched name=C_CrossbowBolt::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_CrossbowBolt_AdjustDtor_140a233d8(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409fecf0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140a23468 symbol=C_CrossbowBolt_AdjustDtor_140a23468 status=matched name=C_CrossbowBolt::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_CrossbowBolt_AdjustDtor_140a23468(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409fecf0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140a234ec symbol=C_CrossbowBolt_AdjustDtor_140a234ec status=matched name=C_CrossbowBolt::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_CrossbowBolt_AdjustDtor_140a234ec(void* self, u32 flags)
{
    return ScalarDeletingDtor_1409fecf0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140a04990(void* self, u32 flags); // 0x140a04990

// @decomp va=0x140a234f8 symbol=C_Missile_AdjustDtor_140a234f8 status=matched name=C_Missile::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Missile_AdjustDtor_140a234f8(void* self, u32 flags)
{
    return ScalarDeletingDtor_140a04990(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140a2336c symbol=C_Missile_AdjustDtor_140a2336c status=matched name=C_Missile::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Missile_AdjustDtor_140a2336c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140a04990(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140a233f0 symbol=C_Missile_AdjustDtor_140a233f0 status=matched name=C_Missile::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Missile_AdjustDtor_140a233f0(void* self, u32 flags)
{
    return ScalarDeletingDtor_140a04990(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140a23474 symbol=C_Missile_AdjustDtor_140a23474 status=matched name=C_Missile::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Missile_AdjustDtor_140a23474(void* self, u32 flags)
{
    return ScalarDeletingDtor_140a04990(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140a0e8e0(void* self, u32 flags); // 0x140a0e8e0

// @decomp va=0x140a2345c symbol=C_Zipline_AdjustDtor_140a2345c status=matched name=C_Zipline::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Zipline_AdjustDtor_140a2345c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140a0e8e0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140a234e0 symbol=C_Zipline_AdjustDtor_140a234e0 status=matched name=C_Zipline::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Zipline_AdjustDtor_140a234e0(void* self, u32 flags)
{
    return ScalarDeletingDtor_140a0e8e0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140a23360 symbol=C_Zipline_AdjustDtor_140a23360 status=matched name=C_Zipline::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Zipline_AdjustDtor_140a23360(void* self, u32 flags)
{
    return ScalarDeletingDtor_140a0e8e0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140a233e4 symbol=C_Zipline_AdjustDtor_140a233e4 status=matched name=C_Zipline::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_Zipline_AdjustDtor_140a233e4(void* self, u32 flags)
{
    return ScalarDeletingDtor_140a0e8e0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140a37660(void* self, u32 flags); // 0x140a37660

// @decomp va=0x140a68910 symbol=C_WeaponX_AdjustDtor_140a68910 status=matched name=C_WeaponX::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_WeaponX_AdjustDtor_140a68910(void* self, u32 flags)
{
    return ScalarDeletingDtor_140a37660(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140a6891c symbol=C_WeaponX_AdjustDtor_140a6891c status=matched name=C_WeaponX::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_WeaponX_AdjustDtor_140a6891c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140a37660(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140a68928 symbol=C_WeaponX_AdjustDtor_140a68928 status=matched name=C_WeaponX::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_WeaponX_AdjustDtor_140a68928(void* self, u32 flags)
{
    return ScalarDeletingDtor_140a37660(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140a68904 symbol=C_WeaponX_AdjustDtor_140a68904 status=matched name=C_WeaponX::vfunc_0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* C_WeaponX_AdjustDtor_140a68904(void* self, u32 flags)
{
    return ScalarDeletingDtor_140a37660(AdjustThis<void>(self, 0x28), flags);
}
