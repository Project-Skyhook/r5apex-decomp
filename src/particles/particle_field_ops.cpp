// Particle operator constant, field read, and field setter accessors
#include "tier0/platform.h"

namespace
{
template<class T>
FORCEINLINE T& Field(void* self, int offset)
{
    return *reinterpret_cast<T*>(static_cast<byte*>(self) + offset);
}

template<class T>
FORCEINLINE const T& Field(const void* self, int offset)
{
    return *reinterpret_cast<const T*>(static_cast<const byte*>(self) + offset);
}
}

extern byte g_Field_141725880[];
extern byte g_Field_141725940[];
extern byte g_Field_141725980[];
extern byte g_Field_141725A00[];
extern byte g_Field_141725AB0[];
extern byte g_Field_141726AE0[];
extern byte g_Field_141727030[];
extern byte g_Field_141727070[];
extern byte g_Field_14172BF70[];
extern byte g_Field_142364D00[];
extern byte g_Field_14236D7B0[];
extern byte g_Field_142392920[];
extern byte g_Field_165788F98[];
extern byte g_Field_165788FC0[];
extern byte g_Field_165788FE8[];
extern byte g_Field_1657892C0[];
extern byte g_Field_165789308[];
extern byte g_Field_165789370[];
extern byte g_Field_165789438[];
extern byte g_Field_1657894D0[];
extern byte g_Field_165789528[];
extern byte g_Field_1657895B0[];
extern byte g_Field_1657895E8[];
extern byte g_Field_165789610[];
extern byte g_Field_1657896D0[];

// @decomp va=0x140ace400 symbol=Particle_Constant_140ace400 status=cleaned name=shared_vfunc_ace400 subsys=particles
extern "C" DECOMP_NOINLINE u32 Particle_Constant_140ace400(void*)
{
    return 0x102u;
}

// @decomp va=0x140ace410 symbol=Particle_Constant_140ace410 status=cleaned name=shared_vfunc_ace410 subsys=particles
extern "C" DECOMP_NOINLINE u32 Particle_Constant_140ace410(void*)
{
    return 0x44u;
}

// @decomp va=0x140aced90 symbol=Particle_Constant_140aced90 status=cleaned name=shared_vfunc_aced90 subsys=particles
extern "C" DECOMP_NOINLINE u32 Particle_Constant_140aced90(void*)
{
    return 0x902u;
}

// @decomp va=0x140af3540 symbol=Particle_Read_140af3540 status=cleaned name=shared_vfunc_af3540 subsys=particles
extern "C" DECOMP_NOINLINE u32 Particle_Read_140af3540(void*, const void* self)
{
    return Field<u32>(self, 0x8c);
}

// @decomp va=0x140b38b60 symbol=CPlayer_Read_140b38b60 status=cleaned name=CPlayer::vfunc_186 subsys=particles
extern "C" DECOMP_NOINLINE u32 CPlayer_Read_140b38b60(const void* self)
{
    return Field<u32>(self, 0x5a74);
}

// @decomp va=0x140b446b0 symbol=Particle_Set_140b446b0 status=cleaned name=shared_vfunc_b446b0 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_Set_140b446b0(void* self, u32 value)
{
    Field<u32>(self, 0xc0) = value;
}

// @decomp va=0x140b446c0 symbol=Particle_Set_140b446c0 status=cleaned name=shared_vfunc_b446c0 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_Set_140b446c0(void* self, u32 value)
{
    Field<u32>(self, 0xc4) = value;
}

// @decomp va=0x140b446d0 symbol=Particle_Read_140b446d0 status=cleaned name=shared_vfunc_b446d0 subsys=particles
extern "C" DECOMP_NOINLINE u32 Particle_Read_140b446d0(const void* self)
{
    return Field<u32>(self, 0xc4);
}

// @decomp va=0x140b446e0 symbol=Particle_Set_140b446e0 status=cleaned name=shared_vfunc_b446e0 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_Set_140b446e0(void* self, u32 value)
{
    Field<u32>(self, 0xc8) = value;
}

// @decomp va=0x140b446f0 symbol=Particle_Read_140b446f0 status=cleaned name=shared_vfunc_b446f0 subsys=particles
extern "C" DECOMP_NOINLINE u32 Particle_Read_140b446f0(const void* self)
{
    return Field<u32>(self, 0xc8);
}

// @decomp va=0x140b62f20 symbol=CBaseGrenade_Address_140b62f20 status=cleaned name=CBaseGrenade::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE void* CBaseGrenade_Address_140b62f20(void*)
{
    return g_Field_141725940;
}

// @decomp va=0x140b63340 symbol=CBaseGrenade_Address_140b63340 status=cleaned name=CBaseGrenade::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void* CBaseGrenade_Address_140b63340(void*)
{
    return g_Field_1657895E8;
}

// @decomp va=0x140b63dc0 symbol=CBaseGrenade_Address_140b63dc0 status=cleaned name=CBaseGrenade::vfunc_6 subsys=particles
extern "C" DECOMP_NOINLINE void* CBaseGrenade_Address_140b63dc0(void*)
{
    return g_Field_14236D7B0;
}

// @decomp va=0x140b6aa00 symbol=CBaseViewModel_Address_140b6aa00 status=cleaned name=CBaseViewModel::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void* CBaseViewModel_Address_140b6aa00(void*)
{
    return g_Field_165788FE8;
}

// @decomp va=0x140b6ce10 symbol=CInfoTargetMinimap_Address_140b6ce10 status=cleaned name=CInfoTargetMinimap::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void* CInfoTargetMinimap_Address_140b6ce10(void*)
{
    return g_Field_1657892C0;
}

// @decomp va=0x140b6cfb0 symbol=CBeam_Address_140b6cfb0 status=cleaned name=CBeam::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void* CBeam_Address_140b6cfb0(void*)
{
    return g_Field_165788FC0;
}

// @decomp va=0x140b6e4e0 symbol=CEntityFactory_Address_140b6e4e0 status=cleaned name=CEntityFactory::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void* CEntityFactory_Address_140b6e4e0(void*)
{
    return g_Field_141725980;
}

// @decomp va=0x140b6fc60 symbol=CInfoTarget_Address_140b6fc60 status=cleaned name=CInfoTarget::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void* CInfoTarget_Address_140b6fc60(void*)
{
    return g_Field_1657894D0;
}

// @decomp va=0x140b78f00 symbol=CPropDoor_Address_140b78f00 status=cleaned name=CPropDoor::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE void* CPropDoor_Address_140b78f00(void*)
{
    return g_Field_141725AB0;
}

// @decomp va=0x140b78f10 symbol=CPropDoor_Address_140b78f10 status=cleaned name=CPropDoor::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void* CPropDoor_Address_140b78f10(void*)
{
    return g_Field_165789370;
}

// @decomp va=0x140b7e870 symbol=Particle_Read_140b7e870 status=cleaned name=Particle_Read_140b7e870 subsys=particles
extern "C" DECOMP_NOINLINE u8 Particle_Read_140b7e870(const void* self)
{
    return Field<u8>(self, 0x1374);
}

// @decomp va=0x140b7e880 symbol=CPropDoor_Address_140b7e880 status=cleaned name=CPropDoor::vfunc_6 subsys=particles
extern "C" DECOMP_NOINLINE void* CPropDoor_Address_140b7e880(void*)
{
    return g_Field_142364D00;
}

// @decomp va=0x140b80490 symbol=CTEScriptParticleSystem_Address_140b80490 status=cleaned name=CTEScriptParticleSystem::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* CTEScriptParticleSystem_Address_140b80490(void*)
{
    return g_Field_1657895B0;
}

// @decomp va=0x140b808a0 symbol=CTEScriptParticleSystemOnEntity_Address_140b808a0 status=cleaned name=CTEScriptParticleSystemOnEntity::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* CTEScriptParticleSystemOnEntity_Address_140b808a0(void*)
{
    return g_Field_165788F98;
}

// @decomp va=0x140b80e20 symbol=CTEScriptParticleSystemOnEntityWithPos_Address_140b80e20 status=cleaned name=CTEScriptParticleSystemOnEntityWithPos::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE void* CTEScriptParticleSystemOnEntityWithPos_Address_140b80e20(void*)
{
    return g_Field_165789438;
}

// @decomp va=0x140b866c0 symbol=CEntityBlocker_Address_140b866c0 status=cleaned name=CEntityBlocker::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void* CEntityBlocker_Address_140b866c0(void*)
{
    return g_Field_165789308;
}

// @decomp va=0x140b87960 symbol=CEnvWindShared_Address_140b87960 status=cleaned name=CEnvWindShared::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void* CEnvWindShared_Address_140b87960(void*)
{
    return g_Field_141725A00;
}

// @decomp va=0x140bb2aa0 symbol=CGameRulesProxy_Address_140bb2aa0 status=cleaned name=CGameRulesProxy::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void* CGameRulesProxy_Address_140bb2aa0(void*)
{
    return g_Field_165789610;
}

// @decomp va=0x140bbef70 symbol=CGlobalNonRewinding_Address_140bbef70 status=cleaned name=CGlobalNonRewinding::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void* CGlobalNonRewinding_Address_140bbef70(void*)
{
    return g_Field_165789528;
}

// @decomp va=0x140bbef80 symbol=CGlobalNonRewinding_Address_140bbef80 status=cleaned name=CGlobalNonRewinding::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE void* CGlobalNonRewinding_Address_140bbef80(void*)
{
    return g_Field_141725880;
}

// @decomp va=0x140bc18d0 symbol=CEntityFactory_Constant_140bc18d0 status=cleaned name=CEntityFactory::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE u32 CEntityFactory_Constant_140bc18d0(void*)
{
    return 0x1310u;
}

// @decomp va=0x140bc1990 symbol=Particle_Address_140bc1990 status=cleaned name=shared_vfunc_bc1990 subsys=particles
extern "C" DECOMP_NOINLINE void* Particle_Address_140bc1990(void*)
{
    return g_Field_141727070;
}

// @decomp va=0x140bc19a0 symbol=Particle_Constant_140bc19a0 status=cleaned name=shared_vfunc_bc19a0 subsys=particles
extern "C" DECOMP_NOINLINE u32 Particle_Constant_140bc19a0(void*)
{
    return 0xb10u;
}

// @decomp va=0x140bc1b80 symbol=CEntityFactory_Constant_140bc1b80 status=cleaned name=CEntityFactory::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE u32 CEntityFactory_Constant_140bc1b80(void*)
{
    return 0x13e0u;
}

// @decomp va=0x140bc1c90 symbol=Particle_Constant_140bc1c90 status=cleaned name=shared_vfunc_bc1c90 subsys=particles
extern "C" DECOMP_NOINLINE u32 Particle_Constant_140bc1c90(void*)
{
    return 0xbc0u;
}

// @decomp va=0x140bc1ec0 symbol=CEntityFactory_Address_140bc1ec0 status=cleaned name=CEntityFactory::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void* CEntityFactory_Address_140bc1ec0(void*)
{
    return g_Field_141727030;
}

// @decomp va=0x140bc1ed0 symbol=CEntityFactory_Constant_140bc1ed0 status=cleaned name=CEntityFactory::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE u32 CEntityFactory_Constant_140bc1ed0(void*)
{
    return 0x15d0u;
}

// @decomp va=0x140bc1fb0 symbol=CEntityFactory_Constant_140bc1fb0 status=cleaned name=CEntityFactory::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE u32 CEntityFactory_Constant_140bc1fb0(void*)
{
    return 0x2560u;
}

// @decomp va=0x140bcbbb0 symbol=CPlayerDecoy_Constant_140bcbbb0 status=cleaned name=CPlayerDecoy::vfunc_186 subsys=particles
extern "C" DECOMP_NOINLINE u32 CPlayerDecoy_Constant_140bcbbb0(void*)
{
    return 0x1400bu;
}

// @decomp va=0x140bcbf70 symbol=Particle_Set_140bcbf70 status=cleaned name=Particle_Set_140bcbf70 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_Set_140bcbf70(void* self, u8 value)
{
    Field<u8>(self, 0x13fd) = value;
}

// @decomp va=0x140bcbf80 symbol=Particle_Set_140bcbf80 status=cleaned name=Particle_Set_140bcbf80 subsys=particles
extern "C" DECOMP_NOINLINE void Particle_Set_140bcbf80(void* self, u8 value)
{
    Field<u8>(self, 0x13fc) = value;
}

// @decomp va=0x140bd4580 symbol=CPhysSaveRestoreBlockHandler_GetName_140bd4580 status=cleaned name=CPhysSaveRestoreBlockHandler::vfunc_0 subsys=particles
extern "C" DECOMP_NOINLINE const char* CPhysSaveRestoreBlockHandler_GetName_140bd4580(void*)
{
    return "Physics";
}

// @decomp va=0x140bd7390 symbol=CPlayerDecoy_Address_140bd7390 status=cleaned name=CPlayerDecoy::vfunc_6 subsys=particles
extern "C" DECOMP_NOINLINE void* CPlayerDecoy_Address_140bd7390(void*)
{
    return g_Field_142392920;
}

// @decomp va=0x140bd8a10 symbol=CPlayerDecoy_Address_140bd8a10 status=cleaned name=CPlayerDecoy::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void* CPlayerDecoy_Address_140bd8a10(void*)
{
    return g_Field_1657896D0;
}

// @decomp va=0x140bd9350 symbol=CEntityFactory_Address_140bd9350 status=cleaned name=CEntityFactory::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void* CEntityFactory_Address_140bd9350(void*)
{
    return g_Field_141726AE0;
}

// @decomp va=0x140f4fdf0 symbol=CNPC_Bullseye_Address_140f4fdf0 status=cleaned name=CNPC_Bullseye::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE void* CNPC_Bullseye_Address_140f4fdf0(void*)
{
    return g_Field_14172BF70;
}

// @decomp va=0x140f51850 symbol=CEntityFactory_Constant_140f51850 status=cleaned name=CEntityFactory::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE u32 CEntityFactory_Constant_140f51850(void*)
{
    return 0x66b0u;
}
