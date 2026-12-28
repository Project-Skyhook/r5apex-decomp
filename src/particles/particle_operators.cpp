// Particle System Operators, Emitters & Renderers
// Source Engine particles module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "mathlib/vector.h"

struct CParticleSystemDefinition
{
    u8 _pad00[0x8c];
    u32 m_nRenderPassMask;       // +0x8c
    u8 _pad90[0x348];
    u8 m_nFlags;                 // +0x3d8
};

struct CParticleCollection
{
    u8 _pad00[0x50];
    f32 m_flCurTime;             // +0x50
    u8 _pad54[0x08];
    s32 m_nActiveParticles;      // +0x5c
    f32 m_flDt;                  // +0x60
    u8 _pad64[0x34];
    CParticleSystemDefinition* m_pDef; // +0x98
    u8 _padA0[0x110];
    u16 m_nScriptHandle;         // +0x1b0
};

struct CParticleRenderPassInfo
{
    u64 m_nReserved;             // +0x00
    u64 m_pMaterial;             // +0x08
    u16 m_nSortKey;              // +0x10
    u16 m_nFlags;                // +0x12
};

struct CParticleEmitterContext
{
    union
    {
        struct
        {
            f32 m_flNoiseScale;  // +0x00
            u32 m_nUnused;       // +0x04
        };
        u64 m_nTotalEmitted;     // +0x00
    };
    f32 m_flNextEmitTime;        // +0x08
    f32 m_flStartTime;           // +0x0c
    bool m_bEmit;                // +0x10
    u8 _pad11[0x03];
    bool m_bHasEmitted;          // +0x14
};

struct CParticleNoiseSource
{
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void Reset() = 0;    // vtable +0x30 (index 6)
};

struct CParticleEmitterBase
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V10() = 0; virtual void V11() = 0;
    virtual void V12() = 0; virtual void V13() = 0; virtual void V14() = 0; virtual void V15() = 0;
    virtual void V16() = 0; virtual void V17() = 0; virtual void V18() = 0; virtual void V19() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V30() = 0; virtual void V31() = 0;
    virtual void V32() = 0; virtual void V33() = 0; virtual void V34() = 0; virtual void V35() = 0;
    virtual void V36() = 0; virtual void V37() = 0; virtual void V38() = 0; virtual void V39() = 0;
    virtual void StartEmissionAtTime(f32 flCurTime, CParticleCollection* pParticles, CParticleEmitterContext* pContext) = 0; // +0x140 (index 40)
};

struct CParticleQueryInterface
{
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0;
    virtual void V04() = 0; virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0;
    virtual void V08() = 0; virtual void V09() = 0; virtual void V10() = 0; virtual void V11() = 0;
    virtual void V12() = 0; virtual void V13() = 0; virtual void V14() = 0; virtual void V15() = 0;
    virtual void V16() = 0; virtual void V17() = 0; virtual void V18() = 0; virtual void V19() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0;
    virtual void V24() = 0; virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0;
    virtual void V28() = 0; virtual void V29() = 0; virtual void V30() = 0; virtual void V31() = 0;
    virtual void V32() = 0; virtual void V33() = 0; virtual void V34() = 0; virtual void V35() = 0;
    virtual void V36() = 0; virtual void V37() = 0; virtual void V38() = 0; virtual void V39() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0;
    virtual bool IsModelRenderSupported() = 0; // +0x160 (index 44)
};

struct CParticleSystemMgr
{
    u8 _pad00[0x1a0];
    CParticleQueryInterface* m_pQuery; // +0x1a0
};

struct C_OP_InstantaneousEmitter
{
    void** m_vtable;
    u8 _pad08[0x7c];
    s32 m_nSnapshotControlPoint; // +0x84
    u8 _pad88[0x10];
    s32 m_nControlPoint1;        // +0x98
    s32 m_nControlPoint2;        // +0x9c
    bool m_bUseControlPoint;     // +0xa0
};

struct C_OP_ContinuousEmitter : CParticleEmitterBase
{
    u8 _pad08[0x68];
    f32 m_flStartTime;           // +0x70
    f32 m_flEmitRate;            // +0x74
    f32 m_flEmissionDuration;    // +0x78
};

struct C_OP_NoiseEmitter : CParticleEmitterBase
{
    u8 _pad08[0x50];
    CParticleNoiseSource* m_pNoiseSource; // +0x58
    u8 _pad60[0x10];
    f32 m_flStartTime;           // +0x70
    f32 m_flEmissionDuration;    // +0x74
};

struct C_OP_MaintainEmitterContext
{
    f32 m_flStartTime;           // +0x00
    f32 m_flLastEmitTime;        // +0x04
    bool m_bEmit;                // +0x08
};

struct C_OP_MaintainEmitter
{
    void** m_vtable;
    u8 _pad08[0x6c];
    f32 m_flStartTime;           // +0x74
    s32 m_nScaleControlPoint;      // +0x78
    s32 m_nScaleControlPointField; // +0x7c
};

struct C_OP_ForceBasedOnDistanceToPlane
{
    void** m_vtable;
    u8 _pad08[0x94];
    s32 m_nControlPointNumber;   // +0x9c
};

struct C_OP_MovementMaintainOffset
{
    void** m_vtable;
    u8 _pad08[0x68];
    s32 m_nCP;                   // +0x70
};

struct C_OP_MovementRotateParticleAroundAxis
{
    void** m_vtable;
    u8 _pad08[0x78];
    s32 m_nCP;                   // +0x80
};

struct C_OP_DistanceEmitter
{
    void** m_vtable;
    u8 _pad08[0x70];
    s32 m_nStartCP;              // +0x78
    s32 m_nControlPointNumber;   // +0x7c
};

struct C_OP_FadeOutSimple
{
    void** m_vtable;
    u8 _pad08[0x68];
    f32 m_flFadeOutTime;         // +0x70
    f32 m_flFadeOutTimeInv;      // +0x74
};

struct C_OP_GraphVector
{
    void** m_vtable;
    u8 _pad08[0x171];
    bool m_bUseControlPoint;     // +0x179
    u8 _pad17a[0x02];
    s32 m_nFieldInput;           // +0x17c
    s32 m_nInputMode;            // +0x180
    s32 m_nControlPoint1;        // +0x184
    s32 m_nControlPoint2;        // +0x188
};

struct C_OP_GraphScalar
{
    void** m_vtable;
    u8 _pad08[0xf4];
    s32 m_nFieldInput;           // +0xfc
    s32 m_nInputMode;            // +0x100
    s32 m_nControlPoint;         // +0x104
};

struct C_OP_RemapModelVolumetoCP
{
    void** m_vtable;
    u8 _pad08[0x68];
    s32 m_nInControlPointNumber; // +0x70
    u8 _pad74[0x08];
    s32 m_nOutControlPointNumber; // +0x7c
};

struct C_OP_VelocityDecay
{
    void** m_vtable;
    u8 _pad08[0x68];
    f32 m_flMinVelocity;         // +0x70
};

struct C_OP_RestartAfterDuration
{
    void** m_vtable;
    u8 _pad08[0x70];
    s32 m_nCP;                   // +0x78
    s32 m_nCPField;              // +0x7c
};

struct C_OP_Spin
{
    void** m_vtable;
    u8 _pad08[0x68];
    s32 m_nSpinRateDegrees;      // +0x70
    s32 _pad74;                  // +0x74
    s32 m_nSpinRateMinDegrees;   // +0x78
    s32 _pad7c;                  // +0x7c
    f32 m_fSpinRateRadians;      // +0x80
    f32 m_fSpinRateMinRadians;   // +0x84
};

struct C_OP_ControlpointLight
{
    void** m_vtable;
    u8 _pad08[0x68];
    s32 m_nControlPoint1;        // +0x70
    u8 _pad74[0x30];
    s32 m_nControlPoint2;        // +0xa4
    u8 _pada8[0x30];
    s32 m_nControlPoint3;        // +0xd8
    u8 _paddc[0x30];
    s32 m_nControlPoint4;        // +0x10c
};

struct C_OP_DistanceBetweenCPsToCP
{
    void** m_vtable;
    u8 _pad08[0x70];
    s32 m_nStartCP;              // +0x78
    u8 _pad7c[0x0c];
    s32 m_nEndCP;                // +0x88
    s32 m_nOutputCP;             // +0x8c
};

struct C_OP_PercentageBetweenCPsVector
{
    void** m_vtable;
    u8 _pad08[0x8c];
    s32 m_nStartCP;              // +0x94
    s32 m_nEndCP;                // +0x98
};

struct C_OP_CPOffsetToPercentageBetweenCPs
{
    void** m_vtable;
    u8 _pad08[0x74];
    s32 m_nInputCP;              // +0x7c
    s32 m_nStartCP;              // +0x80
    s32 m_nEndCP;                // +0x84
    s32 m_nOutputCP;             // +0x88
};

struct C_OP_VelocityMatchingForceContext
{
    Vector m_vecOrigin;          // +0x00
    f32 m_flPrevTime;            // +0x0c
};

struct C_OP_MovementPlaceOnGround
{
    void** m_vtable;
    u8 _pad08[0xf8];
    s32 m_nRefCP1;               // +0x100
    s32 m_nRefCP2;               // +0x104
    u8 _pad108[0x08];
    s32 m_nLerpCP;               // +0x110
};

struct C_OP_OrientTo2dDirection
{
    void** m_vtable;
    u8 _pad08[0x6c];
    f32 m_flSpinStrength;        // +0x74
};

struct C_OP_StopAfterCPDuration
{
    void** m_vtable;
    u8 _pad08[0x6c];
    s32 m_nCP;                   // +0x74
    s32 m_nCPField;              // +0x78
};

struct C_OP_SetControlPointRotation
{
    void** m_vtable;
    u8 _pad08[0x78];
    s32 m_nCP;                   // +0x80
    s32 m_nLocalCP;              // +0x84
};

struct C_OP_MaxVelocity
{
    void** m_vtable;
    u8 _pad08[0x6c];
    s32 m_nOverrideCP;           // +0x74
    s32 m_nOverrideCPField;      // +0x78
};

struct C_OP_LagCompensation
{
    void** m_vtable;
    u8 _pad08[0x68];
    s32 m_nDesiredVelocityCP;    // +0x70
    s32 m_nLatencyCP;            // +0x74
    s32 m_nLatencyCPField;       // +0x78
    s32 m_nDesiredVelocityCPField; // +0x7c
};

struct C_OP_MaintainSequentialPath
{
    void** m_vtable;
    u8 _pad08[0x94];
    s32 m_nStartCP;              // +0x9c
    s32 m_nEndCP;                // +0xa0
};

struct C_OP_RemapDotProductToScalar
{
    void** m_vtable;
    u8 _pad08[0x6c];
    s32 m_nInputCP1;             // +0x74
    s32 m_nInputCP2;             // +0x78
    u8 _pad7c[0x08];
    s32 m_nFieldOutput;          // +0x84
    u8 _pad88[0x08];
    bool m_bActiveRange;         // +0x90
};

struct C_OP_RemapCPtoScalar
{
    void** m_vtable;
    u8 _pad08[0x80];
    s32 m_nFieldOutput;          // +0x88
    u8 _pad8c[0x08];
    bool m_bScaleInitialRange;   // +0x94
};

struct C_OP_NormalLock
{
    void** m_vtable;
    u8 _pad08[0x68];
    s32 m_nControlPointNumber;   // +0x70
};

struct C_OP_SetControlPointToImpactPoint
{
    void** m_vtable;
    u8 _pad08[0x7c];
    f32 m_flUpdateRate;          // +0x84
};

struct C_OP_RemapCPtoVector
{
    void** m_vtable;
    u8 _pad08[0x70];
    s32 m_nCPInput;              // +0x78
    u8 _pad7c[0x18];
    s32 m_nFieldOutput;          // +0x94
    u8 _pad98[0x18];
    bool m_bScaleInitialRange;   // +0xb0
    u8 _padb1[0x03];
    s32 m_nLocalSpaceCP;         // +0xb4
};

struct C_OP_SetCPOrientationToDirection
{
    void** m_vtable;
    u8 _pad08[0x68];
    s32 m_nInputControlPoint;    // +0x70
    s32 m_nOutputControlPoint;   // +0x74
};

struct C_OP_RemapWorldCPToScreen
{
    void** m_vtable;
    u8 _pad08[0x68];
    s32 m_nInputCP;              // +0x70
    s32 m_nOutputCP;             // +0x74
};

struct C_OP_RenderSprites
{
    void** m_vtable;
    u8 _pad08[0xa0];
    s32 m_nOrientationControlPoint; // +0xa8
    u8 _padac[0x30];
    s32 m_nVisibilityControlPoint;  // +0xdc
};

struct C_OP_RenderRope
{
    void** m_vtable;
    u8 _pad08[0xbc];
    s32 m_nStartCP;              // +0xc4
    s32 m_nEndCP;                // +0xc8
    u8 _padcc[0x24];
    bool m_bUseControlPoints;    // +0xf0
};

struct C_OP_RenderModels
{
    void** m_vtable;
    u8 _pad08[0x1b4];
    s32 m_nManualFrameField;     // +0x1bc
    u8 _pad1c0[0x214];
    bool m_bOrientZ;             // +0x3d4
};

struct C_OP_RenderScripts
{
    void** m_vtable;
    u8 _pad08[0xa9];
    bool m_bEnabled;             // +0xb1
};

extern "C" Vector vec3_origin;
extern "C" CParticleSystemMgr* g_pParticleSystemMgr;

extern "C" void C_OP_InstantaneousEmitter_EmitInternal(
    C_OP_InstantaneousEmitter* self,
    CParticleCollection* pParticles,
    CParticleEmitterContext* pContext,
    bool bForce);

extern "C" void CParticleCollection_GetControlPointTransformAtTime(
    CParticleCollection* pParticles,
    s32 nControlPoint,
    f32 flTime,
    void* pOutTransform);

// @decomp va=0x140ac8b90 symbol=C_OP_InstantaneousEmitter_StartEmission status=cleaned name=C_OP_InstantaneousEmitter::StartEmission subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_InstantaneousEmitter_StartEmission(
    C_OP_InstantaneousEmitter* self,
    CParticleCollection* pParticles,
    CParticleEmitterContext* pContext,
    bool bInfiniteOnly)
{
    if (!bInfiniteOnly)
    {
        C_OP_InstantaneousEmitter_EmitInternal(self, pParticles, pContext, true);
        pContext->m_bHasEmitted = true;
    }
}

// @decomp va=0x140ac8a50 symbol=C_OP_InstantaneousEmitter_GetRequiredControlPointMask status=cleaned name=C_OP_InstantaneousEmitter::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_InstantaneousEmitter_GetRequiredControlPointMask(
    C_OP_InstantaneousEmitter* self)
{
    u64 nMask = 0;
    if (self->m_nSnapshotControlPoint >= 0)
    {
        nMask |= (1ULL << self->m_nSnapshotControlPoint);
    }
    if (self->m_bUseControlPoint)
    {
        nMask |= (1ULL << self->m_nControlPoint2);
        nMask |= (1ULL << self->m_nControlPoint1);
    }
    return nMask;
}

// @decomp va=0x140ac9100 symbol=C_OP_ContinuousEmitter_StopEmission status=cleaned name=C_OP_ContinuousEmitter::vfunc_25 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_ContinuousEmitter_StopEmission(
    C_OP_ContinuousEmitter* self,
    CParticleCollection* pParticles,
    CParticleEmitterContext* pContext,
    bool bInfiniteOnly)
{
    if (!bInfiniteOnly || self->m_flEmissionDuration == 0.0f)
    {
        pContext->m_bEmit = false;
    }
}

// @decomp va=0x140ac9120 symbol=C_OP_ContinuousEmitter_StartEmission status=cleaned name=C_OP_ContinuousEmitter::vfunc_26 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_ContinuousEmitter_StartEmission(
    C_OP_ContinuousEmitter* self,
    CParticleCollection* pParticles,
    CParticleEmitterContext* pContext,
    bool bInfiniteOnly)
{
    if (!bInfiniteOnly || self->m_flEmissionDuration == 0.0f)
    {
        pContext->m_bEmit = true;
        self->StartEmissionAtTime(pParticles->m_flCurTime, pParticles, pContext);
    }
}

// @decomp va=0x140ac9150 symbol=C_OP_ContinuousEmitter_InitContextData status=cleaned name=C_OP_ContinuousEmitter::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_ContinuousEmitter_InitContextData(
    C_OP_ContinuousEmitter* self,
    CParticleCollection* pParticles,
    CParticleEmitterContext* pContext)
{
    pContext->m_flNextEmitTime = self->m_flStartTime;
    pContext->m_nTotalEmitted = 0;
    pContext->m_flStartTime = 0.0f;
    pContext->m_bEmit = true;
}

// @decomp va=0x140ac97c0 symbol=C_OP_NoiseEmitter_StopEmission status=cleaned name=C_OP_NoiseEmitter::vfunc_25 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_NoiseEmitter_StopEmission(
    C_OP_NoiseEmitter* self,
    CParticleCollection* pParticles,
    CParticleEmitterContext* pContext,
    bool bInfiniteOnly)
{
    if (!bInfiniteOnly || self->m_flEmissionDuration == 0.0f)
    {
        pContext->m_bEmit = false;
    }
}

// @decomp va=0x140ac97e0 symbol=C_OP_NoiseEmitter_StartEmission status=cleaned name=C_OP_NoiseEmitter::vfunc_26 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_NoiseEmitter_StartEmission(
    C_OP_NoiseEmitter* self,
    CParticleCollection* pParticles,
    CParticleEmitterContext* pContext,
    bool bInfiniteOnly)
{
    if (!bInfiniteOnly || self->m_flEmissionDuration == 0.0f)
    {
        pContext->m_bEmit = true;
        self->StartEmissionAtTime(pParticles->m_flCurTime, pParticles, pContext);
    }
}

// @decomp va=0x140ac9810 symbol=C_OP_NoiseEmitter_InitContextData status=cleaned name=C_OP_NoiseEmitter::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_NoiseEmitter_InitContextData(
    C_OP_NoiseEmitter* self,
    CParticleCollection* pParticles,
    CParticleEmitterContext* pContext)
{
    pContext->m_flNextEmitTime = self->m_flStartTime;
    pContext->m_flStartTime = 0.0f;
    pContext->m_flNoiseScale = 1.0f;
    pContext->m_nUnused = 0;
    pContext->m_bEmit = true;
}

// @decomp va=0x140ac9830 symbol=C_OP_NoiseEmitter_Restart status=cleaned name=C_OP_NoiseEmitter::vfunc_27 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_NoiseEmitter_Restart(
    C_OP_NoiseEmitter* self,
    CParticleCollection* pParticles,
    CParticleEmitterContext* pContext)
{
    if (self->m_flEmissionDuration != 0.0f)
    {
        f32 flNextEmit = self->m_flStartTime + pParticles->m_flCurTime;
        pContext->m_flNoiseScale = 1.0f;
        pContext->m_nUnused = 0;
        pContext->m_flNextEmitTime = flNextEmit;
        pContext->m_flStartTime = pParticles->m_flCurTime;
    }
}

// @decomp va=0x140ac9860 symbol=C_OP_NoiseEmitter_OnEmitStart status=cleaned name=C_OP_NoiseEmitter::vfunc_40 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_NoiseEmitter_OnEmitStart(
    C_OP_NoiseEmitter* self,
    f32 flCurTime,
    CParticleCollection* pParticles,
    CParticleEmitterContext* pContext)
{
    if (self->m_flStartTime + pContext->m_flStartTime >= flCurTime)
    {
        return;
    }
    self->m_pNoiseSource->Reset();
    pContext->m_flNoiseScale = 1.0f;
    pContext->m_nUnused = 0;
}

// @decomp va=0x140ac9d00 symbol=C_OP_MaintainEmitter_GetRequiredControlPointMask status=cleaned name=C_OP_MaintainEmitter::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_MaintainEmitter_GetRequiredControlPointMask(
    C_OP_MaintainEmitter* self)
{
    u64 nMask = 0;
    if (self->m_nScaleControlPoint >= 0)
    {
        nMask |= (1ULL << self->m_nScaleControlPoint);
    }
    return nMask;
}

// @decomp va=0x140ac9d50 symbol=C_OP_MaintainEmitter_InitContextData status=cleaned name=C_OP_MaintainEmitter::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_MaintainEmitter_InitContextData(
    C_OP_MaintainEmitter* self,
    CParticleCollection* pParticles,
    C_OP_MaintainEmitterContext* pContext)
{
    pContext->m_flLastEmitTime = 0.0f;
    pContext->m_bEmit = true;
    pContext->m_flStartTime = self->m_flStartTime;
}

// @decomp va=0x140ac9d10 symbol=C_OP_MaintainEmitter_InitParams status=cleaned name=C_OP_MaintainEmitter::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_MaintainEmitter_InitParams(
    C_OP_MaintainEmitter* self)
{
    self->m_nScaleControlPointField = Clamp(self->m_nScaleControlPointField, 0, 2);
    self->m_nScaleControlPoint = Clamp(self->m_nScaleControlPoint, -1, 64);
}

// @decomp va=0x140aca040 symbol=C_OP_DistanceEmitter_GetRequiredControlPointMask status=cleaned name=C_OP_DistanceEmitter::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_DistanceEmitter_GetRequiredControlPointMask(
    C_OP_DistanceEmitter* self)
{
    u64 nMask = 0;
    if (self->m_nControlPointNumber >= 0)
    {
        nMask |= (1ULL << self->m_nControlPointNumber);
    }
    if (self->m_nStartCP >= 0)
    {
        nMask |= (1ULL << self->m_nStartCP);
    }
    return nMask;
}

// @decomp va=0x140aca060 symbol=C_OP_DistanceEmitter_GetRequiredControlPointMaskAlt status=cleaned name=C_OP_DistanceEmitter::vfunc_12 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_DistanceEmitter_GetRequiredControlPointMaskAlt(
    C_OP_DistanceEmitter* self)
{
    u64 nMask = 0;
    if (self->m_nControlPointNumber >= 0)
    {
        nMask |= (1ULL << self->m_nControlPointNumber);
    }
    return nMask;
}

// @decomp va=0x140acc170 symbol=C_OP_ForceBasedOnDistanceToPlane_GetRequiredControlPointMask status=cleaned name=C_OP_ForceBasedOnDistanceToPlane::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_ForceBasedOnDistanceToPlane_GetRequiredControlPointMask(
    C_OP_ForceBasedOnDistanceToPlane* self)
{
    return 1ULL << self->m_nControlPointNumber;
}

// @decomp va=0x140acf4f0 symbol=C_OP_FadeOutSimple_InitParams status=cleaned name=C_OP_FadeOutSimple::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_FadeOutSimple_InitParams(
    C_OP_FadeOutSimple* self)
{
    if (self->m_flFadeOutTime == 0.0f)
    {
        self->m_flFadeOutTimeInv = 8388608.0f;
    }
    else
    {
        self->m_flFadeOutTimeInv = 1.0f / self->m_flFadeOutTime;
    }
}

// @decomp va=0x140acf9e0 symbol=C_OP_GraphVector_GetReadInitialAttributes status=cleaned name=C_OP_GraphVector::vfunc_13 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_GraphVector_GetReadInitialAttributes(
    C_OP_GraphVector* self)
{
    if ((u32)(self->m_nInputMode - 1) > 1U)
    {
        return 0;
    }
    return 1U << self->m_nFieldInput;
}

// @decomp va=0x140acfa00 symbol=C_OP_GraphVector_GetRequiredControlPointMask status=cleaned name=C_OP_GraphVector::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_GraphVector_GetRequiredControlPointMask(
    C_OP_GraphVector* self)
{
    u64 nMask = 0;
    if (self->m_bUseControlPoint)
    {
        nMask |= (1ULL << self->m_nControlPoint1);
    }
    if (self->m_nControlPoint2 != -1)
    {
        nMask |= (1ULL << self->m_nControlPoint2);
    }
    return nMask;
}

// @decomp va=0x140acfc10 symbol=C_OP_GraphScalar_GetReadInitialAttributes status=cleaned name=C_OP_GraphScalar::vfunc_13 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_GraphScalar_GetReadInitialAttributes(
    C_OP_GraphScalar* self)
{
    if ((u32)(self->m_nInputMode - 1) > 1U)
    {
        return 0;
    }
    return 1U << self->m_nFieldInput;
}

// @decomp va=0x140acfc30 symbol=C_OP_GraphScalar_GetRequiredControlPointMask status=cleaned name=C_OP_GraphScalar::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_GraphScalar_GetRequiredControlPointMask(
    C_OP_GraphScalar* self)
{
    u64 nMask = 0;
    if (self->m_nControlPoint != -1)
    {
        nMask |= (1ULL << self->m_nControlPoint);
    }
    return nMask;
}

// @decomp va=0x140ad2300 symbol=C_OP_RemapModelVolumetoCP_GetRequiredControlPointMask status=cleaned name=C_OP_RemapModelVolumetoCP::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_RemapModelVolumetoCP_GetRequiredControlPointMask(
    C_OP_RemapModelVolumetoCP* self)
{
    u64 nMask = 0;
    if (self->m_nInControlPointNumber != -1)
    {
        nMask |= (1ULL << self->m_nInControlPointNumber);
    }
    if (self->m_nOutControlPointNumber != -1)
    {
        nMask |= (1ULL << self->m_nOutControlPointNumber);
    }
    return nMask;
}

// @decomp va=0x140ad3d20 symbol=C_OP_VelocityDecay_InitParams status=cleaned name=C_OP_VelocityDecay::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_VelocityDecay_InitParams(
    C_OP_VelocityDecay* self)
{
    self->m_flMinVelocity = (f32)Max(0.001, (f64)self->m_flMinVelocity);
}

// @decomp va=0x140ad4170 symbol=C_OP_RestartAfterDuration_InitParams status=cleaned name=C_OP_RestartAfterDuration::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_RestartAfterDuration_InitParams(
    C_OP_RestartAfterDuration* self)
{
    self->m_nCP = Clamp(self->m_nCP, -1, 64);
    self->m_nCPField = Clamp(self->m_nCPField, 0, 2);
}

// @decomp va=0x140ad4ed0 symbol=C_OP_Spin_GetWrittenAttributes status=cleaned name=C_OP_Spin::vfunc_7 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_Spin_GetWrittenAttributes(
    C_OP_Spin* self)
{
    if ((f64)self->m_nSpinRateDegrees == 0.0)
    {
        return 0;
    }
    return 0x10U;
}

// @decomp va=0x140ad4ef0 symbol=C_OP_Spin_InitParams status=cleaned name=C_OP_Spin::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_Spin_InitParams(
    C_OP_Spin* self)
{
    self->m_fSpinRateRadians = (f32)self->m_nSpinRateDegrees * (3.14159265358979323846f / 180.0f);
    self->m_fSpinRateMinRadians = (f32)self->m_nSpinRateMinDegrees * (3.14159265358979323846f / 180.0f);
}

// @decomp va=0x140ad4f70 symbol=C_OP_SpinYaw_GetWrittenAttributes status=cleaned name=C_OP_SpinYaw::vfunc_7 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_SpinYaw_GetWrittenAttributes(
    C_OP_Spin* self)
{
    if ((f64)self->m_nSpinRateDegrees == 0.0)
    {
        return 0;
    }
    return 0x1000U;
}

// @decomp va=0x140ad6830 symbol=C_OP_ControlpointLight_GetRequiredControlPointMask status=cleaned name=C_OP_ControlpointLight::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_ControlpointLight_GetRequiredControlPointMask(
    C_OP_ControlpointLight* self)
{
    u64 nMask = (1ULL << self->m_nControlPoint4);
    nMask |= (1ULL << self->m_nControlPoint3);
    nMask |= (1ULL << self->m_nControlPoint2);
    nMask |= (1ULL << self->m_nControlPoint1);
    return nMask;
}

// @decomp va=0x140ad93b0 symbol=C_OP_DistanceBetweenCPsToCP_GetRequiredControlPointMask status=cleaned name=C_OP_DistanceBetweenCPsToCP::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_DistanceBetweenCPsToCP_GetRequiredControlPointMask(
    C_OP_DistanceBetweenCPsToCP* self)
{
    u64 nMask = (1ULL << self->m_nStartCP);
    nMask |= (1ULL << self->m_nOutputCP);
    nMask |= (1ULL << self->m_nEndCP);
    return nMask;
}

// @decomp va=0x140ad9bf0 symbol=C_OP_PercentageBetweenCPsVector_GetRequiredControlPointMask status=cleaned name=C_OP_PercentageBetweenCPsVector::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_PercentageBetweenCPsVector_GetRequiredControlPointMask(
    C_OP_PercentageBetweenCPsVector* self)
{
    u64 nMask = (1ULL << self->m_nEndCP);
    nMask |= (1ULL << self->m_nStartCP);
    return nMask;
}

// @decomp va=0x140adb200 symbol=C_OP_CPOffsetToPercentageBetweenCPs_GetRequiredControlPointMask status=cleaned name=C_OP_CPOffsetToPercentageBetweenCPs::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_CPOffsetToPercentageBetweenCPs_GetRequiredControlPointMask(
    C_OP_CPOffsetToPercentageBetweenCPs* self)
{
    u64 nMask = (1ULL << self->m_nOutputCP);
    nMask |= (1ULL << self->m_nEndCP);
    nMask |= (1ULL << self->m_nStartCP);
    nMask |= (1ULL << self->m_nInputCP);
    return nMask;
}

// @decomp va=0x140adbe00 symbol=C_OP_VelocityMatchingForce_InitContextData status=cleaned name=C_OP_VelocityMatchingForce::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_VelocityMatchingForce_InitContextData(
    void* self,
    CParticleCollection* pParticles,
    C_OP_VelocityMatchingForceContext* pContext)
{
    pContext->m_vecOrigin.x = vec3_origin.x;
    pContext->m_vecOrigin.y = vec3_origin.y;
    pContext->m_vecOrigin.z = vec3_origin.z;
    pContext->m_flPrevTime = 0.0f;
}

// @decomp va=0x140adc240 symbol=C_OP_MovementMaintainOffset_GetRequiredControlPointMask status=cleaned name=C_OP_MovementMaintainOffset::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_MovementMaintainOffset_GetRequiredControlPointMask(
    C_OP_MovementMaintainOffset* self)
{
    u64 nMask = 0;
    if (self->m_nCP != -1)
    {
        nMask |= (1ULL << self->m_nCP);
    }
    return nMask;
}

// @decomp va=0x140adc7d0 symbol=C_OP_MovementPlaceOnGround_GetRequiredControlPointMask status=cleaned name=C_OP_MovementPlaceOnGround::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_MovementPlaceOnGround_GetRequiredControlPointMask(
    C_OP_MovementPlaceOnGround* self)
{
    u64 nMask = 0;
    if (self->m_nRefCP1 != -1)
    {
        nMask |= (1ULL << self->m_nRefCP1);
    }
    if (self->m_nRefCP2 != -1)
    {
        nMask |= (1ULL << self->m_nRefCP2);
    }
    if (self->m_nLerpCP != -1)
    {
        nMask |= (1ULL << self->m_nLerpCP);
    }
    return nMask;
}

// @decomp va=0x140add260 symbol=C_OP_OrientTo2dDirection_InitParams status=cleaned name=C_OP_OrientTo2dDirection::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_OrientTo2dDirection_InitParams(
    C_OP_OrientTo2dDirection* self)
{
    self->m_flSpinStrength = Clamp(self->m_flSpinStrength, 0.0f, 1.0f);
}

// @decomp va=0x140add650 symbol=C_OP_StopAfterCPDuration_GetRequiredControlPointMask status=cleaned name=C_OP_StopAfterCPDuration::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_StopAfterCPDuration_GetRequiredControlPointMask(
    C_OP_StopAfterCPDuration* self)
{
    u64 nMask = 0;
    if (self->m_nCP != -1)
    {
        nMask |= (1ULL << self->m_nCP);
    }
    return nMask;
}

// @decomp va=0x140add660 symbol=C_OP_StopAfterCPDuration_InitParams status=cleaned name=C_OP_StopAfterCPDuration::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_StopAfterCPDuration_InitParams(
    C_OP_StopAfterCPDuration* self)
{
    self->m_nCP = Clamp(self->m_nCP, -1, 64);
    self->m_nCPField = Clamp(self->m_nCPField, 0, 2);
}

// @decomp va=0x140add960 symbol=C_OP_SetControlPointRotation_GetRequiredControlPointMask status=cleaned name=C_OP_SetControlPointRotation::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_SetControlPointRotation_GetRequiredControlPointMask(
    C_OP_SetControlPointRotation* self)
{
    u64 nMask = (1ULL << self->m_nCP);
    if (self->m_nLocalCP != -1)
    {
        nMask |= (1ULL << self->m_nLocalCP);
    }
    return nMask;
}

// @decomp va=0x140addd90 symbol=C_OP_MovementRotateParticleAroundAxis_GetRequiredControlPointMask status=cleaned name=C_OP_MovementRotateParticleAroundAxis::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_MovementRotateParticleAroundAxis_GetRequiredControlPointMask(
    C_OP_MovementRotateParticleAroundAxis* self)
{
    return 1ULL << self->m_nCP;
}

// @decomp va=0x140ade710 symbol=C_OP_MaxVelocity_InitParams status=cleaned name=C_OP_MaxVelocity::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_MaxVelocity_InitParams(
    C_OP_MaxVelocity* self)
{
    self->m_nOverrideCPField = Clamp(self->m_nOverrideCPField, 0, 2);
}

// @decomp va=0x140ade960 symbol=C_OP_LagCompensation_GetRequiredControlPointMask status=cleaned name=C_OP_LagCompensation::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_LagCompensation_GetRequiredControlPointMask(
    C_OP_LagCompensation* self)
{
    u64 nMask = 0;
    if (self->m_nDesiredVelocityCP != -1)
    {
        nMask |= (1ULL << self->m_nDesiredVelocityCP);
    }
    if (self->m_nLatencyCPField != -1)
    {
        nMask |= (1ULL << self->m_nLatencyCPField);
    }
    return nMask;
}

// @decomp va=0x140ade980 symbol=C_OP_LagCompensation_InitParams status=cleaned name=C_OP_LagCompensation::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_LagCompensation_InitParams(
    C_OP_LagCompensation* self)
{
    self->m_nDesiredVelocityCPField = Clamp(self->m_nDesiredVelocityCPField, 0, 2);
    self->m_nLatencyCP = Clamp(self->m_nLatencyCP, -1, 2);
}

// @decomp va=0x140aded30 symbol=C_OP_MaintainSequentialPath_GetRequiredControlPointMask status=cleaned name=C_OP_MaintainSequentialPath::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_MaintainSequentialPath_GetRequiredControlPointMask(
    C_OP_MaintainSequentialPath* self)
{
    u64 nMask = (1ULL << self->m_nEndCP);
    nMask |= (1ULL << self->m_nStartCP);
    return nMask;
}

// @decomp va=0x140adfef0 symbol=C_OP_RemapDotProductToScalar_GetReadInitialAttributes status=cleaned name=C_OP_RemapDotProductToScalar::vfunc_13 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RemapDotProductToScalar_GetReadInitialAttributes(
    C_OP_RemapDotProductToScalar* self)
{
    if (self->m_bActiveRange)
    {
        return 1U << self->m_nFieldOutput;
    }
    return 0;
}

// @decomp va=0x140adff10 symbol=C_OP_RemapDotProductToScalar_GetRequiredControlPointMask status=cleaned name=C_OP_RemapDotProductToScalar::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_RemapDotProductToScalar_GetRequiredControlPointMask(
    C_OP_RemapDotProductToScalar* self)
{
    u64 nMask = (1ULL << self->m_nInputCP2);
    nMask |= (1ULL << self->m_nInputCP1);
    return nMask;
}

// @decomp va=0x140ae0340 symbol=C_OP_RemapCPtoScalar_GetReadInitialAttributes status=cleaned name=C_OP_RemapCPtoScalar::vfunc_13 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RemapCPtoScalar_GetReadInitialAttributes(
    C_OP_RemapCPtoScalar* self)
{
    if (self->m_bScaleInitialRange)
    {
        return 1U << self->m_nFieldOutput;
    }
    return 0;
}

// @decomp va=0x140ae0620 symbol=C_OP_NormalLock_InitContextData status=cleaned name=C_OP_NormalLock::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_NormalLock_InitContextData(
    C_OP_NormalLock* self,
    CParticleCollection* pParticles,
    void* pContext)
{
    CParticleCollection_GetControlPointTransformAtTime(
        pParticles, self->m_nControlPointNumber, pParticles->m_flCurTime, pContext);
}

// @decomp va=0x140ae0a90 symbol=C_OP_SetControlPointToImpactPoint_InitContextData status=cleaned name=C_OP_SetControlPointToImpactPoint::vfunc_5 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_SetControlPointToImpactPoint_InitContextData(
    C_OP_SetControlPointToImpactPoint* self,
    CParticleCollection* pParticles,
    f32* pContext)
{
    *pContext = (f32)(0.0 - (f64)self->m_flUpdateRate);
}

// @decomp va=0x140ae0d70 symbol=C_OP_RemapCPtoVector_GetWrittenAttributes status=cleaned name=C_OP_RemapCPtoVector::vfunc_7 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RemapCPtoVector_GetWrittenAttributes(
    C_OP_RemapCPtoVector* self)
{
    return (1U << self->m_nFieldOutput) | 4U;
}

// @decomp va=0x140ae0d80 symbol=C_OP_RemapCPtoVector_GetReadInitialAttributes status=cleaned name=C_OP_RemapCPtoVector::vfunc_13 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RemapCPtoVector_GetReadInitialAttributes(
    C_OP_RemapCPtoVector* self)
{
    if (self->m_bScaleInitialRange)
    {
        return 1U << self->m_nFieldOutput;
    }
    return 0;
}

// @decomp va=0x140ae0da0 symbol=C_OP_RemapCPtoVector_GetRequiredControlPointMask status=cleaned name=C_OP_RemapCPtoVector::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_RemapCPtoVector_GetRequiredControlPointMask(
    C_OP_RemapCPtoVector* self)
{
    u64 nMask = (1ULL << self->m_nCPInput);
    if (self->m_nLocalSpaceCP != -1)
    {
        nMask |= (1ULL << self->m_nLocalSpaceCP);
    }
    return nMask;
}

// @decomp va=0x140ae16b0 symbol=C_OP_SetCPOrientationToDirection_GetRequiredControlPointMask status=cleaned name=C_OP_SetCPOrientationToDirection::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_SetCPOrientationToDirection_GetRequiredControlPointMask(
    C_OP_SetCPOrientationToDirection* self)
{
    u64 nMask = (1ULL << self->m_nOutputControlPoint);
    nMask |= (1ULL << self->m_nInputControlPoint);
    return nMask;
}

// @decomp va=0x140ae1f50 symbol=C_OP_RemapWorldCPToScreen_GetRequiredControlPointMask status=cleaned name=C_OP_RemapWorldCPToScreen::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_RemapWorldCPToScreen_GetRequiredControlPointMask(
    C_OP_RemapWorldCPToScreen* self)
{
    u64 nMask = 0;
    if (self->m_nInputCP != -1)
    {
        nMask |= (1ULL << self->m_nInputCP);
    }
    if (self->m_nOutputCP != -1)
    {
        nMask |= (1ULL << self->m_nOutputCP);
    }
    return nMask;
}

// @decomp va=0x140ae1f70 symbol=C_OP_RemapWorldCPToScreen_InitParams status=cleaned name=C_OP_RemapWorldCPToScreen::vfunc_1 subsys=particles
extern "C" DECOMP_NOINLINE void C_OP_RemapWorldCPToScreen_InitParams(
    C_OP_RemapWorldCPToScreen* self,
    CParticleSystemDefinition* pDef)
{
    if (self->m_nInputCP == self->m_nOutputCP)
    {
        self->m_nOutputCP = -1;
    }
    pDef->m_nFlags |= 0x10;
}

// @decomp va=0x140af3550 symbol=C_OP_RenderPoints_SetupRenderPass status=cleaned name=C_OP_RenderPoints::vfunc_49 subsys=particles
extern "C" DECOMP_NOINLINE bool C_OP_RenderPoints_SetupRenderPass(
    void* self,
    CParticleRenderPassInfo* pPassInfo,
    void* pContext,
    CParticleCollection* pParticles,
    u32 nRenderPassFlags)
{
    if ((nRenderPassFlags & pParticles->m_pDef->m_nRenderPassMask) == 0)
    {
        return false;
    }
    pPassInfo->m_nFlags |= 1;
    pPassInfo->m_pMaterial = 0;
    return true;
}

// @decomp va=0x140af3880 symbol=C_OP_RenderSprites_GetRequiredControlPointMask status=cleaned name=C_OP_RenderSprites::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_RenderSprites_GetRequiredControlPointMask(
    C_OP_RenderSprites* self)
{
    u64 nMask = 0;
    if (self->m_nVisibilityControlPoint >= 0)
    {
        nMask |= (1ULL << self->m_nVisibilityControlPoint);
    }
    if (self->m_nOrientationControlPoint >= 0)
    {
        nMask |= (1ULL << self->m_nOrientationControlPoint);
    }
    return nMask;
}

// @decomp va=0x140af7210 symbol=C_OP_RenderRope_GetRequiredControlPointMask status=cleaned name=C_OP_RenderRope::vfunc_9 subsys=particles
extern "C" DECOMP_NOINLINE u64 C_OP_RenderRope_GetRequiredControlPointMask(
    C_OP_RenderRope* self)
{
    if (self->m_bUseControlPoints)
    {
        u64 nMask = (1ULL << self->m_nEndCP);
        nMask |= (1ULL << self->m_nStartCP);
        return nMask;
    }
    return 0;
}

// @decomp va=0x140af93e0 symbol=C_OP_RenderModels_GetReadAttributes status=cleaned name=C_OP_RenderModels::vfunc_8 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_RenderModels_GetReadAttributes(
    C_OP_RenderModels* self)
{
    u32 nMask = self->m_bOrientZ ? 0x1112d9U : 0x3912d9U;
    nMask |= (1U << self->m_nManualFrameField);
    return nMask;
}

// @decomp va=0x140af9410 symbol=C_OP_RenderModels_IsRenderSupported status=cleaned name=C_OP_RenderModels::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE bool C_OP_RenderModels_IsRenderSupported(
    C_OP_RenderModels* self)
{
    return g_pParticleSystemMgr->m_pQuery->IsModelRenderSupported();
}

// @decomp va=0x140afb3a0 symbol=C_OP_RenderScripts_SetupRenderPass status=cleaned name=C_OP_RenderScripts::vfunc_49 subsys=particles
extern "C" DECOMP_NOINLINE bool C_OP_RenderScripts_SetupRenderPass(
    C_OP_RenderScripts* self,
    CParticleRenderPassInfo* pPassInfo,
    void* pContext,
    CParticleCollection* pParticles,
    u32 nRenderPassFlags)
{
    if (!self->m_bEnabled || pParticles->m_nScriptHandle == 0xFFFF || (nRenderPassFlags & 2) == 0)
    {
        return false;
    }
    pPassInfo->m_nFlags |= 9;
    pPassInfo->m_pMaterial = 0;
    return true;
}
