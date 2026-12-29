// Shared entity scalar deleting destructors calling class teardown and free helpers.
#include "entity_release.h"

extern "C" const u8 VTable_1413C9F98[];
extern "C" const u8 VTable_1413CA780[];
extern "C" const u8 VTable_1413CAAC0[];
extern "C" const u8 VTable_1413CD498[];
extern "C" const u8 VTable_1413CEF90[];
extern "C" const u8 VTable_1413D3FB8[];
extern "C" const u8 VTable_1413D47C8[];
extern "C" const u8 VTable_1413D6280[];
extern "C" const u8 VTable_1413D7938[];
extern "C" const u8 VTable_1413D84F8[];
extern "C" const u8 VTable_1413DAB80[];
extern "C" const u8 VTable_1413DAE98[];
extern "C" const u8 VTable_1413DB010[];
extern "C" const u8 VTable_1413DB5A0[];
extern "C" const u8 VTable_1413DC9A8[];
extern "C" const u8 VTable_1413DD5B8[];
extern "C" const u8 VTable_1413DDED8[];
extern "C" const u8 VTable_1413DED78[];
extern "C" const u8 VTable_1413E2B48[];
extern "C" const u8 VTable_1413E2C10[];
extern "C" const u8 VTable_1413E61A8[];
extern "C" const u8 VTable_1413E6AD8[];
extern "C" const u8 VTable_1413E7F88[];
extern "C" const u8 VTable_1413E91E8[];
extern "C" const u8 VTable_1413EA460[];
extern "C" const u8 VTable_1413EAD48[];
extern "C" const u8 VTable_1413EF608[];
extern "C" const u8 VTable_1413F4FA8[];
extern "C" const u8 VTable_1413F6328[];
extern "C" const u8 VTable_1413F9E58[];
extern "C" const u8 VTable_1413FA770[];
extern "C" const u8 VTable_1413FB440[];
extern "C" const u8 VTable_1413FC078[];
extern "C" const u8 VTable_1413FD898[];
extern "C" const u8 VTable_1413FEBA0[];
extern "C" const u8 VTable_1413FF748[];
extern "C" const u8 VTable_141425568[];
extern "C" const u8 VTable_1414255A0[];
extern "C" const u8 VTable_1414261A8[];
extern "C" const u8 VTable_141426A40[];
extern "C" const u8 VTable_14142AE18[];
extern "C" const u8 VTable_14142AF90[];
extern "C" const u8 VTable_14142B1D8[];
extern "C" const u8 VTable_141445D98[];
extern "C" const u8 VTable_141446130[];
extern "C" const u8 VTable_141446C88[];
extern "C" const u8 VTable_141448608[];
extern "C" const u8 VTable_14144A5B8[];
extern "C" const u8 VTable_14144AEB8[];
extern "C" const u8 VTable_14144BF00[];
extern "C" const u8 VTable_14144C9C0[];
extern "C" const u8 VTable_14144C9F0[];
extern "C" const u8 VTable_14144CB68[];
extern "C" const u8 VTable_14144CED8[];
extern "C" const u8 VTable_14144EC20[];
extern "C" const u8 VTable_141451430[];
extern "C" const u8 VTable_1414521B0[];
extern "C" const u8 VTable_1414523B0[];
extern "C" const u8 VTable_1414AA1B0[];
extern "C" const u8 VTable_1414AD3B0[];
extern "C" const u8 VTable_1414AFDC8[];
extern "C" const u8 VTable_1414AFEE0[];
extern "C" const u8 VTable_1414AFF68[];
extern "C" const u8 VTable_1414B0070[];
extern "C" const u8 VTable_1414B0390[];
extern "C" const u8 VTable_1414B0B58[];
extern "C" const u8 VTable_1414B0F68[];
extern "C" const u8 VTable_1414B2080[];
extern "C" const u8 VTable_141516FB0[];
extern "C" const u8 VTable_14151A0B0[];
extern "C" const u8 VTable_1415254E0[];
extern "C" const u8 VTable_141526F30[];
extern "C" const u8 VTable_141543B08[];
extern "C" const u8 VTable_14154D010[];
extern "C" const u8 VTable_141565260[];
extern "C" const u8 VTable_1415930F8[];
extern "C" const u8 VTable_141595950[];
extern "C" const u8 VTable_141596F08[];
extern "C" const u8 VTable_141599368[];
extern "C" const u8 VTable_1415993E0[];
extern "C" const u8 VTable_14159ADB8[];
extern "C" void Destroy_1405EB920(void*);
extern "C" void Destroy_140616890(void*);
extern "C" void Destroy_140692980(void*);
extern "C" void Destroy_1407D76A0(void*);
extern "C" void Destroy_1409C8FE0(void*);
extern "C" void Destroy_1409E3E40(void*);
extern "C" void Destroy_140CC5120(void*);
extern "C" void Destroy_140CE49C0(void*);
extern "C" void Destroy_140D0D0C0(void*);
extern "C" void Destroy_140D2C8D0(void*);
extern "C" void Destroy_140DED2D0(void*);
extern "C" void Destroy_140DF8620(void*);
extern "C" void Destroy_140E26BD0(void*);
extern "C" void Destroy_140E81700(void*);
extern "C" void Destroy_140EB8230(void*);

// @decomp va=0x1405b9010 symbol=DestroyEntity_1405B9010 status=cleaned name=C_DynamicPropLightweight::vfunc_1 subsys=physics
extern "C" DECOMP_NOINLINE void* DestroyEntity_1405B9010(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_1413D47C8;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_1413E7F88;
    *reinterpret_cast<const u8**>(self + 0x18) = VTable_1413C9F98;
    *reinterpret_cast<const u8**>(self + 0x20) = VTable_1413D84F8;
    *reinterpret_cast<const u8**>(self + 0x28) = VTable_1413E6AD8;
    Destroy_140692980(self);
    FreeEntity(self, flags, 0x1340);
    return self;
}

// @decomp va=0x1406334a0 symbol=DestroyEntity_1406334A0 status=cleaned name=C_CascadeLight::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DestroyEntity_1406334A0(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_1413CD498;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_1413DB5A0;
    *reinterpret_cast<const u8**>(self + 0x18) = VTable_1413DB010;
    *reinterpret_cast<const u8**>(self + 0x20) = VTable_1413CA780;
    *reinterpret_cast<const u8**>(self + 0x28) = VTable_1413EA460;
    Destroy_140616890(self);
    FreeEntity(self, flags, 0xb80);
    return self;
}

// @decomp va=0x14063dd00 symbol=DestroyEntity_14063DD00 status=cleaned name=C_MovieDisplay::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DestroyEntity_14063DD00(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_1413E2C10;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_1413DAE98;
    *reinterpret_cast<const u8**>(self + 0x18) = VTable_1413E2B48;
    *reinterpret_cast<const u8**>(self + 0x20) = VTable_1413D3FB8;
    *reinterpret_cast<const u8**>(self + 0x28) = VTable_1413D6280;
    Destroy_140616890(self);
    FreeEntity(self, flags, 0xb80);
    return self;
}

// @decomp va=0x140647d70 symbol=DestroyEntity_140647D70 status=cleaned name=C_PhysBox::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DestroyEntity_140647D70(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_1413E91E8;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_1413DAB80;
    *reinterpret_cast<const u8**>(self + 0x18) = VTable_1413EAD48;
    *reinterpret_cast<const u8**>(self + 0x20) = VTable_1413CAAC0;
    *reinterpret_cast<const u8**>(self + 0x28) = VTable_1413D7938;
    Destroy_140616890(self);
    FreeEntity(self, flags, 0xa40);
    return self;
}

// @decomp va=0x140648b30 symbol=DestroyEntity_140648B30 status=cleaned name=C_StatueProp::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DestroyEntity_140648B30(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_1413E61A8;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_1413CEF90;
    *reinterpret_cast<const u8**>(self + 0x18) = VTable_1413DDED8;
    *reinterpret_cast<const u8**>(self + 0x20) = VTable_1413DC9A8;
    *reinterpret_cast<const u8**>(self + 0x28) = VTable_1413DED78;
    *reinterpret_cast<const u8**>(self + 0x1300) = VTable_1413DD5B8;
    Destroy_1405EB920(self);
    FreeEntity(self, flags, 0x13c0);
    return self;
}

// @decomp va=0x1406db2c0 symbol=DestroyEntity_1406DB2C0 status=cleaned name=C_TweakLight::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DestroyEntity_1406DB2C0(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_1413FD898;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_1413F6328;
    *reinterpret_cast<const u8**>(self + 0x18) = VTable_1413F4FA8;
    *reinterpret_cast<const u8**>(self + 0x20) = VTable_1413FEBA0;
    *reinterpret_cast<const u8**>(self + 0x28) = VTable_1413FB440;
    Destroy_140616890(self);
    FreeEntity(self, flags, 0xa80);
    return self;
}

// @decomp va=0x1406e57a0 symbol=DestroyEntity_1406E57A0 status=cleaned name=C_World::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DestroyEntity_1406E57A0(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_1413EF608;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_1413FC078;
    *reinterpret_cast<const u8**>(self + 0x18) = VTable_1413F9E58;
    *reinterpret_cast<const u8**>(self + 0x20) = VTable_1413FA770;
    *reinterpret_cast<const u8**>(self + 0x28) = VTable_1413FF748;
    Destroy_140616890(self);
    FreeEntity(self, flags, 0xbc0);
    return self;
}

// @decomp va=0x140738990 symbol=DestroyEntity_140738990 status=cleaned name=C_PhysPropClientside::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DestroyEntity_140738990(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_1414255A0;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_14142AE18;
    *reinterpret_cast<const u8**>(self + 0x18) = VTable_14142AF90;
    *reinterpret_cast<const u8**>(self + 0x20) = VTable_141425568;
    *reinterpret_cast<const u8**>(self + 0x28) = VTable_14142B1D8;
    *reinterpret_cast<const u8**>(self + 0x1300) = VTable_141426A40;
    *reinterpret_cast<const u8**>(self + 0x1308) = VTable_1414261A8;
    Destroy_1407D76A0(self);
    Destroy_1405EB920(self);
    FreeEntity(self, flags, 0x13c0);
    return self;
}

// @decomp va=0x1407e1920 symbol=DestroyEntity_1407E1920 status=cleaned name=C_BaseGrenade::vfunc_1 subsys=animation
extern "C" DECOMP_NOINLINE void* DestroyEntity_1407E1920(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_14144AEB8;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_14144C9F0;
    *reinterpret_cast<const u8**>(self + 0x18) = VTable_14144CB68;
    *reinterpret_cast<const u8**>(self + 0x20) = VTable_141445D98;
    *reinterpret_cast<const u8**>(self + 0x28) = VTable_141448608;
    Destroy_1409E3E40(self);
    FreeEntity(self, flags, 0x28c0);
    return self;
}

// @decomp va=0x1407e2b90 symbol=DestroyEntity_1407E2B90 status=cleaned name=C_BaseViewModel::vfunc_1 subsys=animation
extern "C" DECOMP_NOINLINE void* DestroyEntity_1407E2B90(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_141446C88;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_14144A5B8;
    *reinterpret_cast<const u8**>(self + 0x18) = VTable_141446130;
    *reinterpret_cast<const u8**>(self + 0x20) = VTable_14144BF00;
    *reinterpret_cast<const u8**>(self + 0x28) = VTable_14144C9C0;
    Destroy_1405EB920(self);
    FreeEntity(self, flags, 0x4c40);
    return self;
}

// @decomp va=0x1408a58f0 symbol=DestroyEntity_1408A58F0 status=cleaned name=C_TriggerSlip::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DestroyEntity_1408A58F0(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_1414523B0;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_14144EC20;
    *reinterpret_cast<const u8**>(self + 0x18) = VTable_1414521B0;
    *reinterpret_cast<const u8**>(self + 0x20) = VTable_141451430;
    *reinterpret_cast<const u8**>(self + 0x28) = VTable_14144CED8;
    Destroy_140616890(self);
    FreeEntity(self, flags, 0xac0);
    return self;
}

// @decomp va=0x1409c8210 symbol=DestroyEntity_1409C8210 status=cleaned name=C_PredictedFirstPersonProxy::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* DestroyEntity_1409C8210(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_1414AD3B0;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_1414B0070;
    *reinterpret_cast<const u8**>(self + 0x18) = VTable_1414B0B58;
    *reinterpret_cast<const u8**>(self + 0x20) = VTable_1414AFDC8;
    *reinterpret_cast<const u8**>(self + 0x28) = VTable_1414B0F68;
    Destroy_1409C8FE0(self);
    FreeEntity(self, flags, 0x13c0);
    return self;
}

// @decomp va=0x1409ee140 symbol=DestroyEntity_1409EE140 status=cleaned name=C_ScriptTraceVolume::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* DestroyEntity_1409EE140(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_1414B0390;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_1414AA1B0;
    *reinterpret_cast<const u8**>(self + 0x18) = VTable_1414AFF68;
    *reinterpret_cast<const u8**>(self + 0x20) = VTable_1414AFEE0;
    *reinterpret_cast<const u8**>(self + 0x28) = VTable_1414B2080;
    Destroy_140616890(self);
    FreeEntity(self, flags, 0xa40);
    return self;
}

// @decomp va=0x140c94700 symbol=DestroyEntity_140C94700 status=cleaned name=CHealthKit::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140C94700(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_141516FB0;
    Destroy_140D0D0C0(self + 0x1220);
    Destroy_140D0D0C0(self + 0x11f8);
    Destroy_140CC5120(self);
    FreeEntity(self, flags, 0x1260);
    return self;
}

// @decomp va=0x140d704a0 symbol=DestroyEntity_140D704A0 status=cleaned name=CNPC_Gunship::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140D704A0(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_141526F30;
    *reinterpret_cast<const u8**>(self + 0x5960) = VTable_14151A0B0;
    *reinterpret_cast<const u8**>(self + 0x5968) = VTable_1415254E0;
    Destroy_140D2C8D0(self);
    FreeEntity(self, flags, 0x6aa0);
    return self;
}

// @decomp va=0x140d85d80 symbol=DestroyEntity_140D85D80 status=cleaned name=CTriggerBrush::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140D85D80(u8* self, unsigned flags)
{
    Destroy_140D0D0C0(self + 0xb60);
    Destroy_140D0D0C0(self + 0xb38);
    Destroy_140D0D0C0(self + 0xb10);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb90);
    return self;
}

// @decomp va=0x140d85fe0 symbol=DestroyEntity_140D85FE0 status=cleaned name=CFuncMoveLinear::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140D85FE0(u8* self, unsigned flags)
{
    Destroy_140D0D0C0(self + 0xbf0);
    Destroy_140D0D0C0(self + 0xbc8);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xc20);
    return self;
}

// @decomp va=0x140d86070 symbol=DestroyEntity_140D86070 status=cleaned name=CBreakableSurface::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140D86070(u8* self, unsigned flags)
{
    Destroy_140D0D0C0(self + 0xba0);
    Destroy_140D0D0C0(self + 0xb78);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0x11c0);
    return self;
}

// @decomp va=0x140d86100 symbol=DestroyEntity_140D86100 status=cleaned name=CBreakable::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140D86100(u8* self, unsigned flags)
{
    Destroy_140D0D0C0(self + 0xba0);
    Destroy_140D0D0C0(self + 0xb78);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xc10);
    return self;
}

// @decomp va=0x140d8a5c0 symbol=DestroyEntity_140D8A5C0 status=cleaned name=CDynamicPropLightweight::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140D8A5C0(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_141543B08;
    *reinterpret_cast<const u8**>(self + 0x11f0) = VTable_141565260;
    Destroy_140DF8620(self);
    FreeEntity(self, flags, 0x1330);
    return self;
}

// @decomp va=0x140deb250 symbol=DestroyEntity_140DEB250 status=cleaned name=CPointSpotlight::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140DEB250(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_14154D010;
    Destroy_140DED2D0(self);
    Destroy_140D0D0C0(self + 0xb80);
    Destroy_140D0D0C0(self + 0xb58);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xbb0);
    return self;
}

// @decomp va=0x140df1dd0 symbol=DestroyEntity_140DF1DD0 status=cleaned name=CBreakableProp::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140DF1DD0(u8* self, unsigned flags)
{
    Destroy_140D0D0C0(self + 0x1248);
    Destroy_140D0D0C0(self + 0x1220);
    Destroy_140D0D0C0(self + 0x11f8);
    Destroy_140CC5120(self);
    FreeEntity(self, flags, 0x12f0);
    return self;
}

// @decomp va=0x140e60460 symbol=DestroyEntity_140E60460 status=cleaned name=CTriggerImpact::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140E60460(u8* self, unsigned flags)
{
    Destroy_140D0D0C0(self + 0xd20);
    Destroy_140D0D0C0(self + 0xce0);
    Destroy_140E26BD0(self);
    FreeEntity(self, flags, 0xd50);
    return self;
}

// @decomp va=0x140e60650 symbol=DestroyEntity_140E60650 status=cleaned name=CTriggerLook::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140E60650(u8* self, unsigned flags)
{
    Destroy_140D0D0C0(self + 0xd30);
    Destroy_140D0D0C0(self + 0xce0);
    Destroy_140E26BD0(self);
    FreeEntity(self, flags, 0xd60);
    return self;
}

// @decomp va=0x140e606e0 symbol=DestroyEntity_140E606E0 status=cleaned name=CTeamVehicleSpawnPoint::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140E606E0(u8* self, unsigned flags)
{
    Destroy_140D0D0C0(self + 0x2350);
    Destroy_140D0D0C0(self + 0xb10);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0x2380);
    return self;
}

// @decomp va=0x140e607e0 symbol=DestroyEntity_140E607E0 status=cleaned name=CDropPodProp::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140E607E0(u8* self, unsigned flags)
{
    Destroy_140D0D0C0(self + 0x1388);
    Destroy_140D0D0C0(self + 0x1360);
    Destroy_140DF8620(self);
    FreeEntity(self, flags, 0x13b0);
    return self;
}

// @decomp va=0x140e60870 symbol=DestroyEntity_140E60870 status=cleaned name=CDropPoint::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140E60870(u8* self, unsigned flags)
{
    Destroy_140D0D0C0(self + 0xb38);
    Destroy_140D0D0C0(self + 0xb10);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb60);
    return self;
}

// @decomp va=0x140e60900 symbol=DestroyEntity_140E60900 status=cleaned name=CEnvDropZone::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140E60900(u8* self, unsigned flags)
{
    Destroy_140D0D0C0(self + 0xb98);
    Destroy_140D0D0C0(self + 0xb70);
    Destroy_140D0D0C0(self + 0xb48);
    Destroy_140D0D0C0(self + 0xb20);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xbc0);
    return self;
}

// @decomp va=0x140e60db0 symbol=DestroyEntity_140E60DB0 status=cleaned name=CPhysBox::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyEntity_140E60DB0(u8* self, unsigned flags)
{
    Destroy_140D0D0C0(self + 0xce0);
    Destroy_140D0D0C0(self + 0xcb8);
    Destroy_140D0D0C0(self + 0xc90);
    Destroy_140D0D0C0(self + 0xc68);
    Destroy_140D0D0C0(self + 0xc40);
    Destroy_140D0D0C0(self + 0xba0);
    Destroy_140D0D0C0(self + 0xb78);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xd10);
    return self;
}

// @decomp va=0x140ee1e70 symbol=DestroyEntity_140EE1E70 status=cleaned name=CAI_FollowBehavior::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* DestroyEntity_140EE1E70(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_141596F08;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_141599368;
    Destroy_140E81700(self);
    FreeEntity(self, flags, 0x138);
    return self;
}

// @decomp va=0x140eeb880 symbol=DestroyEntity_140EEB880 status=cleaned name=CAI_SearchBehavior::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* DestroyEntity_140EEB880(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_1415993E0;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_14159ADB8;
    Destroy_140E81700(self);
    FreeEntity(self, flags, 0x50);
    return self;
}

// @decomp va=0x140eebae0 symbol=DestroyEntity_140EEBAE0 status=cleaned name=CAI_PatrolBehavior::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* DestroyEntity_140EEBAE0(u8* self, unsigned flags)
{
    *reinterpret_cast<const u8**>(self + 0) = VTable_141595950;
    *reinterpret_cast<const u8**>(self + 0x10) = VTable_1415930F8;
    Destroy_140E81700(self);
    FreeEntity(self, flags, 0x50);
    return self;
}

// @decomp va=0x140f81290 symbol=DestroyEntity_140F81290 status=cleaned name=CInfoPlacementHelper::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* DestroyEntity_140F81290(u8* self, unsigned flags)
{
    Destroy_140D0D0C0(self + 0xb38);
    Destroy_140D0D0C0(self + 0xb10);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb80);
    return self;
}

// @decomp va=0x14103a410 symbol=DestroyEntity_14103A410 status=cleaned name=CNPC_SentryTurret::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* DestroyEntity_14103A410(u8* self, unsigned flags)
{
    Destroy_140D0D0C0(self + 0x66f8);
    Destroy_140D0D0C0(self + 0x66d0);
    Destroy_140D0D0C0(self + 0x66a8);
    Destroy_140EB8230(self);
    FreeEntity(self, flags, 0x6730);
    return self;
}
