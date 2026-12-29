// Particle operator attribute mask queries mapping operator flags to particle attribute bitmasks
#include "tier0/platform.h"
#include <intrin.h>

namespace ParticleDefinition
{
struct Operator;
struct Methods
{
    void* slots[7];
    u32 (*AttributeMask)(Operator*);
};

struct Operator
{
    const Methods* methods;
};

static FORCEINLINE u32 InitialMask(u32 value)
{
    u32 mask;
    _addcarry_u32(0, value, 0, &mask);
    return mask;
}

static FORCEINLINE u32 ConvertAttributes(u32 attributes)
{
    u32 mask = InitialMask((attributes & 5) ? 2 : 0);
    if (attributes & 0x102)     mask |= 4;
    if (attributes & 0x101030)  mask |= 0x10;
    if (attributes & 0x1800408) mask |= 0x20;
    if (attributes & 0x100C0)   mask |= 0x40;
    if (attributes & 0x2200)    mask |= 0x80;
    if (attributes & 0xC000)    mask |= 0x100;
    if (attributes & 0x280000)  mask |= 0x200;
    return mask;
}

// The stack allocation includes padding above the operator fields.
template<size_t Size>
static FORCEINLINE u32 QueryAttributes(const Methods& methods)
{
    struct Instance : Operator { u8 data[Size - sizeof(Operator)]; };
    Instance op;
    op.methods = &methods;
    return ConvertAttributes(methods.AttributeMask(&op));
}
}

using namespace ParticleDefinition;

extern "C" const Methods C_OP_BoxConstraint_Methods_1414BEAA0;

// @decomp va=0x140aac1d0 symbol=C_OP_BoxConstraint_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_OP_BoxConstraint_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_BoxConstraint_Methods_1414BEAA0);
}

extern "C" const Methods C_OP_WorldTraceConstraint_Methods_1414BEC30;

// @decomp va=0x140aac350 symbol=C_OP_WorldTraceConstraint_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_OP_WorldTraceConstraint_QueryAttributeMask()
{
    return QueryAttributes<0x130>(C_OP_WorldTraceConstraint_Methods_1414BEC30);
}

extern "C" const Methods C_OP_WorldCollideConstraint_Methods_1414BE560;

// @decomp va=0x140aac480 symbol=C_OP_WorldCollideConstraint_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_OP_WorldCollideConstraint_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_WorldCollideConstraint_Methods_1414BE560);
}

extern "C" const Methods C_OP_PlanarConstraint_Methods_1414BE880;

// @decomp va=0x140aac5a0 symbol=C_OP_PlanarConstraint_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_OP_PlanarConstraint_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_PlanarConstraint_Methods_1414BE880);
}

extern "C" const Methods C_OP_ConstrainDistanceToPath_Methods_1414BF028;

// @decomp va=0x140aac710 symbol=C_OP_ConstrainDistanceToPath_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_OP_ConstrainDistanceToPath_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_OP_ConstrainDistanceToPath_Methods_1414BF028);
}

extern "C" const Methods C_OP_ConstrainDistance_Methods_1414BEDC0;

// @decomp va=0x140aac860 symbol=C_OP_ConstrainDistance_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u32 C_OP_ConstrainDistance_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_ConstrainDistance_Methods_1414BEDC0);
}

extern "C" const Methods C_INIT_RemapInitialCPDirectionToRotation_Methods_1414C2D30;

// @decomp va=0x140ac2ab0 symbol=C_INIT_RemapInitialCPDirectionToRotation_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RemapInitialCPDirectionToRotation_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_RemapInitialCPDirectionToRotation_Methods_1414C2D30);
}

extern "C" const Methods C_INIT_RemapInitialDirectionToCPToVector_Methods_1414C01A0;

// @decomp va=0x140ac2c00 symbol=C_INIT_RemapInitialDirectionToCPToVector_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RemapInitialDirectionToCPToVector_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_RemapInitialDirectionToCPToVector_Methods_1414C01A0);
}

extern "C" const Methods C_INIT_InitFromParentKilled_Methods_1414C3C18;

// @decomp va=0x140ac2d70 symbol=C_INIT_InitFromParentKilled_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_InitFromParentKilled_QueryAttributeMask()
{
    return QueryAttributes<0x100>(C_INIT_InitFromParentKilled_Methods_1414C3C18);
}

extern "C" const Methods C_INIT_NormalOffset_Methods_1414C4338;

// @decomp va=0x140ac2f90 symbol=C_INIT_NormalOffset_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_NormalOffset_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_NormalOffset_Methods_1414C4338);
}

extern "C" const Methods C_INIT_NormalAlignToCP_Methods_1414BFC60;

// @decomp va=0x140ac3120 symbol=C_INIT_NormalAlignToCP_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_NormalAlignToCP_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_NormalAlignToCP_Methods_1414BFC60);
}

extern "C" const Methods C_INIT_ModelCull_Methods_1414C15C0;

// @decomp va=0x140ac3280 symbol=C_INIT_ModelCull_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_ModelCull_QueryAttributeMask()
{
    return QueryAttributes<0x100>(C_INIT_ModelCull_Methods_1414C15C0);
}

extern "C" const Methods C_INIT_CreateFromPlaneCache_Methods_1414C50B0;

// @decomp va=0x140ac3410 symbol=C_INIT_CreateFromPlaneCache_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_CreateFromPlaneCache_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_CreateFromPlaneCache_Methods_1414C50B0);
}

extern "C" const Methods C_INIT_LifespanFromVelocity_Methods_1414C4CB8;

// @decomp va=0x140ac3580 symbol=C_INIT_LifespanFromVelocity_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_LifespanFromVelocity_QueryAttributeMask()
{
    return QueryAttributes<0x130>(C_INIT_LifespanFromVelocity_Methods_1414C4CB8);
}

extern "C" const Methods C_INIT_CreateFromParentParticles_Methods_1414C1D20;

// @decomp va=0x140ac3840 symbol=C_INIT_CreateFromParentParticles_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_CreateFromParentParticles_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_INIT_CreateFromParentParticles_Methods_1414C1D20);
}

extern "C" const Methods C_INIT_ChaoticAttractor_Methods_1414C48C0;

// @decomp va=0x140ac3980 symbol=C_INIT_ChaoticAttractor_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_ChaoticAttractor_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_ChaoticAttractor_Methods_1414C48C0);
}

extern "C" const Methods C_INIT_RandomSecondSequence_Methods_1414C2EC0;

// @decomp va=0x140ac3d90 symbol=C_INIT_RandomSecondSequence_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomSecondSequence_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_INIT_RandomSecondSequence_Methods_1414C2EC0);
}

extern "C" const Methods C_INIT_RandomYawFlip_Methods_1414C0800;

// @decomp va=0x140ac3ec0 symbol=C_INIT_RandomYawFlip_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomYawFlip_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_INIT_RandomYawFlip_Methods_1414C0800);
}

extern "C" const Methods C_INIT_InitialRepulsionVelocity_Methods_1414C0EA8;

// @decomp va=0x140ac3ff0 symbol=C_INIT_InitialRepulsionVelocity_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_InitialRepulsionVelocity_QueryAttributeMask()
{
    return QueryAttributes<0x130>(C_INIT_InitialRepulsionVelocity_Methods_1414C0EA8);
}

extern "C" const Methods C_INIT_CreateSequentialPath_Methods_1414C28F0;

// @decomp va=0x140ac4120 symbol=C_INIT_CreateSequentialPath_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_CreateSequentialPath_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_CreateSequentialPath_Methods_1414C28F0);
}

extern "C" const Methods C_INIT_CreateInHierarchy_Methods_1414C1B90;

// @decomp va=0x140ac4440 symbol=C_INIT_CreateInHierarchy_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_CreateInHierarchy_QueryAttributeMask()
{
    return QueryAttributes<0xC0>(C_INIT_CreateInHierarchy_Methods_1414C1B90);
}

extern "C" const Methods C_INIT_SequenceLifeTime_Methods_1414C0AF8;

// @decomp va=0x140ac4600 symbol=C_INIT_SequenceLifeTime_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_SequenceLifeTime_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_INIT_SequenceLifeTime_Methods_1414C0AF8);
}

extern "C" const Methods C_INIT_AgeNoise_Methods_1414C1EB0;

// @decomp va=0x140ac4720 symbol=C_INIT_AgeNoise_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_AgeNoise_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_AgeNoise_Methods_1414C1EB0);
}

extern "C" const Methods C_INIT_VelocityFromCP_Methods_1414C38B0;

// @decomp va=0x140ac48a0 symbol=C_INIT_VelocityFromCP_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_VelocityFromCP_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_INIT_VelocityFromCP_Methods_1414C38B0);
}

extern "C" const Methods C_INIT_InheritVelocity_Methods_1414C0010;

// @decomp va=0x140ac49e0 symbol=C_INIT_InheritVelocity_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_InheritVelocity_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_INIT_InheritVelocity_Methods_1414C0010);
}

extern "C" const Methods C_INIT_MoveBetweenPoints_Methods_1414C3FD0;

// @decomp va=0x140ac4be0 symbol=C_INIT_MoveBetweenPoints_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_MoveBetweenPoints_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_MoveBetweenPoints_Methods_1414C3FD0);
}

extern "C" const Methods C_INIT_CreateAlongPath_Methods_1414C0628;

// @decomp va=0x140ac4d00 symbol=C_INIT_CreateAlongPath_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_CreateAlongPath_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_CreateAlongPath_Methods_1414C0628);
}

extern "C" const Methods C_INIT_PositionWarp_Methods_1414C5EE0;

// @decomp va=0x140ac4f10 symbol=C_INIT_PositionWarp_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_PositionWarp_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_PositionWarp_Methods_1414C5EE0);
}

extern "C" const Methods C_INIT_SequenceFromCP_Methods_1414C5418;

// @decomp va=0x140ac50a0 symbol=C_INIT_SequenceFromCP_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_SequenceFromCP_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_INIT_SequenceFromCP_Methods_1414C5418);
}

extern "C" const Methods C_INIT_RandomSequence_Methods_1414BFE38;

// @decomp va=0x140ac5200 symbol=C_INIT_RandomSequence_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomSequence_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_INIT_RandomSequence_Methods_1414BFE38);
}

extern "C" const Methods C_INIT_RandomTrailLength_Methods_1414C23F0;

// @decomp va=0x140ac5320 symbol=C_INIT_RandomTrailLength_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomTrailLength_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_INIT_RandomTrailLength_Methods_1414C23F0);
}

extern "C" const Methods C_INIT_RandomYaw_Methods_1414C66D0;

// @decomp va=0x140ac5710 symbol=C_INIT_RandomYaw_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomYaw_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_RandomYaw_Methods_1414C66D0);
}

extern "C" const Methods C_INIT_RandomRotationSpeed_Methods_1414C3DA8;

// @decomp va=0x140ac5850 symbol=C_INIT_RandomRotationSpeed_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomRotationSpeed_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_RandomRotationSpeed_Methods_1414C3DA8);
}

extern "C" const Methods C_INIT_RandomRotation_Methods_1414C25C8;

// @decomp va=0x140ac5970 symbol=C_INIT_RandomRotation_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomRotation_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_RandomRotation_Methods_1414C25C8);
}

extern "C" const Methods C_INIT_RandomAlpha_Methods_1414C41A8;

// @decomp va=0x140ac5a90 symbol=C_INIT_RandomAlpha_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomAlpha_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_INIT_RandomAlpha_Methods_1414C41A8);
}

extern "C" const Methods C_INIT_RandomRadius_Methods_1414C3548;

// @decomp va=0x140ac5bb0 symbol=C_INIT_RandomRadius_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomRadius_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_INIT_RandomRadius_Methods_1414C3548);
}

extern "C" const Methods C_INIT_RandomVectorComponent_Methods_1414C36D8;

// @decomp va=0x140ac5cf0 symbol=C_INIT_RandomVectorComponent_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomVectorComponent_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_INIT_RandomVectorComponent_Methods_1414C36D8);
}

extern "C" const Methods C_INIT_RandomVector_Methods_1414C1430;

// @decomp va=0x140ac5e10 symbol=C_INIT_RandomVector_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomVector_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_RandomVector_Methods_1414C1430);
}

extern "C" const Methods C_INIT_RandomScalar_Methods_1414C0498;

// @decomp va=0x140ac5f30 symbol=C_INIT_RandomScalar_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomScalar_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_INIT_RandomScalar_Methods_1414C0498);
}

extern "C" const Methods C_INIT_RandomLifeTime_Methods_1414BFA88;

// @decomp va=0x140ac6050 symbol=C_INIT_RandomLifeTime_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RandomLifeTime_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_INIT_RandomLifeTime_Methods_1414BFA88);
}

extern "C" const Methods C_INIT_InitialVelocityNoise_Methods_1414C5AA0;

// @decomp va=0x140ac6170 symbol=C_INIT_InitialVelocityNoise_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_InitialVelocityNoise_QueryAttributeMask()
{
    return QueryAttributes<0xD0>(C_INIT_InitialVelocityNoise_Methods_1414C5AA0);
}

extern "C" const Methods C_INIT_VelocityRandom_Methods_1414C64F8;

// @decomp va=0x140ac6360 symbol=C_INIT_VelocityRandom_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_VelocityRandom_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_VelocityRandom_Methods_1414C64F8);
}

extern "C" const Methods C_INIT_PositionPlaceOnGround_Methods_1414C3A88;

// @decomp va=0x140ac64e0 symbol=C_INIT_PositionPlaceOnGround_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_PositionPlaceOnGround_QueryAttributeMask()
{
    return QueryAttributes<0x110>(C_INIT_PositionPlaceOnGround_Methods_1414C3A88);
}

extern "C" const Methods C_INIT_PositionOffset_Methods_1414C55A8;

// @decomp va=0x140ac6680 symbol=C_INIT_PositionOffset_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_PositionOffset_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_PositionOffset_Methods_1414C55A8);
}

extern "C" const Methods C_INIT_CreateWithinBox_Methods_1414C3050;

// @decomp va=0x140ac6800 symbol=C_INIT_CreateWithinBox_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_CreateWithinBox_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_CreateWithinBox_Methods_1414C3050);
}

extern "C" const Methods C_INIT_CreateWithinControlPointBox_Methods_1414C1928;

// @decomp va=0x140ac6920 symbol=C_INIT_CreateWithinControlPointBox_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_CreateWithinControlPointBox_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_CreateWithinControlPointBox_Methods_1414C1928);
}

extern "C" const Methods C_INIT_CreateWithinSphere_Methods_1414C2088;

// @decomp va=0x140ac6a40 symbol=C_INIT_CreateWithinSphere_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_CreateWithinSphere_QueryAttributeMask()
{
    return QueryAttributes<0xD0>(C_INIT_CreateWithinSphere_Methods_1414C2088);
}

extern "C" const Methods C_INIT_SetHitboxToModel_Methods_1414C1798;

// @decomp va=0x140ac6c50 symbol=C_INIT_SetHitboxToModel_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_SetHitboxToModel_QueryAttributeMask()
{
    return QueryAttributes<0x120>(C_INIT_SetHitboxToModel_Methods_1414C1798);
}

extern "C" const Methods C_INIT_SetHitboxToClosest_Methods_1414C6320;

// @decomp va=0x140ac6d80 symbol=C_INIT_SetHitboxToClosest_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_SetHitboxToClosest_QueryAttributeMask()
{
    return QueryAttributes<0x110>(C_INIT_SetHitboxToClosest_Methods_1414C6320);
}

extern "C" const Methods C_INIT_CreateOnModel_Methods_1414C4B28;

// @decomp va=0x140ac6ea0 symbol=C_INIT_CreateOnModel_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_CreateOnModel_QueryAttributeMask()
{
    return QueryAttributes<0x120>(C_INIT_CreateOnModel_Methods_1414C4B28);
}

extern "C" const Methods C_INIT_CreateInEpitrochoid_Methods_1414C44C8;

// @decomp va=0x140ac6fd0 symbol=C_INIT_CreateInEpitrochoid_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_CreateInEpitrochoid_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_INIT_CreateInEpitrochoid_Methods_1414C44C8);
}

extern "C" const Methods C_INIT_RingWave_Methods_1414C2218;

// @decomp va=0x140ac70f0 symbol=C_INIT_RingWave_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_RingWave_QueryAttributeMask()
{
    return QueryAttributes<0xC0>(C_INIT_RingWave_Methods_1414C2218);
}

extern "C" const Methods C_OP_DistanceEmitter_Methods_1414C6BF8;

// @decomp va=0x140acab40 symbol=C_OP_DistanceEmitter_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_DistanceEmitter_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_DistanceEmitter_Methods_1414C6BF8);
}

extern "C" const Methods C_OP_MaintainEmitter_Methods_1414C6F60;

// @decomp va=0x140acac80 symbol=C_OP_MaintainEmitter_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_MaintainEmitter_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_MaintainEmitter_Methods_1414C6F60);
}

extern "C" const Methods C_OP_NoiseEmitter_Methods_1414C6A68;

// @decomp va=0x140acadb0 symbol=C_OP_NoiseEmitter_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_NoiseEmitter_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_OP_NoiseEmitter_Methods_1414C6A68);
}

extern "C" const Methods C_OP_ContinuousEmitter_Methods_1414C7138;

// @decomp va=0x140acaef0 symbol=C_OP_ContinuousEmitter_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_ContinuousEmitter_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_ContinuousEmitter_Methods_1414C7138);
}

extern "C" const Methods C_OP_InstantaneousDistanceEmitter_Methods_1414C72C8;

// @decomp va=0x140acb030 symbol=C_OP_InstantaneousDistanceEmitter_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_InstantaneousDistanceEmitter_QueryAttributeMask()
{
    return QueryAttributes<0xB0>(C_OP_InstantaneousDistanceEmitter_Methods_1414C72C8);
}

extern "C" const Methods C_OP_InstantaneousEmitter_Methods_1414C6D88;

// @decomp va=0x140acb180 symbol=C_OP_InstantaneousEmitter_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_InstantaneousEmitter_QueryAttributeMask()
{
    return QueryAttributes<0xB0>(C_OP_InstantaneousEmitter_Methods_1414C6D88);
}

extern "C" const Methods C_OP_TurbulenceForce_Methods_1414C7E08;

// @decomp va=0x140acd2f0 symbol=C_OP_TurbulenceForce_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_TurbulenceForce_QueryAttributeMask()
{
    return QueryAttributes<0xB0>(C_OP_TurbulenceForce_Methods_1414C7E08);
}

extern "C" const Methods C_OP_TimeVaryingForce_Methods_1414C7518;

// @decomp va=0x140acd4b0 symbol=C_OP_TimeVaryingForce_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_TimeVaryingForce_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_OP_TimeVaryingForce_Methods_1414C7518);
}

extern "C" const Methods C_OP_ForceBasedOnDistanceToPlane_Methods_1414C7FE0;

// @decomp va=0x140acd630 symbol=C_OP_ForceBasedOnDistanceToPlane_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_ForceBasedOnDistanceToPlane_QueryAttributeMask()
{
    return QueryAttributes<0xB0>(C_OP_ForceBasedOnDistanceToPlane_Methods_1414C7FE0);
}

extern "C" const Methods C_OP_AttractToControlPoint_Methods_1414C7880;

// @decomp va=0x140acd7d0 symbol=C_OP_AttractToControlPoint_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_AttractToControlPoint_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_AttractToControlPoint_Methods_1414C7880);
}

extern "C" const Methods C_OP_TwistAroundAxis_Methods_1414C76F0;

// @decomp va=0x140acd910 symbol=C_OP_TwistAroundAxis_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_TwistAroundAxis_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_TwistAroundAxis_Methods_1414C76F0);
}

extern "C" const Methods C_OP_ParentVortices_Methods_1414C7A10;

// @decomp va=0x140acda60 symbol=C_OP_ParentVortices_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_ParentVortices_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_ParentVortices_Methods_1414C7A10);
}

extern "C" const Methods C_OP_RandomForce_Methods_1414C7BA0;

// @decomp va=0x140acdb80 symbol=C_OP_RandomForce_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RandomForce_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_RandomForce_Methods_1414C7BA0);
}

extern "C" const Methods C_OP_RemapControlPointDirectionToVector_Methods_1414CF270;

// @decomp va=0x140ae5610 symbol=C_OP_RemapControlPointDirectionToVector_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RemapControlPointDirectionToVector_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_RemapControlPointDirectionToVector_Methods_1414CF270);
}

extern "C" const Methods C_OP_NormalizeVector_Methods_1414D2708;

// @decomp va=0x140ae5730 symbol=C_OP_NormalizeVector_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_NormalizeVector_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_NormalizeVector_Methods_1414D2708);
}

extern "C" const Methods C_OP_OrientTowardPlayer_Methods_1414CCD68;

// @decomp va=0x140ae5860 symbol=C_OP_OrientTowardPlayer_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_OrientTowardPlayer_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_OrientTowardPlayer_Methods_1414CCD68);
}

extern "C" const Methods C_OP_RemapDirectionToCPToVector_Methods_1414D0A20;

// @decomp va=0x140ae5980 symbol=C_OP_RemapDirectionToCPToVector_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RemapDirectionToCPToVector_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_RemapDirectionToCPToVector_Methods_1414D0A20);
}

extern "C" const Methods C_OP_SetCPOrientationToDirection_Methods_1414D04E0;

// @decomp va=0x140ae5af0 symbol=C_OP_SetCPOrientationToDirection_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_SetCPOrientationToDirection_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_SetCPOrientationToDirection_Methods_1414D04E0);
}

extern "C" const Methods C_OP_RemapCPVelocityToVector_Methods_1414CDED8;

// @decomp va=0x140ae5c10 symbol=C_OP_RemapCPVelocityToVector_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RemapCPVelocityToVector_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_RemapCPVelocityToVector_Methods_1414CDED8);
}

extern "C" const Methods C_OP_RemapVelocityToVector_Methods_1414D2458;

// @decomp va=0x140ae5d30 symbol=C_OP_RemapVelocityToVector_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RemapVelocityToVector_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_RemapVelocityToVector_Methods_1414D2458);
}

extern "C" const Methods C_OP_RemapCPtoVector_Methods_1414CA270;

// @decomp va=0x140ae5e50 symbol=C_OP_RemapCPtoVector_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RemapCPtoVector_QueryAttributeMask()
{
    return QueryAttributes<0xC0>(C_OP_RemapCPtoVector_Methods_1414CA270);
}

extern "C" const Methods C_OP_SetControlPointToImpactPoint_Methods_1414D34F0;

// @decomp va=0x140ae6040 symbol=C_OP_SetControlPointToImpactPoint_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_SetControlPointToImpactPoint_QueryAttributeMask()
{
    return QueryAttributes<0x120>(C_OP_SetControlPointToImpactPoint_Methods_1414D34F0);
}

extern "C" const Methods C_OP_NormalLock_Methods_1414CE910;

// @decomp va=0x140ae6170 symbol=C_OP_NormalLock_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_NormalLock_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_NormalLock_Methods_1414CE910);
}

extern "C" const Methods C_OP_LockToSavedSequentialPath_Methods_1414CEF50;

// @decomp va=0x140ae6380 symbol=C_OP_LockToSavedSequentialPath_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_LockToSavedSequentialPath_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_OP_LockToSavedSequentialPath_Methods_1414CEF50);
}

extern "C" const Methods C_OP_MaintainSequentialPath_Methods_1414CB698;

// @decomp va=0x140ae64a0 symbol=C_OP_MaintainSequentialPath_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_MaintainSequentialPath_QueryAttributeMask()
{
    return QueryAttributes<0xB0>(C_OP_MaintainSequentialPath_Methods_1414CB698);
}

extern "C" const Methods C_OP_LagCompensation_Methods_1414CC7C0;

// @decomp va=0x140ae65f0 symbol=C_OP_LagCompensation_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_LagCompensation_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_LagCompensation_Methods_1414CC7C0);
}

extern "C" const Methods C_OP_MaxVelocity_Methods_1414C9838;

// @decomp va=0x140ae6710 symbol=C_OP_MaxVelocity_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_MaxVelocity_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_MaxVelocity_Methods_1414C9838);
}

extern "C" const Methods C_OP_RotateVector_Methods_1414CE560;

// @decomp va=0x140ae6830 symbol=C_OP_RotateVector_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RotateVector_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_OP_RotateVector_Methods_1414CE560);
}

extern "C" const Methods C_OP_MovementRotateParticleAroundAxis_Methods_1414CE6F0;

// @decomp va=0x140ae69b0 symbol=C_OP_MovementRotateParticleAroundAxis_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_MovementRotateParticleAroundAxis_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_MovementRotateParticleAroundAxis_Methods_1414CE6F0);
}

extern "C" const Methods C_OP_SetControlPointRotation_Methods_1414CC5E8;

// @decomp va=0x140ae6b10 symbol=C_OP_SetControlPointRotation_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_SetControlPointRotation_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_SetControlPointRotation_Methods_1414CC5E8);
}

extern "C" const Methods C_OP_Orient2DRelToCP_Methods_1414CF0E0;

// @decomp va=0x140ae6c30 symbol=C_OP_Orient2DRelToCP_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_Orient2DRelToCP_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_Orient2DRelToCP_Methods_1414CF0E0);
}

extern "C" const Methods C_OP_StopAfterCPDuration_Methods_1414C9618;

// @decomp va=0x140ae6d50 symbol=C_OP_StopAfterCPDuration_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_StopAfterCPDuration_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_StopAfterCPDuration_Methods_1414C9618);
}

extern "C" const Methods C_OP_RestartAfterDuration_Methods_1414C9000;

// @decomp va=0x140ae6e70 symbol=C_OP_RestartAfterDuration_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RestartAfterDuration_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_RestartAfterDuration_Methods_1414C9000);
}

extern "C" const Methods C_OP_OrientTo2dDirection_Methods_1414D22C8;

// @decomp va=0x140ae6f90 symbol=C_OP_OrientTo2dDirection_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_OrientTo2dDirection_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_OrientTo2dDirection_Methods_1414D22C8);
}

extern "C" const Methods C_OP_MovementPlaceOnGround_Methods_1414CEC30;

// @decomp va=0x140ae7120 symbol=C_OP_MovementPlaceOnGround_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_MovementPlaceOnGround_QueryAttributeMask()
{
    return QueryAttributes<0x120>(C_OP_MovementPlaceOnGround_Methods_1414CEC30);
}

extern "C" const Methods C_OP_MovementMaintainOffset_Methods_1414D39E8;

// @decomp va=0x140ae72d0 symbol=C_OP_MovementMaintainOffset_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_MovementMaintainOffset_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_MovementMaintainOffset_Methods_1414D39E8);
}

extern "C" const Methods C_OP_VelocityMatchingForce_Methods_1414D01C0;

// @decomp va=0x140ae73f0 symbol=C_OP_VelocityMatchingForce_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_VelocityMatchingForce_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_VelocityMatchingForce_Methods_1414D01C0);
}

extern "C" const Methods C_OP_LockToBone_Methods_1414D17E0;

// @decomp va=0x140ae7880 symbol=C_OP_LockToBone_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_LockToBone_QueryAttributeMask()
{
    return QueryAttributes<0x100>(C_OP_LockToBone_Methods_1414D17E0);
}

extern "C" const Methods C_OP_MoveToHitbox_Methods_1414CDA50;

// @decomp va=0x140ae7a20 symbol=C_OP_MoveToHitbox_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_MoveToHitbox_QueryAttributeMask()
{
    return QueryAttributes<0x100>(C_OP_MoveToHitbox_Methods_1414CDA50);
}

extern "C" const Methods C_OP_DampenToCP_Methods_1414D1358;

// @decomp va=0x140ae7fa0 symbol=C_OP_DampenToCP_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_DampenToCP_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_DampenToCP_Methods_1414D1358);
}

extern "C" const Methods C_OP_PositionLock_Methods_1414D0030;

// @decomp va=0x140ae87b0 symbol=C_OP_PositionLock_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_PositionLock_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_OP_PositionLock_Methods_1414D0030);
}

extern "C" const Methods C_OP_InterpolateRadius_Methods_1414D2C90;

// @decomp va=0x140ae8a40 symbol=C_OP_InterpolateRadius_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_InterpolateRadius_QueryAttributeMask()
{
    return QueryAttributes<0xB0>(C_OP_InterpolateRadius_Methods_1414D2C90);
}

extern "C" const Methods C_OP_SpinYaw_Methods_1414CDBE0;

// @decomp va=0x140ae8bd0 symbol=C_OP_SpinYaw_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_SpinYaw_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_SpinYaw_Methods_1414CDBE0);
}

extern "C" const Methods C_OP_Spin_Methods_1414CBC20;

// @decomp va=0x140ae8cf0 symbol=C_OP_Spin_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_Spin_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_Spin_Methods_1414CBC20);
}

extern "C" const Methods C_OP_AxisSpin_Methods_1414CF590;

// @decomp va=0x140ae8e10 symbol=C_OP_AxisSpin_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_AxisSpin_QueryAttributeMask()
{
    return QueryAttributes<0xA0>(C_OP_AxisSpin_Methods_1414CF590);
}

extern "C" const Methods C_OP_FadeOutSimple_Methods_1414D0350;

// @decomp va=0x140ae9ff0 symbol=C_OP_FadeOutSimple_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_FadeOutSimple_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_FadeOutSimple_Methods_1414D0350);
}

extern "C" const Methods C_OP_FadeInSimple_Methods_1414D3318;

// @decomp va=0x140aea110 symbol=C_OP_FadeInSimple_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_FadeInSimple_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_FadeInSimple_Methods_1414D3318);
}

extern "C" const Methods C_OP_FadeOut_Methods_1414CD6E8;

// @decomp va=0x140aea230 symbol=C_OP_FadeOut_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_FadeOut_QueryAttributeMask()
{
    return QueryAttributes<0xB0>(C_OP_FadeOut_Methods_1414CD6E8);
}

extern "C" const Methods C_OP_FadeIn_Methods_1414D3188;

// @decomp va=0x140aea350 symbol=C_OP_FadeIn_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_FadeIn_QueryAttributeMask()
{
    return QueryAttributes<0x80>(C_OP_FadeIn_Methods_1414D3188);
}

extern "C" const Methods C_OP_BasicMovement_Methods_1414CC380;

// @decomp va=0x140aea550 symbol=C_OP_BasicMovement_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_BasicMovement_QueryAttributeMask()
{
    return QueryAttributes<0x90>(C_OP_BasicMovement_Methods_1414CC380);
}

extern "C" const Methods C_OP_RenderScripts_Methods_1414D4D80;

// @decomp va=0x140afbd50 symbol=C_OP_RenderScripts_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RenderScripts_QueryAttributeMask()
{
    return QueryAttributes<0xC0>(C_OP_RenderScripts_Methods_1414D4D80);
}

extern "C" const Methods C_OP_RenderLightSource_Methods_1414D4510;

// @decomp va=0x140afc0a0 symbol=C_OP_RenderLightSource_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RenderLightSource_QueryAttributeMask()
{
    return QueryAttributes<0xD0>(C_OP_RenderLightSource_Methods_1414D4510);
}

extern "C" const Methods C_OP_RenderModels_Methods_1414D4000;

// @decomp va=0x140afc1e0 symbol=C_OP_RenderModels_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RenderModels_QueryAttributeMask()
{
    return QueryAttributes<0x420>(C_OP_RenderModels_Methods_1414D4000);
}

extern "C" const Methods C_OP_RenderScreenVelocityRotate_Methods_1414D4BD0;

// @decomp va=0x140afc390 symbol=C_OP_RenderScreenVelocityRotate_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RenderScreenVelocityRotate_QueryAttributeMask()
{
    return QueryAttributes<0xC0>(C_OP_RenderScreenVelocityRotate_Methods_1414D4BD0);
}

extern "C" const Methods C_OP_RenderRope_Methods_1414D4A20;

// @decomp va=0x140afc4c0 symbol=C_OP_RenderRope_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RenderRope_QueryAttributeMask()
{
    return QueryAttributes<0x100>(C_OP_RenderRope_Methods_1414D4A20);
}

extern "C" const Methods C_OP_RenderSpritesTrail_Methods_1414D4828;

// @decomp va=0x140afc620 symbol=C_OP_RenderSpritesTrail_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RenderSpritesTrail_QueryAttributeMask()
{
    return QueryAttributes<0xF0>(C_OP_RenderSpritesTrail_Methods_1414D4828);
}

extern "C" const Methods C_OP_RenderSprites_Methods_1414D41B0;

// @decomp va=0x140afc800 symbol=C_OP_RenderSprites_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RenderSprites_QueryAttributeMask()
{
    return QueryAttributes<0x100>(C_OP_RenderSprites_Methods_1414D41B0);
}

extern "C" const Methods C_OP_RenderPoints_Methods_1414D3E08;

// @decomp va=0x140afc960 symbol=C_OP_RenderPoints_QueryAttributeMask status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RenderPoints_QueryAttributeMask()
{
    return QueryAttributes<0xC0>(C_OP_RenderPoints_Methods_1414D3E08);
}
