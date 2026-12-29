// Shared deleting destructors for engine, network message, and shared objects.
#include "entity_release.h"

static FORCEINLINE void FreeAligned(void* self, unsigned flags, size_t size)
{
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            // The aligned block stores the original allocation just before its payload.
            void* base = reinterpret_cast<void**>(reinterpret_cast<u64>(self) & ~7ull)[-1];
            FreeFromAllocator(base);
        }
        else
            FreeSized_1401B3280(self, size);
    }
}

static FORCEINLINE void FreeChecked(void* self, unsigned flags, size_t size)
{
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!self)
                return;
            FreeFromAllocator(self);
        }
        else
            FreeSized_1401B3280(self, size);
    }
}

extern "C" const u8 VTable_141326298[];
extern "C" const u8 VTable_141329E00[];
extern "C" const u8 VTable_1414BE6F0[];
extern "C" const u8 VTable_1414DB6E8[];
extern "C" const u8 VTable_1414EE778[];
extern "C" const u8 VTable_1414F5068[];
extern "C" const u8 VTable_141510548[];
extern "C" const u8 VTable_141517948[];
extern "C" const u8 VTable_14151F250[];
extern "C" const u8 VTable_141521878[];
extern "C" const u8 VTable_14153A790[];
extern "C" const u8 VTable_1415562B0[];
extern "C" const u8 VTable_1415A2288[];
extern "C" const u8 VTable_1415A73E0[];
extern "C" void Destroy_1401FB290(void*);
extern "C" void Destroy_1402BD570(void*);
extern "C" void Destroy_1402D1230(void*);
extern "C" void Destroy_1403532C0(void*);
extern "C" void Destroy_1404C3050(void*);
extern "C" void Destroy_1405DD520(void*);
extern "C" void Destroy_1405EB920(void*);
extern "C" void Destroy_1405EC050(void*);
extern "C" void Destroy_140616890(void*);
extern "C" void Destroy_1406F0B70(void*);
extern "C" void Destroy_140802180(void*);
extern "C" void Destroy_1408AD630(void*);
extern "C" void Destroy_140B87360(void*);
extern "C" void Destroy_140CC5120(void*);
extern "C" void Destroy_140CE49C0(void*);
extern "C" void Destroy_140D0D0C0(void*);
extern "C" void Destroy_140E26BD0(void*);
extern "C" void Destroy_140FAA1A0(void*);

// @decomp va=0x1401fb380 symbol=ReleaseObject_1401FB380 status=cleaned name=CLC_ClaimClientSidePickup::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* ReleaseObject_1401FB380(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x30);
    return self;
}

// @decomp va=0x1402022d0 symbol=ReleaseObject_1402022D0 status=cleaned name=CLC_ClientSayText::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402022D0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x128);
    return self;
}

// @decomp va=0x1402297d0 symbol=ReleaseObject_1402297D0 status=cleaned name=ReleaseObject_1402297D0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402297D0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x90);
    return self;
}

// @decomp va=0x1402705c0 symbol=ReleaseObject_1402705C0 status=cleaned name=ReleaseObject_1402705C0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402705C0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x88);
    return self;
}

// @decomp va=0x1402bab80 symbol=ReleaseObject_1402BAB80 status=cleaned name=CLC_AntiCheat::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402BAB80(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x130);
    return self;
}

// @decomp va=0x1402bac20 symbol=ReleaseObject_1402BAC20 status=cleaned name=CLC_AntiCheatChallenge::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402BAC20(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0xa0);
    return self;
}

// @decomp va=0x1402bafb0 symbol=ReleaseObject_1402BAFB0 status=cleaned name=ReleaseObject_1402BAFB0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402BAFB0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x28);
    return self;
}

// @decomp va=0x1402d0650 symbol=ReleaseObject_1402D0650 status=cleaned name=NET_StringCmd::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D0650(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x428);
    return self;
}

// @decomp va=0x1402d0700 symbol=ReleaseObject_1402D0700 status=cleaned name=SVC_FixAngle::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D0700(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x38);
    return self;
}

// @decomp va=0x1402d0790 symbol=ReleaseObject_1402D0790 status=cleaned name=NET_SignonState::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D0790(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0xb0);
    return self;
}

// @decomp va=0x1402d08c0 symbol=ReleaseObject_1402D08C0 status=cleaned name=CLC_SetPlaylistVarOverride::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D08C0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x120);
    return self;
}

// @decomp va=0x1402d0950 symbol=ReleaseObject_1402D0950 status=cleaned name=SVC_Print::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D0950(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x830);
    return self;
}

// @decomp va=0x1402d0a00 symbol=ReleaseObject_1402D0A00 status=cleaned name=SVC_DatatableChecksum::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D0A00(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x228);
    return self;
}

// @decomp va=0x1402d0b60 symbol=ReleaseObject_1402D0B60 status=cleaned name=SVC_PersistenceDefFile::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D0B60(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x78);
    return self;
}

// @decomp va=0x1402d0c50 symbol=ReleaseObject_1402D0C50 status=cleaned name=SVC_PersistenceBaseline::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D0C50(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x18030);
    return self;
}

// @decomp va=0x1402d0d00 symbol=ReleaseObject_1402D0D00 status=cleaned name=SVC_PersistenceUpdateVar::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D0D00(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x138);
    return self;
}

// @decomp va=0x1402d0f90 symbol=ReleaseObject_1402D0F90 status=cleaned name=SVC_Playlists::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D0F90(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x7d030);
    return self;
}

// @decomp va=0x1402d1030 symbol=ReleaseObject_1402D1030 status=cleaned name=SVC_VoiceData::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D1030(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x70);
    return self;
}

// @decomp va=0x1402d1120 symbol=ReleaseObject_1402D1120 status=cleaned name=SVC_GrantClientSidePickup::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D1120(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x40);
    return self;
}

// @decomp va=0x1402d3430 symbol=ReleaseObject_1402D3430 status=cleaned name=SVC_ServerInfo::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D3430(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x828);
    return self;
}

// @decomp va=0x1402d3490 symbol=ReleaseObject_1402D3490 status=cleaned name=SVC_Snapshot::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D3490(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0xd8);
    return self;
}

// @decomp va=0x1402d6730 symbol=ReleaseObject_1402D6730 status=cleaned name=CLC_PersistenceRequestSave::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D6730(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x20);
    return self;
}

// @decomp va=0x140302600 symbol=ReleaseObject_140302600 status=cleaned name=CLC_DurangoVoiceData::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_140302600(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x98);
    return self;
}

// @decomp va=0x1403026c0 symbol=ReleaseObject_1403026C0 status=cleaned name=CLC_PersistenceClientToken::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1403026C0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x430);
    return self;
}

// @decomp va=0x1403063e0 symbol=ReleaseObject_1403063E0 status=cleaned name=CLC_FileCRCCheck::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1403063E0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x230);
    return self;
}

// @decomp va=0x1403552b0 symbol=ReleaseObject_1403552B0 status=cleaned name=SVC_PlaylistChange::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1403552B0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x60);
    return self;
}

// @decomp va=0x140359940 symbol=ReleaseObject_140359940 status=cleaned name=SVC_CreateStringTable::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_140359940(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141329E00;
    FreeEntity(self, flags, 0x1b0);
    return self;
}

// @decomp va=0x140c96350 symbol=ReleaseObject_140C96350 status=cleaned name=CAI_Component::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140C96350(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141510548;
    FreeEntity(self, flags, 0x10);
    return self;
}

// @decomp va=0x140e85cc0 symbol=ReleaseObject_140E85CC0 status=cleaned name=CAI_TacticalServices::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* ReleaseObject_140E85CC0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141510548;
    FreeEntity(self, flags, 0x50);
    return self;
}

// @decomp va=0x140f05980 symbol=ReleaseObject_140F05980 status=cleaned name=CAI_MoveProbe::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* ReleaseObject_140F05980(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141510548;
    FreeEntity(self, flags, 0x30);
    return self;
}

// @decomp va=0x140f0b4d0 symbol=ReleaseObject_140F0B4D0 status=cleaned name=CAI_MoveAndShootOverlay::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* ReleaseObject_140F0B4D0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141510548;
    FreeEntity(self, flags, 0x20);
    return self;
}

// @decomp va=0x1401f6070 symbol=ReleaseObject_1401F6070 status=cleaned name=CDataCacheSection::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* ReleaseObject_1401F6070(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141326298;
    FreeAligned(self, flags, 0x90);
    return self;
}

// @decomp va=0x140aa8b40 symbol=ReleaseObject_140AA8B40 status=cleaned name=C_ParticleOperatorInstance::vfunc_47 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AA8B40(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x70);
    return self;
}

// @decomp va=0x140aace70 symbol=ReleaseObject_140AACE70 status=cleaned name=ReleaseObject_140AACE70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AACE70(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x88);
    return self;
}

// @decomp va=0x140aacef0 symbol=ReleaseObject_140AACEF0 status=cleaned name=C_OP_WorldTraceConstraint::vfunc_47 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AACEF0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x130);
    return self;
}

// @decomp va=0x140aacf70 symbol=ReleaseObject_140AACF70 status=cleaned name=ReleaseObject_140AACF70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AACF70(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x78);
    return self;
}

// @decomp va=0x140aacff0 symbol=ReleaseObject_140AACFF0 status=cleaned name=ReleaseObject_140AACFF0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AACFF0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x90);
    return self;
}

// @decomp va=0x140aad070 symbol=ReleaseObject_140AAD070 status=cleaned name=ReleaseObject_140AAD070 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AAD070(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x98);
    return self;
}

// @decomp va=0x140ac84d0 symbol=ReleaseObject_140AC84D0 status=cleaned name=ReleaseObject_140AC84D0 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AC84D0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x100);
    return self;
}

// @decomp va=0x140ac8550 symbol=ReleaseObject_140AC8550 status=cleaned name=ReleaseObject_140AC8550 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AC8550(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0xa0);
    return self;
}

// @decomp va=0x140ac85d0 symbol=ReleaseObject_140AC85D0 status=cleaned name=C_INIT_DistanceToCPInit::vfunc_47 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AC85D0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x128);
    return self;
}

// @decomp va=0x140ac8650 symbol=ReleaseObject_140AC8650 status=cleaned name=C_INIT_RemapCPtoVector::vfunc_47 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AC8650(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0xc0);
    return self;
}

// @decomp va=0x140ac86d0 symbol=ReleaseObject_140AC86D0 status=cleaned name=ReleaseObject_140AC86D0 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AC86D0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x80);
    return self;
}

// @decomp va=0x140ac8750 symbol=ReleaseObject_140AC8750 status=cleaned name=ReleaseObject_140AC8750 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AC8750(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0xb0);
    return self;
}

// @decomp va=0x140ac87d0 symbol=ReleaseObject_140AC87D0 status=cleaned name=ReleaseObject_140AC87D0 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AC87D0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0xb8);
    return self;
}

// @decomp va=0x140ac8850 symbol=ReleaseObject_140AC8850 status=cleaned name=ReleaseObject_140AC8850 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AC8850(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0xa8);
    return self;
}

// @decomp va=0x140ac88d0 symbol=ReleaseObject_140AC88D0 status=cleaned name=C_INIT_CreateWithinSphere::vfunc_47 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AC88D0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0xd0);
    return self;
}

// @decomp va=0x140ac8950 symbol=ReleaseObject_140AC8950 status=cleaned name=C_INIT_PositionPlaceOnGround::vfunc_47 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AC8950(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x110);
    return self;
}

// @decomp va=0x140ac89d0 symbol=ReleaseObject_140AC89D0 status=cleaned name=C_INIT_SetHitboxToModel::vfunc_47 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AC89D0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x118);
    return self;
}

// @decomp va=0x140aeaf10 symbol=ReleaseObject_140AEAF10 status=cleaned name=ReleaseObject_140AEAF10 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AEAF10(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x120);
    return self;
}

// @decomp va=0x140aeaf90 symbol=ReleaseObject_140AEAF90 status=cleaned name=C_OP_ModelCull::vfunc_47 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AEAF90(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0xf8);
    return self;
}

// @decomp va=0x140aeb010 symbol=ReleaseObject_140AEB010 status=cleaned name=C_OP_OscillateVector::vfunc_47 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AEB010(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0xc8);
    return self;
}

// @decomp va=0x140aeb090 symbol=ReleaseObject_140AEB090 status=cleaned name=C_OP_ControlpointLight::vfunc_47 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AEB090(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x310);
    return self;
}

// @decomp va=0x140aeb110 symbol=ReleaseObject_140AEB110 status=cleaned name=C_OP_GraphScalar::vfunc_47 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AEB110(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x228);
    return self;
}

// @decomp va=0x140aeb190 symbol=ReleaseObject_140AEB190 status=cleaned name=C_OP_GraphVector::vfunc_47 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AEB190(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x3e8);
    return self;
}

// @decomp va=0x140afcdc0 symbol=ReleaseObject_140AFCDC0 status=cleaned name=C_OP_RenderModels::vfunc_47 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AFCDC0(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0x418);
    return self;
}

// @decomp va=0x140afce40 symbol=ReleaseObject_140AFCE40 status=cleaned name=C_OP_RenderSpritesTrail::vfunc_47 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140AFCE40(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414BE6F0;
    FreeAligned(self, flags, 0xe8);
    return self;
}

// @decomp va=0x1406258d0 symbol=ReleaseObject_1406258D0 status=cleaned name=C_BaseHelicopter::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* ReleaseObject_1406258D0(void* self, unsigned flags)
{
    Destroy_1408AD630(static_cast<u8*>(self) + 0x1a40);
    Destroy_1405DD520(self);
    FreeEntity(self, flags, 0x1a80);
    return self;
}

// @decomp va=0x140626420 symbol=ReleaseObject_140626420 status=cleaned name=C_ViewmodelAttachmentModel::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* ReleaseObject_140626420(void* self, unsigned flags)
{
    Destroy_1405EC050(static_cast<u8*>(self) + 0x1308);
    Destroy_1405EB920(self);
    FreeEntity(self, flags, 0x14c0);
    return self;
}

// @decomp va=0x140631190 symbol=ReleaseObject_140631190 status=cleaned name=C_EnvWind::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* ReleaseObject_140631190(void* self, unsigned flags)
{
    Destroy_140802180(static_cast<u8*>(self) + 0xa00);
    Destroy_140616890(self);
    FreeEntity(self, flags, 0xb80);
    return self;
}

// @decomp va=0x14063ea30 symbol=ReleaseObject_14063EA30 status=cleaned name=C_NPC_Dropship::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* ReleaseObject_14063EA30(void* self, unsigned flags)
{
    Destroy_1408AD630(static_cast<u8*>(self) + 0x1a40);
    Destroy_1405DD520(self);
    FreeEntity(self, flags, 0x1ac0);
    return self;
}

// @decomp va=0x140747f10 symbol=ReleaseObject_140747F10 status=cleaned name=CHudTrain::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* ReleaseObject_140747F10(void* self, unsigned flags)
{
    Destroy_1404C3050(static_cast<u8*>(self) + 0x50);
    Destroy_1406F0B70(self);
    FreeEntity(self, flags, 0x2d0);
    return self;
}

// @decomp va=0x140d76370 symbol=ReleaseObject_140D76370 status=cleaned name=CPathTrack::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140D76370(void* self, unsigned flags)
{
    Destroy_140D0D0C0(static_cast<u8*>(self) + 0xb40);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb70);
    return self;
}

// @decomp va=0x140d86190 symbol=ReleaseObject_140D86190 status=cleaned name=CEnvLaser::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140D86190(void* self, unsigned flags)
{
    Destroy_140D0D0C0(static_cast<u8*>(self) + 0xbe8);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xc10);
    return self;
}

// @decomp va=0x140d86210 symbol=ReleaseObject_140D86210 status=cleaned name=CEnvBeam::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140D86210(void* self, unsigned flags)
{
    Destroy_140D0D0C0(static_cast<u8*>(self) + 0xc20);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xc50);
    return self;
}

// @decomp va=0x140d86290 symbol=ReleaseObject_140D86290 status=cleaned name=CEnvWind::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140D86290(void* self, unsigned flags)
{
    Destroy_140B87360(static_cast<u8*>(self) + 0xb10);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xce0);
    return self;
}

// @decomp va=0x140d8f210 symbol=ReleaseObject_140D8F210 status=cleaned name=ReleaseObject_140D8F210 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140D8F210(void* self, unsigned flags)
{
    Destroy_140D0D0C0(static_cast<u8*>(self) + 0xb10);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0x2350);
    return self;
}

// @decomp va=0x140e2bb60 symbol=ReleaseObject_140E2BB60 status=cleaned name=CTriggerCamera::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140E2BB60(void* self, unsigned flags)
{
    Destroy_140D0D0C0(static_cast<u8*>(self) + 0xb88);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xbb0);
    return self;
}

// @decomp va=0x140e31ac0 symbol=ReleaseObject_140E31AC0 status=cleaned name=CTriggerCylinder::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140E31AC0(void* self, unsigned flags)
{
    Destroy_140D0D0C0(static_cast<u8*>(self) + 0xce0);
    Destroy_140E26BD0(self);
    FreeEntity(self, flags, 0xd20);
    return self;
}

// @decomp va=0x140e31b40 symbol=ReleaseObject_140E31B40 status=cleaned name=CTriggerRemove::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140E31B40(void* self, unsigned flags)
{
    Destroy_140D0D0C0(static_cast<u8*>(self) + 0xce0);
    Destroy_140E26BD0(self);
    FreeEntity(self, flags, 0xd10);
    return self;
}

// @decomp va=0x140e33220 symbol=ReleaseObject_140E33220 status=cleaned name=CTriggerCylinderHeavy::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140E33220(void* self, unsigned flags)
{
    Destroy_140D0D0C0(static_cast<u8*>(self) + 0xce0);
    Destroy_140E26BD0(self);
    FreeEntity(self, flags, 0xd70);
    return self;
}

// @decomp va=0x140e604f0 symbol=ReleaseObject_140E604F0 status=cleaned name=CTriggerProximity::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140E604F0(void* self, unsigned flags)
{
    Destroy_140D0D0C0(static_cast<u8*>(self) + 0xcf8);
    Destroy_140E26BD0(self);
    FreeEntity(self, flags, 0xd20);
    return self;
}

// @decomp va=0x140e60d30 symbol=ReleaseObject_140E60D30 status=cleaned name=CPhysExplosion::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140E60D30(void* self, unsigned flags)
{
    Destroy_140D0D0C0(static_cast<u8*>(self) + 0xb30);
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb60);
    return self;
}

// @decomp va=0x140fe0150 symbol=ReleaseObject_140FE0150 status=cleaned name=CCrossbowBolt::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ReleaseObject_140FE0150(void* self, unsigned flags)
{
    Destroy_140D0D0C0(static_cast<u8*>(self) + 0x24d0);
    Destroy_140FAA1A0(self);
    FreeEntity(self, flags, 0x2510);
    return self;
}

// @decomp va=0x140b69910 symbol=ReleaseObject_140B69910 status=cleaned name=CBaseViewModel::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void* ReleaseObject_140B69910(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414DB6E8;
    Destroy_140CC5120(self);
    FreeEntity(self, flags, 0x15d0);
    return self;
}

// @decomp va=0x140c31a10 symbol=ReleaseObject_140C31A10 status=cleaned name=CSpriteOriented::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140C31A10(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414EE778;
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb70);
    return self;
}

// @decomp va=0x140c3b390 symbol=ReleaseObject_140C3B390 status=cleaned name=CTriggerSlip::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140C3B390(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1414F5068;
    Destroy_140E26BD0(self);
    FreeEntity(self, flags, 0xd00);
    return self;
}

// @decomp va=0x140d35c10 symbol=ReleaseObject_140D35C10 status=cleaned name=CEntityDissolve::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140D35C10(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141521878;
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb50);
    return self;
}

// @decomp va=0x140d6a850 symbol=ReleaseObject_140D6A850 status=cleaned name=CFuncBrush::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140D6A850(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_141517948;
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb30);
    return self;
}

// @decomp va=0x140d73f90 symbol=ReleaseObject_140D73F90 status=cleaned name=CParticleSystem::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140D73F90(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_14151F250;
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xbe0);
    return self;
}

// @decomp va=0x140def570 symbol=ReleaseObject_140DEF570 status=cleaned name=CPostProcessController::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140DEF570(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_14153A790;
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb30);
    return self;
}

// @decomp va=0x140e0ad00 symbol=ReleaseObject_140E0AD00 status=cleaned name=CImportantOnEntSound::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* ReleaseObject_140E0AD00(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1415562B0;
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb40);
    return self;
}

// @decomp va=0x140f92630 symbol=ReleaseObject_140F92630 status=cleaned name=CPredictedFirstPersonProxy::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ReleaseObject_140F92630(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1415A73E0;
    Destroy_140CC5120(self);
    FreeEntity(self, flags, 0x1240);
    return self;
}

// @decomp va=0x140f93240 symbol=ReleaseObject_140F93240 status=cleaned name=CFirstPersonProxy::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ReleaseObject_140F93240(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1415A73E0;
    Destroy_140CC5120(self);
    FreeEntity(self, flags, 0x1220);
    return self;
}

// @decomp va=0x140fb1970 symbol=ReleaseObject_140FB1970 status=cleaned name=CScriptTraceVolume::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* ReleaseObject_140FB1970(void* self, unsigned flags)
{
    *static_cast<const void**>(self) = VTable_1415A2288;
    Destroy_140CE49C0(self);
    FreeEntity(self, flags, 0xb40);
    return self;
}

// @decomp va=0x1401fb210 symbol=ReleaseObject_1401FB210 status=cleaned name=NET_SetConVar::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void* ReleaseObject_1401FB210(void* self, unsigned flags)
{
    Destroy_1401FB290(self);
    FreeChecked(self, flags, 0x40);
    return self;
}

// @decomp va=0x1402bd4f0 symbol=ReleaseObject_1402BD4F0 status=cleaned name=SVC_ClassInfo::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402BD4F0(void* self, unsigned flags)
{
    Destroy_1402BD570(self);
    FreeChecked(self, flags, 0x50);
    return self;
}

// @decomp va=0x1402d0df0 symbol=ReleaseObject_1402D0DF0 status=cleaned name=SVC_DLCNotifyOwnership::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D0DF0(void* self, unsigned flags)
{
    Destroy_1402BD570(self);
    FreeChecked(self, flags, 0x48);
    return self;
}

// @decomp va=0x1402d11b0 symbol=ReleaseObject_1402D11B0 status=cleaned name=SVC_UserMessage::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_1402D11B0(void* self, unsigned flags)
{
    Destroy_1402D1230(self);
    FreeChecked(self, flags, 0xa8);
    return self;
}

// @decomp va=0x140353240 symbol=ReleaseObject_140353240 status=cleaned name=Base_CmdKeyValues::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_140353240(void* self, unsigned flags)
{
    Destroy_1403532C0(self);
    FreeChecked(self, flags, 0x20);
    return self;
}

// @decomp va=0x140353780 symbol=ReleaseObject_140353780 status=cleaned name=CLC_CmdKeyValues::vfunc_0 subsys=network
extern "C" DECOMP_NOINLINE void* ReleaseObject_140353780(void* self, unsigned flags)
{
    Destroy_1403532C0(self);
    FreeChecked(self, flags, 0x28);
    return self;
}
