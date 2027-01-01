#include "tier0/wide_bits.h"
// @decomp-flags /d2mtschedlimit65535
// @decomp-ltcg
#include <intrin.h>
#include <assert.h>
#include "tier1/utlmemory.h"

namespace ParticleInitializerRegistration
{
struct CParticleOperatorDefinition;
using ParticleOperator = CParticleOperatorDefinition*;

extern "C" DECOMP_NOINLINE s64 UtlMemory_CalcNewAllocationCount_1401B33A0(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
{
    return UtlMemory_CalcNewAllocationCount(nAllocationCount, nGrowSize, nNewSize, nBytesItem);
}

struct OpVector
{
    CUtlMemory<ParticleOperator> data;
    s32 m_Size;
    s32 m_pad;

    template <bool GrowFirst>
    static FORCEINLINE s64 CalcNew(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            if (GrowFirst)
            {
                s64 base = nNewSize - 1;
                unsigned __int64 result;
                _addcarry_u64(0, static_cast<unsigned __int64>(nGrowSize - (base % nGrowSize)), static_cast<unsigned __int64>(base), &result);
                nAllocationCount = static_cast<s64>(result);
            }
            else
            {
                nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
            }
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    template <bool GrowFirst>
    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = m_Size + num;
        s64 nGrow = nAllocationRequested - data.m_nAllocationCount;
        if (nGrow > 0 && data.m_nGrowSize >= 0)
        {
            s64 nNew = CalcNew<GrowFirst>(data.m_nAllocationCount, data.m_nGrowSize, nAllocationRequested, sizeof(ParticleOperator));
            if (nNew < nAllocationRequested)
            {
                if (nNew == 0 && nAllocationRequested < 0)
                    nNew = -1;
                else
                {
                    while (nNew < nAllocationRequested)
                        nNew = (nNew + nAllocationRequested) / 2;
                }
            }
            data.m_nAllocationCount = nNew;
            const auto& storage = data.m_pMemory;
            if (storage)
            {
                data.m_pMemory = static_cast<ParticleOperator*>(MemAlloc_Get()->ReallocImpl(data.m_pMemory, data.m_nAllocationCount * sizeof(ParticleOperator)));
            }
            else
            {
                size_t nBytes = nNew * sizeof(ParticleOperator);
                data.m_pMemory = static_cast<ParticleOperator*>(MemAlloc_Get()->AllocImpl(nBytes));
            }
        }
        m_Size += num;
    }

    template <bool Wide>
    FORCEINLINE void GrowVectorNoInline(s32 num = 1)
    {
        s64 nAllocationRequested = m_Size + num;
        s64 nGrow = nAllocationRequested - data.m_nAllocationCount;
        if (nGrow > 0 && data.m_nGrowSize >= 0)
        {
            s64 nNew = UtlMemory_CalcNewAllocationCount_1401B33A0(data.m_nAllocationCount, data.m_nGrowSize, nAllocationRequested, Wide ? WideOps::ThroughCarry(s64(sizeof(ParticleOperator))) : sizeof(ParticleOperator));
            if (nNew < nAllocationRequested)
            {
                if (nNew == 0 && nNew - 1 >= nAllocationRequested)
                    nNew = -1;
                else
                {
                    while (nNew < nAllocationRequested)
                        nNew = (nNew + nAllocationRequested) / 2;
                }
            }
            data.m_nAllocationCount = nNew;
            const auto& storage = data.m_pMemory;
            if (storage)
            {
                data.m_pMemory = static_cast<ParticleOperator*>(MemAlloc_Get()->ReallocImpl(data.m_pMemory, data.m_nAllocationCount * sizeof(ParticleOperator)));
            }
            else
            {
                size_t nBytes = nNew * sizeof(ParticleOperator);
                data.m_pMemory = static_cast<ParticleOperator*>(MemAlloc_Get()->AllocImpl(nBytes));
            }
        }
        m_Size += num;
    }

    template <bool GrowFirst = false>
    FORCEINLINE void AddToTail(ParticleOperator elem)
    {
        s32 idx = m_Size;
        GrowVector<GrowFirst>(1);
        assert(idx >= 0 && idx < data.m_nAllocationCount && data.m_pMemory);
        data.m_pMemory[idx] = elem;
    }

    template <bool Wide = false>
    FORCEINLINE void AddToTailNoInline(ParticleOperator elem)
    {
        s32 idx = m_Size;
        GrowVectorNoInline<Wide>(1);
        assert(idx >= 0 && idx < data.m_nAllocationCount && data.m_pMemory);
        data.m_pMemory[idx] = elem;
    }
};
static_assert(sizeof(OpVector) == 0x20, "Particle operator list size");

struct ParticleSystemMgr
{
    OpVector ops[8];
};
extern "C" ParticleSystemMgr* g_pParticleSystemMgr_14D4E6D68;

static DECOMP_NOINLINE void RegisterParticleOpByType_140b1a9f0(void* pUnused, s32 nType, ParticleOperator pOp)
{
    (void)pUnused;
    g_pParticleSystemMgr_14D4E6D68->ops[nType].AddToTail<true>(pOp);
}

extern "C" CParticleOperatorDefinition g_C_INIT_AgeNoise_1422B67C8;
extern "C" CParticleOperatorDefinition g_C_INIT_ChaoticAttractor_141F2EEA8;
extern "C" CParticleOperatorDefinition g_C_INIT_ColorLitPerParticle_1422C15D8;
extern "C" CParticleOperatorDefinition g_C_INIT_CreateAlongPath_141F29278;
extern "C" CParticleOperatorDefinition g_C_INIT_CreateFromParentParticles_141F20968;
extern "C" CParticleOperatorDefinition g_C_INIT_CreateFromPlaneCache_1422C16F8;
extern "C" CParticleOperatorDefinition g_C_INIT_CreateInEpitrochoid_1422C1BB8;
extern "C" CParticleOperatorDefinition g_C_INIT_CreateInHierarchy_141F33F38;
extern "C" CParticleOperatorDefinition g_C_INIT_CreateOnModel_141F1D5D8;
extern "C" CParticleOperatorDefinition g_C_INIT_CreateSequentialPath_1422C1778;
extern "C" CParticleOperatorDefinition g_C_INIT_CreateWithinBox_1422B5408;
extern "C" CParticleOperatorDefinition g_C_INIT_CreateWithinControlPointBox_141F29508;
extern "C" CParticleOperatorDefinition g_C_INIT_CreateWithinSphere_1422C2678;
extern "C" CParticleOperatorDefinition g_C_INIT_CreationNoise_141F263F8;
extern "C" CParticleOperatorDefinition g_C_INIT_DistanceToCPInit_1422C20D8;
extern "C" CParticleOperatorDefinition g_C_INIT_InheritFromParentParticles_141F27638;
extern "C" CParticleOperatorDefinition g_C_INIT_InheritVelocity_1422B4B78;
extern "C" CParticleOperatorDefinition g_C_INIT_InitFromParentKilled_141F2F768;
extern "C" CParticleOperatorDefinition g_C_INIT_InitialRepulsionVelocity_1422B4878;
extern "C" CParticleOperatorDefinition g_C_INIT_InitialVelocityNoise_1422C26F8;
extern "C" CParticleOperatorDefinition g_C_INIT_LifespanFromVelocity_141F23488;
extern "C" CParticleOperatorDefinition g_C_INIT_ModelCull_1422C19F8;
extern "C" CParticleOperatorDefinition g_C_INIT_MoveBetweenPoints_141F302F8;
extern "C" CParticleOperatorDefinition g_C_INIT_NormalAlignToCP_141F30B58;
extern "C" CParticleOperatorDefinition g_C_INIT_NormalOffset_1422C23B8;
extern "C" CParticleOperatorDefinition g_C_INIT_OffsetVectorToVector_141F26EF8;
extern "C" CParticleOperatorDefinition g_C_INIT_PositionOffset_1422B6348;
extern "C" CParticleOperatorDefinition g_C_INIT_PositionPlaceOnGround_141F1A328;
extern "C" CParticleOperatorDefinition g_C_INIT_PositionWarp_1422B6748;
extern "C" CParticleOperatorDefinition g_C_INIT_RandomAlpha_1422C0F58;
extern "C" CParticleOperatorDefinition g_C_INIT_RandomColor_141F21D68;
extern "C" CParticleOperatorDefinition g_C_INIT_RandomLifeTime_141F29588;
extern "C" CParticleOperatorDefinition g_C_INIT_RandomRadius_141F11E18;
extern "C" CParticleOperatorDefinition g_C_INIT_RandomRotationSpeed_141F118B8;
extern "C" CParticleOperatorDefinition g_C_INIT_RandomRotation_141F20A88;
extern "C" CParticleOperatorDefinition g_C_INIT_RandomScalar_141F29398;
extern "C" CParticleOperatorDefinition g_C_INIT_RandomSecondSequence_141F2EAD8;
extern "C" CParticleOperatorDefinition g_C_INIT_RandomSequence_1422C2558;
extern "C" CParticleOperatorDefinition g_C_INIT_RandomTrailLength_141F12368;
extern "C" CParticleOperatorDefinition g_C_INIT_RandomVectorComponent_1422C1978;
extern "C" CParticleOperatorDefinition g_C_INIT_RandomVector_1422C2778;
extern "C" CParticleOperatorDefinition g_C_INIT_RandomYawFlip_141F11E98;
extern "C" CParticleOperatorDefinition g_C_INIT_RandomYaw_1422C2298;
extern "C" CParticleOperatorDefinition g_C_INIT_RemapCPtoScalar_141F25EB8;
extern "C" CParticleOperatorDefinition g_C_INIT_RemapCPtoVector_141F1FDF8;
extern "C" CParticleOperatorDefinition g_C_INIT_RemapInitialCPDirectionToRotation_141F27758;
extern "C" CParticleOperatorDefinition g_C_INIT_RemapInitialDirectionToCPToVector_141F20198;
extern "C" CParticleOperatorDefinition g_C_INIT_RemapParticleCountToScalar_141F2ED38;
extern "C" CParticleOperatorDefinition g_C_INIT_RemapScalarToVector_1422C1D78;
extern "C" CParticleOperatorDefinition g_C_INIT_RemapScalar_141F19DC8;
extern "C" CParticleOperatorDefinition g_C_INIT_RemapSpeedToScalar_141F11D98;
extern "C" CParticleOperatorDefinition g_C_INIT_RemapWorldCPtoScreen_1422C1FB8;
extern "C" CParticleOperatorDefinition g_C_INIT_RingWave_1422C2438;
extern "C" CParticleOperatorDefinition g_C_INIT_SequenceFromCP_1422C17F8;
extern "C" CParticleOperatorDefinition g_C_INIT_SequenceLifeTime_141F20C48;
extern "C" CParticleOperatorDefinition g_C_INIT_SetCPPosition_1422B6848;
extern "C" CParticleOperatorDefinition g_C_INIT_SetHitboxToClosest_141F29408;
extern "C" CParticleOperatorDefinition g_C_INIT_SetHitboxToModel_141F301D8;
extern "C" CParticleOperatorDefinition g_C_INIT_VelocityFromCP_141F2FEA8;
extern "C" CParticleOperatorDefinition g_C_INIT_VelocityRandom_1422C1E98;
} // namespace ParticleInitializerRegistration
using namespace ParticleInitializerRegistration;

// @decomp va=0x140ac0550 symbol=ParticleSystemMgr_RegisterOps_AC0550 status=cleaned name=CParticleSystemMgr::RegisterBuiltinInitializers subsys=particles
extern "C" DECOMP_NOINLINE void ParticleSystemMgr_RegisterOps_AC0550()
{
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<false>(&g_C_INIT_RingWave_1422C2438);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<false>(&g_C_INIT_CreateAlongPath_141F29278);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<false>(&g_C_INIT_MoveBetweenPoints_141F302F8);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<false>(&g_C_INIT_CreateWithinSphere_1422C2678);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<false>(&g_C_INIT_VelocityRandom_1422C1E98);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<false>(&g_C_INIT_CreateOnModel_141F1D5D8);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<false>(&g_C_INIT_CreateWithinBox_1422B5408);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<true>(&g_C_INIT_CreateWithinControlPointBox_141F29508);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<true>(&g_C_INIT_RandomRotationSpeed_141F118B8);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<true>(&g_C_INIT_RandomLifeTime_141F29588);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<true>(&g_C_INIT_RandomAlpha_1422C0F58);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<false>(&g_C_INIT_RandomRadius_141F11E18);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<true>(&g_C_INIT_RandomRotation_141F20A88);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<true>(&g_C_INIT_RandomYaw_1422C2298);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<true>(&g_C_INIT_RandomColor_141F21D68);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<true>(&g_C_INIT_ColorLitPerParticle_1422C15D8);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<true>(&g_C_INIT_RandomTrailLength_141F12368);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<true>(&g_C_INIT_RandomSequence_1422C2558);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<true>(&g_C_INIT_PositionOffset_1422B6348);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<true>(&g_C_INIT_PositionWarp_1422B6748);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<true>(&g_C_INIT_PositionPlaceOnGround_141F1A328);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTail<true>(&g_C_INIT_CreationNoise_141F263F8);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTailNoInline<true>(&g_C_INIT_InitialVelocityNoise_1422C26F8);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTailNoInline(&g_C_INIT_RemapScalar_141F19DC8);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTailNoInline(&g_C_INIT_RemapParticleCountToScalar_141F2ED38);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTailNoInline(&g_C_INIT_InheritVelocity_1422B4B78);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTailNoInline(&g_C_INIT_AgeNoise_1422B67C8);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTailNoInline(&g_C_INIT_SequenceLifeTime_141F20C48);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTailNoInline(&g_C_INIT_CreateInHierarchy_141F33F38);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTailNoInline(&g_C_INIT_RemapScalarToVector_1422C1D78);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTailNoInline(&g_C_INIT_OffsetVectorToVector_141F26EF8);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTailNoInline(&g_C_INIT_CreateSequentialPath_1422C1778);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTailNoInline(&g_C_INIT_InitialRepulsionVelocity_1422B4878);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTailNoInline(&g_C_INIT_RandomYawFlip_141F11E98);
    g_pParticleSystemMgr_14D4E6D68->ops[2].AddToTailNoInline(&g_C_INIT_RandomSecondSequence_141F2EAD8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_RemapCPtoScalar_141F25EB8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_RemapCPtoVector_141F1FDF8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_RemapSpeedToScalar_141F11D98);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_CreateFromParentParticles_141F20968);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_DistanceToCPInit_1422C20D8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_LifespanFromVelocity_141F23488);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_CreateFromPlaneCache_1422C16F8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_ChaoticAttractor_141F2EEA8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_ModelCull_1422C19F8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_NormalAlignToCP_141F30B58);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_NormalOffset_1422C23B8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_VelocityFromCP_141F2FEA8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_SequenceFromCP_1422C17F8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_InitFromParentKilled_141F2F768);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_SetHitboxToModel_141F301D8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_InheritFromParentParticles_141F27638);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_RandomVector_1422C2778);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_RandomVectorComponent_1422C1978);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_RandomScalar_141F29398);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_CreateInEpitrochoid_1422C1BB8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_SetHitboxToClosest_141F29408);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_RemapInitialDirectionToCPToVector_141F20198);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_RemapInitialCPDirectionToRotation_141F27758);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_RemapWorldCPtoScreen_1422C1FB8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 2, &g_C_INIT_SetCPPosition_1422B6848);
}
namespace ParticleInitializerRegistration
{
extern "C" CParticleOperatorDefinition g_C_OP_CPOffsetToPercentageBetweenCPs_1422C7CD8;
extern "C" CParticleOperatorDefinition g_C_OP_Spin_1422C8238;
extern "C" CParticleOperatorDefinition g_C_OP_RemapBoundingVolumetoCP_1422C82B8;
extern "C" CParticleOperatorDefinition g_C_OP_LerpEndCapScalar_1422C8478;
extern "C" CParticleOperatorDefinition g_C_OP_PositionLock_1422C84F8;
extern "C" CParticleOperatorDefinition g_C_OP_RemapVelocityToVector_1422C8618;
extern "C" CParticleOperatorDefinition g_C_OP_Decay_1422C87D8;
extern "C" CParticleOperatorDefinition g_C_OP_RampScalarSpline_1422C8858;
extern "C" CParticleOperatorDefinition g_C_OP_FadeAndKill_1422C88D8;
extern "C" CParticleOperatorDefinition g_C_OP_OscillateVectorSimple_1422C8958;
extern "C" CParticleOperatorDefinition g_C_OP_BasicMovement_1422C8A78;
extern "C" CParticleOperatorDefinition g_C_OP_LagCompensation_1422C8B98;
extern "C" CParticleOperatorDefinition g_C_OP_MovementMaintainOffset_1422C8D28;
extern "C" CParticleOperatorDefinition g_C_OP_Cull_1422C9708;
extern "C" CParticleOperatorDefinition g_C_OP_RadiusDecay_1422C98F8;
extern "C" CParticleOperatorDefinition g_C_OP_RotateVector_1422C9978;
extern "C" CParticleOperatorDefinition g_C_OP_OscillateScalarSimple_1422C99F8;
extern "C" CParticleOperatorDefinition g_C_OP_SetControlPointToImpactPoint_1422C9FF8;
extern "C" CParticleOperatorDefinition g_C_OP_RemapDotProductToScalar_1422CA078;
extern "C" CParticleOperatorDefinition g_C_OP_OscillateScalar_1422CA198;
extern "C" CParticleOperatorDefinition g_C_OP_InheritFromParentParticles_1422CA218;
extern "C" CParticleOperatorDefinition g_C_OP_VectorNoise_1422CA3D8;
extern "C" CParticleOperatorDefinition g_C_OP_PercentageBetweenCPsVector_1422CA458;
extern "C" CParticleOperatorDefinition g_C_OP_SetChildControlPoints_1422CA9B8;
extern "C" CParticleOperatorDefinition g_C_OP_SetPerChildControlPoint_1422CAA38;
extern "C" CParticleOperatorDefinition g_C_OP_FadeInSimple_1422CAAB8;
extern "C" CParticleOperatorDefinition g_C_OP_RemapWorldCPToScreen_1422CABD8;
extern "C" CParticleOperatorDefinition g_C_OP_LerpScalar_1422CACF8;
extern "C" CParticleOperatorDefinition g_C_OP_RampScalarSplineSimple_1422CAD78;
extern "C" CParticleOperatorDefinition g_C_OP_SpinUpdate_1422CAEB8;
extern "C" CParticleOperatorDefinition g_C_OP_SetControlPointToPlayer_1422CAFA8;
extern "C" CParticleOperatorDefinition g_C_OP_RemapCPVelocityToVector_1422CB1E8;
extern "C" CParticleOperatorDefinition g_C_OP_LockToBone_1422CB268;
extern "C" CParticleOperatorDefinition g_C_OP_ModelCull_1422CB2E8;
extern "C" CParticleOperatorDefinition g_C_OP_ColorInterpolate_1422CB848;
extern "C" CParticleOperatorDefinition g_C_OP_SetControlPointPositions_1422CB968;
extern "C" CParticleOperatorDefinition g_C_OP_Noise_1422CBA88;
extern "C" CParticleOperatorDefinition g_C_OP_FadeIn_1422CBB08;
extern "C" CParticleOperatorDefinition g_C_OP_DistanceToCP_1422CBC38;
extern "C" CParticleOperatorDefinition g_C_OP_RemapSpeed_1422CBE68;
extern "C" CParticleOperatorDefinition g_C_OP_SetControlPointsToParticle_1422CBF88;
extern "C" CParticleOperatorDefinition g_C_OP_NormalizeVector_1422CC4E8;
extern "C" CParticleOperatorDefinition g_C_OP_DistanceBetweenCPsToCP_1422CCC88;
extern "C" CParticleOperatorDefinition g_C_OP_RemapCPtoVector_1422CCD08;
extern "C" CParticleOperatorDefinition g_C_OP_SetCPOrientationToDirection_1422CCE28;
extern "C" CParticleOperatorDefinition g_C_OP_ClampVector_1422CCF78;
extern "C" CParticleOperatorDefinition g_C_OP_PositionBetweenCPs_1422CCFF8;
extern "C" CParticleOperatorDefinition g_C_OP_RemapControlPointDirectionToVector_1422CD118;
extern "C" CParticleOperatorDefinition g_C_OP_MaxVelocity_1422CDB98;
extern "C" CParticleOperatorDefinition g_C_OP_FadeOut_1422CDDF8;
extern "C" CParticleOperatorDefinition g_C_OP_LerpVector_1422CDE48;
extern "C" CParticleOperatorDefinition g_C_OP_DistanceBetweenCPs_1422CDEC8;
extern "C" CParticleOperatorDefinition g_C_OP_LerpEndCapVector_1422CDFE8;
extern "C" CParticleOperatorDefinition g_C_OP_RemapSpeedtoCP_1422CE878;
extern "C" CParticleOperatorDefinition g_C_OP_LockToSavedSequentialPath_1422CEA38;
extern "C" CParticleOperatorDefinition g_C_OP_VelocityDecay_1422CF038;
extern "C" CParticleOperatorDefinition g_C_OP_OrientTowardPlayer_1422CF158;
extern "C" CParticleOperatorDefinition g_C_OP_SpinYaw_1422CF6B8;
extern "C" CParticleOperatorDefinition g_C_OP_RemapDirectionToCPToVector_1422CFEE8;
extern "C" CParticleOperatorDefinition g_C_OP_RestartAfterDuration_1422D02F8;
extern "C" CParticleOperatorDefinition g_C_OP_FadeOutSimple_1422D0378;
extern "C" CParticleOperatorDefinition g_C_OP_PlaneCull_1422D03F8;
extern "C" CParticleOperatorDefinition g_C_OP_RemapScalar_1422D0658;
extern "C" CParticleOperatorDefinition g_C_OP_PercentageBetweenCPs_1422D15F8;
extern "C" CParticleOperatorDefinition g_C_OP_GraphScalar_1422D1678;
extern "C" CParticleOperatorDefinition g_C_OP_RemapModelVolumetoCP_1422D1838;
extern "C" CParticleOperatorDefinition g_C_OP_SetControlPointToCenter_1422D18B8;
extern "C" CParticleOperatorDefinition g_C_OP_RampScalarLinear_1422D1938;
extern "C" CParticleOperatorDefinition g_C_OP_AlphaDecay_1422D19B8;
extern "C" CParticleOperatorDefinition g_C_OP_NormalLock_1422D1A38;
extern "C" CParticleOperatorDefinition g_C_OP_DecayMaintainCount_1422D1AB8;
extern "C" CParticleOperatorDefinition g_C_OP_MovementRotateParticleAroundAxis_1422D1BD8;
extern "C" CParticleOperatorDefinition g_C_OP_VelocityMatchingForce_1422D1CF8;
extern "C" CParticleOperatorDefinition g_C_OP_AxisSpin_1422D1D78;
extern "C" CParticleOperatorDefinition g_C_OP_SoundMeterScalar_1422D1F38;
extern "C" CParticleOperatorDefinition g_C_OP_ControlpointLight_1422D20F8;
extern "C" CParticleOperatorDefinition g_C_OP_ProjectileArc_1422D22D8;
extern "C" CParticleOperatorDefinition g_C_OP_MoveToHitbox_1422D2358;
extern "C" CParticleOperatorDefinition g_C_OP_FadeAndKillForTracers_1422D2478;
extern "C" CParticleOperatorDefinition g_C_OP_DifferencePreviousParticle_1422D2598;
extern "C" CParticleOperatorDefinition g_C_OP_Orient2DRelToCP_1422D2618;
extern "C" CParticleOperatorDefinition g_C_OP_MovementPlaceOnGround_1422D2698;
extern "C" CParticleOperatorDefinition g_C_OP_OrientTo2dDirection_1422D27B8;
extern "C" CParticleOperatorDefinition g_C_OP_RemapAverageScalarValuetoCP_1422D2DF8;
extern "C" CParticleOperatorDefinition g_C_OP_GraphVector_1422D33F8;
extern "C" CParticleOperatorDefinition g_C_OP_OscillateVector_1422D3638;
extern "C" CParticleOperatorDefinition g_C_OP_RampScalarLinearSimple_1422D3B68;
extern "C" CParticleOperatorDefinition g_C_OP_DistanceCull_1422D3BE8;
extern "C" CParticleOperatorDefinition g_C_OP_InterpolateRadius_1422D3E98;
extern "C" CParticleOperatorDefinition g_C_OP_RemapCPtoScalar_1422D3F18;
extern "C" CParticleOperatorDefinition g_C_OP_MaintainSequentialPath_1422D3F98;
extern "C" CParticleOperatorDefinition g_C_OP_SetControlPointRotation_1422D4228;
extern "C" CParticleOperatorDefinition g_C_OP_StopAfterCPDuration_1422D42A8;
extern "C" CParticleOperatorDefinition g_C_OP_DampenToCP_1422D4468;
extern "C" CParticleOperatorDefinition g_C_OP_ClampScalar_1422D44E8;

// Register the built-in particle operators.
// @decomp va=0x140ae2d70 symbol=RegisterBuiltinParticleOperators_140AE2D70 status=cleaned name=CParticleSystemMgr::RegisterBuiltinOperators subsys=particles
extern "C" DECOMP_NOINLINE void RegisterBuiltinParticleOperators_140AE2D70()
{
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<false>(&g_C_OP_BasicMovement_1422C8A78);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<false>(&g_C_OP_Decay_1422C87D8);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<false>(&g_C_OP_DecayMaintainCount_1422D1AB8);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<false>(&g_C_OP_VelocityDecay_1422CF038);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<false>(&g_C_OP_AlphaDecay_1422D19B8);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<false>(&g_C_OP_FadeAndKill_1422C88D8);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<false>(&g_C_OP_FadeAndKillForTracers_1422D2478);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<false>(&g_C_OP_FadeIn_1422CBB08);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<false>(&g_C_OP_FadeInSimple_1422CAAB8);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<false>(&g_C_OP_FadeOut_1422CDDF8);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<false>(&g_C_OP_FadeOutSimple_1422D0378);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<false>(&g_C_OP_Spin_1422C8238);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<false>(&g_C_OP_AxisSpin_1422D1D78);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<false>(&g_C_OP_SpinUpdate_1422CAEB8);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<true>(&g_C_OP_SpinYaw_1422CF6B8);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<true>(&g_C_OP_OrientTo2dDirection_1422D27B8);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<true>(&g_C_OP_Orient2DRelToCP_1422D2618);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<true>(&g_C_OP_InterpolateRadius_1422D3E98);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<true>(&g_C_OP_ColorInterpolate_1422CB848);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<true>(&g_C_OP_OscillateScalar_1422CA198);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<true>(&g_C_OP_OscillateScalarSimple_1422C99F8);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTail<true>(&g_C_OP_OscillateVector_1422D3638);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTailNoInline(&g_C_OP_OscillateVectorSimple_1422C8958);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTailNoInline(&g_C_OP_DampenToCP_1422D4468);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTailNoInline(&g_C_OP_PositionLock_1422C84F8);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTailNoInline(&g_C_OP_LockToBone_1422CB268);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTailNoInline(&g_C_OP_DistanceBetweenCPs_1422CDEC8);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTailNoInline(&g_C_OP_DistanceBetweenCPsToCP_1422CCC88);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTailNoInline(&g_C_OP_PercentageBetweenCPs_1422D15F8);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTailNoInline(&g_C_OP_PercentageBetweenCPsVector_1422CA458);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTailNoInline(&g_C_OP_DistanceToCP_1422CBC38);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTailNoInline(&g_C_OP_SetControlPointToPlayer_1422CAFA8);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTailNoInline(&g_C_OP_SetControlPointToCenter_1422D18B8);
    g_pParticleSystemMgr_14D4E6D68->ops[1].AddToTailNoInline(&g_C_OP_SetChildControlPoints_1422CA9B8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_SetControlPointsToParticle_1422CBF88);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_SetControlPointPositions_1422CB968);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_SetControlPointToImpactPoint_1422C9FF8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_CPOffsetToPercentageBetweenCPs_1422C7CD8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_PlaneCull_1422D03F8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_ModelCull_1422CB2E8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_Cull_1422C9708);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_DistanceCull_1422D3BE8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_ControlpointLight_1422D20F8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RemapScalar_1422D0658);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_SoundMeterScalar_1422D1F38);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RemapSpeed_1422CBE68);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RemapSpeedtoCP_1422CE878);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_Noise_1422CBA88);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_VectorNoise_1422CA3D8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_VelocityMatchingForce_1422D1CF8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_MaxVelocity_1422CDB98);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_MaintainSequentialPath_1422D3F98);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_MovementMaintainOffset_1422C8D28);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_MovementPlaceOnGround_1422D2698);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RemapDotProductToScalar_1422CA078);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RemapCPtoScalar_1422D3F18);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RemapCPtoVector_1422CCD08);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RemapDirectionToCPToVector_1422CFEE8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_OrientTowardPlayer_1422CF158);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RemapModelVolumetoCP_1422D1838);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RemapBoundingVolumetoCP_1422C82B8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RemapVelocityToVector_1422C8618);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RemapCPVelocityToVector_1422CB1E8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RemapControlPointDirectionToVector_1422CD118);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RemapAverageScalarValuetoCP_1422D2DF8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_DifferencePreviousParticle_1422D2598);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RampScalarLinear_1422D1938);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RampScalarSpline_1422C8858);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RampScalarSplineSimple_1422CAD78);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RampScalarLinearSimple_1422D3B68);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_NormalLock_1422D1A38);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_NormalizeVector_1422CC4E8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RotateVector_1422C9978);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_SetControlPointRotation_1422D4228);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_SetCPOrientationToDirection_1422CCE28);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_StopAfterCPDuration_1422D42A8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RestartAfterDuration_1422D02F8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_MoveToHitbox_1422D2358);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_ClampScalar_1422D44E8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_ClampVector_1422CCF78);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_GraphScalar_1422D1678);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_GraphVector_1422D33F8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RadiusDecay_1422C98F8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_LockToSavedSequentialPath_1422CEA38);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_SetPerChildControlPoint_1422CAA38);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_LerpVector_1422CDE48);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_LerpScalar_1422CACF8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_LerpEndCapScalar_1422C8478);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_LerpEndCapVector_1422CDFE8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_InheritFromParentParticles_1422CA218);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_LagCompensation_1422C8B98);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_MovementRotateParticleAroundAxis_1422D1BD8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_RemapWorldCPToScreen_1422CABD8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_PositionBetweenCPs_1422CCFF8);
    RegisterParticleOpByType_140b1a9f0(nullptr, 1, &g_C_OP_ProjectileArc_1422D22D8);
}
}
