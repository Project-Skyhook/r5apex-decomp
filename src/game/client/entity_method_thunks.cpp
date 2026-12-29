#include "tier0/platform.h"
#include <intrin.h>

// Recover the owning object from a secondary interface pointer.
static FORCEINLINE void* AdjustThis(void* self, u64 offset)
{
    u64 address;
    _subborrow_u64(0, reinterpret_cast<u64>(self), offset, &address);
    return reinterpret_cast<void*>(address);
}

extern "C" bool Sub_140618460(void* self); // 0x140618460
extern "C" bool Sub_1406450B0(void* self, int index, void* data); // 0x1406450b0
extern "C" bool Sub_140750770(void* self); // 0x140750770
extern "C" bool Sub_1408AE210(void* self, void* entity, int mask); // 0x1408ae210
extern "C" bool Sub_1409A8320(int index); // 0x1409a8320
extern "C" float Sub_1405F1510(void* self); // 0x1405f1510
extern "C" int Sub_1405CC0C0(void* self, int flags); // 0x1405cc0c0
extern "C" int Sub_1406DB180(const char* name); // 0x1406db180
extern "C" int Sub_140C61770(int value); // 0x140c61770
extern "C" void AimAssist_LoadConfigs(); // 0x1405b2a80
extern "C" void C_CascadeLight_Release_1406335D0(void* self); // 0x1406335d0
extern "C" void C_TweakLight_Release_1406DC850(void* self); // 0x1406dc850
extern "C" void C_World_Release_1406E6FB0(void* self); // 0x1406e6fb0
extern "C" void Sub_14047ED80(void* self, const char* text); // 0x14047ed80
extern "C" void Sub_1405CC1E0(void* self, int flags); // 0x1405cc1e0
extern "C" void Sub_1405CFDC0(void* self); // 0x1405cfdc0
extern "C" void Sub_1405E1720(void* self); // 0x1405e1720
extern "C" void Sub_1405EB3F0(void* self); // 0x1405eb3f0
extern "C" void Sub_1405FA430(void* self); // 0x1405fa430
extern "C" void Sub_1406175B0(void* self); // 0x1406175b0
extern "C" void Sub_1406179B0(void* self); // 0x1406179b0
extern "C" void Sub_14061AAE0(void* self, int updateType); // 0x14061aae0
extern "C" void Sub_1406207F0(void* self); // 0x1406207f0
extern "C" void Sub_1406300D0(void* self); // 0x1406300d0
extern "C" void Sub_140642C10(void* self); // 0x140642c10
extern "C" void Sub_140648690(void* self); // 0x140648690
extern "C" void Sub_1406C8810(void* self); // 0x1406c8810
extern "C" void Sub_1406CAA30(void* self); // 0x1406caa30
extern "C" void Sub_1406DA710(void* self); // 0x1406da710
extern "C" void Sub_1406DACA0(void* self); // 0x1406daca0
extern "C" void Sub_1406DC1E0(void* self); // 0x1406dc1e0
extern "C" void Sub_1406EF6F0(void* self); // 0x1406ef6f0
extern "C" void Sub_140720100(u8 mode); // 0x140720100
extern "C" void Sub_1407203A0(u8 mode); // 0x1407203a0
extern "C" void Sub_14072A580(void* self, int count, void* items); // 0x14072a580
extern "C" void Sub_14088A5D0(void* self); // 0x14088a5d0
extern "C" void Sub_140A5E5E0(void* self, float* color); // 0x140a5e5e0
extern "C" void* Sub_1407D09F0(void* self); // 0x1407d09f0
extern "C" void* Sub_1407DC230(void* self); // 0x1407dc230
extern "C" void* Sub_14086BC40(void* self); // 0x14086bc40
extern "C" void* Sub_14086BCA0(void* self); // 0x14086bca0
extern "C" void* Sub_140890B80(void* self); // 0x140890b80
extern "C" void* Sub_140A5E580(void* self); // 0x140a5e580
extern byte g_Object_14232A6F0[];
extern byte g_Object_164323250[];
extern void* g_CascadeLight_14D413E28;

// @decomp va=0x1405a9500 symbol=Method_Forward_1405A9500 status=cleaned name=Method_Forward_1405A9500 subsys=physics
extern "C" DECOMP_NOINLINE void* Method_Forward_1405A9500(void* self)
{
    return Sub_1407DC230(self);
}

// @decomp va=0x1405a9510 symbol=Method_Forward_1405A9510 status=cleaned name=Method_Forward_1405A9510 subsys=physics
extern "C" DECOMP_NOINLINE void* Method_Forward_1405A9510(void* self)
{
    return Sub_1407DC230(static_cast<byte*>(self) - 0x10);
}

// @decomp va=0x1405b2b50 symbol=Method_LoadAimConfigs_1405B2B50 status=cleaned name=Method_LoadAimConfigs subsys=physics
extern "C" DECOMP_NOINLINE void Method_LoadAimConfigs_1405B2B50()
{
    AimAssist_LoadConfigs();
}

// @decomp va=0x1405c0b50 symbol=CHLClient_Forward_1405C0B50 status=cleaned name=CHLClient::vfunc_62 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CHLClient_Forward_1405C0B50(void*, int index)
{
    return Sub_1409A8320(index);
}

// @decomp va=0x1405c0cb0 symbol=CHLClient_Forward_1405C0CB0 status=cleaned name=CHLClient::vfunc_36 subsys=client_entities
extern "C" DECOMP_NOINLINE int CHLClient_Forward_1405C0CB0(void*, const char* name)
{
    return Sub_1406DB180(name);
}

// @decomp va=0x1405c1790 symbol=CHLClient_Forward_1405C1790 status=cleaned name=CHLClient::vfunc_85 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Forward_1405C1790(void*)
{
    Sub_140720100(0);
}

// @decomp va=0x1405c17a0 symbol=CHLClient_Forward_1405C17A0 status=cleaned name=CHLClient::vfunc_86 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Forward_1405C17A0(void*)
{
    Sub_1407203A0(0);
}

// @decomp va=0x1405c19a0 symbol=CHLClient_Forward_1405C19A0 status=cleaned name=CHLClient::vfunc_96 subsys=client_entities
extern "C" DECOMP_NOINLINE void CHLClient_Forward_1405C19A0(void* self)
{
    Sub_1406EF6F0(self);
}

// @decomp va=0x1405c1a10 symbol=CGameUI_IsPlayingVideo_1405C1A10 status=cleaned name=CGameUI::IsPlayingFullScreenVideo subsys=client_entities
extern "C" DECOMP_NOINLINE bool CGameUI_IsPlayingVideo_1405C1A10(void* self)
{
    return Sub_140750770(self);
}

// @decomp va=0x1405cc1d0 symbol=Method_Forward_1405CC1D0 status=cleaned name=Method_Forward_1405CC1D0 subsys=client_entities
extern "C" DECOMP_NOINLINE int Method_Forward_1405CC1D0(void* self)
{
    return Sub_1405CC0C0(self, 0x20);
}

// @decomp va=0x1405cc560 symbol=Method_Forward_1405CC560 status=cleaned name=Method_Forward_1405CC560 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_Forward_1405CC560(void*, void* self)
{
    Sub_1405CC1E0(self, 0x20);
}

// @decomp va=0x1405cf4f0 symbol=Method_Forward_1405CF4F0 status=cleaned name=Method_Forward_1405CF4F0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_Forward_1405CF4F0()
{
    Sub_1405CFDC0(g_Object_164323250);
}

// @decomp va=0x1405f15b0 symbol=Method_Forward_1405F15B0 status=cleaned name=Method_Forward_1405F15B0 subsys=client_entities
extern "C" DECOMP_NOINLINE float Method_Forward_1405F15B0(void* self)
{
    return Sub_1405F1510(static_cast<byte*>(self) - 0x10);
}

// @decomp va=0x140627630 symbol=C_BaseViewModel_Forward_140627630 status=cleaned name=C_BaseViewModel::vfunc_4 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_BaseViewModel_Forward_140627630(void* self)
{
    return Sub_140618460(self);
}

// @decomp va=0x14062e8b0 symbol=C_CombatWeaponClone_Forward_14062E8B0 status=cleaned name=C_CombatWeaponClone::vfunc_14 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_CombatWeaponClone_Forward_14062E8B0(byte* self, float* color)
{
    Sub_140A5E5E0(*reinterpret_cast<byte**>(self + 0x1328) + 0x10, color);
}

// @decomp va=0x1406335d0 symbol=C_CascadeLight_Release_1406335D0 status=cleaned name=C_CascadeLight::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_CascadeLight_Release_1406335D0(void* self)
{
    g_CascadeLight_14D413E28 = nullptr;
    Sub_1406179B0(self);
}

// @decomp va=0x140642cb0 symbol=C_ParticleSystem_Forward_140642CB0 status=cleaned name=C_ParticleSystem::vfunc_8 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_ParticleSystem_Forward_140642CB0(void* self, int updateType)
{
    static_cast<byte*>(self)[0x9f2] = static_cast<byte*>(self)[0x9f1];
    Sub_14061AAE0(self, updateType);
}

// @decomp va=0x140646e60 symbol=Method_Forward_140646E60 status=cleaned name=Method_Forward_140646E60 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Method_Forward_140646E60(void* self, int index)
{
    return Sub_1406450B0(self, index, nullptr);
}

// @decomp va=0x14067b840 symbol=Method_Forward_14067B840 status=cleaned name=Method_Forward_14067B840 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Method_Forward_14067B840(const byte* self)
{
    return Sub_1409A8320(*reinterpret_cast<const int*>(self + 0x38) - 1);
}

// @decomp va=0x1406bd17c symbol=C_PhysicsProp_Release_1406BD17C status=cleaned name=C_PhysicsProp::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_PhysicsProp_Release_1406BD17C(void* self)
{
    Sub_140648690(AdjustThis(self, 0x8));
}

// @decomp va=0x1406bd32c symbol=C_DynamicLight_Release_1406BD32C status=cleaned name=C_DynamicLight::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_DynamicLight_Release_1406BD32C(void* self)
{
    Sub_1406300D0(AdjustThis(self, 0x8));
}

// @decomp va=0x1406bd4f4 symbol=Method_Release_1406BD4F4 status=cleaned name=Method_Release_1406BD4F4 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_Release_1406BD4F4(void* self)
{
    Sub_1406179B0(AdjustThis(self, 0x8));
}

// @decomp va=0x1406bd560 symbol=Method_Release_1406BD560 status=cleaned name=Method_Release_1406BD560 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_Release_1406BD560(void* self)
{
    Sub_1405FA430(AdjustThis(self, 0x8));
}

// @decomp va=0x1406bd620 symbol=C_ParticleSystem_Release_1406BD620 status=cleaned name=C_ParticleSystem::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_ParticleSystem_Release_1406BD620(void* self)
{
    Sub_140642C10(AdjustThis(self, 0x8));
}

// @decomp va=0x1406bd71c symbol=C_ClientRagdoll_Release_1406BD71C status=cleaned name=C_ClientRagdoll::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_ClientRagdoll_Release_1406BD71C(void* self)
{
    Sub_1405EB3F0(AdjustThis(self, 0x8));
}

// @decomp va=0x1406bd8e4 symbol=C_AmbientGeneric_Release_1406BD8E4 status=cleaned name=C_AmbientGeneric::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_AmbientGeneric_Release_1406BD8E4(void* self)
{
    Sub_1405E1720(AdjustThis(self, 0x8));
}

// @decomp va=0x1406bd92c symbol=C_CascadeLight_Release_1406BD92C status=cleaned name=C_CascadeLight::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_CascadeLight_Release_1406BD92C(void* self)
{
    C_CascadeLight_Release_1406335D0(AdjustThis(self, 0x8));
}

// @decomp va=0x1406ce170 symbol=C_Team_Forward_1406CE170 status=cleaned name=C_Team::vfunc_8 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_Team_Forward_1406CE170(void* self, int updateType)
{
    Sub_14061AAE0(self, updateType);
}

// @decomp va=0x1406d73a0 symbol=C_TriggerCylinderHeavy_Forward_1406D73A0 status=cleaned name=C_TriggerCylinderHeavy::vfunc_8 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_TriggerCylinderHeavy_Forward_1406D73A0(void* self, int updateType)
{
    *reinterpret_cast<u32*>(static_cast<byte*>(self) + 0xa9c) = *reinterpret_cast<u32*>(static_cast<byte*>(self) + 0xaa0);
    Sub_14061AAE0(self, updateType);
}

// @decomp va=0x1406dc840 symbol=C_TweakLight_Forward_1406DC840 status=cleaned name=C_TweakLight::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_TweakLight_Forward_1406DC840(void* self)
{
    Sub_1406DC1E0(static_cast<byte*>(self) - 0x20);
}

// @decomp va=0x1406dc850 symbol=C_TweakLight_Release_1406DC850 status=cleaned name=C_TweakLight::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_TweakLight_Release_1406DC850(void* self)
{
    Sub_1406179B0(self);
}

// @decomp va=0x1406dc860 symbol=C_TweakLight_Forward_1406DC860 status=cleaned name=C_TweakLight::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_TweakLight_Forward_1406DC860(void* self)
{
    Sub_1406DC1E0(static_cast<byte*>(self) - 0x18);
}

// @decomp va=0x1406e6fb0 symbol=C_World_Release_1406E6FB0 status=cleaned name=C_World::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_World_Release_1406E6FB0(void* self)
{
    Sub_1406175B0(static_cast<byte*>(self) - 0x18);
}

// @decomp va=0x14071561c symbol=C_World_Release_14071561C status=cleaned name=C_World::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_World_Release_14071561C(void* self)
{
    C_World_Release_1406E6FB0(AdjustThis(self, 0x8));
}

// @decomp va=0x140715694 symbol=C_ImportantOnEntSound_Release_140715694 status=cleaned name=C_ImportantOnEntSound::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_ImportantOnEntSound_Release_140715694(void* self)
{
    Sub_1406CAA30(AdjustThis(self, 0x8));
}

// @decomp va=0x14071570c symbol=C_LightProbeVolume_Release_14071570C status=cleaned name=C_LightProbeVolume::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_LightProbeVolume_Release_14071570C(void* self)
{
    Sub_1406DA710(AdjustThis(self, 0x8));
}

// @decomp va=0x140715760 symbol=C_LightEnvironmentVolume_Release_140715760 status=cleaned name=C_LightEnvironmentVolume::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_LightEnvironmentVolume_Release_140715760(void* self)
{
    Sub_1406DACA0(AdjustThis(self, 0x8));
}

// @decomp va=0x1407157cc symbol=C_TriggerSoundscape_Release_1407157CC status=cleaned name=C_TriggerSoundscape::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_TriggerSoundscape_Release_1407157CC(void* self)
{
    Sub_1406C8810(AdjustThis(self, 0x8));
}

// @decomp va=0x1407157e4 symbol=C_TweakLight_Release_1407157E4 status=cleaned name=C_TweakLight::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_TweakLight_Release_1407157E4(void* self)
{
    C_TweakLight_Release_1406DC850(AdjustThis(self, 0x8));
}

// @decomp va=0x14072a630 symbol=Method_Forward_14072A630 status=cleaned name=Method_Forward_14072A630 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_Forward_14072A630(byte* self)
{
    Sub_14072A580(self, *reinterpret_cast<int*>(self + 8), *reinterpret_cast<void**>(self));
}

// @decomp va=0x1407cf3c0 symbol=Method_Forward_1407CF3C0 status=cleaned name=Method_Forward_1407CF3C0 subsys=animation
extern "C" DECOMP_NOINLINE void* Method_Forward_1407CF3C0(void* self)
{
    return Sub_1407D09F0(self);
}

// @decomp va=0x1407d2890 symbol=C_BulletsTraceFilter_Forward_1407D2890 status=cleaned name=C_BulletsTraceFilter::vfunc_1 subsys=animation
extern "C" DECOMP_NOINLINE bool C_BulletsTraceFilter_Forward_1407D2890(void* self, void* entity, int mask)
{
    return Sub_1408AE210(self, entity, mask);
}

// @decomp va=0x140858e10 symbol=Method_Forward_140858E10 status=cleaned name=Method_Forward_140858E10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Method_Forward_140858E10(void* self)
{
    return Sub_14086BC40(self);
}

// @decomp va=0x140858e20 symbol=Method_Forward_140858E20 status=cleaned name=Method_Forward_140858E20 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Method_Forward_140858E20(void* self)
{
    return Sub_14086BCA0(self);
}

// @decomp va=0x14086b910 symbol=Method_Forward_14086B910 status=cleaned name=Method_Forward_14086B910 subsys=client_entities
extern "C" DECOMP_NOINLINE int Method_Forward_14086B910(const byte* self)
{
    return Sub_140C61770(*reinterpret_cast<const int*>(self + 0x316c));
}

// @decomp va=0x140870d60 symbol=Method_Forward_140870D60 status=cleaned name=Method_Forward_140870D60 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Method_Forward_140870D60(void* self)
{
    return Sub_140A5E580(self);
}

// @decomp va=0x14088a9a0 symbol=Method_Forward_14088A9A0 status=cleaned name=Method_Forward_14088A9A0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_Forward_14088A9A0(void* self)
{
    Sub_14088A5D0(static_cast<byte*>(self) - 0x20);
}

// @decomp va=0x14088a9b0 symbol=Method_Forward_14088A9B0 status=cleaned name=Method_Forward_14088A9B0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_Forward_14088A9B0(void* self)
{
    Sub_14088A5D0(static_cast<byte*>(self) - 0x18);
}

// @decomp va=0x140890b70 symbol=Method_Forward_140890B70 status=cleaned name=Method_Forward_140890B70 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Method_Forward_140890B70(void* self)
{
    return Sub_140890B80(self);
}

// @decomp va=0x1408d4160 symbol=Method_Forward_1408D4160 status=cleaned name=Method_Forward_1408D4160 subsys=client_entities
extern "C" DECOMP_NOINLINE void Method_Forward_1408D4160(const char* text)
{
    Sub_14047ED80(g_Object_14232A6F0, text);
}

// @decomp va=0x14090cc80 symbol=C_BaseParticleEntity_Forward_14090CC80 status=cleaned name=C_BaseParticleEntity::vfunc_136 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_BaseParticleEntity_Forward_14090CC80(void* self)
{
    Sub_1406207F0(self);
}
