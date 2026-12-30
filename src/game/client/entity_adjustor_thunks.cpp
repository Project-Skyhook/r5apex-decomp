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
struct C_TEScriptParticleSystemBase;

extern "C" void* ScalarDeletingDtor_1405ae950(void* self, u32 flags); // 0x1405ae950

// @decomp va=0x1406bd2f0 symbol=CAimAssistTargets_AdjustDtor_1406bd2f0 status=cleaned name=CAimAssistTargets::vfunc_10 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CAimAssistTargets_AdjustDtor_1406bd2f0(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405ae950(AdjustThis<void>(self, 0x8), flags);
}

extern "C" void* DeleteEntity_5B8E90(void* self, u32 flags); // 0x1405b8e90

// @decomp va=0x1406bd2a8 symbol=Shared_AdjustDtor_1406bd2a8 status=cleaned name=Shared_AdjustDtor_1406bd2a8 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Shared_AdjustDtor_1406bd2a8(void* self, u32 flags)
{
    return DeleteEntity_5B8E90(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd4c4 symbol=Shared_AdjustDtor_1406bd4c4 status=cleaned name=Shared_AdjustDtor_1406bd4c4 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Shared_AdjustDtor_1406bd4c4(void* self, u32 flags)
{
    return DeleteEntity_5B8E90(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd194 symbol=Shared_AdjustDtor_1406bd194 status=cleaned name=Shared_AdjustDtor_1406bd194 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Shared_AdjustDtor_1406bd194(void* self, u32 flags)
{
    return DeleteEntity_5B8E90(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd3e0 symbol=Shared_AdjustDtor_1406bd3e0 status=cleaned name=Shared_AdjustDtor_1406bd3e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Shared_AdjustDtor_1406bd3e0(void* self, u32 flags)
{
    return DeleteEntity_5B8E90(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1405b8f60(void* self, u32 flags); // 0x1405b8f60

// @decomp va=0x1406bd11c symbol=Shared_AdjustDtor_1406bd11c status=cleaned name=Shared_AdjustDtor_1406bd11c subsys=client_entities
extern "C" DECOMP_NOINLINE void* Shared_AdjustDtor_1406bd11c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405b8f60(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd140 symbol=Shared_AdjustDtor_1406bd140 status=cleaned name=Shared_AdjustDtor_1406bd140 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Shared_AdjustDtor_1406bd140(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405b8f60(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd38c symbol=Shared_AdjustDtor_1406bd38c status=cleaned name=Shared_AdjustDtor_1406bd38c subsys=client_entities
extern "C" DECOMP_NOINLINE void* Shared_AdjustDtor_1406bd38c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405b8f60(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd104 symbol=Shared_AdjustDtor_1406bd104 status=cleaned name=Shared_AdjustDtor_1406bd104 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Shared_AdjustDtor_1406bd104(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405b8f60(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1405b9010(void* self, u32 flags); // 0x1405b9010

// @decomp va=0x1406bd698 symbol=C_DynamicPropLightweight_AdjustDtor_1406bd698 status=cleaned name=C_DynamicPropLightweight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_DynamicPropLightweight_AdjustDtor_1406bd698(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405b9010(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd890 symbol=C_DynamicPropLightweight_AdjustDtor_1406bd890 status=cleaned name=C_DynamicPropLightweight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_DynamicPropLightweight_AdjustDtor_1406bd890(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405b9010(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd29c symbol=C_DynamicPropLightweight_AdjustDtor_1406bd29c status=cleaned name=C_DynamicPropLightweight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_DynamicPropLightweight_AdjustDtor_1406bd29c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405b9010(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd4b8 symbol=C_DynamicPropLightweight_AdjustDtor_1406bd4b8 status=cleaned name=C_DynamicPropLightweight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_DynamicPropLightweight_AdjustDtor_1406bd4b8(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405b9010(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1405b9100(void* self, u32 flags); // 0x1405b9100

// @decomp va=0x1406bd1d0 symbol=C_ShieldProp_AdjustDtor_1406bd1d0 status=cleaned name=C_ShieldProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ShieldProp_AdjustDtor_1406bd1d0(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405b9100(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd338 symbol=C_ShieldProp_AdjustDtor_1406bd338 status=cleaned name=C_ShieldProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ShieldProp_AdjustDtor_1406bd338(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405b9100(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd548 symbol=C_ShieldProp_AdjustDtor_1406bd548 status=cleaned name=C_ShieldProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ShieldProp_AdjustDtor_1406bd548(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405b9100(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd734 symbol=C_DeathBoxProp_AdjustDtor_1406bd734 status=cleaned name=C_DeathBoxProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_DeathBoxProp_AdjustDtor_1406bd734(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405b9100(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1405dd4b0(void* self, u32 flags); // 0x1405dd4b0

// @decomp va=0x1406bd878 symbol=C_AI_BaseNPC_AdjustDtor_1406bd878 status=cleaned name=C_AI_BaseNPC::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_AI_BaseNPC_AdjustDtor_1406bd878(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405dd4b0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd26c symbol=C_AI_BaseNPC_AdjustDtor_1406bd26c status=cleaned name=C_AI_BaseNPC::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_AI_BaseNPC_AdjustDtor_1406bd26c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405dd4b0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd4a0 symbol=C_AI_BaseNPC_AdjustDtor_1406bd4a0 status=cleaned name=C_AI_BaseNPC::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_AI_BaseNPC_AdjustDtor_1406bd4a0(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405dd4b0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd6bc symbol=C_AI_BaseNPC_AdjustDtor_1406bd6bc status=cleaned name=C_AI_BaseNPC::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_AI_BaseNPC_AdjustDtor_1406bd6bc(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405dd4b0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1405e0870(void* self, u32 flags); // 0x1405e0870

// @decomp va=0x1406bd938 symbol=C_TitanSoul_AdjustDtor_1406bd938 status=cleaned name=C_TitanSoul::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TitanSoul_AdjustDtor_1406bd938(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405e0870(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd344 symbol=C_TitanSoul_AdjustDtor_1406bd344 status=cleaned name=C_TitanSoul::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TitanSoul_AdjustDtor_1406bd344(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405e0870(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd554 symbol=C_TitanSoul_AdjustDtor_1406bd554 status=cleaned name=C_TitanSoul::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TitanSoul_AdjustDtor_1406bd554(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405e0870(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd740 symbol=C_TitanSoul_AdjustDtor_1406bd740 status=cleaned name=C_TitanSoul::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TitanSoul_AdjustDtor_1406bd740(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405e0870(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1405e18c0(void* self, u32 flags); // 0x1405e18c0

// @decomp va=0x1406bd7dc symbol=C_AmbientGeneric_AdjustDtor_1406bd7dc status=cleaned name=C_AmbientGeneric::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_AmbientGeneric_AdjustDtor_1406bd7dc(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405e18c0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd1c4 symbol=C_AmbientGeneric_AdjustDtor_1406bd1c4 status=cleaned name=C_AmbientGeneric::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_AmbientGeneric_AdjustDtor_1406bd1c4(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405e18c0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd410 symbol=C_AmbientGeneric_AdjustDtor_1406bd410 status=cleaned name=C_AmbientGeneric::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_AmbientGeneric_AdjustDtor_1406bd410(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405e18c0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd614 symbol=C_AmbientGeneric_AdjustDtor_1406bd614 status=cleaned name=C_AmbientGeneric::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_AmbientGeneric_AdjustDtor_1406bd614(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405e18c0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1405eaa70(void* self, u32 flags); // 0x1405eaa70

// @decomp va=0x1406bd8a8 symbol=C_ClientRagdoll_AdjustDtor_1406bd8a8 status=cleaned name=C_ClientRagdoll::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ClientRagdoll_AdjustDtor_1406bd8a8(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405eaa70(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd2c0 symbol=C_ClientRagdoll_AdjustDtor_1406bd2c0 status=cleaned name=C_ClientRagdoll::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ClientRagdoll_AdjustDtor_1406bd2c0(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405eaa70(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd4dc symbol=C_ClientRagdoll_AdjustDtor_1406bd4dc status=cleaned name=C_ClientRagdoll::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ClientRagdoll_AdjustDtor_1406bd4dc(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405eaa70(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd6d4 symbol=C_ClientRagdoll_AdjustDtor_1406bd6d4 status=cleaned name=C_ClientRagdoll::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ClientRagdoll_AdjustDtor_1406bd6d4(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405eaa70(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1405eb8b0(void* self, u32 flags); // 0x1405eb8b0

// @decomp va=0x1406bd74c symbol=C_BreakableProp_AdjustDtor_1406bd74c status=cleaned name=C_BreakableProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BreakableProp_AdjustDtor_1406bd74c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405eb8b0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd164 symbol=C_BaseAnimating_AdjustDtor_1406bd164 status=cleaned name=C_BaseAnimating::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseAnimating_AdjustDtor_1406bd164(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405eb8b0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd3bc symbol=C_BaseAnimating_AdjustDtor_1406bd3bc status=cleaned name=C_BaseAnimating::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseAnimating_AdjustDtor_1406bd3bc(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405eb8b0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd5c0 symbol=C_BreakableProp_AdjustDtor_1406bd5c0 status=cleaned name=C_BreakableProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BreakableProp_AdjustDtor_1406bd5c0(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405eb8b0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1405fcf10(void* self, u32 flags); // 0x1405fcf10

// @decomp va=0x1406bd488 symbol=C_BaseAnimatingOverlay_AdjustDtor_1406bd488 status=cleaned name=C_BaseAnimatingOverlay::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseAnimatingOverlay_AdjustDtor_1406bd488(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405fcf10(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd6b0 symbol=C_BaseAnimatingOverlay_AdjustDtor_1406bd6b0 status=cleaned name=C_BaseAnimatingOverlay::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseAnimatingOverlay_AdjustDtor_1406bd6b0(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405fcf10(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd8b4 symbol=C_BaseAnimatingOverlay_AdjustDtor_1406bd8b4 status=cleaned name=C_BaseAnimatingOverlay::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseAnimatingOverlay_AdjustDtor_1406bd8b4(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405fcf10(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd2cc symbol=C_BaseAnimatingOverlay_AdjustDtor_1406bd2cc status=cleaned name=C_BaseAnimatingOverlay::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseAnimatingOverlay_AdjustDtor_1406bd2cc(void* self, u32 flags)
{
    return ScalarDeletingDtor_1405fcf10(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406025f0(void* self, u32 flags); // 0x1406025f0

// @decomp va=0x1406bd83c symbol=C_BaseCombatCharacter_AdjustDtor_1406bd83c status=cleaned name=C_BaseCombatCharacter::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseCombatCharacter_AdjustDtor_1406bd83c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406025f0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd224 symbol=C_BaseCombatCharacter_AdjustDtor_1406bd224 status=cleaned name=C_BaseCombatCharacter::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseCombatCharacter_AdjustDtor_1406bd224(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406025f0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd464 symbol=C_BaseCombatCharacter_AdjustDtor_1406bd464 status=cleaned name=C_BaseCombatCharacter::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseCombatCharacter_AdjustDtor_1406bd464(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406025f0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd674 symbol=C_BaseCombatCharacter_AdjustDtor_1406bd674 status=cleaned name=C_BaseCombatCharacter::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseCombatCharacter_AdjustDtor_1406bd674(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406025f0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140614bf0(void* self, u32 flags); // 0x140614bf0

// @decomp va=0x1406bd458 symbol=Shared_AdjustDtor_1406bd458 status=cleaned name=Shared_AdjustDtor_1406bd458 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Shared_AdjustDtor_1406bd458(void* self, u32 flags)
{
    return ScalarDeletingDtor_140614bf0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd350 symbol=Shared_AdjustDtor_1406bd350 status=cleaned name=Shared_AdjustDtor_1406bd350 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Shared_AdjustDtor_1406bd350(void* self, u32 flags)
{
    return ScalarDeletingDtor_140614bf0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd56c symbol=Shared_AdjustDtor_1406bd56c status=cleaned name=Shared_AdjustDtor_1406bd56c subsys=client_entities
extern "C" DECOMP_NOINLINE void* Shared_AdjustDtor_1406bd56c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140614bf0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd254 symbol=Shared_AdjustDtor_1406bd254 status=cleaned name=Shared_AdjustDtor_1406bd254 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Shared_AdjustDtor_1406bd254(void* self, u32 flags)
{
    return ScalarDeletingDtor_140614bf0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406258d0(void* self, u32 flags); // 0x1406258d0

// @decomp va=0x1406bd824 symbol=C_BaseHelicopter_AdjustDtor_1406bd824 status=cleaned name=C_BaseHelicopter::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseHelicopter_AdjustDtor_1406bd824(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406258d0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd20c symbol=C_BaseHelicopter_AdjustDtor_1406bd20c status=cleaned name=C_BaseHelicopter::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseHelicopter_AdjustDtor_1406bd20c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406258d0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd440 symbol=C_BaseHelicopter_AdjustDtor_1406bd440 status=cleaned name=C_BaseHelicopter::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseHelicopter_AdjustDtor_1406bd440(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406258d0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd65c symbol=C_BaseHelicopter_AdjustDtor_1406bd65c status=cleaned name=C_BaseHelicopter::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseHelicopter_AdjustDtor_1406bd65c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406258d0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ClientEnt_dtor2_625dc0(u8* self, u32 flags); // 0x140625dc0

// @decomp va=0x1406bd8f0 symbol=C_BaseTempEntity_AdjustDtor_1406bd8f0 status=cleaned name=C_BaseTempEntity::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseTempEntity_AdjustDtor_1406bd8f0(void* self, u32 flags)
{
    return ClientEnt_dtor2_625dc0(AdjustThis<u8>(self, 0x10), flags);
}

extern "C" void* ScalarDeletingDtor_140626420(void* self, u32 flags); // 0x140626420

// @decomp va=0x1406bd668 symbol=C_ViewmodelAttachmentModel_AdjustDtor_1406bd668 status=cleaned name=C_ViewmodelAttachmentModel::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ViewmodelAttachmentModel_AdjustDtor_1406bd668(void* self, u32 flags)
{
    return ScalarDeletingDtor_140626420(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd860 symbol=C_ViewmodelAttachmentModel_AdjustDtor_1406bd860 status=cleaned name=C_ViewmodelAttachmentModel::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ViewmodelAttachmentModel_AdjustDtor_1406bd860(void* self, u32 flags)
{
    return ScalarDeletingDtor_140626420(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd248 symbol=C_ViewmodelAttachmentModel_AdjustDtor_1406bd248 status=cleaned name=C_ViewmodelAttachmentModel::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ViewmodelAttachmentModel_AdjustDtor_1406bd248(void* self, u32 flags)
{
    return ScalarDeletingDtor_140626420(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd47c symbol=C_ViewmodelAttachmentModel_AdjustDtor_1406bd47c status=cleaned name=C_ViewmodelAttachmentModel::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ViewmodelAttachmentModel_AdjustDtor_1406bd47c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140626420(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14062c0b0(void* self, u32 flags); // 0x14062c0b0

// @decomp va=0x1406bd4e8 symbol=C_ColorCorrection_AdjustDtor_1406bd4e8 status=cleaned name=C_ColorCorrection::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ColorCorrection_AdjustDtor_1406bd4e8(void* self, u32 flags)
{
    return ScalarDeletingDtor_14062c0b0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd6e0 symbol=C_ColorCorrection_AdjustDtor_1406bd6e0 status=cleaned name=C_ColorCorrection::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ColorCorrection_AdjustDtor_1406bd6e0(void* self, u32 flags)
{
    return ScalarDeletingDtor_14062c0b0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd8fc symbol=C_ColorCorrection_AdjustDtor_1406bd8fc status=cleaned name=C_ColorCorrection::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ColorCorrection_AdjustDtor_1406bd8fc(void* self, u32 flags)
{
    return ScalarDeletingDtor_14062c0b0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd2fc symbol=C_ColorCorrection_AdjustDtor_1406bd2fc status=cleaned name=C_ColorCorrection::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ColorCorrection_AdjustDtor_1406bd2fc(void* self, u32 flags)
{
    return ScalarDeletingDtor_14062c0b0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14062cb10(void* self, u32 flags); // 0x14062cb10

// @decomp va=0x1406bd62c symbol=C_CombatWeaponClone_AdjustDtor_1406bd62c status=cleaned name=C_CombatWeaponClone::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_CombatWeaponClone_AdjustDtor_1406bd62c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14062cb10(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd830 symbol=C_CombatWeaponClone_AdjustDtor_1406bd830 status=cleaned name=C_CombatWeaponClone::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_CombatWeaponClone_AdjustDtor_1406bd830(void* self, u32 flags)
{
    return ScalarDeletingDtor_14062cb10(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd218 symbol=C_CombatWeaponClone_AdjustDtor_1406bd218 status=cleaned name=C_CombatWeaponClone::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_CombatWeaponClone_AdjustDtor_1406bd218(void* self, u32 flags)
{
    return ScalarDeletingDtor_14062cb10(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd44c symbol=C_CombatWeaponClone_AdjustDtor_1406bd44c status=cleaned name=C_CombatWeaponClone::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_CombatWeaponClone_AdjustDtor_1406bd44c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14062cb10(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140631190(void* self, u32 flags); // 0x140631190

// @decomp va=0x1406bd818 symbol=C_EnvWind_AdjustDtor_1406bd818 status=cleaned name=C_EnvWind::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_EnvWind_AdjustDtor_1406bd818(void* self, u32 flags)
{
    return ScalarDeletingDtor_140631190(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd200 symbol=C_EnvWind_AdjustDtor_1406bd200 status=cleaned name=C_EnvWind::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_EnvWind_AdjustDtor_1406bd200(void* self, u32 flags)
{
    return ScalarDeletingDtor_140631190(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd434 symbol=C_EnvWind_AdjustDtor_1406bd434 status=cleaned name=C_EnvWind::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_EnvWind_AdjustDtor_1406bd434(void* self, u32 flags)
{
    return ScalarDeletingDtor_140631190(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd650 symbol=C_EnvWind_AdjustDtor_1406bd650 status=cleaned name=C_EnvWind::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_EnvWind_AdjustDtor_1406bd650(void* self, u32 flags)
{
    return ScalarDeletingDtor_140631190(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140631b70(void* self, u32 flags); // 0x140631b70

// @decomp va=0x1406bd158 symbol=C_EntityDissolve_AdjustDtor_1406bd158 status=cleaned name=C_EntityDissolve::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_EntityDissolve_AdjustDtor_1406bd158(void* self, u32 flags)
{
    return ScalarDeletingDtor_140631b70(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd3b0 symbol=C_EntityDissolve_AdjustDtor_1406bd3b0 status=cleaned name=C_EntityDissolve::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_EntityDissolve_AdjustDtor_1406bd3b0(void* self, u32 flags)
{
    return ScalarDeletingDtor_140631b70(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd5b4 symbol=C_EntityDissolve_AdjustDtor_1406bd5b4 status=cleaned name=C_EntityDissolve::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_EntityDissolve_AdjustDtor_1406bd5b4(void* self, u32 flags)
{
    return ScalarDeletingDtor_140631b70(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd7a0 symbol=C_EntityDissolve_AdjustDtor_1406bd7a0 status=cleaned name=C_EntityDissolve::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_EntityDissolve_AdjustDtor_1406bd7a0(void* self, u32 flags)
{
    return ScalarDeletingDtor_140631b70(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406334a0(void* self, u32 flags); // 0x1406334a0

// @decomp va=0x1406bd3ec symbol=C_CascadeLight_AdjustDtor_1406bd3ec status=cleaned name=C_CascadeLight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_CascadeLight_AdjustDtor_1406bd3ec(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406334a0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd5e4 symbol=C_CascadeLight_AdjustDtor_1406bd5e4 status=cleaned name=C_CascadeLight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_CascadeLight_AdjustDtor_1406bd5e4(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406334a0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd7e8 symbol=C_CascadeLight_AdjustDtor_1406bd7e8 status=cleaned name=C_CascadeLight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_CascadeLight_AdjustDtor_1406bd7e8(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406334a0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd1dc symbol=C_CascadeLight_AdjustDtor_1406bd1dc status=cleaned name=C_CascadeLight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_CascadeLight_AdjustDtor_1406bd1dc(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406334a0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140638240(void* self, u32 flags); // 0x140638240

// @decomp va=0x1406bd53c symbol=C_FogVolume_AdjustDtor_1406bd53c status=cleaned name=C_FogVolume::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_FogVolume_AdjustDtor_1406bd53c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140638240(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd728 symbol=C_FogVolume_AdjustDtor_1406bd728 status=cleaned name=C_FogVolume::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_FogVolume_AdjustDtor_1406bd728(void* self, u32 flags)
{
    return ScalarDeletingDtor_140638240(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd110 symbol=C_FogVolume_AdjustDtor_1406bd110 status=cleaned name=C_FogVolume::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_FogVolume_AdjustDtor_1406bd110(void* self, u32 flags)
{
    return ScalarDeletingDtor_140638240(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd35c symbol=C_FogVolume_AdjustDtor_1406bd35c status=cleaned name=C_FogVolume::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_FogVolume_AdjustDtor_1406bd35c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140638240(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140639160(void* self, u32 flags); // 0x140639160

// @decomp va=0x1406bd518 symbol=C_BreakableSurface_AdjustDtor_1406bd518 status=cleaned name=C_BreakableSurface::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BreakableSurface_AdjustDtor_1406bd518(void* self, u32 flags)
{
    return ScalarDeletingDtor_140639160(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd710 symbol=C_BreakableSurface_AdjustDtor_1406bd710 status=cleaned name=C_BreakableSurface::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BreakableSurface_AdjustDtor_1406bd710(void* self, u32 flags)
{
    return ScalarDeletingDtor_140639160(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd920 symbol=C_BreakableSurface_AdjustDtor_1406bd920 status=cleaned name=C_BreakableSurface::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BreakableSurface_AdjustDtor_1406bd920(void* self, u32 flags)
{
    return ScalarDeletingDtor_140639160(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd320 symbol=C_BreakableSurface_AdjustDtor_1406bd320 status=cleaned name=C_BreakableSurface::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BreakableSurface_AdjustDtor_1406bd320(void* self, u32 flags)
{
    return ScalarDeletingDtor_140639160(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14063b0a0(void* self, u32 flags); // 0x14063b0a0

// @decomp va=0x1406bd3d4 symbol=C_FuncBrushLightweight_AdjustDtor_1406bd3d4 status=cleaned name=C_FuncBrushLightweight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_FuncBrushLightweight_AdjustDtor_1406bd3d4(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063b0a0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd14c symbol=C_FuncBrushLightweight_AdjustDtor_1406bd14c status=cleaned name=C_FuncBrushLightweight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_FuncBrushLightweight_AdjustDtor_1406bd14c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063b0a0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd398 symbol=C_FuncBrushLightweight_AdjustDtor_1406bd398 status=cleaned name=C_FuncBrushLightweight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_FuncBrushLightweight_AdjustDtor_1406bd398(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063b0a0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd1b8 symbol=C_FuncBrushLightweight_AdjustDtor_1406bd1b8 status=cleaned name=C_FuncBrushLightweight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_FuncBrushLightweight_AdjustDtor_1406bd1b8(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063b0a0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14063bfe0(void* self, u32 flags); // 0x14063bfe0

// @decomp va=0x1406bd374 symbol=C_Gib_AdjustDtor_1406bd374 status=cleaned name=C_Gib::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Gib_AdjustDtor_1406bd374(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063bfe0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd590 symbol=C_Gib_AdjustDtor_1406bd590 status=cleaned name=C_Gib::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Gib_AdjustDtor_1406bd590(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063bfe0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd77c symbol=C_Gib_AdjustDtor_1406bd77c status=cleaned name=C_Gib::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Gib_AdjustDtor_1406bd77c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063bfe0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd188 symbol=C_Gib_AdjustDtor_1406bd188 status=cleaned name=C_Gib::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Gib_AdjustDtor_1406bd188(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063bfe0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ClientEnt_dtor2_63d450(u8* self, u32 flags); // 0x14063d450

// @decomp va=0x1406bd8d8 symbol=C_TEGibEvent_AdjustDtor_1406bd8d8 status=cleaned name=C_TEGibEvent::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TEGibEvent_AdjustDtor_1406bd8d8(void* self, u32 flags)
{
    return ClientEnt_dtor2_63d450(AdjustThis<u8>(self, 0x10), flags);
}

extern "C" void* ScalarDeletingDtor_14063dd00(void* self, u32 flags); // 0x14063dd00

// @decomp va=0x1406bd290 symbol=C_MovieDisplay_AdjustDtor_1406bd290 status=cleaned name=C_MovieDisplay::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_MovieDisplay_AdjustDtor_1406bd290(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063dd00(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd4ac symbol=C_MovieDisplay_AdjustDtor_1406bd4ac status=cleaned name=C_MovieDisplay::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_MovieDisplay_AdjustDtor_1406bd4ac(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063dd00(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd6c8 symbol=C_MovieDisplay_AdjustDtor_1406bd6c8 status=cleaned name=C_MovieDisplay::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_MovieDisplay_AdjustDtor_1406bd6c8(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063dd00(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd8cc symbol=C_MovieDisplay_AdjustDtor_1406bd8cc status=cleaned name=C_MovieDisplay::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_MovieDisplay_AdjustDtor_1406bd8cc(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063dd00(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14063def0(void* self, u32 flags); // 0x14063def0

// @decomp va=0x1406bd704 symbol=C_NPC_Drone_AdjustDtor_1406bd704 status=cleaned name=C_NPC_Drone::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_Drone_AdjustDtor_1406bd704(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063def0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd914 symbol=C_NPC_Drone_AdjustDtor_1406bd914 status=cleaned name=C_NPC_Drone::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_Drone_AdjustDtor_1406bd914(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063def0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd314 symbol=C_NPC_Drone_AdjustDtor_1406bd314 status=cleaned name=C_NPC_Drone::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_Drone_AdjustDtor_1406bd314(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063def0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd530 symbol=C_NPC_Drone_AdjustDtor_1406bd530 status=cleaned name=C_NPC_Drone::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_Drone_AdjustDtor_1406bd530(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063def0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14063ea30(void* self, u32 flags); // 0x14063ea30

// @decomp va=0x1406bd470 symbol=C_NPC_Dropship_AdjustDtor_1406bd470 status=cleaned name=C_NPC_Dropship::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_Dropship_AdjustDtor_1406bd470(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063ea30(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd68c symbol=C_NPC_Dropship_AdjustDtor_1406bd68c status=cleaned name=C_NPC_Dropship::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_Dropship_AdjustDtor_1406bd68c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063ea30(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd884 symbol=C_NPC_Dropship_AdjustDtor_1406bd884 status=cleaned name=C_NPC_Dropship::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_Dropship_AdjustDtor_1406bd884(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063ea30(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd284 symbol=C_NPC_Dropship_AdjustDtor_1406bd284 status=cleaned name=C_NPC_Dropship::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_Dropship_AdjustDtor_1406bd284(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063ea30(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14063ee70(void* self, u32 flags); // 0x14063ee70

// @decomp va=0x1406bd8c0 symbol=C_NPC_Titan_AdjustDtor_1406bd8c0 status=cleaned name=C_NPC_Titan::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_Titan_AdjustDtor_1406bd8c0(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063ee70(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd2e4 symbol=C_NPC_Titan_AdjustDtor_1406bd2e4 status=cleaned name=C_NPC_Titan::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_Titan_AdjustDtor_1406bd2e4(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063ee70(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd50c symbol=C_NPC_Titan_AdjustDtor_1406bd50c status=cleaned name=C_NPC_Titan::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_Titan_AdjustDtor_1406bd50c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063ee70(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd6f8 symbol=C_NPC_Titan_AdjustDtor_1406bd6f8 status=cleaned name=C_NPC_Titan::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_Titan_AdjustDtor_1406bd6f8(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063ee70(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14063fbf0(void* self, u32 flags); // 0x14063fbf0

// @decomp va=0x1406bd7d0 symbol=C_NPC_SentryTurret_AdjustDtor_1406bd7d0 status=cleaned name=C_NPC_SentryTurret::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_SentryTurret_AdjustDtor_1406bd7d0(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063fbf0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd1ac symbol=C_NPC_SentryTurret_AdjustDtor_1406bd1ac status=cleaned name=C_NPC_SentryTurret::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_SentryTurret_AdjustDtor_1406bd1ac(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063fbf0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd3f8 symbol=C_NPC_SentryTurret_AdjustDtor_1406bd3f8 status=cleaned name=C_NPC_SentryTurret::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_SentryTurret_AdjustDtor_1406bd3f8(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063fbf0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd5fc symbol=C_NPC_SentryTurret_AdjustDtor_1406bd5fc status=cleaned name=C_NPC_SentryTurret::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_NPC_SentryTurret_AdjustDtor_1406bd5fc(void* self, u32 flags)
{
    return ScalarDeletingDtor_14063fbf0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140642970(void* self, u32 flags); // 0x140642970

// @decomp va=0x1406bd134 symbol=C_ParticleSystem_AdjustDtor_1406bd134 status=cleaned name=C_ParticleSystem::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ParticleSystem_AdjustDtor_1406bd134(void* self, u32 flags)
{
    return ScalarDeletingDtor_140642970(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd380 symbol=C_ParticleSystem_AdjustDtor_1406bd380 status=cleaned name=C_ParticleSystem::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ParticleSystem_AdjustDtor_1406bd380(void* self, u32 flags)
{
    return ScalarDeletingDtor_140642970(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd59c symbol=C_ParticleSystem_AdjustDtor_1406bd59c status=cleaned name=C_ParticleSystem::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ParticleSystem_AdjustDtor_1406bd59c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140642970(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd788 symbol=C_ParticleSystem_AdjustDtor_1406bd788 status=cleaned name=C_ParticleSystem::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ParticleSystem_AdjustDtor_1406bd788(void* self, u32 flags)
{
    return ScalarDeletingDtor_140642970(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140647d70(void* self, u32 flags); // 0x140647d70

// @decomp va=0x1406bd404 symbol=C_PhysBox_AdjustDtor_1406bd404 status=cleaned name=C_PhysBox::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PhysBox_AdjustDtor_1406bd404(void* self, u32 flags)
{
    return ScalarDeletingDtor_140647d70(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd608 symbol=C_PhysBox_AdjustDtor_1406bd608 status=cleaned name=C_PhysBox::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PhysBox_AdjustDtor_1406bd608(void* self, u32 flags)
{
    return ScalarDeletingDtor_140647d70(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd80c symbol=C_PhysBox_AdjustDtor_1406bd80c status=cleaned name=C_PhysBox::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PhysBox_AdjustDtor_1406bd80c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140647d70(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd1f4 symbol=C_PhysBox_AdjustDtor_1406bd1f4 status=cleaned name=C_PhysBox::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PhysBox_AdjustDtor_1406bd1f4(void* self, u32 flags)
{
    return ScalarDeletingDtor_140647d70(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140648440(void* self, u32 flags); // 0x140648440

// @decomp va=0x1406bd2d8 symbol=C_PhysicsProp_AdjustDtor_1406bd2d8 status=cleaned name=C_PhysicsProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PhysicsProp_AdjustDtor_1406bd2d8(void* self, u32 flags)
{
    return ScalarDeletingDtor_140648440(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd500 symbol=C_PhysicsProp_AdjustDtor_1406bd500 status=cleaned name=C_PhysicsProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PhysicsProp_AdjustDtor_1406bd500(void* self, u32 flags)
{
    return ScalarDeletingDtor_140648440(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd6ec symbol=C_PhysicsProp_AdjustDtor_1406bd6ec status=cleaned name=C_PhysicsProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PhysicsProp_AdjustDtor_1406bd6ec(void* self, u32 flags)
{
    return ScalarDeletingDtor_140648440(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd908 symbol=C_PhysicsProp_AdjustDtor_1406bd908 status=cleaned name=C_PhysicsProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PhysicsProp_AdjustDtor_1406bd908(void* self, u32 flags)
{
    return ScalarDeletingDtor_140648440(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140648b30(void* self, u32 flags); // 0x140648b30

// @decomp va=0x1406bd170 symbol=C_StatueProp_AdjustDtor_1406bd170 status=cleaned name=C_StatueProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_StatueProp_AdjustDtor_1406bd170(void* self, u32 flags)
{
    return ScalarDeletingDtor_140648b30(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd3c8 symbol=C_StatueProp_AdjustDtor_1406bd3c8 status=cleaned name=C_StatueProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_StatueProp_AdjustDtor_1406bd3c8(void* self, u32 flags)
{
    return ScalarDeletingDtor_140648b30(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd5d8 symbol=C_StatueProp_AdjustDtor_1406bd5d8 status=cleaned name=C_StatueProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_StatueProp_AdjustDtor_1406bd5d8(void* self, u32 flags)
{
    return ScalarDeletingDtor_140648b30(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd7c4 symbol=C_StatueProp_AdjustDtor_1406bd7c4 status=cleaned name=C_StatueProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_StatueProp_AdjustDtor_1406bd7c4(void* self, u32 flags)
{
    return ScalarDeletingDtor_140648b30(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14066c080(void* self, u32 flags); // 0x14066c080

// @decomp va=0x1406bd428 symbol=C_Player_AdjustDtor_1406bd428 status=cleaned name=C_Player::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Player_AdjustDtor_1406bd428(void* self, u32 flags)
{
    return ScalarDeletingDtor_14066c080(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd638 symbol=C_Player_AdjustDtor_1406bd638 status=cleaned name=C_Player::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Player_AdjustDtor_1406bd638(void* self, u32 flags)
{
    return ScalarDeletingDtor_14066c080(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd848 symbol=C_Player_AdjustDtor_1406bd848 status=cleaned name=C_Player::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Player_AdjustDtor_1406bd848(void* self, u32 flags)
{
    return ScalarDeletingDtor_14066c080(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd230 symbol=C_Player_AdjustDtor_1406bd230 status=cleaned name=C_Player::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Player_AdjustDtor_1406bd230(void* self, u32 flags)
{
    return ScalarDeletingDtor_14066c080(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14068d590(void* self, u32 flags); // 0x14068d590

// @decomp va=0x1406bd128 symbol=C_PlayerResource_AdjustDtor_1406bd128 status=cleaned name=C_PlayerResource::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerResource_AdjustDtor_1406bd128(void* self, u32 flags)
{
    return ScalarDeletingDtor_14068d590(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd368 symbol=C_PlayerResource_AdjustDtor_1406bd368 status=cleaned name=C_PlayerResource::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerResource_AdjustDtor_1406bd368(void* self, u32 flags)
{
    return ScalarDeletingDtor_14068d590(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd584 symbol=C_PlayerResource_AdjustDtor_1406bd584 status=cleaned name=C_PlayerResource::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerResource_AdjustDtor_1406bd584(void* self, u32 flags)
{
    return ScalarDeletingDtor_14068d590(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd770 symbol=C_PlayerResource_AdjustDtor_1406bd770 status=cleaned name=C_PlayerResource::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerResource_AdjustDtor_1406bd770(void* self, u32 flags)
{
    return ScalarDeletingDtor_14068d590(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14068f5e0(void* self, u32 flags); // 0x14068f5e0

// @decomp va=0x1406bd3a4 symbol=C_PointCamera_AdjustDtor_1406bd3a4 status=cleaned name=C_PointCamera::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PointCamera_AdjustDtor_1406bd3a4(void* self, u32 flags)
{
    return ScalarDeletingDtor_14068f5e0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd5a8 symbol=C_PointCamera_AdjustDtor_1406bd5a8 status=cleaned name=C_PointCamera::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PointCamera_AdjustDtor_1406bd5a8(void* self, u32 flags)
{
    return ScalarDeletingDtor_14068f5e0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd794 symbol=C_PointCamera_AdjustDtor_1406bd794 status=cleaned name=C_PointCamera::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PointCamera_AdjustDtor_1406bd794(void* self, u32 flags)
{
    return ScalarDeletingDtor_14068f5e0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd1a0 symbol=C_PointCamera_AdjustDtor_1406bd1a0 status=cleaned name=C_PointCamera::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PointCamera_AdjustDtor_1406bd1a0(void* self, u32 flags)
{
    return ScalarDeletingDtor_14068f5e0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140690c00(void* self, u32 flags); // 0x140690c00

// @decomp va=0x1406bd6a4 symbol=C_PostProcessController_AdjustDtor_1406bd6a4 status=cleaned name=C_PostProcessController::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PostProcessController_AdjustDtor_1406bd6a4(void* self, u32 flags)
{
    return ScalarDeletingDtor_140690c00(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd89c symbol=C_PostProcessController_AdjustDtor_1406bd89c status=cleaned name=C_PostProcessController::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PostProcessController_AdjustDtor_1406bd89c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140690c00(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd2b4 symbol=C_PostProcessController_AdjustDtor_1406bd2b4 status=cleaned name=C_PostProcessController::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PostProcessController_AdjustDtor_1406bd2b4(void* self, u32 flags)
{
    return ScalarDeletingDtor_140690c00(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd4d0 symbol=C_PostProcessController_AdjustDtor_1406bd4d0 status=cleaned name=C_PostProcessController::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PostProcessController_AdjustDtor_1406bd4d0(void* self, u32 flags)
{
    return ScalarDeletingDtor_140690c00(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140692910(void* self, u32 flags); // 0x140692910

// @decomp va=0x1406bd680 symbol=C_DynamicProp_AdjustDtor_1406bd680 status=cleaned name=C_DynamicProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_DynamicProp_AdjustDtor_1406bd680(void* self, u32 flags)
{
    return ScalarDeletingDtor_140692910(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd86c symbol=C_DynamicProp_AdjustDtor_1406bd86c status=cleaned name=C_DynamicProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_DynamicProp_AdjustDtor_1406bd86c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140692910(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd260 symbol=C_DynamicProp_AdjustDtor_1406bd260 status=cleaned name=C_DynamicProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_DynamicProp_AdjustDtor_1406bd260(void* self, u32 flags)
{
    return ScalarDeletingDtor_140692910(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd494 symbol=C_DynamicProp_AdjustDtor_1406bd494 status=cleaned name=C_DynamicProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_DynamicProp_AdjustDtor_1406bd494(void* self, u32 flags)
{
    return ScalarDeletingDtor_140692910(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140696230(void* self, u32 flags); // 0x140696230

// @decomp va=0x1406bd5f0 symbol=C_ScriptProp_AdjustDtor_1406bd5f0 status=cleaned name=C_ScriptProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptProp_AdjustDtor_1406bd5f0(void* self, u32 flags)
{
    return ScalarDeletingDtor_140696230(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1406bd7f4 symbol=C_ScriptProp_AdjustDtor_1406bd7f4 status=cleaned name=C_ScriptProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptProp_AdjustDtor_1406bd7f4(void* self, u32 flags)
{
    return ScalarDeletingDtor_140696230(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1406bd1e8 symbol=C_ScriptProp_AdjustDtor_1406bd1e8 status=cleaned name=C_ScriptProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptProp_AdjustDtor_1406bd1e8(void* self, u32 flags)
{
    return ScalarDeletingDtor_140696230(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1406bd41c symbol=C_ScriptProp_AdjustDtor_1406bd41c status=cleaned name=C_ScriptProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptProp_AdjustDtor_1406bd41c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140696230(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406c32f0(void* self, u32 flags); // 0x1406c32f0

// @decomp va=0x1407157d8 symbol=C_RopeKeyframe_AdjustDtor_1407157d8 status=cleaned name=C_RopeKeyframe::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_RopeKeyframe_AdjustDtor_1407157d8(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406c32f0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140715514 symbol=C_RopeKeyframe_AdjustDtor_140715514 status=cleaned name=C_RopeKeyframe::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_RopeKeyframe_AdjustDtor_140715514(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406c32f0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1407155e0 symbol=C_RopeKeyframe_AdjustDtor_1407155e0 status=cleaned name=C_RopeKeyframe::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_RopeKeyframe_AdjustDtor_1407155e0(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406c32f0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1407156d0 symbol=C_RopeKeyframe_AdjustDtor_1407156d0 status=cleaned name=C_RopeKeyframe::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_RopeKeyframe_AdjustDtor_1407156d0(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406c32f0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406c8750(void* self, u32 flags); // 0x1406c8750

// @decomp va=0x14071555c symbol=C_TriggerSoundscape_AdjustDtor_14071555c status=cleaned name=C_TriggerSoundscape::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerSoundscape_AdjustDtor_14071555c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406c8750(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x14071564c symbol=C_TriggerSoundscape_AdjustDtor_14071564c status=cleaned name=C_TriggerSoundscape::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerSoundscape_AdjustDtor_14071564c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406c8750(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140715724 symbol=C_TriggerSoundscape_AdjustDtor_140715724 status=cleaned name=C_TriggerSoundscape::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerSoundscape_AdjustDtor_140715724(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406c8750(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140715844 symbol=C_TriggerSoundscape_AdjustDtor_140715844 status=cleaned name=C_TriggerSoundscape::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerSoundscape_AdjustDtor_140715844(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406c8750(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406cdfa0(void* self, u32 flags); // 0x1406cdfa0

// @decomp va=0x1407157a8 symbol=C_Team_AdjustDtor_1407157a8 status=cleaned name=C_Team::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Team_AdjustDtor_1407157a8(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406cdfa0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140715874 symbol=C_Team_AdjustDtor_140715874 status=cleaned name=C_Team::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Team_AdjustDtor_140715874(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406cdfa0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1407155c8 symbol=C_Team_AdjustDtor_1407155c8 status=cleaned name=C_Team::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Team_AdjustDtor_1407155c8(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406cdfa0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1407156b8 symbol=C_Team_AdjustDtor_1407156b8 status=cleaned name=C_Team::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Team_AdjustDtor_1407156b8(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406cdfa0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ClientEnt_dtor2_6cfe90(u8* self, u32 flags); // 0x1406cfe90

// @decomp va=0x140715838 symbol=C_TEBaseBeam_AdjustDtor_140715838 status=cleaned name=C_TEBaseBeam::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TEBaseBeam_AdjustDtor_140715838(void* self, u32 flags)
{
    return ClientEnt_dtor2_6cfe90(AdjustThis<u8>(self, 0x10), flags);
}

extern "C" void* ClientEnt_dtor2_6d0650(u8* self, u32 flags); // 0x1406d0650

// @decomp va=0x14071558c symbol=C_TEBeamEntPoint_AdjustDtor_14071558c status=cleaned name=C_TEBeamEntPoint::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TEBeamEntPoint_AdjustDtor_14071558c(void* self, u32 flags)
{
    return ClientEnt_dtor2_6d0650(AdjustThis<u8>(self, 0x10), flags);
}

extern "C" void* ClientEnt_dtor2_6d0aa0(u8* self, u32 flags); // 0x1406d0aa0

// @decomp va=0x140715610 symbol=Shared_AdjustDtor_140715610 status=cleaned name=Shared_AdjustDtor_140715610 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Shared_AdjustDtor_140715610(void* self, u32 flags)
{
    return ClientEnt_dtor2_6d0aa0(AdjustThis<u8>(self, 0x10), flags);
}

extern "C" void* ClientEnt_dtor2_6d0e00(u8* self, u32 flags); // 0x1406d0e00

// @decomp va=0x140715640 symbol=C_TEBeamRingPoint_AdjustDtor_140715640 status=cleaned name=C_TEBeamRingPoint::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TEBeamRingPoint_AdjustDtor_140715640(void* self, u32 flags)
{
    return ClientEnt_dtor2_6d0e00(AdjustThis<u8>(self, 0x10), flags);
}

extern "C" void* ClientEnt_dtor2_6d11e0(u8* self, u32 flags); // 0x1406d11e0

// @decomp va=0x1407156f4 symbol=C_TEBeamSpline_AdjustDtor_1407156f4 status=cleaned name=C_TEBeamSpline::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TEBeamSpline_AdjustDtor_1407156f4(void* self, u32 flags)
{
    return ClientEnt_dtor2_6d11e0(AdjustThis<u8>(self, 0x10), flags);
}

extern "C" void* ClientEnt_dtor2_6d1870(u8* self, u32 flags); // 0x1406d1870

// @decomp va=0x140715604 symbol=C_TEEffectDispatch_AdjustDtor_140715604 status=cleaned name=C_TEEffectDispatch::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TEEffectDispatch_AdjustDtor_140715604(void* self, u32 flags)
{
    return ClientEnt_dtor2_6d1870(AdjustThis<u8>(self, 0x10), flags);
}

extern "C" void* ClientEnt_dtor2_6d3680(u8* self, u32 flags); // 0x1406d3680

// @decomp va=0x1407156ac symbol=C_TEShatterSurface_AdjustDtor_1407156ac status=cleaned name=C_TEShatterSurface::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TEShatterSurface_AdjustDtor_1407156ac(void* self, u32 flags)
{
    return ClientEnt_dtor2_6d3680(AdjustThis<u8>(self, 0x10), flags);
}

extern "C" void* ClientEnt_dtor2_6d6cf0(u8* self, u32 flags); // 0x1406d6cf0

// @decomp va=0x140715784 symbol=C_TEPhysicsProp_AdjustDtor_140715784 status=cleaned name=C_TEPhysicsProp::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TEPhysicsProp_AdjustDtor_140715784(void* self, u32 flags)
{
    return ClientEnt_dtor2_6d6cf0(AdjustThis<u8>(self, 0x10), flags);
}

extern "C" void* ClientEnt_dtor2_6d6d80(u8* self, u32 flags); // 0x1406d6d80

// @decomp va=0x140715538 symbol=C_TESoundDispatch_AdjustDtor_140715538 status=cleaned name=C_TESoundDispatch::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TESoundDispatch_AdjustDtor_140715538(void* self, u32 flags)
{
    return ClientEnt_dtor2_6d6d80(AdjustThis<u8>(self, 0x10), flags);
}

extern "C" void* ScalarDeletingDtor_1406d6fc0(void* self, u32 flags); // 0x1406d6fc0

// @decomp va=0x1407157c0 symbol=C_TriggerPlayerMovement_AdjustDtor_1407157c0 status=cleaned name=C_TriggerPlayerMovement::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerPlayerMovement_AdjustDtor_1407157c0(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d6fc0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140715508 symbol=C_TriggerPlayerMovement_AdjustDtor_140715508 status=cleaned name=C_TriggerPlayerMovement::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerPlayerMovement_AdjustDtor_140715508(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d6fc0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1407155d4 symbol=C_TriggerPlayerMovement_AdjustDtor_1407155d4 status=cleaned name=C_TriggerPlayerMovement::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerPlayerMovement_AdjustDtor_1407155d4(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d6fc0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1407156c4 symbol=C_TriggerPlayerMovement_AdjustDtor_1407156c4 status=cleaned name=C_TriggerPlayerMovement::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerPlayerMovement_AdjustDtor_1407156c4(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d6fc0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406d70b0(void* self, u32 flags); // 0x1406d70b0

// @decomp va=0x14071552c symbol=C_TriggerCylinderHeavy_AdjustDtor_14071552c status=cleaned name=C_TriggerCylinderHeavy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerCylinderHeavy_AdjustDtor_14071552c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d70b0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1407155f8 symbol=C_TriggerCylinderHeavy_AdjustDtor_1407155f8 status=cleaned name=C_TriggerCylinderHeavy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerCylinderHeavy_AdjustDtor_1407155f8(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d70b0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1407156e8 symbol=C_TriggerCylinderHeavy_AdjustDtor_1407156e8 status=cleaned name=C_TriggerCylinderHeavy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerCylinderHeavy_AdjustDtor_1407156e8(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d70b0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1407157fc symbol=C_TriggerCylinderHeavy_AdjustDtor_1407157fc status=cleaned name=C_TriggerCylinderHeavy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerCylinderHeavy_AdjustDtor_1407157fc(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d70b0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406d8f10(void* self, u32 flags); // 0x1406d8f10

// @decomp va=0x14071582c symbol=C_TriggerPointGravity_AdjustDtor_14071582c status=cleaned name=C_TriggerPointGravity::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerPointGravity_AdjustDtor_14071582c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d8f10(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140715580 symbol=C_TriggerPointGravity_AdjustDtor_140715580 status=cleaned name=C_TriggerPointGravity::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerPointGravity_AdjustDtor_140715580(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d8f10(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x14071567c symbol=C_TriggerPointGravity_AdjustDtor_14071567c status=cleaned name=C_TriggerPointGravity::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerPointGravity_AdjustDtor_14071567c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d8f10(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x14071576c symbol=C_TriggerPointGravity_AdjustDtor_14071576c status=cleaned name=C_TriggerPointGravity::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerPointGravity_AdjustDtor_14071576c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d8f10(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406d9100(void* self, u32 flags); // 0x1406d9100

// @decomp va=0x140715628 symbol=C_Volume_AdjustDtor_140715628 status=cleaned name=C_Volume::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Volume_AdjustDtor_140715628(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d9100(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140715718 symbol=C_Volume_AdjustDtor_140715718 status=cleaned name=C_Volume::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Volume_AdjustDtor_140715718(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d9100(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140715814 symbol=C_Volume_AdjustDtor_140715814 status=cleaned name=C_Volume::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Volume_AdjustDtor_140715814(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d9100(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140715550 symbol=C_Volume_AdjustDtor_140715550 status=cleaned name=C_Volume::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Volume_AdjustDtor_140715550(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406d9100(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406da420(void* self, u32 flags); // 0x1406da420

// @decomp va=0x1407157f0 symbol=C_TriggerMultipleClientSide_AdjustDtor_1407157f0 status=cleaned name=C_TriggerMultipleClientSide::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerMultipleClientSide_AdjustDtor_1407157f0(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406da420(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140715520 symbol=C_TriggerMultipleClientSide_AdjustDtor_140715520 status=cleaned name=C_TriggerMultipleClientSide::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerMultipleClientSide_AdjustDtor_140715520(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406da420(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1407155ec symbol=C_TriggerMultipleClientSide_AdjustDtor_1407155ec status=cleaned name=C_TriggerMultipleClientSide::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerMultipleClientSide_AdjustDtor_1407155ec(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406da420(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1407156dc symbol=C_TriggerMultipleClientSide_AdjustDtor_1407156dc status=cleaned name=C_TriggerMultipleClientSide::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerMultipleClientSide_AdjustDtor_1407156dc(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406da420(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406dab70(void* self, u32 flags); // 0x1406dab70

// @decomp va=0x1407154fc symbol=C_LightEnvironmentVolume_AdjustDtor_1407154fc status=cleaned name=C_LightEnvironmentVolume::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_LightEnvironmentVolume_AdjustDtor_1407154fc(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406dab70(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1407155bc symbol=C_LightProbeVolume_AdjustDtor_1407155bc status=cleaned name=C_LightProbeVolume::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_LightProbeVolume_AdjustDtor_1407155bc(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406dab70(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1407156a0 symbol=C_LightEnvironmentVolume_AdjustDtor_1407156a0 status=cleaned name=C_LightEnvironmentVolume::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_LightEnvironmentVolume_AdjustDtor_1407156a0(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406dab70(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x14071579c symbol=C_LightProbeVolume_AdjustDtor_14071579c status=cleaned name=C_LightProbeVolume::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_LightProbeVolume_AdjustDtor_14071579c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406dab70(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406db2c0(void* self, u32 flags); // 0x1406db2c0

// @decomp va=0x140715574 symbol=C_TweakLight_AdjustDtor_140715574 status=cleaned name=C_TweakLight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TweakLight_AdjustDtor_140715574(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406db2c0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140715670 symbol=C_TweakLight_AdjustDtor_140715670 status=cleaned name=C_TweakLight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TweakLight_AdjustDtor_140715670(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406db2c0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140715754 symbol=C_TweakLight_AdjustDtor_140715754 status=cleaned name=C_TweakLight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TweakLight_AdjustDtor_140715754(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406db2c0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x14071585c symbol=C_TweakLight_AdjustDtor_14071585c status=cleaned name=C_TweakLight::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TweakLight_AdjustDtor_14071585c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406db2c0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406e0ab0(void* self, u32 flags); // 0x1406e0ab0

// @decomp va=0x140715700 symbol=C_PlayerVehicle_AdjustDtor_140715700 status=cleaned name=C_PlayerVehicle::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerVehicle_AdjustDtor_140715700(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e0ab0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140715808 symbol=C_PlayerVehicle_AdjustDtor_140715808 status=cleaned name=C_PlayerVehicle::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerVehicle_AdjustDtor_140715808(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e0ab0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140715544 symbol=C_PlayerVehicle_AdjustDtor_140715544 status=cleaned name=C_PlayerVehicle::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerVehicle_AdjustDtor_140715544(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e0ab0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140715634 symbol=C_PlayerVehicle_AdjustDtor_140715634 status=cleaned name=C_PlayerVehicle::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerVehicle_AdjustDtor_140715634(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e0ab0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406e2740(void* self, u32 flags); // 0x1406e2740

// @decomp va=0x140715664 symbol=C_VGuiScreen_AdjustDtor_140715664 status=cleaned name=C_VGuiScreen::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_VGuiScreen_AdjustDtor_140715664(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e2740(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140715748 symbol=C_VGuiScreen_AdjustDtor_140715748 status=cleaned name=C_VGuiScreen::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_VGuiScreen_AdjustDtor_140715748(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e2740(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140715850 symbol=C_VGuiScreen_AdjustDtor_140715850 status=cleaned name=C_VGuiScreen::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_VGuiScreen_AdjustDtor_140715850(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e2740(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1407155a4 symbol=C_VGuiScreen_AdjustDtor_1407155a4 status=cleaned name=C_VGuiScreen::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_VGuiScreen_AdjustDtor_1407155a4(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e2740(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406e57a0(void* self, u32 flags); // 0x1406e57a0

// @decomp va=0x140715868 symbol=C_World_AdjustDtor_140715868 status=cleaned name=C_World::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_World_AdjustDtor_140715868(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e57a0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1407155b0 symbol=C_World_AdjustDtor_1407155b0 status=cleaned name=C_World::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_World_AdjustDtor_1407155b0(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e57a0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140715688 symbol=C_World_AdjustDtor_140715688 status=cleaned name=C_World::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_World_AdjustDtor_140715688(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e57a0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140715790 symbol=C_World_AdjustDtor_140715790 status=cleaned name=C_World::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_World_AdjustDtor_140715790(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e57a0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406e6ee0(void* self, u32 flags); // 0x1406e6ee0

// @decomp va=0x140715820 symbol=C_EntityLinkPage_AdjustDtor_140715820 status=cleaned name=C_EntityLinkPage::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_EntityLinkPage_AdjustDtor_140715820(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e6ee0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140715568 symbol=C_EntityLinkPage_AdjustDtor_140715568 status=cleaned name=C_EntityLinkPage::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_EntityLinkPage_AdjustDtor_140715568(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e6ee0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140715658 symbol=C_EntityLinkPage_AdjustDtor_140715658 status=cleaned name=C_EntityLinkPage::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_EntityLinkPage_AdjustDtor_140715658(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e6ee0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x14071573c symbol=C_EntityLinkPage_AdjustDtor_14071573c status=cleaned name=C_EntityLinkPage::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_EntityLinkPage_AdjustDtor_14071573c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406e6ee0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1406f54e0(void* self, u32 flags); // 0x1406f54e0

// @decomp va=0x140715778 symbol=HudCloseCaptionSPPositioningProxy_AdjustDtor_140715778 status=cleaned name=HudCloseCaptionSPPositioningProxy::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* HudCloseCaptionSPPositioningProxy_AdjustDtor_140715778(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406f54e0(AdjustThis<void>(self, 0x50), flags);
}

extern "C" void* ScalarDeletingDtor_1406f5890(void* self, u32 flags); // 0x1406f5890

// @decomp va=0x1407157b4 symbol=HudCloseCaptionMPPositioningProxy_AdjustDtor_1407157b4 status=cleaned name=HudCloseCaptionMPPositioningProxy::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* HudCloseCaptionMPPositioningProxy_AdjustDtor_1407157b4(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406f5890(AdjustThis<void>(self, 0x50), flags);
}

extern "C" void* ScalarDeletingDtor_1406f63a0(void* self, u32 flags); // 0x1406f63a0

// @decomp va=0x140715730 symbol=CHudCloseCaption_AdjustDtor_140715730 status=cleaned name=CHudCloseCaption::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudCloseCaption_AdjustDtor_140715730(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406f63a0(AdjustThis<void>(self, 0x50), flags);
}

extern "C" void* ScalarDeletingDtor_1406fa820(void* self, u32 flags); // 0x1406fa820

// @decomp va=0x140715598 symbol=CHudSubtitles_AdjustDtor_140715598 status=cleaned name=CHudSubtitles::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudSubtitles_AdjustDtor_140715598(void* self, u32 flags)
{
    return ScalarDeletingDtor_1406fa820(AdjustThis<void>(self, 0x50), flags);
}

extern "C" void* ScalarDeletingDtor_140715c70(void* self, u32 flags); // 0x140715c70

// @decomp va=0x1407b9c50 symbol=CDefaultClientRenderable_AdjustDtor_1407b9c50 status=cleaned name=CDefaultClientRenderable::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CDefaultClientRenderable_AdjustDtor_1407b9c50(void* self, u32 flags)
{
    return ScalarDeletingDtor_140715c70(AdjustThis<void>(self, 0x10), flags);
}

extern "C" void* ScalarDeletingDtor_1407246a0(void* self, u32 flags); // 0x1407246a0

// @decomp va=0x1407b9c74 symbol=CHudMenu_AdjustDtor_1407b9c74 status=cleaned name=CHudMenu::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudMenu_AdjustDtor_1407b9c74(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407246a0(AdjustThis<void>(self, 0x50), flags);
}

extern "C" void* ScalarDeletingDtor_140725b40(void* self, u32 flags); // 0x140725b40

// @decomp va=0x1407b9c2c symbol=CHudMessage_AdjustDtor_1407b9c2c status=cleaned name=CHudMessage::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudMessage_AdjustDtor_1407b9c2c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140725b40(AdjustThis<void>(self, 0x50), flags);
}

extern "C" void* ScalarDeletingDtor_14072c9e0(void* self, u32 flags); // 0x14072c9e0

// @decomp va=0x1407b9c20 symbol=CLegacyParticleEffectBinding_AdjustDtor_1407b9c20 status=cleaned name=CLegacyParticleEffectBinding::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CLegacyParticleEffectBinding_AdjustDtor_1407b9c20(void* self, u32 flags)
{
    return ScalarDeletingDtor_14072c9e0(AdjustThis<void>(self, 0x10), flags);
}

extern "C" void* ScalarDeletingDtor_140734f20(void* self, u32 flags); // 0x140734f20

// @decomp va=0x1407b9c68 symbol=CParticleEffect_AdjustDtor_1407b9c68 status=cleaned name=CParticleEffect::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CParticleEffect_AdjustDtor_1407b9c68(void* self, u32 flags)
{
    return ScalarDeletingDtor_140734f20(AdjustThis<void>(self, 0x750), flags);
}

// @decomp va=0x1407b9c14 symbol=CParticleEffect_AdjustDtor_1407b9c14 status=cleaned name=CParticleEffect::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CParticleEffect_AdjustDtor_1407b9c14(void* self, u32 flags)
{
    return ScalarDeletingDtor_140734f20(AdjustThis<void>(self, 0x760), flags);
}

extern "C" void* ScalarDeletingDtor_140738990(void* self, u32 flags); // 0x140738990

// @decomp va=0x1407b9c80 symbol=C_PhysPropClientside_AdjustDtor_1407b9c80 status=cleaned name=C_PhysPropClientside::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PhysPropClientside_AdjustDtor_1407b9c80(void* self, u32 flags)
{
    return ScalarDeletingDtor_140738990(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1407b9c98 symbol=C_PhysPropClientside_AdjustDtor_1407b9c98 status=cleaned name=C_PhysPropClientside::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PhysPropClientside_AdjustDtor_1407b9c98(void* self, u32 flags)
{
    return ScalarDeletingDtor_140738990(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1407b9c38 symbol=C_PhysPropClientside_AdjustDtor_1407b9c38 status=cleaned name=C_PhysPropClientside::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PhysPropClientside_AdjustDtor_1407b9c38(void* self, u32 flags)
{
    return ScalarDeletingDtor_140738990(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1407b9c5c symbol=C_PhysPropClientside_AdjustDtor_1407b9c5c status=cleaned name=C_PhysPropClientside::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PhysPropClientside_AdjustDtor_1407b9c5c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140738990(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140747f10(void* self, u32 flags); // 0x140747f10

// @decomp va=0x1407b9c44 symbol=CHudTrain_AdjustDtor_1407b9c44 status=cleaned name=CHudTrain::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CHudTrain_AdjustDtor_1407b9c44(void* self, u32 flags)
{
    return ScalarDeletingDtor_140747f10(AdjustThis<void>(self, 0x50), flags);
}

extern "C" void* ScalarDeletingDtor_1407698c0(void* self, u32 flags); // 0x1407698c0

// @decomp va=0x1407b9c8c symbol=Beam_t_AdjustDtor_1407b9c8c status=cleaned name=Beam_t::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Beam_t_AdjustDtor_1407b9c8c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407698c0(AdjustThis<void>(self, 0x10), flags);
}

extern "C" void* ScalarDeletingDtor_1407e1920(void* self, u32 flags); // 0x1407e1920

// @decomp va=0x14084bca4 symbol=C_BaseGrenade_AdjustDtor_14084bca4 status=cleaned name=C_BaseGrenade::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseGrenade_AdjustDtor_14084bca4(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407e1920(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x14084bd0c symbol=C_BaseGrenade_AdjustDtor_14084bd0c status=cleaned name=C_BaseGrenade::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseGrenade_AdjustDtor_14084bd0c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407e1920(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x14084bd78 symbol=C_BaseGrenade_AdjustDtor_14084bd78 status=cleaned name=C_BaseGrenade::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseGrenade_AdjustDtor_14084bd78(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407e1920(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x14084bc74 symbol=C_BaseGrenade_AdjustDtor_14084bc74 status=cleaned name=C_BaseGrenade::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseGrenade_AdjustDtor_14084bc74(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407e1920(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1407e2b90(void* self, u32 flags); // 0x1407e2b90

// @decomp va=0x14084bd9c symbol=C_BaseViewModel_AdjustDtor_14084bd9c status=cleaned name=C_BaseViewModel::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseViewModel_AdjustDtor_14084bd9c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407e2b90(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x14084bc8c symbol=C_BaseViewModel_AdjustDtor_14084bc8c status=cleaned name=C_BaseViewModel::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseViewModel_AdjustDtor_14084bc8c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407e2b90(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x14084bcd4 symbol=C_BaseViewModel_AdjustDtor_14084bcd4 status=cleaned name=C_BaseViewModel::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseViewModel_AdjustDtor_14084bcd4(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407e2b90(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x14084bd3c symbol=C_BaseViewModel_AdjustDtor_14084bd3c status=cleaned name=C_BaseViewModel::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseViewModel_AdjustDtor_14084bd3c(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407e2b90(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1407eb210(void* self, u32 flags); // 0x1407eb210

// @decomp va=0x14084bd84 symbol=C_Beam_AdjustDtor_14084bd84 status=cleaned name=C_Beam::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Beam_AdjustDtor_14084bd84(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407eb210(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x14084bc80 symbol=C_Beam_AdjustDtor_14084bc80 status=cleaned name=C_Beam::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Beam_AdjustDtor_14084bc80(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407eb210(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x14084bcc8 symbol=C_Beam_AdjustDtor_14084bcc8 status=cleaned name=C_Beam::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Beam_AdjustDtor_14084bcc8(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407eb210(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x14084bd30 symbol=C_Beam_AdjustDtor_14084bd30 status=cleaned name=C_Beam::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Beam_AdjustDtor_14084bd30(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407eb210(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1407ecd50(void* self, u32 flags); // 0x1407ecd50

// @decomp va=0x14084bc68 symbol=C_ClientSidePickup_AdjustDtor_14084bc68 status=cleaned name=C_ClientSidePickup::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ClientSidePickup_AdjustDtor_14084bc68(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407ecd50(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x14084bcbc symbol=C_ClientSidePickup_AdjustDtor_14084bcbc status=cleaned name=C_ClientSidePickup::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ClientSidePickup_AdjustDtor_14084bcbc(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407ecd50(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x14084bd24 symbol=C_ClientSidePickup_AdjustDtor_14084bd24 status=cleaned name=C_ClientSidePickup::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ClientSidePickup_AdjustDtor_14084bd24(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407ecd50(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x14084bd90 symbol=C_ClientSidePickup_AdjustDtor_14084bd90 status=cleaned name=C_ClientSidePickup::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ClientSidePickup_AdjustDtor_14084bd90(void* self, u32 flags)
{
    return ScalarDeletingDtor_1407ecd50(AdjustThis<void>(self, 0x28), flags);
}

extern "C" C_TEScriptParticleSystemBase* C_TEScriptParticleSystem_ScalarDeletingDtor(C_TEScriptParticleSystemBase* self, u32 flags); // 0x1407fd290

// @decomp va=0x14084bd54 symbol=C_TEScriptParticleSystem_AdjustDtor_14084bd54 status=cleaned name=C_TEScriptParticleSystem::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE C_TEScriptParticleSystemBase* C_TEScriptParticleSystem_AdjustDtor_14084bd54(void* self, u32 flags)
{
    return C_TEScriptParticleSystem_ScalarDeletingDtor(AdjustThis<C_TEScriptParticleSystemBase>(self, 0x10), flags);
}

extern "C" C_TEScriptParticleSystemBase* C_TEScriptParticleSystemOnEntity_ScalarDeletingDtor(C_TEScriptParticleSystemBase* self, u32 flags); // 0x1407fd5f0

// @decomp va=0x14084bd48 symbol=C_TEScriptParticleSystemOnEntity_AdjustDtor_14084bd48 status=cleaned name=C_TEScriptParticleSystemOnEntity::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE C_TEScriptParticleSystemBase* C_TEScriptParticleSystemOnEntity_AdjustDtor_14084bd48(void* self, u32 flags)
{
    return C_TEScriptParticleSystemOnEntity_ScalarDeletingDtor(AdjustThis<C_TEScriptParticleSystemBase>(self, 0x10), flags);
}

extern "C" C_TEScriptParticleSystemBase* C_TEScriptParticleSystemOnEntityWithPos_ScalarDeletingDtor(C_TEScriptParticleSystemBase* self, u32 flags); // 0x1407fda60

// @decomp va=0x14084bd00 symbol=C_TEScriptParticleSystemOnEntityWithPos_AdjustDtor_14084bd00 status=cleaned name=C_TEScriptParticleSystemOnEntityWithPos::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE C_TEScriptParticleSystemBase* C_TEScriptParticleSystemOnEntityWithPos_AdjustDtor_14084bd00(void* self, u32 flags)
{
    return C_TEScriptParticleSystemOnEntityWithPos_ScalarDeletingDtor(AdjustThis<C_TEScriptParticleSystemBase>(self, 0x10), flags);
}

extern "C" void* ScalarDeletingDtor_14082aee0(void* self, u32 flags); // 0x14082aee0

// @decomp va=0x14084bd60 symbol=C_GameRulesProxy_AdjustDtor_14084bd60 status=cleaned name=C_GameRulesProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GameRulesProxy_AdjustDtor_14084bd60(void* self, u32 flags)
{
    return ScalarDeletingDtor_14082aee0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x14084bc50 symbol=C_GameRulesProxy_AdjustDtor_14084bc50 status=cleaned name=C_GameRulesProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GameRulesProxy_AdjustDtor_14084bc50(void* self, u32 flags)
{
    return ScalarDeletingDtor_14082aee0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x14084bcb0 symbol=C_GameRulesProxy_AdjustDtor_14084bcb0 status=cleaned name=C_GameRulesProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GameRulesProxy_AdjustDtor_14084bcb0(void* self, u32 flags)
{
    return ScalarDeletingDtor_14082aee0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x14084bd18 symbol=C_GameRulesProxy_AdjustDtor_14084bd18 status=cleaned name=C_GameRulesProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GameRulesProxy_AdjustDtor_14084bd18(void* self, u32 flags)
{
    return ScalarDeletingDtor_14082aee0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14083a4a0(void* self, u32 flags); // 0x14083a4a0

// @decomp va=0x14084bc98 symbol=C_GlobalNonRewinding_AdjustDtor_14084bc98 status=cleaned name=C_GlobalNonRewinding::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GlobalNonRewinding_AdjustDtor_14084bc98(void* self, u32 flags)
{
    return ScalarDeletingDtor_14083a4a0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x14084bcf4 symbol=C_GlobalNonRewinding_AdjustDtor_14084bcf4 status=cleaned name=C_GlobalNonRewinding::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GlobalNonRewinding_AdjustDtor_14084bcf4(void* self, u32 flags)
{
    return ScalarDeletingDtor_14083a4a0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x14084bd6c symbol=C_GlobalNonRewinding_AdjustDtor_14084bd6c status=cleaned name=C_GlobalNonRewinding::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GlobalNonRewinding_AdjustDtor_14084bd6c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14083a4a0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x14084bc5c symbol=C_GlobalNonRewinding_AdjustDtor_14084bc5c status=cleaned name=C_GlobalNonRewinding::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_GlobalNonRewinding_AdjustDtor_14084bc5c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14083a4a0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140853c30(void* self, u32 flags); // 0x140853c30

// @decomp va=0x1409039b8 symbol=C_PlayerDecoy_AdjustDtor_1409039b8 status=cleaned name=C_PlayerDecoy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerDecoy_AdjustDtor_1409039b8(void* self, u32 flags)
{
    return ScalarDeletingDtor_140853c30(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140903a78 symbol=C_PlayerDecoy_AdjustDtor_140903a78 status=cleaned name=C_PlayerDecoy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerDecoy_AdjustDtor_140903a78(void* self, u32 flags)
{
    return ScalarDeletingDtor_140853c30(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140903b14 symbol=C_PlayerDecoy_AdjustDtor_140903b14 status=cleaned name=C_PlayerDecoy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerDecoy_AdjustDtor_140903b14(void* self, u32 flags)
{
    return ScalarDeletingDtor_140853c30(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140903904 symbol=C_PlayerDecoy_AdjustDtor_140903904 status=cleaned name=C_PlayerDecoy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerDecoy_AdjustDtor_140903904(void* self, u32 flags)
{
    return ScalarDeletingDtor_140853c30(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140875ec0(void* self, u32 flags); // 0x140875ec0

// @decomp va=0x140903a18 symbol=C_PlayerTasklist_AdjustDtor_140903a18 status=cleaned name=C_PlayerTasklist::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerTasklist_AdjustDtor_140903a18(void* self, u32 flags)
{
    return ScalarDeletingDtor_140875ec0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140903acc symbol=C_PlayerTasklist_AdjustDtor_140903acc status=cleaned name=C_PlayerTasklist::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerTasklist_AdjustDtor_140903acc(void* self, u32 flags)
{
    return ScalarDeletingDtor_140875ec0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1409038a4 symbol=C_PlayerTasklist_AdjustDtor_1409038a4 status=cleaned name=C_PlayerTasklist::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerTasklist_AdjustDtor_1409038a4(void* self, u32 flags)
{
    return ScalarDeletingDtor_140875ec0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140903964 symbol=C_PlayerTasklist_AdjustDtor_140903964 status=cleaned name=C_PlayerTasklist::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerTasklist_AdjustDtor_140903964(void* self, u32 flags)
{
    return ScalarDeletingDtor_140875ec0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14087ad80(void* self, u32 flags); // 0x14087ad80

// @decomp va=0x140903a90 symbol=C_PlayerWaypoint_AdjustDtor_140903a90 status=cleaned name=C_PlayerWaypoint::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerWaypoint_AdjustDtor_140903a90(void* self, u32 flags)
{
    return ScalarDeletingDtor_14087ad80(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140903b2c symbol=C_PlayerWaypoint_AdjustDtor_140903b2c status=cleaned name=C_PlayerWaypoint::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerWaypoint_AdjustDtor_140903b2c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14087ad80(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x14090391c symbol=C_PlayerWaypoint_AdjustDtor_14090391c status=cleaned name=C_PlayerWaypoint::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerWaypoint_AdjustDtor_14090391c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14087ad80(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1409039e8 symbol=C_PlayerWaypoint_AdjustDtor_1409039e8 status=cleaned name=C_PlayerWaypoint::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PlayerWaypoint_AdjustDtor_1409039e8(void* self, u32 flags)
{
    return ScalarDeletingDtor_14087ad80(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140884b20(void* self, u32 flags); // 0x140884b20

// @decomp va=0x140903ae4 symbol=C_PropSurvival_AdjustDtor_140903ae4 status=cleaned name=C_PropSurvival::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PropSurvival_AdjustDtor_140903ae4(void* self, u32 flags)
{
    return ScalarDeletingDtor_140884b20(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1409038bc symbol=C_PropSurvival_AdjustDtor_1409038bc status=cleaned name=C_PropSurvival::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PropSurvival_AdjustDtor_1409038bc(void* self, u32 flags)
{
    return ScalarDeletingDtor_140884b20(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x14090397c symbol=C_PropSurvival_AdjustDtor_14090397c status=cleaned name=C_PropSurvival::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PropSurvival_AdjustDtor_14090397c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140884b20(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140903a48 symbol=C_PropSurvival_AdjustDtor_140903a48 status=cleaned name=C_PropSurvival::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_PropSurvival_AdjustDtor_140903a48(void* self, u32 flags)
{
    return ScalarDeletingDtor_140884b20(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140886b00(void* self, u32 flags); // 0x140886b00

// @decomp va=0x140903910 symbol=C_ScriptNetData_SNDC_GLOBAL_AdjustDtor_140903910 status=cleaned name=C_ScriptNetData_SNDC_GLOBAL::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_GLOBAL_AdjustDtor_140903910(void* self, u32 flags)
{
    return ScalarDeletingDtor_140886b00(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1409039c4 symbol=C_ScriptNetData_SNDC_GLOBAL_AdjustDtor_1409039c4 status=cleaned name=C_ScriptNetData_SNDC_GLOBAL::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_GLOBAL_AdjustDtor_1409039c4(void* self, u32 flags)
{
    return ScalarDeletingDtor_140886b00(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140903a84 symbol=C_ScriptNetData_SNDC_GLOBAL_AdjustDtor_140903a84 status=cleaned name=C_ScriptNetData_SNDC_GLOBAL::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_GLOBAL_AdjustDtor_140903a84(void* self, u32 flags)
{
    return ScalarDeletingDtor_140886b00(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140903b20 symbol=C_ScriptNetData_SNDC_GLOBAL_AdjustDtor_140903b20 status=cleaned name=C_ScriptNetData_SNDC_GLOBAL::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_GLOBAL_AdjustDtor_140903b20(void* self, u32 flags)
{
    return ScalarDeletingDtor_140886b00(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140887130(void* self, u32 flags); // 0x140887130

// @decomp va=0x140903a0c symbol=C_ScriptNetData_SNDC_PLAYER_GLOBAL_AdjustDtor_140903a0c status=cleaned name=C_ScriptNetData_SNDC_PLAYER_GLOBAL::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_PLAYER_GLOBAL_AdjustDtor_140903a0c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140887130(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140903880 symbol=C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE_AdjustDtor_140903880 status=cleaned name=C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE_AdjustDtor_140903880(void* self, u32 flags)
{
    return ScalarDeletingDtor_140887130(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140903898 symbol=C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE_AdjustDtor_140903898 status=cleaned name=C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE_AdjustDtor_140903898(void* self, u32 flags)
{
    return ScalarDeletingDtor_140887130(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140903958 symbol=C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE_AdjustDtor_140903958 status=cleaned name=C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_PLAYER_EXCLUSIVE_AdjustDtor_140903958(void* self, u32 flags)
{
    return ScalarDeletingDtor_140887130(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140887dc0(void* self, u32 flags); // 0x140887dc0

// @decomp va=0x140903a3c symbol=C_ScriptNetData_SNDC_TITAN_SOUL_AdjustDtor_140903a3c status=cleaned name=C_ScriptNetData_SNDC_TITAN_SOUL::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_TITAN_SOUL_AdjustDtor_140903a3c(void* self, u32 flags)
{
    return ScalarDeletingDtor_140887dc0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140903afc symbol=C_ScriptNetData_SNDC_TITAN_SOUL_AdjustDtor_140903afc status=cleaned name=C_ScriptNetData_SNDC_TITAN_SOUL::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_TITAN_SOUL_AdjustDtor_140903afc(void* self, u32 flags)
{
    return ScalarDeletingDtor_140887dc0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x1409038ec symbol=C_ScriptNetData_SNDC_TITAN_SOUL_AdjustDtor_1409038ec status=cleaned name=C_ScriptNetData_SNDC_TITAN_SOUL::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_TITAN_SOUL_AdjustDtor_1409038ec(void* self, u32 flags)
{
    return ScalarDeletingDtor_140887dc0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1409039ac symbol=C_ScriptNetData_SNDC_TITAN_SOUL_AdjustDtor_1409039ac status=cleaned name=C_ScriptNetData_SNDC_TITAN_SOUL::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_TITAN_SOUL_AdjustDtor_1409039ac(void* self, u32 flags)
{
    return ScalarDeletingDtor_140887dc0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140888450(void* self, u32 flags); // 0x140888450

// @decomp va=0x1409039dc symbol=C_ScriptNetData_SNDC_DEATH_BOX_AdjustDtor_1409039dc status=cleaned name=C_ScriptNetData_SNDC_DEATH_BOX::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_DEATH_BOX_AdjustDtor_1409039dc(void* self, u32 flags)
{
    return ScalarDeletingDtor_140888450(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140903aa8 symbol=C_ScriptNetData_SNDC_DEATH_BOX_AdjustDtor_140903aa8 status=cleaned name=C_ScriptNetData_SNDC_DEATH_BOX::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_DEATH_BOX_AdjustDtor_140903aa8(void* self, u32 flags)
{
    return ScalarDeletingDtor_140888450(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140903b44 symbol=C_ScriptNetData_SNDC_DEATH_BOX_AdjustDtor_140903b44 status=cleaned name=C_ScriptNetData_SNDC_DEATH_BOX::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_DEATH_BOX_AdjustDtor_140903b44(void* self, u32 flags)
{
    return ScalarDeletingDtor_140888450(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140903934 symbol=C_ScriptNetData_SNDC_DEATH_BOX_AdjustDtor_140903934 status=cleaned name=C_ScriptNetData_SNDC_DEATH_BOX::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_SNDC_DEATH_BOX_AdjustDtor_140903934(void* self, u32 flags)
{
    return ScalarDeletingDtor_140888450(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140888cb0(void* self, u32 flags); // 0x140888cb0

// @decomp va=0x140903994 symbol=C_ScriptNetData_AdjustDtor_140903994 status=cleaned name=C_ScriptNetData::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_AdjustDtor_140903994(void* self, u32 flags)
{
    return ScalarDeletingDtor_140888cb0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140903a60 symbol=C_ScriptNetData_AdjustDtor_140903a60 status=cleaned name=C_ScriptNetData::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_AdjustDtor_140903a60(void* self, u32 flags)
{
    return ScalarDeletingDtor_140888cb0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140903b08 symbol=C_ScriptNetData_AdjustDtor_140903b08 status=cleaned name=C_ScriptNetData::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_AdjustDtor_140903b08(void* self, u32 flags)
{
    return ScalarDeletingDtor_140888cb0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1409038f8 symbol=C_ScriptNetData_AdjustDtor_1409038f8 status=cleaned name=C_ScriptNetData::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetData_AdjustDtor_1409038f8(void* self, u32 flags)
{
    return ScalarDeletingDtor_140888cb0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14088ac40(void* self, u32 flags); // 0x14088ac40

// @decomp va=0x140903a00 symbol=C_ScriptNetDataGlobal_AdjustDtor_140903a00 status=cleaned name=C_ScriptNetDataGlobal::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetDataGlobal_AdjustDtor_140903a00(void* self, u32 flags)
{
    return ScalarDeletingDtor_14088ac40(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140903ac0 symbol=C_ScriptNetDataGlobal_AdjustDtor_140903ac0 status=cleaned name=C_ScriptNetDataGlobal::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetDataGlobal_AdjustDtor_140903ac0(void* self, u32 flags)
{
    return ScalarDeletingDtor_14088ac40(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x14090388c symbol=C_ScriptNetDataGlobal_AdjustDtor_14090388c status=cleaned name=C_ScriptNetDataGlobal::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetDataGlobal_AdjustDtor_14090388c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14088ac40(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x14090394c symbol=C_ScriptNetDataGlobal_AdjustDtor_14090394c status=cleaned name=C_ScriptNetDataGlobal::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptNetDataGlobal_AdjustDtor_14090394c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14088ac40(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14088e740(void* self, u32 flags); // 0x14088e740

// @decomp va=0x1409039f4 symbol=ScriptMoverLightweight_Client_AdjustDtor_1409039f4 status=cleaned name=ScriptMoverLightweight_Client::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* ScriptMoverLightweight_Client_AdjustDtor_1409039f4(void* self, u32 flags)
{
    return ScalarDeletingDtor_14088e740(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140903ab4 symbol=DoorMover_Client_AdjustDtor_140903ab4 status=cleaned name=DoorMover_Client::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* DoorMover_Client_AdjustDtor_140903ab4(void* self, u32 flags)
{
    return ScalarDeletingDtor_14088e740(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140903874 symbol=ScriptMoverLightweight_Client_AdjustDtor_140903874 status=cleaned name=ScriptMoverLightweight_Client::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* ScriptMoverLightweight_Client_AdjustDtor_140903874(void* self, u32 flags)
{
    return ScalarDeletingDtor_14088e740(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140903940 symbol=ScriptMoverLightweight_Client_AdjustDtor_140903940 status=cleaned name=ScriptMoverLightweight_Client::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* ScriptMoverLightweight_Client_AdjustDtor_140903940(void* self, u32 flags)
{
    return ScalarDeletingDtor_14088e740(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14088edb0(void* self, u32 flags); // 0x14088edb0

// @decomp va=0x1409039d0 symbol=C_ScriptMover_AdjustDtor_1409039d0 status=cleaned name=C_ScriptMover::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptMover_AdjustDtor_1409039d0(void* self, u32 flags)
{
    return ScalarDeletingDtor_14088edb0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140903a9c symbol=C_ScriptMover_AdjustDtor_140903a9c status=cleaned name=C_ScriptMover::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptMover_AdjustDtor_140903a9c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14088edb0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140903b38 symbol=C_ScriptMover_AdjustDtor_140903b38 status=cleaned name=C_ScriptMover::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptMover_AdjustDtor_140903b38(void* self, u32 flags)
{
    return ScalarDeletingDtor_14088edb0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140903928 symbol=C_ScriptMover_AdjustDtor_140903928 status=cleaned name=C_ScriptMover::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptMover_AdjustDtor_140903928(void* self, u32 flags)
{
    return ScalarDeletingDtor_14088edb0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_140897250(void* self, u32 flags); // 0x140897250

// @decomp va=0x140903af0 symbol=C_ScriptMoverTrainNode_AdjustDtor_140903af0 status=cleaned name=C_ScriptMoverTrainNode::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptMoverTrainNode_AdjustDtor_140903af0(void* self, u32 flags)
{
    return ScalarDeletingDtor_140897250(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1409038c8 symbol=C_ScriptMoverTrainNode_AdjustDtor_1409038c8 status=cleaned name=C_ScriptMoverTrainNode::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptMoverTrainNode_AdjustDtor_1409038c8(void* self, u32 flags)
{
    return ScalarDeletingDtor_140897250(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140903988 symbol=C_ScriptMoverTrainNode_AdjustDtor_140903988 status=cleaned name=C_ScriptMoverTrainNode::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptMoverTrainNode_AdjustDtor_140903988(void* self, u32 flags)
{
    return ScalarDeletingDtor_140897250(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x140903a54 symbol=C_ScriptMoverTrainNode_AdjustDtor_140903a54 status=cleaned name=C_ScriptMoverTrainNode::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_ScriptMoverTrainNode_AdjustDtor_140903a54(void* self, u32 flags)
{
    return ScalarDeletingDtor_140897250(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14089add0(void* self, u32 flags); // 0x14089add0

// @decomp va=0x1409038e0 symbol=C_Sprite_AdjustDtor_1409038e0 status=cleaned name=C_Sprite::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Sprite_AdjustDtor_1409038e0(void* self, u32 flags)
{
    return ScalarDeletingDtor_14089add0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x1409039a0 symbol=C_Sprite_AdjustDtor_1409039a0 status=cleaned name=C_Sprite::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_Sprite_AdjustDtor_1409039a0(void* self, u32 flags)
{
    return ScalarDeletingDtor_14089add0(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x140903a6c symbol=C_SpriteOriented_AdjustDtor_140903a6c status=cleaned name=C_SpriteOriented::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_SpriteOriented_AdjustDtor_140903a6c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14089add0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1409038d4 symbol=C_SpriteOriented_AdjustDtor_1409038d4 status=cleaned name=C_SpriteOriented::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_SpriteOriented_AdjustDtor_1409038d4(void* self, u32 flags)
{
    return ScalarDeletingDtor_14089add0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_1408a58f0(void* self, u32 flags); // 0x1408a58f0

// @decomp va=0x140903970 symbol=C_TriggerSlip_AdjustDtor_140903970 status=cleaned name=C_TriggerSlip::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerSlip_AdjustDtor_140903970(void* self, u32 flags)
{
    return ScalarDeletingDtor_1408a58f0(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x140903ad8 symbol=C_TriggerSlip_AdjustDtor_140903ad8 status=cleaned name=C_TriggerSlip::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerSlip_AdjustDtor_140903ad8(void* self, u32 flags)
{
    return ScalarDeletingDtor_1408a58f0(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x1409038b0 symbol=C_TriggerSlip_AdjustDtor_1409038b0 status=cleaned name=C_TriggerSlip::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_TriggerSlip_AdjustDtor_1409038b0(void* self, u32 flags)
{
    return ScalarDeletingDtor_1408a58f0(AdjustThis<void>(self, 0x28), flags);
}

extern "C" void* ScalarDeletingDtor_14090cb90(void* self, u32 flags); // 0x14090cb90

// @decomp va=0x14090d844 symbol=C_BaseParticleEntity_AdjustDtor_14090d844 status=cleaned name=C_BaseParticleEntity::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseParticleEntity_AdjustDtor_14090d844(void* self, u32 flags)
{
    return ScalarDeletingDtor_14090cb90(AdjustThis<void>(self, 0x10), flags);
}

// @decomp va=0x14090d820 symbol=C_BaseParticleEntity_AdjustDtor_14090d820 status=cleaned name=C_BaseParticleEntity::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseParticleEntity_AdjustDtor_14090d820(void* self, u32 flags)
{
    return ScalarDeletingDtor_14090cb90(AdjustThis<void>(self, 0x18), flags);
}

// @decomp va=0x14090d82c symbol=C_BaseParticleEntity_AdjustDtor_14090d82c status=cleaned name=C_BaseParticleEntity::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseParticleEntity_AdjustDtor_14090d82c(void* self, u32 flags)
{
    return ScalarDeletingDtor_14090cb90(AdjustThis<void>(self, 0x20), flags);
}

// @decomp va=0x14090d838 symbol=C_BaseParticleEntity_AdjustDtor_14090d838 status=cleaned name=C_BaseParticleEntity::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseParticleEntity_AdjustDtor_14090d838(void* self, u32 flags)
{
    return ScalarDeletingDtor_14090cb90(AdjustThis<void>(self, 0x28), flags);
}

// @decomp va=0x14090d814 symbol=C_BaseParticleEntity_AdjustDtor_14090d814 status=cleaned name=C_BaseParticleEntity::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE void* C_BaseParticleEntity_AdjustDtor_14090d814(void* self, u32 flags)
{
    return ScalarDeletingDtor_14090cb90(AdjustThis<void>(self, 0xA00), flags);
}

struct SoundStopEffect;
extern "C" void* Client_GetOwner_1405a9320(void* self); // 0x1405a9320
extern "C" void StopSoundAtPositionForLocalPlayer(SoundStopEffect* self); // 0x1409e5ae0

// @decomp va=0x1406bd308 symbol=Client_GetOwner_1405a9320_Adjust_1406bd308 status=cleaned name=Client_GetOwner_1405a9320_Adjust_1406bd308 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_GetOwner_1405a9320_Adjust_1406bd308(void* self)
{
    return Client_GetOwner_1405a9320(AdjustThis<void>(self, 0x8));
}

// @decomp va=0x1406bd524 symbol=Client_GetOwner_1405a9320_Adjust_1406bd524 status=cleaned name=Client_GetOwner_1405a9320_Adjust_1406bd524 subsys=client_entities
extern "C" DECOMP_NOINLINE void* Client_GetOwner_1405a9320_Adjust_1406bd524(void* self)
{
    return Client_GetOwner_1405a9320(AdjustThis<void>(self, 0x10));
}

// @decomp va=0x14084bce8 symbol=StopSoundAtPositionForLocalPlayer_Adjust_14084bce8 status=cleaned name=StopSoundAtPositionForLocalPlayer_Adjust subsys=client_entities
extern "C" DECOMP_NOINLINE void StopSoundAtPositionForLocalPlayer_Adjust_14084bce8(void* self)
{
    return StopSoundAtPositionForLocalPlayer(AdjustThis<SoundStopEffect>(self, 0x8));
}
