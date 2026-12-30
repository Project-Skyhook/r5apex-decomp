// Particle Operator Factory Definitions (CParticleOperatorDefinition::CreateInstance)
// Source Engine particles module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/memalloc.h"

struct SParticleOpCommonData
{
    u64 m_q0;
    u64 m_q1;
};

struct CParticleOperatorBase
{
    void* m_pVTable;                    // +0x00
    u8 _pad08[0x50];
    void* m_pDef;                       // +0x58
    SParticleOpCommonData m_CommonData; // +0x60
};

struct CParticleOperatorInit70 : CParticleOperatorBase
{
    u32 m_nField70;                     // +0x70
};

struct CParticleOperatorInit90 : CParticleOperatorBase
{
    u8 _pad70[0x20];
    u64 m_nField90;                     // +0x90
};

struct CParticleOperatorInitMulti : CParticleOperatorBase
{
    u8 _pad70[0x11];
    u32 m_nField81;                     // +0x81
    u8 _pad85[0x30];
    u32 m_nFieldB5;                     // +0xb5
    u8 _padB9[0x30];
    u32 m_nFieldE9;                     // +0xe9
    u8 _padED[0x30];
    u32 m_nField11D;                    // +0x11d
    u8 _pad121[0x87];
    u32 m_nField1A8;                    // +0x1a8
    u8 _pad1AC[0x6c];
    u32 m_nField218;                    // +0x218
    u8 _pad21C[0x6c];
    u32 m_nField288;                    // +0x288
    u8 _pad28C[0x6c];
    u32 m_nField2F8;                    // +0x2f8
};

extern "C" {
extern void* g_vtable_ParticleOp_1414BFA88[];
extern void* g_vtable_ParticleOp_1414BFC60[];
extern void* g_vtable_ParticleOp_1414BFE38[];
extern void* g_vtable_ParticleOp_1414C0010[];
extern void* g_vtable_ParticleOp_1414C01A0[];
extern void* g_vtable_ParticleOp_1414C0498[];
extern void* g_vtable_ParticleOp_1414C0628[];
extern void* g_vtable_ParticleOp_1414C0800[];
extern void* g_vtable_ParticleOp_1414C0AF8[];
extern void* g_vtable_ParticleOp_1414C0CD0[];
extern void* g_vtable_ParticleOp_1414C0EA8[];
extern void* g_vtable_ParticleOp_1414C10C8[];
extern void* g_vtable_ParticleOp_1414C12A0[];
extern void* g_vtable_ParticleOp_1414C1430[];
extern void* g_vtable_ParticleOp_1414C15C0[];
extern void* g_vtable_ParticleOp_1414C1798[];
extern void* g_vtable_ParticleOp_1414C1928[];
extern void* g_vtable_ParticleOp_1414C1B90[];
extern void* g_vtable_ParticleOp_1414C1D20[];
extern void* g_vtable_ParticleOp_1414C1EB0[];
extern void* g_vtable_ParticleOp_1414C2088[];
extern void* g_vtable_ParticleOp_1414C2218[];
extern void* g_vtable_ParticleOp_1414C23F0[];
extern void* g_vtable_ParticleOp_1414C25C8[];
extern void* g_vtable_ParticleOp_1414C2760[];
extern void* g_vtable_ParticleOp_1414C28F0[];
extern void* g_vtable_ParticleOp_1414C2B10[];
extern void* g_vtable_ParticleOp_1414C2D30[];
extern void* g_vtable_ParticleOp_1414C2EC0[];
extern void* g_vtable_ParticleOp_1414C3050[];
extern void* g_vtable_ParticleOp_1414C3228[];
extern void* g_vtable_ParticleOp_1414C33B8[];
extern void* g_vtable_ParticleOp_1414C3548[];
extern void* g_vtable_ParticleOp_1414C36D8[];
extern void* g_vtable_ParticleOp_1414C38B0[];
extern void* g_vtable_ParticleOp_1414C3A88[];
extern void* g_vtable_ParticleOp_1414C3C18[];
extern void* g_vtable_ParticleOp_1414C3DA8[];
extern void* g_vtable_ParticleOp_1414C3FD0[];
extern void* g_vtable_ParticleOp_1414C41A8[];
extern void* g_vtable_ParticleOp_1414C4338[];
extern void* g_vtable_ParticleOp_1414C44C8[];
extern void* g_vtable_ParticleOp_1414C4730[];
extern void* g_vtable_ParticleOp_1414C48C0[];
extern void* g_vtable_ParticleOp_1414C4B28[];
extern void* g_vtable_ParticleOp_1414C4CB8[];
extern void* g_vtable_ParticleOp_1414C4F20[];
extern void* g_vtable_ParticleOp_1414C50B0[];
extern void* g_vtable_ParticleOp_1414C5288[];
extern void* g_vtable_ParticleOp_1414C5418[];
extern void* g_vtable_ParticleOp_1414C55A8[];
extern void* g_vtable_ParticleOp_1414C5738[];
extern void* g_vtable_ParticleOp_1414C5910[];
extern void* g_vtable_ParticleOp_1414C5AA0[];
extern void* g_vtable_ParticleOp_1414C5C30[];
extern void* g_vtable_ParticleOp_1414C5EE0[];
extern void* g_vtable_ParticleOp_1414C6148[];
extern void* g_vtable_ParticleOp_1414C6320[];
extern void* g_vtable_ParticleOp_1414C64F8[];
extern void* g_vtable_ParticleOp_1414C66D0[];
extern void* g_vtable_ParticleOp_1414C6A68[];
extern void* g_vtable_ParticleOp_1414C6BF8[];
extern void* g_vtable_ParticleOp_1414C6D88[];
extern void* g_vtable_ParticleOp_1414C6F60[];
extern void* g_vtable_ParticleOp_1414C7138[];
extern void* g_vtable_ParticleOp_1414C72C8[];
extern void* g_vtable_ParticleOp_1414C7518[];
extern void* g_vtable_ParticleOp_1414C76F0[];
extern void* g_vtable_ParticleOp_1414C7880[];
extern void* g_vtable_ParticleOp_1414C7A10[];
extern void* g_vtable_ParticleOp_1414C7BA0[];
extern void* g_vtable_ParticleOp_1414C7E08[];
extern void* g_vtable_ParticleOp_1414C7FE0[];
extern void* g_vtable_ParticleOp_1414C8E28[];
extern void* g_vtable_ParticleOp_1414C9000[];
extern void* g_vtable_ParticleOp_1414C92B0[];
extern void* g_vtable_ParticleOp_1414C9440[];
extern void* g_vtable_ParticleOp_1414C9618[];
extern void* g_vtable_ParticleOp_1414C9838[];
extern void* g_vtable_ParticleOp_1414C9A58[];
extern void* g_vtable_ParticleOp_1414C9BE8[];
extern void* g_vtable_ParticleOp_1414C9D78[];
extern void* g_vtable_ParticleOp_1414C9F08[];
extern void* g_vtable_ParticleOp_1414CA098[];
extern void* g_vtable_ParticleOp_1414CA270[];
extern void* g_vtable_ParticleOp_1414CA448[];
extern void* g_vtable_ParticleOp_1414CA5D8[];
extern void* g_vtable_ParticleOp_1414CA768[];
extern void* g_vtable_ParticleOp_1414CA940[];
extern void* g_vtable_ParticleOp_1414CAAD0[];
extern void* g_vtable_ParticleOp_1414CAC60[];
extern void* g_vtable_ParticleOp_1414CADF0[];
extern void* g_vtable_ParticleOp_1414CAF80[];
extern void* g_vtable_ParticleOp_1414CB1A0[];
extern void* g_vtable_ParticleOp_1414CB330[];
extern void* g_vtable_ParticleOp_1414CB508[];
extern void* g_vtable_ParticleOp_1414CB698[];
extern void* g_vtable_ParticleOp_1414CB8B8[];
extern void* g_vtable_ParticleOp_1414CBA90[];
extern void* g_vtable_ParticleOp_1414CBC20[];
extern void* g_vtable_ParticleOp_1414CBDB0[];
extern void* g_vtable_ParticleOp_1414CBF88[];
extern void* g_vtable_ParticleOp_1414CC160[];
extern void* g_vtable_ParticleOp_1414CC380[];
extern void* g_vtable_ParticleOp_1414CC5E8[];
extern void* g_vtable_ParticleOp_1414CC7C0[];
extern void* g_vtable_ParticleOp_1414CC998[];
extern void* g_vtable_ParticleOp_1414CCD68[];
extern void* g_vtable_ParticleOp_1414CCEF8[];
extern void* g_vtable_ParticleOp_1414CD160[];
extern void* g_vtable_ParticleOp_1414CD2F0[];
extern void* g_vtable_ParticleOp_1414CD510[];
extern void* g_vtable_ParticleOp_1414CD6E8[];
extern void* g_vtable_ParticleOp_1414CD878[];
extern void* g_vtable_ParticleOp_1414CDA50[];
extern void* g_vtable_ParticleOp_1414CDBE0[];
extern void* g_vtable_ParticleOp_1414CDED8[];
extern void* g_vtable_ParticleOp_1414CE068[];
extern void* g_vtable_ParticleOp_1414CE1F8[];
extern void* g_vtable_ParticleOp_1414CE3D0[];
extern void* g_vtable_ParticleOp_1414CE560[];
extern void* g_vtable_ParticleOp_1414CE6F0[];
extern void* g_vtable_ParticleOp_1414CE910[];
extern void* g_vtable_ParticleOp_1414CEAA0[];
extern void* g_vtable_ParticleOp_1414CEC30[];
extern void* g_vtable_ParticleOp_1414CEDC0[];
extern void* g_vtable_ParticleOp_1414CEF50[];
extern void* g_vtable_ParticleOp_1414CF0E0[];
extern void* g_vtable_ParticleOp_1414CF270[];
extern void* g_vtable_ParticleOp_1414CF400[];
extern void* g_vtable_ParticleOp_1414CF590[];
extern void* g_vtable_ParticleOp_1414CF720[];
extern void* g_vtable_ParticleOp_1414CFA60[];
extern void* g_vtable_ParticleOp_1414CFC80[];
extern void* g_vtable_ParticleOp_1414CFE10[];
extern void* g_vtable_ParticleOp_1414D0030[];
extern void* g_vtable_ParticleOp_1414D01C0[];
extern void* g_vtable_ParticleOp_1414D0350[];
extern void* g_vtable_ParticleOp_1414D04E0[];
extern void* g_vtable_ParticleOp_1414D0670[];
extern void* g_vtable_ParticleOp_1414D0848[];
extern void* g_vtable_ParticleOp_1414D0A20[];
extern void* g_vtable_ParticleOp_1414D0BB0[];
extern void* g_vtable_ParticleOp_1414D0D88[];
extern void* g_vtable_ParticleOp_1414D0F18[];
extern void* g_vtable_ParticleOp_1414D10A8[];
extern void* g_vtable_ParticleOp_1414D1358[];
extern void* g_vtable_ParticleOp_1414D14E8[];
extern void* g_vtable_ParticleOp_1414D17E0[];
extern void* g_vtable_ParticleOp_1414D1A00[];
extern void* g_vtable_ParticleOp_1414D1CF8[];
extern void* g_vtable_ParticleOp_1414D1E88[];
extern void* g_vtable_ParticleOp_1414D2138[];
extern void* g_vtable_ParticleOp_1414D22C8[];
extern void* g_vtable_ParticleOp_1414D2458[];
extern void* g_vtable_ParticleOp_1414D2708[];
extern void* g_vtable_ParticleOp_1414D28E0[];
extern void* g_vtable_ParticleOp_1414D2AB8[];
extern void* g_vtable_ParticleOp_1414D2C90[];
extern void* g_vtable_ParticleOp_1414D2E20[];
extern void* g_vtable_ParticleOp_1414D2FB0[];
extern void* g_vtable_ParticleOp_1414D3188[];
extern void* g_vtable_ParticleOp_1414D3318[];
extern void* g_vtable_ParticleOp_1414D34F0[];
extern void* g_vtable_ParticleOp_1414D36C8[];
extern void* g_vtable_ParticleOp_1414D3858[];
extern void* g_vtable_ParticleOp_1414D39E8[];
extern void* g_vtable_ParticleOp_1414D3B78[];
extern void* g_vtable_ParticleOp_1414D3E08[];
extern void* g_vtable_ParticleOp_1414D4000[];
extern void* g_vtable_ParticleOp_1414D41B0[];
extern void* g_vtable_ParticleOp_1414D4510[];
extern void* g_vtable_ParticleOp_1414D4828[];
extern void* g_vtable_ParticleOp_1414D4A20[];
extern void* g_vtable_ParticleOp_1414D4BD0[];
extern void* g_vtable_ParticleOp_1414D4D80[];
CParticleOperatorBase* CParticleOperator_Construct1DF_140AFCA80(void* pMem);
}

static __forceinline CParticleOperatorBase* AllocParticleOperatorRaw(
    size_t nAllocSize)
{
    return static_cast<CParticleOperatorBase*>(MemAlloc_Get()->AllocImpl(nAllocSize));
}

static __forceinline CParticleOperatorBase* CreateParticleOperatorSimple(
    void* pDef,
    const SParticleOpCommonData* pData,
    size_t nAllocSize,
    void* pVTable)
{
    void* pRaw = AllocParticleOperatorRaw(nAllocSize);
    CParticleOperatorBase* pInst = (CParticleOperatorBase*)pRaw;
    if (pRaw)
    {
        pInst = (CParticleOperatorBase*)(((uintptr_t)pRaw + 0x17) & ~0xFull);
        ((void**)pInst)[-1] = pRaw;
        pInst->m_pVTable = pVTable;
    }
    pInst->m_pDef = pDef;
    pInst->m_CommonData = *pData;
    return pInst;
}

// @decomp va=0x140ac2b90 symbol=CParticleOpDef_C_INIT_RemapInitialCPDirectionToRotation_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RemapInitialCPDirectionToRotation>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RemapInitialCPDirectionToRotation_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C2D30);
}

// @decomp va=0x140ac2d00 symbol=CParticleOpDef_C_INIT_RemapInitialDirectionToCPToVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RemapInitialDirectionToCPToVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RemapInitialDirectionToCPToVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C01A0);
}

// @decomp va=0x140ac2e90 symbol=CParticleOpDef_C_INIT_InitFromParentKilled_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_InitFromParentKilled>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_InitFromParentKilled_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x117, g_vtable_ParticleOp_1414C3C18);
}

// @decomp va=0x140ac2f20 symbol=CParticleOpDef_C_INIT_RemapSpeedToScalar_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RemapSpeedToScalar>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RemapSpeedToScalar_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xb7, g_vtable_ParticleOp_1414C0CD0);
}

// @decomp va=0x140ac30b0 symbol=CParticleOpDef_C_INIT_NormalOffset_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_NormalOffset>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_NormalOffset_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C4338);
}

// @decomp va=0x140ac3210 symbol=CParticleOpDef_C_INIT_NormalAlignToCP_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_NormalAlignToCP>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_NormalAlignToCP_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414BFC60);
}

// @decomp va=0x140ac33a0 symbol=CParticleOpDef_C_INIT_ModelCull_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_ModelCull>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_ModelCull_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x117, g_vtable_ParticleOp_1414C15C0);
}

// @decomp va=0x140ac3510 symbol=CParticleOpDef_C_INIT_CreateFromPlaneCache_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_CreateFromPlaneCache>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_CreateFromPlaneCache_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C50B0);
}

// @decomp va=0x140ac3640 symbol=CParticleOpDef_C_INIT_LifespanFromVelocity_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_LifespanFromVelocity>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_LifespanFromVelocity_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x13f, g_vtable_ParticleOp_1414C4CB8);
}

// @decomp va=0x140ac3750 symbol=CParticleOpDef_C_INIT_DistanceToCPInit_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_DistanceToCPInit>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_DistanceToCPInit_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x13f, g_vtable_ParticleOp_1414C3228);
}

// @decomp va=0x140ac37d0 symbol=CParticleOpDef_C_INIT_InheritFromParentParticles_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_InheritFromParentParticles>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_InheritFromParentParticles_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414C6148);
}

// @decomp va=0x140ac3910 symbol=CParticleOpDef_C_INIT_CreateFromParentParticles_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_CreateFromParentParticles>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_CreateFromParentParticles_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414C1D20);
}

// @decomp va=0x140ac3a30 symbol=CParticleOpDef_C_INIT_ChaoticAttractor_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_ChaoticAttractor>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_ChaoticAttractor_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xb7, g_vtable_ParticleOp_1414C48C0);
}

// @decomp va=0x140ac3ad0 symbol=CParticleOpDef_C_INIT_SetCPPosition_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_SetCPPosition>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_SetCPPosition_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414C2B10);
}

// @decomp va=0x140ac3b40 symbol=CParticleOpDef_C_INIT_RemapWorldCPtoScreen_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RemapWorldCPtoScreen>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RemapWorldCPtoScreen_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414C5910);
}

// @decomp va=0x140ac3c80 symbol=CParticleOpDef_C_INIT_RemapCPtoVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RemapCPtoVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RemapCPtoVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xd7, g_vtable_ParticleOp_1414C5288);
}

// @decomp va=0x140ac3d20 symbol=CParticleOpDef_C_INIT_RemapCPtoScalar_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RemapCPtoScalar>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RemapCPtoScalar_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xb7, g_vtable_ParticleOp_1414C5C30);
}

// @decomp va=0x140ac3e50 symbol=CParticleOpDef_C_INIT_RandomSecondSequence_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RandomSecondSequence>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RandomSecondSequence_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414C2EC0);
}

// @decomp va=0x140ac3f80 symbol=CParticleOpDef_C_INIT_RandomYawFlip_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RandomYawFlip>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RandomYawFlip_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414C0800);
}

// @decomp va=0x140ac40b0 symbol=CParticleOpDef_C_INIT_InitialRepulsionVelocity_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_InitialRepulsionVelocity>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_InitialRepulsionVelocity_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x147, g_vtable_ParticleOp_1414C0EA8);
}

// @decomp va=0x140ac41d0 symbol=CParticleOpDef_C_INIT_CreateSequentialPath_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_CreateSequentialPath>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_CreateSequentialPath_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xb7, g_vtable_ParticleOp_1414C28F0);
}

// @decomp va=0x140ac42c0 symbol=CParticleOpDef_C_INIT_OffsetVectorToVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_OffsetVectorToVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_OffsetVectorToVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xc7, g_vtable_ParticleOp_1414C12A0);
}

// @decomp va=0x140ac43d0 symbol=CParticleOpDef_C_INIT_RemapScalarToVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RemapScalarToVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RemapScalarToVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xcf, g_vtable_ParticleOp_1414C10C8);
}

// @decomp va=0x140ac4590 symbol=CParticleOpDef_C_INIT_CreateInHierarchy_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_CreateInHierarchy>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_CreateInHierarchy_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xcf, g_vtable_ParticleOp_1414C1B90);
}

// @decomp va=0x140ac46b0 symbol=CParticleOpDef_C_INIT_SequenceLifeTime_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_SequenceLifeTime>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_SequenceLifeTime_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414C0AF8);
}

// @decomp va=0x140ac4830 symbol=CParticleOpDef_C_INIT_AgeNoise_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_AgeNoise>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_AgeNoise_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xb7, g_vtable_ParticleOp_1414C1EB0);
}

// @decomp va=0x140ac4970 symbol=CParticleOpDef_C_INIT_VelocityFromCP_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_VelocityFromCP>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_VelocityFromCP_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xa7, g_vtable_ParticleOp_1414C38B0);
}

// @decomp va=0x140ac4a90 symbol=CParticleOpDef_C_INIT_InheritVelocity_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_InheritVelocity>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_InheritVelocity_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414C0010);
}

// @decomp va=0x140ac4b00 symbol=CParticleOpDef_C_INIT_RemapParticleCountToScalar_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RemapParticleCountToScalar>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RemapParticleCountToScalar_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C4730);
}

// @decomp va=0x140ac4b70 symbol=CParticleOpDef_C_INIT_RemapScalar_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RemapScalar>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RemapScalar_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xb7, g_vtable_ParticleOp_1414C33B8);
}

// @decomp va=0x140ac4c90 symbol=CParticleOpDef_C_INIT_MoveBetweenPoints_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_MoveBetweenPoints>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_MoveBetweenPoints_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C3FD0);
}

// @decomp va=0x140ac4db0 symbol=CParticleOpDef_C_INIT_CreateAlongPath_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_CreateAlongPath>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_CreateAlongPath_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C0628);
}

// @decomp va=0x140ac4ea0 symbol=CParticleOpDef_C_INIT_CreationNoise_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_CreationNoise>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_CreationNoise_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xbf, g_vtable_ParticleOp_1414C4F20);
}

// @decomp va=0x140ac5030 symbol=CParticleOpDef_C_INIT_PositionWarp_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_PositionWarp>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_PositionWarp_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xb7, g_vtable_ParticleOp_1414C5EE0);
}

// @decomp va=0x140ac5190 symbol=CParticleOpDef_C_INIT_SequenceFromCP_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_SequenceFromCP>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_SequenceFromCP_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xa7, g_vtable_ParticleOp_1414C5418);
}

// @decomp va=0x140ac52b0 symbol=CParticleOpDef_C_INIT_RandomSequence_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RandomSequence>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RandomSequence_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414BFE38);
}

// @decomp va=0x140ac53d0 symbol=CParticleOpDef_C_INIT_RandomTrailLength_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RandomTrailLength>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RandomTrailLength_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414C23F0);
}

// @decomp va=0x140ac5580 symbol=CParticleOpDef_C_INIT_ColorLitPerParticle_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_ColorLitPerParticle>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_ColorLitPerParticle_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    void* pRaw = AllocParticleOperatorRaw(0xbf);
    CParticleOperatorInit90* pInst = (CParticleOperatorInit90*)pRaw;
    if (pRaw)
    {
        pInst = (CParticleOperatorInit90*)(((uintptr_t)pRaw + 0x17) & ~0xFull);
        ((void**)pInst)[-1] = pRaw;
        pInst->m_pVTable = g_vtable_ParticleOp_1414C2760;
        pInst->m_nField90 = 0;
    }
    pInst->m_pDef = pDef;
    pInst->m_CommonData = *pData;
    return pInst;
}

// @decomp va=0x140ac5690 symbol=CParticleOpDef_C_INIT_RandomColor_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RandomColor>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RandomColor_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    void* pRaw = AllocParticleOperatorRaw(0xcf);
    CParticleOperatorInit90* pInst = (CParticleOperatorInit90*)pRaw;
    if (pRaw)
    {
        pInst = (CParticleOperatorInit90*)(((uintptr_t)pRaw + 0x17) & ~0xFull);
        ((void**)pInst)[-1] = pRaw;
        pInst->m_pVTable = g_vtable_ParticleOp_1414C5738;
        pInst->m_nField90 = 0;
    }
    pInst->m_pDef = pDef;
    pInst->m_CommonData = *pData;
    return pInst;
}

// @decomp va=0x140ac57e0 symbol=CParticleOpDef_C_INIT_RandomYaw_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RandomYaw>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RandomYaw_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C66D0);
}

// @decomp va=0x140ac5900 symbol=CParticleOpDef_C_INIT_RandomRotationSpeed_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RandomRotationSpeed>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RandomRotationSpeed_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C3DA8);
}

// @decomp va=0x140ac5a20 symbol=CParticleOpDef_C_INIT_RandomRotation_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RandomRotation>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RandomRotation_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C25C8);
}

// @decomp va=0x140ac5b40 symbol=CParticleOpDef_C_INIT_RandomAlpha_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RandomAlpha>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RandomAlpha_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xa7, g_vtable_ParticleOp_1414C41A8);
}

// @decomp va=0x140ac5c80 symbol=CParticleOpDef_C_INIT_RandomRadius_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RandomRadius>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RandomRadius_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xa7, g_vtable_ParticleOp_1414C3548);
}

// @decomp va=0x140ac5da0 symbol=CParticleOpDef_C_INIT_RandomVectorComponent_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RandomVectorComponent>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RandomVectorComponent_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414C36D8);
}

// @decomp va=0x140ac5ec0 symbol=CParticleOpDef_C_INIT_RandomVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RandomVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RandomVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C1430);
}

// @decomp va=0x140ac5fe0 symbol=CParticleOpDef_C_INIT_RandomScalar_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RandomScalar>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RandomScalar_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414C0498);
}

// @decomp va=0x140ac6100 symbol=CParticleOpDef_C_INIT_RandomLifeTime_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RandomLifeTime>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RandomLifeTime_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414BFA88);
}

// @decomp va=0x140ac62f0 symbol=CParticleOpDef_C_INIT_InitialVelocityNoise_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_InitialVelocityNoise>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_InitialVelocityNoise_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xe7, g_vtable_ParticleOp_1414C5AA0);
}

// @decomp va=0x140ac6470 symbol=CParticleOpDef_C_INIT_VelocityRandom_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_VelocityRandom>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_VelocityRandom_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xb7, g_vtable_ParticleOp_1414C64F8);
}

// @decomp va=0x140ac6610 symbol=CParticleOpDef_C_INIT_PositionPlaceOnGround_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_PositionPlaceOnGround>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_PositionPlaceOnGround_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x127, g_vtable_ParticleOp_1414C3A88);
}

// @decomp va=0x140ac6790 symbol=CParticleOpDef_C_INIT_PositionOffset_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_PositionOffset>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_PositionOffset_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C55A8);
}

// @decomp va=0x140ac68b0 symbol=CParticleOpDef_C_INIT_CreateWithinBox_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_CreateWithinBox>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_CreateWithinBox_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C3050);
}

// @decomp va=0x140ac69d0 symbol=CParticleOpDef_C_INIT_CreateWithinControlPointBox_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_CreateWithinControlPointBox>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_CreateWithinControlPointBox_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C1928);
}

// @decomp va=0x140ac6be0 symbol=CParticleOpDef_C_INIT_CreateWithinSphere_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_CreateWithinSphere>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_CreateWithinSphere_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xe7, g_vtable_ParticleOp_1414C2088);
}

// @decomp va=0x140ac6d10 symbol=CParticleOpDef_C_INIT_SetHitboxToModel_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_SetHitboxToModel>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_SetHitboxToModel_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x12f, g_vtable_ParticleOp_1414C1798);
}

// @decomp va=0x140ac6e30 symbol=CParticleOpDef_C_INIT_SetHitboxToClosest_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_SetHitboxToClosest>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_SetHitboxToClosest_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x127, g_vtable_ParticleOp_1414C6320);
}

// @decomp va=0x140ac6f60 symbol=CParticleOpDef_C_INIT_CreateOnModel_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_CreateOnModel>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_CreateOnModel_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x12f, g_vtable_ParticleOp_1414C4B28);
}

// @decomp va=0x140ac7080 symbol=CParticleOpDef_C_INIT_CreateInEpitrochoid_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_CreateInEpitrochoid>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_CreateInEpitrochoid_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xb7, g_vtable_ParticleOp_1414C44C8);
}

// @decomp va=0x140ac71e0 symbol=CParticleOpDef_C_INIT_RingWave_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_INIT_RingWave>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_INIT_RingWave_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xcf, g_vtable_ParticleOp_1414C2218);
}

// @decomp va=0x140acac10 symbol=CParticleOpDef_C_OP_DistanceEmitter_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_DistanceEmitter>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_DistanceEmitter_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414C6BF8);
}

// @decomp va=0x140acad40 symbol=CParticleOpDef_C_OP_MaintainEmitter_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_MaintainEmitter>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_MaintainEmitter_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414C6F60);
}

// @decomp va=0x140acae80 symbol=CParticleOpDef_C_OP_NoiseEmitter_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_NoiseEmitter>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_NoiseEmitter_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C6A68);
}

// @decomp va=0x140acafc0 symbol=CParticleOpDef_C_OP_ContinuousEmitter_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_ContinuousEmitter>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_ContinuousEmitter_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xa7, g_vtable_ParticleOp_1414C7138);
}

// @decomp va=0x140acb110 symbol=CParticleOpDef_C_OP_InstantaneousDistanceEmitter_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_InstantaneousDistanceEmitter>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_InstantaneousDistanceEmitter_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xbf, g_vtable_ParticleOp_1414C72C8);
}

// @decomp va=0x140acb230 symbol=CParticleOpDef_C_OP_InstantaneousEmitter_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_InstantaneousEmitter>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_InstantaneousEmitter_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xbf, g_vtable_ParticleOp_1414C6D88);
}

// @decomp va=0x140acd440 symbol=CParticleOpDef_C_OP_TurbulenceForce_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_TurbulenceForce>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_TurbulenceForce_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xc7, g_vtable_ParticleOp_1414C7E08);
}

// @decomp va=0x140acd5c0 symbol=CParticleOpDef_C_OP_TimeVaryingForce_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_TimeVaryingForce>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_TimeVaryingForce_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C7518);
}

// @decomp va=0x140acd760 symbol=CParticleOpDef_C_OP_ForceBasedOnDistanceToPlane_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_ForceBasedOnDistanceToPlane>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_ForceBasedOnDistanceToPlane_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xbf, g_vtable_ParticleOp_1414C7FE0);
}

// @decomp va=0x140acd8a0 symbol=CParticleOpDef_C_OP_AttractToControlPoint_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_AttractToControlPoint>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_AttractToControlPoint_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414C7880);
}

// @decomp va=0x140acd9f0 symbol=CParticleOpDef_C_OP_TwistAroundAxis_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_TwistAroundAxis>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_TwistAroundAxis_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414C76F0);
}

// @decomp va=0x140acdb10 symbol=CParticleOpDef_C_OP_ParentVortices_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_ParentVortices>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_ParentVortices_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414C7A10);
}

// @decomp va=0x140acdc30 symbol=CParticleOpDef_C_OP_RandomForce_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RandomForce>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RandomForce_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414C7BA0);
}

// @decomp va=0x140ae5460 symbol=CParticleOpDef_C_OP_ProjectileArc_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_ProjectileArc>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_ProjectileArc_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414CBDB0);
}

// @decomp va=0x140ae5530 symbol=CParticleOpDef_C_OP_PositionBetweenCPs_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_PositionBetweenCPs>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_PositionBetweenCPs_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414CE1F8);
}

// @decomp va=0x140ae55a0 symbol=CParticleOpDef_C_OP_RemapWorldCPToScreen_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RemapWorldCPToScreen>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RemapWorldCPToScreen_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414CAAD0);
}

// @decomp va=0x140ae56c0 symbol=CParticleOpDef_C_OP_RemapControlPointDirectionToVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RemapControlPointDirectionToVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RemapControlPointDirectionToVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414CF270);
}

// @decomp va=0x140ae57f0 symbol=CParticleOpDef_C_OP_NormalizeVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_NormalizeVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_NormalizeVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x8f, g_vtable_ParticleOp_1414D2708);
}

// @decomp va=0x140ae5910 symbol=CParticleOpDef_C_OP_OrientTowardPlayer_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_OrientTowardPlayer>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_OrientTowardPlayer_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x8f, g_vtable_ParticleOp_1414CCD68);
}

// @decomp va=0x140ae5a80 symbol=CParticleOpDef_C_OP_RemapDirectionToCPToVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RemapDirectionToCPToVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RemapDirectionToCPToVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xa7, g_vtable_ParticleOp_1414D0A20);
}

// @decomp va=0x140ae5ba0 symbol=CParticleOpDef_C_OP_SetCPOrientationToDirection_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_SetCPOrientationToDirection>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_SetCPOrientationToDirection_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x8f, g_vtable_ParticleOp_1414D04E0);
}

// @decomp va=0x140ae5cc0 symbol=CParticleOpDef_C_OP_RemapCPVelocityToVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RemapCPVelocityToVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RemapCPVelocityToVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414CDED8);
}

// @decomp va=0x140ae5de0 symbol=CParticleOpDef_C_OP_RemapVelocityToVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RemapVelocityToVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RemapVelocityToVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414D2458);
}

// @decomp va=0x140ae5fd0 symbol=CParticleOpDef_C_OP_RemapCPtoVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RemapCPtoVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RemapCPtoVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xcf, g_vtable_ParticleOp_1414CA270);
}

// @decomp va=0x140ae6100 symbol=CParticleOpDef_C_OP_SetControlPointToImpactPoint_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_SetControlPointToImpactPoint>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_SetControlPointToImpactPoint_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x12f, g_vtable_ParticleOp_1414D34F0);
}

// @decomp va=0x140ae6230 symbol=CParticleOpDef_C_OP_NormalLock_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_NormalLock>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_NormalLock_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x8f, g_vtable_ParticleOp_1414CE910);
}

// @decomp va=0x140ae62a0 symbol=CParticleOpDef_C_OP_RemapCPtoScalar_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RemapCPtoScalar>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RemapCPtoScalar_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414D2FB0);
}

// @decomp va=0x140ae6310 symbol=CParticleOpDef_C_OP_RemapDotProductToScalar_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RemapDotProductToScalar>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RemapDotProductToScalar_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414CBA90);
}

// @decomp va=0x140ae6430 symbol=CParticleOpDef_C_OP_LockToSavedSequentialPath_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_LockToSavedSequentialPath>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_LockToSavedSequentialPath_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xb7, g_vtable_ParticleOp_1414CEF50);
}

// @decomp va=0x140ae6580 symbol=CParticleOpDef_C_OP_MaintainSequentialPath_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_MaintainSequentialPath>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_MaintainSequentialPath_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xc7, g_vtable_ParticleOp_1414CB698);
}

// @decomp va=0x140ae66a0 symbol=CParticleOpDef_C_OP_LagCompensation_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_LagCompensation>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_LagCompensation_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414CC7C0);
}

// @decomp va=0x140ae67c0 symbol=CParticleOpDef_C_OP_MaxVelocity_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_MaxVelocity>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_MaxVelocity_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414C9838);
}

// @decomp va=0x140ae6940 symbol=CParticleOpDef_C_OP_RotateVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RotateVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RotateVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414CE560);
}

// @decomp va=0x140ae6aa0 symbol=CParticleOpDef_C_OP_MovementRotateParticleAroundAxis_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_MovementRotateParticleAroundAxis>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_MovementRotateParticleAroundAxis_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414CE6F0);
}

// @decomp va=0x140ae6bc0 symbol=CParticleOpDef_C_OP_SetControlPointRotation_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_SetControlPointRotation>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_SetControlPointRotation_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414CC5E8);
}

// @decomp va=0x140ae6ce0 symbol=CParticleOpDef_C_OP_Orient2DRelToCP_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_Orient2DRelToCP>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_Orient2DRelToCP_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414CF0E0);
}

// @decomp va=0x140ae6e00 symbol=CParticleOpDef_C_OP_StopAfterCPDuration_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_StopAfterCPDuration>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_StopAfterCPDuration_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414C9618);
}

// @decomp va=0x140ae6f20 symbol=CParticleOpDef_C_OP_RestartAfterDuration_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RestartAfterDuration>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RestartAfterDuration_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414C9000);
}

// @decomp va=0x140ae7040 symbol=CParticleOpDef_C_OP_OrientTo2dDirection_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_OrientTo2dDirection>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_OrientTo2dDirection_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414D22C8);
}

// @decomp va=0x140ae70b0 symbol=CParticleOpDef_C_OP_InheritFromParentParticles_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_InheritFromParentParticles>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_InheritFromParentParticles_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414CBF88);
}

// @decomp va=0x140ae7260 symbol=CParticleOpDef_C_OP_MovementPlaceOnGround_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_MovementPlaceOnGround>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_MovementPlaceOnGround_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x137, g_vtable_ParticleOp_1414CEC30);
}

// @decomp va=0x140ae7380 symbol=CParticleOpDef_C_OP_MovementMaintainOffset_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_MovementMaintainOffset>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_MovementMaintainOffset_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414D39E8);
}

// @decomp va=0x140ae74a0 symbol=CParticleOpDef_C_OP_VelocityMatchingForce_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_VelocityMatchingForce>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_VelocityMatchingForce_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414D01C0);
}

// @decomp va=0x140ae7530 symbol=CParticleOpDef_C_OP_SetControlPointToCenter_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_SetControlPointToCenter>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_SetControlPointToCenter_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414D2138);
}

// @decomp va=0x140ae7610 symbol=CParticleOpDef_C_OP_ModelCull_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_ModelCull>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_ModelCull_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x10f, g_vtable_ParticleOp_1414D0D88);
}

// @decomp va=0x140ae7680 symbol=CParticleOpDef_C_OP_DistanceCull_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_DistanceCull>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_DistanceCull_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414C9440);
}

// @decomp va=0x140ae7720 symbol=CParticleOpDef_C_OP_PlaneCull_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_PlaneCull>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_PlaneCull_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414CAF80);
}

// @decomp va=0x140ae7810 symbol=CParticleOpDef_C_OP_CPOffsetToPercentageBetweenCPs_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_CPOffsetToPercentageBetweenCPs>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_CPOffsetToPercentageBetweenCPs_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xb7, g_vtable_ParticleOp_1414D2E20);
}

// @decomp va=0x140ae79b0 symbol=CParticleOpDef_C_OP_LockToBone_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_LockToBone>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_LockToBone_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x117, g_vtable_ParticleOp_1414D17E0);
}

// @decomp va=0x140ae7ad0 symbol=CParticleOpDef_C_OP_MoveToHitbox_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_MoveToHitbox>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_MoveToHitbox_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x117, g_vtable_ParticleOp_1414CDA50);
}

// @decomp va=0x140ae7b40 symbol=CParticleOpDef_C_OP_SetControlPointToPlayer_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_SetControlPointToPlayer>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_SetControlPointToPlayer_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414CB8B8);
}

// @decomp va=0x140ae7c40 symbol=CParticleOpDef_C_OP_DistanceToCP_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_DistanceToCP>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_DistanceToCP_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x137, g_vtable_ParticleOp_1414CA768);
}

// @decomp va=0x140ae7d40 symbol=CParticleOpDef_C_OP_PercentageBetweenCPsVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_PercentageBetweenCPsVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_PercentageBetweenCPsVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xb7, g_vtable_ParticleOp_1414CE068);
}

// @decomp va=0x140ae7db0 symbol=CParticleOpDef_C_OP_PercentageBetweenCPs_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_PercentageBetweenCPs>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_PercentageBetweenCPs_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xa7, g_vtable_ParticleOp_1414D2AB8);
}

// @decomp va=0x140ae7ec0 symbol=CParticleOpDef_C_OP_DistanceBetweenCPsToCP_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_DistanceBetweenCPsToCP>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_DistanceBetweenCPsToCP_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x137, g_vtable_ParticleOp_1414CB330);
}

// @decomp va=0x140ae7f30 symbol=CParticleOpDef_C_OP_DistanceBetweenCPs_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_DistanceBetweenCPs>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_DistanceBetweenCPs_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x137, g_vtable_ParticleOp_1414CA448);
}

// @decomp va=0x140ae8050 symbol=CParticleOpDef_C_OP_DampenToCP_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_DampenToCP>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_DampenToCP_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414D1358);
}

// @decomp va=0x140ae81a0 symbol=CParticleOpDef_C_OP_SetControlPointPositions_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_SetControlPointPositions>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_SetControlPointPositions_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xdf, g_vtable_ParticleOp_1414CFE10);
}

// @decomp va=0x140ae8210 symbol=CParticleOpDef_C_OP_SetPerChildControlPoint_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_SetPerChildControlPoint>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_SetPerChildControlPoint_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414D0848);
}

// @decomp va=0x140ae8280 symbol=CParticleOpDef_C_OP_SetControlPointsToParticle_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_SetControlPointsToParticle>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_SetControlPointsToParticle_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414D10A8);
}

// @decomp va=0x140ae82f0 symbol=CParticleOpDef_C_OP_SetChildControlPoints_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_SetChildControlPoints>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_SetChildControlPoints_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414C92B0);
}

// @decomp va=0x140ae8700 symbol=CParticleOpDef_C_OP_ControlpointLight_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_ControlpointLight>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_ControlpointLight_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    void* pRaw = AllocParticleOperatorRaw(0x327);
    CParticleOperatorInitMulti* pInst;
    if (pRaw)
    {
        pInst = (CParticleOperatorInitMulti*)(((uintptr_t)pRaw + 0x17) & ~0xFull);
        ((void**)pInst)[-1] = pRaw;
        pInst->m_pVTable = g_vtable_ParticleOp_1414CFA60;
        *(u32*)((u8*)pInst + 0x81) = 0;
        *(u32*)((u8*)pInst + 0xb5) = 0;
        *(u32*)((u8*)pInst + 0xe9) = 0;
        *(u32*)((u8*)pInst + 0x11d) = 0;
        *(u32*)((u8*)pInst + 0x1a8) = 0;
        *(u32*)((u8*)pInst + 0x218) = 0;
        *(u32*)((u8*)pInst + 0x288) = 0;
        *(u32*)((u8*)pInst + 0x2f8) = 0;
    }
    else
    {
        pInst = nullptr;
    }
    pInst->m_pDef = pDef;
    pInst->m_CommonData = *pData;
    return pInst;
}

// @decomp va=0x140ae8860 symbol=CParticleOpDef_C_OP_PositionLock_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_PositionLock>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_PositionLock_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414D0030);
}

// @decomp va=0x140ae89c0 symbol=CParticleOpDef_C_OP_ColorInterpolate_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_ColorInterpolate>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_ColorInterpolate_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    void* pRaw = AllocParticleOperatorRaw(0xa7);
    CParticleOperatorInit70* pInst = (CParticleOperatorInit70*)pRaw;
    if (pRaw)
    {
        pInst = (CParticleOperatorInit70*)(((uintptr_t)pRaw + 0x17) & ~0xFull);
        ((void**)pInst)[-1] = pRaw;
        pInst->m_pVTable = g_vtable_ParticleOp_1414CD2F0;
        pInst->m_nField70 = 0;
    }
    pInst->m_pDef = pDef;
    pInst->m_CommonData = *pData;
    return pInst;
}

// @decomp va=0x140ae8af0 symbol=CParticleOpDef_C_OP_InterpolateRadius_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_InterpolateRadius>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_InterpolateRadius_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xc7, g_vtable_ParticleOp_1414D2C90);
}

// @decomp va=0x140ae8b60 symbol=CParticleOpDef_C_OP_SpinUpdate_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_SpinUpdate>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_SpinUpdate_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x8f, g_vtable_ParticleOp_1414D0F18);
}

// @decomp va=0x140ae8c80 symbol=CParticleOpDef_C_OP_SpinYaw_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_SpinYaw>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_SpinYaw_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414CDBE0);
}

// @decomp va=0x140ae8da0 symbol=CParticleOpDef_C_OP_Spin_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_Spin>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_Spin_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414CBC20);
}

// @decomp va=0x140ae8f10 symbol=CParticleOpDef_C_OP_AxisSpin_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_AxisSpin>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_AxisSpin_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414CF590);
}

// @decomp va=0x140ae8f80 symbol=CParticleOpDef_C_OP_Cull_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_Cull>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_Cull_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414D1E88);
}

// @decomp va=0x140ae8ff0 symbol=CParticleOpDef_C_OP_DecayMaintainCount_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_DecayMaintainCount>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_DecayMaintainCount_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414CB1A0);
}

// @decomp va=0x140ae9070 symbol=CParticleOpDef_C_OP_RadiusDecay_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RadiusDecay>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RadiusDecay_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x8f, g_vtable_ParticleOp_1414C9BE8);
}

// @decomp va=0x140ae90e0 symbol=CParticleOpDef_C_OP_AlphaDecay_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_AlphaDecay>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_AlphaDecay_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x8f, g_vtable_ParticleOp_1414CA098);
}

// @decomp va=0x140ae9150 symbol=CParticleOpDef_C_OP_VelocityDecay_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_VelocityDecay>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_VelocityDecay_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x8f, g_vtable_ParticleOp_1414C9D78);
}

// @decomp va=0x140ae91c0 symbol=CParticleOpDef_C_OP_Decay_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_Decay>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_Decay_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x8f, g_vtable_ParticleOp_1414CD878);
}

// @decomp va=0x140ae9290 symbol=CParticleOpDef_C_OP_VectorNoise_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_VectorNoise>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_VectorNoise_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xb7, g_vtable_ParticleOp_1414D28E0);
}

// @decomp va=0x140ae9320 symbol=CParticleOpDef_C_OP_Noise_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_Noise>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_Noise_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xa7, g_vtable_ParticleOp_1414CCEF8);
}

// @decomp va=0x140ae9390 symbol=CParticleOpDef_C_OP_RampScalarSplineSimple_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RampScalarSplineSimple>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RampScalarSplineSimple_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xc7, g_vtable_ParticleOp_1414C9A58);
}

// @decomp va=0x140ae9400 symbol=CParticleOpDef_C_OP_RampScalarLinearSimple_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RampScalarLinearSimple>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RampScalarLinearSimple_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xb7, g_vtable_ParticleOp_1414CEDC0);
}

// @decomp va=0x140ae9470 symbol=CParticleOpDef_C_OP_RampScalarSpline_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RampScalarSpline>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RampScalarSpline_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xd7, g_vtable_ParticleOp_1414CF720);
}

// @decomp va=0x140ae94e0 symbol=CParticleOpDef_C_OP_RampScalarLinear_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RampScalarLinear>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RampScalarLinear_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xd7, g_vtable_ParticleOp_1414CA5D8);
}

// @decomp va=0x140ae9550 symbol=CParticleOpDef_C_OP_RemapAverageScalarValuetoCP_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RemapAverageScalarValuetoCP>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RemapAverageScalarValuetoCP_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414CB508);
}

// @decomp va=0x140ae95c0 symbol=CParticleOpDef_C_OP_RemapBoundingVolumetoCP_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RemapBoundingVolumetoCP>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RemapBoundingVolumetoCP_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414C8E28);
}

// @decomp va=0x140ae9630 symbol=CParticleOpDef_C_OP_RemapModelVolumetoCP_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RemapModelVolumetoCP>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RemapModelVolumetoCP_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414CD510);
}

// @decomp va=0x140ae96d0 symbol=CParticleOpDef_C_OP_RemapSpeedtoCP_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RemapSpeedtoCP>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RemapSpeedtoCP_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xa7, g_vtable_ParticleOp_1414D14E8);
}

// @decomp va=0x140ae9740 symbol=CParticleOpDef_C_OP_RemapSpeed_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RemapSpeed>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RemapSpeed_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414CC160);
}

// @decomp va=0x140ae97b0 symbol=CParticleOpDef_C_OP_LerpVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_LerpVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_LerpVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414D36C8);
}

// @decomp va=0x140ae9820 symbol=CParticleOpDef_C_OP_LerpEndCapVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_LerpEndCapVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_LerpEndCapVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414CA940);
}

// @decomp va=0x140ae9890 symbol=CParticleOpDef_C_OP_LerpEndCapScalar_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_LerpEndCapScalar>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_LerpEndCapScalar_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414CF400);
}

// @decomp va=0x140ae9900 symbol=CParticleOpDef_C_OP_LerpScalar_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_LerpScalar>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_LerpScalar_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414CAC60);
}

// @decomp va=0x140ae9970 symbol=CParticleOpDef_C_OP_SoundMeterScalar_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_SoundMeterScalar>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_SoundMeterScalar_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xa7, g_vtable_ParticleOp_1414D0BB0);
}

// @decomp va=0x140ae99e0 symbol=CParticleOpDef_C_OP_RemapScalar_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RemapScalar>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RemapScalar_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xa7, g_vtable_ParticleOp_1414CADF0);
}

// @decomp va=0x140ae9a50 symbol=CParticleOpDef_C_OP_DifferencePreviousParticle_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_DifferencePreviousParticle>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_DifferencePreviousParticle_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xa7, g_vtable_ParticleOp_1414CC998);
}

// @decomp va=0x140ae9b10 symbol=CParticleOpDef_C_OP_OscillateVectorSimple_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_OscillateVectorSimple>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_OscillateVectorSimple_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xaf, g_vtable_ParticleOp_1414C9F08);
}

// @decomp va=0x140ae9c50 symbol=CParticleOpDef_C_OP_OscillateVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_OscillateVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_OscillateVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xdf, g_vtable_ParticleOp_1414CEAA0);
}

// @decomp va=0x140ae9cc0 symbol=CParticleOpDef_C_OP_OscillateScalarSimple_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_OscillateScalarSimple>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_OscillateScalarSimple_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xc7, g_vtable_ParticleOp_1414D0670);
}

// @decomp va=0x140ae9d60 symbol=CParticleOpDef_C_OP_OscillateScalar_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_OscillateScalar>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_OscillateScalar_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xbf, g_vtable_ParticleOp_1414CFC80);
}

// @decomp va=0x140ae9de0 symbol=CParticleOpDef_C_OP_GraphScalar_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_GraphScalar>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_GraphScalar_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x23f, g_vtable_ParticleOp_1414D1A00);
}

// @decomp va=0x140ae9e60 symbol=CParticleOpDef_C_OP_GraphVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_GraphVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_GraphVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x3ff, g_vtable_ParticleOp_1414D3858);
}

// @decomp va=0x140ae9f10 symbol=CParticleOpDef_C_OP_ClampVector_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_ClampVector>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_ClampVector_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xa7, g_vtable_ParticleOp_1414CD160);
}

// @decomp va=0x140ae9f80 symbol=CParticleOpDef_C_OP_ClampScalar_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_ClampScalar>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_ClampScalar_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414D3B78);
}

// @decomp va=0x140aea0a0 symbol=CParticleOpDef_C_OP_FadeOutSimple_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_FadeOutSimple>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_FadeOutSimple_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x8f, g_vtable_ParticleOp_1414D0350);
}

// @decomp va=0x140aea1c0 symbol=CParticleOpDef_C_OP_FadeInSimple_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_FadeInSimple>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_FadeInSimple_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x8f, g_vtable_ParticleOp_1414D3318);
}

// @decomp va=0x140aea2e0 symbol=CParticleOpDef_C_OP_FadeOut_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_FadeOut>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_FadeOut_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xc7, g_vtable_ParticleOp_1414CD6E8);
}

// @decomp va=0x140aea400 symbol=CParticleOpDef_C_OP_FadeIn_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_FadeIn>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_FadeIn_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x97, g_vtable_ParticleOp_1414D3188);
}

// @decomp va=0x140aea470 symbol=CParticleOpDef_C_OP_FadeAndKillForTracers_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_FadeAndKillForTracers>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_FadeAndKillForTracers_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xa7, g_vtable_ParticleOp_1414CE3D0);
}

// @decomp va=0x140aea4e0 symbol=CParticleOpDef_C_OP_FadeAndKill_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_FadeAndKill>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_FadeAndKill_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xa7, g_vtable_ParticleOp_1414D1CF8);
}

// @decomp va=0x140aea600 symbol=CParticleOpDef_C_OP_BasicMovement_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_BasicMovement>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_BasicMovement_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x9f, g_vtable_ParticleOp_1414CC380);
}

// @decomp va=0x140afbe00 symbol=CParticleOpDef_C_OP_RenderScripts_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RenderScripts>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RenderScripts_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xcf, g_vtable_ParticleOp_1414D4D80);
}

// @decomp va=0x140afc030 symbol=CParticleOpDef_CreateInstance_140afc030 status=cleaned name=CParticleOperatorDefinition::CreateInstance_140afc030 subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_CreateInstance_140afc030(void* pDef, const SParticleOpCommonData* pData)
{
    void* pRaw = AllocParticleOperatorRaw(0x1df);
    CParticleOperatorBase* pInst = (CParticleOperatorBase*)pRaw;
    if (pRaw)
    {
        void* pAligned = (void*)(((uintptr_t)pRaw + 0x17) & ~0xFull);
        ((void**)pAligned)[-1] = pRaw;
        pInst = CParticleOperator_Construct1DF_140AFCA80(pAligned);
    }
    pInst->m_pDef = pDef;
    pInst->m_CommonData = *pData;
    return pInst;
}

// @decomp va=0x140afc170 symbol=CParticleOpDef_C_OP_RenderLightSource_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RenderLightSource>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RenderLightSource_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xdf, g_vtable_ParticleOp_1414D4510);
}

// @decomp va=0x140afc320 symbol=CParticleOpDef_C_OP_RenderModels_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RenderModels>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RenderModels_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x42f, g_vtable_ParticleOp_1414D4000);
}

// @decomp va=0x140afc450 symbol=CParticleOpDef_C_OP_RenderScreenVelocityRotate_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RenderScreenVelocityRotate>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RenderScreenVelocityRotate_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xcf, g_vtable_ParticleOp_1414D4BD0);
}

// @decomp va=0x140afc5b0 symbol=CParticleOpDef_C_OP_RenderRope_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RenderRope>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RenderRope_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x10f, g_vtable_ParticleOp_1414D4A20);
}

// @decomp va=0x140afc790 symbol=CParticleOpDef_C_OP_RenderSpritesTrail_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RenderSpritesTrail>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RenderSpritesTrail_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xff, g_vtable_ParticleOp_1414D4828);
}

// @decomp va=0x140afc8f0 symbol=CParticleOpDef_C_OP_RenderSprites_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RenderSprites>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RenderSprites_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0x117, g_vtable_ParticleOp_1414D41B0);
}

// @decomp va=0x140afca10 symbol=CParticleOpDef_C_OP_RenderPoints_CreateInstance status=cleaned name=CParticleOperatorDefinition<C_OP_RenderPoints>::CreateInstance subsys=particles
extern "C" CParticleOperatorBase* CParticleOpDef_C_OP_RenderPoints_CreateInstance(void* pDef, const SParticleOpCommonData* pData)
{
    return CreateParticleOperatorSimple(pDef, pData, 0xcf, g_vtable_ParticleOp_1414D3E08);
}
