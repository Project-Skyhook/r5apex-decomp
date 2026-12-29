// Shared scalar deleting destructors for client and server entity classes.
#include "entity_release.h"

extern "C" void Destroy_1405DD520(void*);
extern "C" void Destroy_1405EB920(void*);
extern "C" void Destroy_140616890(void*);
extern "C" void Destroy_1406391D0(void*);
extern "C" void Destroy_14063B880(void*);
extern "C" void Destroy_1406429E0(void*);
extern "C" void Destroy_14066C160(void*);
extern "C" void Destroy_140692980(void*);
extern "C" void Destroy_1406D9090(void*);
extern "C" void Destroy_1406F0B70(void*);
extern "C" void Destroy_1406F6410(void*);
extern "C" void Destroy_140888D20(void*);
extern "C" void Destroy_14088EE20(void*);
extern "C" void Destroy_14089AE40(void*);
extern "C" void Destroy_14090CC00(void*);
extern "C" void Destroy_1409C8FE0(void*);
extern "C" void Destroy_1409E3E40(void*);
extern "C" void Destroy_140A376D0(void*);
extern "C" void Destroy_140C07340(void*);
extern "C" void Destroy_140CA0EF0(void*);
extern "C" void Destroy_140CC5120(void*);
extern "C" void Destroy_140CE49C0(void*);
extern "C" void Destroy_140D2A600(void*);
extern "C" void Destroy_140D2C8D0(void*);
extern "C" void Destroy_140D618D0(void*);
extern "C" void Destroy_140D6F070(void*);
extern "C" void Destroy_140D859C0(void*);
extern "C" void Destroy_140D85AF0(void*);
extern "C" void Destroy_140DB7DC0(void*);
extern "C" void Destroy_140DF8620(void*);
extern "C" void Destroy_140E03770(void*);
extern "C" void Destroy_140E07E30(void*);
extern "C" void Destroy_140E0C170(void*);
extern "C" void Destroy_140E0DDB0(void*);
extern "C" void Destroy_140E133A0(void*);
extern "C" void Destroy_140E26BD0(void*);
extern "C" void Destroy_140EB8230(void*);
extern "C" void Destroy_140EDFD70(void*);
extern "C" void Destroy_140FAA1A0(void*);
extern "C" void Destroy_140FFAD20(void*);

// @decomp va=0x1405b8e90 symbol=DeleteEntity_5B8E90 status=cleaned name=DeleteEntity_5B8E90 subsys=physics
extern "C" DECOMP_NOINLINE void* DeleteEntity_5B8E90(void* self, unsigned flags)
{
    Destroy_140616890(self);
    FreeEntity(self, flags, 0xa80);
    return self;
}

// @decomp va=0x1405b8f60 symbol=DeleteEntity_5B8F60 status=cleaned name=DeleteEntity_5B8F60 subsys=physics
extern "C" DECOMP_NOINLINE void* DeleteEntity_5B8F60(void* self, unsigned flags)
{
    Destroy_140616890(self);
    FreeEntity(self, flags, 0xa40);
    return self;
}

// @decomp va=0x1405b9100 symbol=DeleteEntity_5B9100 status=cleaned name=C_DeathBoxProp::vfunc_1 subsys=physics
extern "C" DECOMP_NOINLINE void* DeleteEntity_5B9100(void* self, unsigned flags)
{
    Destroy_140692980(self);
    FreeEntity(self, flags, 0x1380);
    return self;
}

// @decomp va=0x1405dd4b0 symbol=DeleteEntity_5DD4B0 status=cleaned name=C_AI_BaseNPC::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_5DD4B0(void* self, unsigned flags)
{
    Destroy_1405DD520(self);
    FreeEntity(self, flags, 0x1a40);
    return self;
}

// @decomp va=0x1405eaa70 symbol=DeleteEntity_5EAA70 status=cleaned name=C_ClientRagdoll::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_5EAA70(void* self, unsigned flags)
{
    Destroy_1405EB920(self);
    FreeEntity(self, flags, 0x13c0);
    return self;
}

// @decomp va=0x1405eb8b0 symbol=DeleteEntity_5EB8B0 status=cleaned name=C_BreakableProp::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_5EB8B0(void* self, unsigned flags)
{
    Destroy_1405EB920(self);
    FreeEntity(self, flags, 0x1300);
    return self;
}

// @decomp va=0x1405fcf10 symbol=DeleteEntity_5FCF10 status=cleaned name=C_BaseAnimatingOverlay::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_5FCF10(void* self, unsigned flags)
{
    Destroy_1405EB920(self);
    FreeEntity(self, flags, 0x1680);
    return self;
}

// @decomp va=0x140614bf0 symbol=DeleteEntity_614BF0 status=cleaned name=DeleteEntity_614BF0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_614BF0(void* self, unsigned flags)
{
    Destroy_140616890(self);
    FreeEntity(self, flags, 0xa00);
    return self;
}

// @decomp va=0x140639160 symbol=DeleteEntity_639160 status=cleaned name=C_BreakableSurface::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_639160(void* self, unsigned flags)
{
    Destroy_1406391D0(self);
    FreeEntity(self, flags, 0xf00);
    return self;
}

// @decomp va=0x14063b0a0 symbol=DeleteEntity_63B0A0 status=cleaned name=C_FuncBrush::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_63B0A0(void* self, unsigned flags)
{
    Destroy_14063B880(self);
    FreeEntity(self, flags, 0xa80);
    return self;
}

// @decomp va=0x14063ee70 symbol=DeleteEntity_63EE70 status=cleaned name=C_NPC_Titan::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_63EE70(void* self, unsigned flags)
{
    Destroy_1405DD520(self);
    FreeEntity(self, flags, 0x1b00);
    return self;
}

// @decomp va=0x14063fbf0 symbol=DeleteEntity_63FBF0 status=cleaned name=C_NPC_SentryTurret::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_63FBF0(void* self, unsigned flags)
{
    Destroy_1405DD520(self);
    FreeEntity(self, flags, 0x1a80);
    return self;
}

// @decomp va=0x140642970 symbol=DeleteEntity_642970 status=cleaned name=C_ParticleSystem::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_642970(void* self, unsigned flags)
{
    Destroy_1406429E0(self);
    FreeEntity(self, flags, 0xac0);
    return self;
}

// @decomp va=0x140648440 symbol=DeleteEntity_648440 status=cleaned name=C_PhysicsProp::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_648440(void* self, unsigned flags)
{
    Destroy_1405EB920(self);
    FreeEntity(self, flags, 0x1380);
    return self;
}

// @decomp va=0x14066c080 symbol=DeleteEntity_66C080 status=cleaned name=C_Player::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_66C080(void* self, unsigned flags)
{
    Destroy_14066C160(self);
    FreeEntity(self, flags, 0x41c0);
    return self;
}

// @decomp va=0x140692910 symbol=DeleteEntity_692910 status=cleaned name=C_DynamicProp::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_692910(void* self, unsigned flags)
{
    Destroy_140692980(self);
    FreeEntity(self, flags, 0x1340);
    return self;
}

// @decomp va=0x140696230 symbol=DeleteEntity_696230 status=cleaned name=C_ScriptProp::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_696230(void* self, unsigned flags)
{
    Destroy_140692980(self);
    FreeEntity(self, flags, 0x1400);
    return self;
}

// @decomp va=0x1406d9100 symbol=DeleteEntity_6D9100 status=cleaned name=C_Volume::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_6D9100(void* self, unsigned flags)
{
    Destroy_1406D9090(self);
    FreeEntity(self, flags, 0xac0);
    return self;
}

// @decomp va=0x1406dab70 symbol=DeleteEntity_6DAB70 status=cleaned name=C_LightProbeVolume::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_6DAB70(void* self, unsigned flags)
{
    Destroy_1406D9090(self);
    FreeEntity(self, flags, 0xb00);
    return self;
}

// @decomp va=0x1406e6ee0 symbol=DeleteEntity_6E6EE0 status=cleaned name=C_EntityLinkPage::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_6E6EE0(void* self, unsigned flags)
{
    Destroy_140616890(self);
    FreeEntity(self, flags, 0x1240);
    return self;
}

// @decomp va=0x1406f0b00 symbol=DeleteEntity_6F0B00 status=cleaned name=CHudElement::`scalar deleting destructor' subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_6F0B00(void* self, unsigned flags)
{
    Destroy_1406F0B70(self);
    FreeEntity(self, flags, 0x50);
    return self;
}

// @decomp va=0x1406f63a0 symbol=DeleteEntity_6F63A0 status=cleaned name=CHudCloseCaption::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_6F63A0(void* self, unsigned flags)
{
    Destroy_1406F6410(self);
    FreeEntity(self, flags, 0x438);
    return self;
}

// @decomp va=0x1407eb210 symbol=DeleteEntity_7EB210 status=cleaned name=C_Beam::vfunc_1 subsys=animation
extern "C" DECOMP_NOINLINE void* DeleteEntity_7EB210(void* self, unsigned flags)
{
    Destroy_140616890(self);
    FreeEntity(self, flags, 0xac0);
    return self;
}

// @decomp va=0x14083a4a0 symbol=DeleteEntity_83A4A0 status=cleaned name=C_GlobalNonRewinding::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_83A4A0(void* self, unsigned flags)
{
    Destroy_140616890(self);
    FreeEntity(self, flags, 0xe40);
    return self;
}

// @decomp va=0x140875ec0 symbol=DeleteEntity_875EC0 status=cleaned name=C_PlayerTasklist::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_875EC0(void* self, unsigned flags)
{
    Destroy_140616890(self);
    FreeEntity(self, flags, 0xf80);
    return self;
}

// @decomp va=0x140886b00 symbol=DeleteEntity_886B00 status=cleaned name=C_ScriptNetData_SNDC_GLOBAL::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_886B00(void* self, unsigned flags)
{
    Destroy_140888D20(self);
    FreeEntity(self, flags, 0xd80);
    return self;
}

// @decomp va=0x140887130 symbol=DeleteEntity_887130 status=cleaned name=C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_887130(void* self, unsigned flags)
{
    Destroy_140888D20(self);
    FreeEntity(self, flags, 0xd00);
    return self;
}

// @decomp va=0x140887dc0 symbol=DeleteEntity_887DC0 status=cleaned name=C_ScriptNetData_SNDC_TITAN_SOUL::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_887DC0(void* self, unsigned flags)
{
    Destroy_140888D20(self);
    FreeEntity(self, flags, 0xcc0);
    return self;
}

// @decomp va=0x140888450 symbol=DeleteEntity_888450 status=cleaned name=C_ScriptNetData_SNDC_DEATH_BOX::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_888450(void* self, unsigned flags)
{
    Destroy_140888D20(self);
    FreeEntity(self, flags, 0xc80);
    return self;
}

// @decomp va=0x140888cb0 symbol=DeleteEntity_888CB0 status=cleaned name=C_ScriptNetData::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_888CB0(void* self, unsigned flags)
{
    Destroy_140888D20(self);
    FreeEntity(self, flags, 0xc40);
    return self;
}

// @decomp va=0x14088e740 symbol=DeleteEntity_88E740 status=cleaned name=DoorMover_Client::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_88E740(void* self, unsigned flags)
{
    Destroy_14088EE20(self);
    FreeEntity(self, flags, 0x1580);
    return self;
}

// @decomp va=0x14088edb0 symbol=DeleteEntity_88EDB0 status=cleaned name=C_ScriptMover::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_88EDB0(void* self, unsigned flags)
{
    Destroy_14088EE20(self);
    FreeEntity(self, flags, 0x1540);
    return self;
}

// @decomp va=0x140897250 symbol=DeleteEntity_897250 status=cleaned name=C_ScriptMoverTrainNode::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_897250(void* self, unsigned flags)
{
    Destroy_140616890(self);
    FreeEntity(self, flags, 0x1040);
    return self;
}

// @decomp va=0x14089add0 symbol=DeleteEntity_89ADD0 status=cleaned name=C_SpriteOriented::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_89ADD0(void* self, unsigned flags)
{
    Destroy_14089AE40(self);
    FreeEntity(self, flags, 0xa80);
    return self;
}

// @decomp va=0x14090cb90 symbol=DeleteEntity_90CB90 status=cleaned name=C_BaseParticleEntity::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DeleteEntity_90CB90(void* self, unsigned flags)
{
    Destroy_14090CC00(self);
    FreeEntity(self, flags, 0xb40);
    return self;
}

// @decomp va=0x1409c8f70 symbol=DeleteEntity_9C8F70 status=cleaned name=C_FirstPersonProxy::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* DeleteEntity_9C8F70(void* self, unsigned flags)
{
    Destroy_1409C8FE0(self);
    FreeEntity(self, flags, 0x1380);
    return self;
}

// @decomp va=0x1409d70e0 symbol=DeleteEntity_9D70E0 status=cleaned name=C_GrappleHook::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* DeleteEntity_9D70E0(void* self, unsigned flags)
{
    Destroy_1405EB920(self);
    FreeEntity(self, flags, 0x1340);
    return self;
}

// @decomp va=0x1409e3dd0 symbol=DeleteEntity_9E3DD0 status=cleaned name=C_Projectile::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* DeleteEntity_9E3DD0(void* self, unsigned flags)
{
    Destroy_1409E3E40(self);
    FreeEntity(self, flags, 0x2800);
    return self;
}

// @decomp va=0x1409fecf0 symbol=DeleteEntity_9FECF0 status=cleaned name=C_CrossbowBolt::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* DeleteEntity_9FECF0(void* self, unsigned flags)
{
    Destroy_1409E3E40(self);
    FreeEntity(self, flags, 0x2840);
    return self;
}

// @decomp va=0x140a37660 symbol=DeleteEntity_A37660 status=cleaned name=C_WeaponX::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* DeleteEntity_A37660(void* self, unsigned flags)
{
    Destroy_140A376D0(self);
    FreeEntity(self, flags, 0x6440);
    return self;
}

// @decomp va=0x140b6e5d0 symbol=DeleteEntity_B6E5D0 status=cleaned name=CBeam::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void* DeleteEntity_B6E5D0(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xbc0);
    return self;
}

// @decomp va=0x140bc4390 symbol=DeleteEntity_BC4390 status=cleaned name=CGlobalNonRewinding::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void* DeleteEntity_BC4390(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0x1310);
    return self;
}

// @decomp va=0x140bc4400 symbol=DeleteEntity_BC4400 status=cleaned name=DeleteEntity_BC4400 subsys=particles
extern "C" DECOMP_NOINLINE void* DeleteEntity_BC4400(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb10);
    return self;
}

// @decomp va=0x140bc4470 symbol=DeleteEntity_BC4470 status=cleaned name=CPropDoor::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void* DeleteEntity_BC4470(void* self, unsigned flags)
{
    Destroy_140DF8620(self);
    FreeEntity(self, flags, 0x13e0);
    return self;
}

// @decomp va=0x140c03c80 symbol=DeleteEntity_C03C80 status=cleaned name=CPlayerTasklist::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_C03C80(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0x1030);
    return self;
}

// @decomp va=0x140c07a40 symbol=DeleteEntity_C07A40 status=cleaned name=CPlayerWaypoint::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_C07A40(void* self, unsigned flags)
{
    Destroy_140C07340(self);
    FreeEntity(self, flags, 0xde0);
    return self;
}

// @decomp va=0x140c81ee0 symbol=DeleteEntity_C81EE0 status=cleaned name=DeleteEntity_C81EE0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_C81EE0(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb40);
    return self;
}

// @decomp va=0x140c81f70 symbol=DeleteEntity_C81F70 status=cleaned name=CScriptMoverTrainNode::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_C81F70(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0x1130);
    return self;
}

// @decomp va=0x140c82090 symbol=DeleteEntity_C82090 status=cleaned name=CScriptNetData_SNDC_TITAN_SOUL::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_C82090(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb70);
    return self;
}

// @decomp va=0x140c82100 symbol=DeleteEntity_C82100 status=cleaned name=CScriptNetData_SNDC_GLOBAL::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_C82100(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xc20);
    return self;
}

// @decomp va=0x140c95120 symbol=DeleteEntity_C95120 status=cleaned name=DeleteEntity_C95120 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_C95120(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb30);
    return self;
}

// @decomp va=0x140ca0e80 symbol=DeleteEntity_CA0E80 status=cleaned name=CAI_Senses::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_CA0E80(void* self, unsigned flags)
{
    Destroy_140CA0EF0(self);
    FreeEntity(self, flags, 0x560);
    return self;
}

// @decomp va=0x140cb7b80 symbol=DeleteEntity_CB7B80 status=cleaned name=DeleteEntity_CB7B80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_CB7B80(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb20);
    return self;
}

// @decomp va=0x140cc50b0 symbol=DeleteEntity_CC50B0 status=cleaned name=CBaseAnimating::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_CC50B0(void* self, unsigned flags)
{
    Destroy_140CC5120(self);
    FreeEntity(self, flags, 0x11f0);
    return self;
}

// @decomp va=0x140ccddf0 symbol=DeleteEntity_CCDDF0 status=cleaned name=CBaseAnimatingOverlay::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_CCDDF0(void* self, unsigned flags)
{
    Destroy_140CC5120(self);
    FreeEntity(self, flags, 0x15b0);
    return self;
}

// @decomp va=0x140d2a6e0 symbol=DeleteEntity_D2A6E0 status=cleaned name=CAI_Motor::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_D2A6E0(void* self, unsigned flags)
{
    Destroy_140D2A600(self);
    FreeEntity(self, flags, 0x100);
    return self;
}

// @decomp va=0x140d2c860 symbol=DeleteEntity_D2C860 status=cleaned name=CBaseHelicopter::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_D2C860(void* self, unsigned flags)
{
    Destroy_140D2C8D0(self);
    FreeEntity(self, flags, 0x6a70);
    return self;
}

// @decomp va=0x140d32790 symbol=DeleteEntity_D32790 status=cleaned name=CColorCorrection::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_D32790(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xc50);
    return self;
}

// @decomp va=0x140d61b00 symbol=DeleteEntity_D61B00 status=cleaned name=CGameUIEntity::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_D61B00(void* self, unsigned flags)
{
    Destroy_140D618D0(self);
    FreeEntity(self, flags, 0x11f0);
    return self;
}

// @decomp va=0x140d6f000 symbol=DeleteEntity_D6F000 status=cleaned name=CNPC_Flyer::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_D6F000(void* self, unsigned flags)
{
    Destroy_140D6F070(self);
    FreeEntity(self, flags, 0x6a00);
    return self;
}

// @decomp va=0x140d85950 symbol=DeleteEntity_D85950 status=cleaned name=CNPC_SuperSpectre::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_D85950(void* self, unsigned flags)
{
    Destroy_140D859C0(self);
    FreeEntity(self, flags, 0x6a90);
    return self;
}

// @decomp va=0x140d85d10 symbol=DeleteEntity_D85D10 status=cleaned name=CNPC_Dropship::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_D85D10(void* self, unsigned flags)
{
    Destroy_140D2C8D0(self);
    FreeEntity(self, flags, 0x6aa0);
    return self;
}

// @decomp va=0x140d85e20 symbol=DeleteEntity_D85E20 status=cleaned name=CGamePlayerEquip::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_D85E20(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xcb0);
    return self;
}

// @decomp va=0x140d85e90 symbol=DeleteEntity_D85E90 status=cleaned name=CGameText::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_D85E90(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb60);
    return self;
}

// @decomp va=0x140d85f00 symbol=DeleteEntity_D85F00 status=cleaned name=CWorldItem::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_D85F00(void* self, unsigned flags)
{
    Destroy_140CC5120(self);
    FreeEntity(self, flags, 0x1200);
    return self;
}

// @decomp va=0x140d85f70 symbol=DeleteEntity_D85F70 status=cleaned name=CGameOperator::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_D85F70(void* self, unsigned flags)
{
    Destroy_140D618D0(self);
    FreeEntity(self, flags, 0x1200);
    return self;
}

// @decomp va=0x140d8a700 symbol=DeleteEntity_D8A700 status=cleaned name=CDeathBoxProp::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_D8A700(void* self, unsigned flags)
{
    Destroy_140DF8620(self);
    FreeEntity(self, flags, 0x1370);
    return self;
}

// @decomp va=0x140db7b80 symbol=DeleteEntity_DB7B80 status=cleaned name=CPlayer::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_DB7B80(void* self, unsigned flags)
{
    Destroy_140DB7DC0(self);
    FreeEntity(self, flags, 0x7ef0);
    return self;
}

// @decomp va=0x140df85b0 symbol=DeleteEntity_DF85B0 status=cleaned name=CDynamicProp::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_DF85B0(void* self, unsigned flags)
{
    Destroy_140DF8620(self);
    FreeEntity(self, flags, 0x1330);
    return self;
}

// @decomp va=0x140dfb460 symbol=DeleteEntity_DFB460 status=cleaned name=CScriptProp::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_DFB460(void* self, unsigned flags)
{
    Destroy_140DF8620(self);
    FreeEntity(self, flags, 0x13b0);
    return self;
}

// @decomp va=0x140dfc310 symbol=DeleteEntity_DFC310 status=cleaned name=CShieldProp::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_DFC310(void* self, unsigned flags)
{
    Destroy_140DF8620(self);
    FreeEntity(self, flags, 0x1340);
    return self;
}

// @decomp va=0x140e03700 symbol=DeleteEntity_E03700 status=cleaned name=CRopeKeyframe::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_E03700(void* self, unsigned flags)
{
    Destroy_140E03770(self);
    FreeEntity(self, flags, 0xcc0);
    return self;
}

// @decomp va=0x140e06e50 symbol=DeleteEntity_E06E50 status=cleaned name=CEnvSoundscapeProxy::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_E06E50(void* self, unsigned flags)
{
    Destroy_140E07E30(self);
    FreeEntity(self, flags, 0xbb0);
    return self;
}

// @decomp va=0x140e07dc0 symbol=DeleteEntity_E07DC0 status=cleaned name=CEnvSoundscapeTriggerable::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_E07DC0(void* self, unsigned flags)
{
    Destroy_140E07E30(self);
    FreeEntity(self, flags, 0xba0);
    return self;
}

// @decomp va=0x140e0c100 symbol=DeleteEntity_E0C100 status=cleaned name=CSpawner::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_E0C100(void* self, unsigned flags)
{
    Destroy_140E0C170(self);
    FreeEntity(self, flags, 0xb70);
    return self;
}

// @decomp va=0x140e0dd40 symbol=DeleteEntity_E0DD40 status=cleaned name=CHardPointEntity::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_E0DD40(void* self, unsigned flags)
{
    Destroy_140E0DDB0(self);
    FreeEntity(self, flags, 0xb40);
    return self;
}

// @decomp va=0x140e13330 symbol=DeleteEntity_E13330 status=cleaned name=CTeam::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_E13330(void* self, unsigned flags)
{
    Destroy_140E133A0(self);
    FreeEntity(self, flags, 0xe40);
    return self;
}

// @decomp va=0x140e26b60 symbol=DeleteEntity_E26B60 status=cleaned name=DeleteEntity_E26B60 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_E26B60(void* self, unsigned flags)
{
    Destroy_140E26BD0(self);
    FreeEntity(self, flags, 0xce0);
    return self;
}

// @decomp va=0x140e2dc20 symbol=DeleteEntity_E2DC20 status=cleaned name=CTriggerViewProxy::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_E2DC20(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb90);
    return self;
}

// @decomp va=0x140e55d80 symbol=DeleteEntity_E55D80 status=cleaned name=CEntityLinkPage::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_E55D80(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0x1320);
    return self;
}

// @decomp va=0x140e60570 symbol=DeleteEntity_E60570 status=cleaned name=CTriggerTeleport::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_E60570(void* self, unsigned flags)
{
    Destroy_140E26BD0(self);
    FreeEntity(self, flags, 0xcf0);
    return self;
}

// @decomp va=0x140e605e0 symbol=DeleteEntity_E605E0 status=cleaned name=CTriggerPush::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_E605E0(void* self, unsigned flags)
{
    Destroy_140E26BD0(self);
    FreeEntity(self, flags, 0xd00);
    return self;
}

// @decomp va=0x140e60770 symbol=DeleteEntity_E60770 status=cleaned name=CSoundEnt::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_E60770(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0x3320);
    return self;
}

// @decomp va=0x140e60cc0 symbol=DeleteEntity_E60CC0 status=cleaned name=CPlayerResource::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DeleteEntity_E60CC0(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0x2750);
    return self;
}

// @decomp va=0x140e82580 symbol=DeleteEntity_E82580 status=cleaned name=CAI_BaseActor::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* DeleteEntity_E82580(void* self, unsigned flags)
{
    Destroy_140D85AF0(self);
    FreeEntity(self, flags, 0x6790);
    return self;
}

// @decomp va=0x140eb81c0 symbol=DeleteEntity_EB81C0 status=cleaned name=CAI_BaseNPC::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* DeleteEntity_EB81C0(void* self, unsigned flags)
{
    Destroy_140EB8230(self);
    FreeEntity(self, flags, 0x6650);
    return self;
}

// @decomp va=0x140ec35b0 symbol=DeleteEntity_EC35B0 status=cleaned name=CAI_BaseFlyingBot::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* DeleteEntity_EC35B0(void* self, unsigned flags)
{
    Destroy_140D6F070(self);
    FreeEntity(self, flags, 0x69f0);
    return self;
}

// @decomp va=0x140edfd00 symbol=DeleteEntity_EDFD00 status=cleaned name=CAI_AssaultBehavior::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* DeleteEntity_EDFD00(void* self, unsigned flags)
{
    Destroy_140EDFD70(self);
    FreeEntity(self, flags, 0xe8);
    return self;
}

// @decomp va=0x140efe5b0 symbol=DeleteEntity_EFE5B0 status=cleaned name=CAI_Hint::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* DeleteEntity_EFE5B0(void* self, unsigned flags)
{
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xbb0);
    return self;
}

// @decomp va=0x140faa130 symbol=DeleteEntity_FAA130 status=cleaned name=CProjectile::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* DeleteEntity_FAA130(void* self, unsigned flags)
{
    Destroy_140FAA1A0(self);
    FreeEntity(self, flags, 0x24a0);
    return self;
}

// @decomp va=0x140ffacb0 symbol=DeleteEntity_FFACB0 status=cleaned name=CWeaponX::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* DeleteEntity_FFACB0(void* self, unsigned flags)
{
    Destroy_140FFAD20(self);
    FreeEntity(self, flags, 0x2a80);
    return self;
}

// @decomp va=0x14102d670 symbol=DeleteEntity_02D670 status=cleaned name=CNPC_Pilot::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* DeleteEntity_02D670(void* self, unsigned flags)
{
    Destroy_140D859C0(self);
    FreeEntity(self, flags, 0x6aa0);
    return self;
}
