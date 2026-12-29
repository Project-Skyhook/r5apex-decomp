// Source Engine particles: CParticleOperatorDefinition::vfunc_4 (C_INIT_ColorLitPerParticle_QueryAttributeMask), CParticleOperatorDefinition::vfunc_4 (C_OP_ControlpointLight_QueryAttributeMask), and CParticleOperatorDefinition::vfunc_4 (C_OP_ColorInterpolate_QueryAttributeMask) implementations.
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

}

using namespace ParticleDefinition;

extern "C" const Methods C_INIT_ColorLitPerParticle_Methods_1414C2760;

// @decomp va=0x140ac5440 symbol=C_INIT_ColorLitPerParticle_QueryAttributeMask_140AC5440 status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_INIT_ColorLitPerParticle_QueryAttributeMask_140AC5440()
{
    struct Instance : Operator { u8 data[0xB0 - sizeof(Operator)]; };
    Instance op;
    op.methods = &C_INIT_ColorLitPerParticle_Methods_1414C2760;
    *reinterpret_cast<u32*>(op.data + 0x90 - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0x94 - sizeof(Operator)) = 0;
    return ConvertAttributes(C_INIT_ColorLitPerParticle_Methods_1414C2760.AttributeMask(&op));
}

extern "C" const Methods C_OP_ControlpointLight_Methods_1414CFA60;

// @decomp va=0x140ae8360 symbol=C_OP_ControlpointLight_QueryAttributeMask_140AE8360 status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_ControlpointLight_QueryAttributeMask_140AE8360()
{
    struct Instance : Operator { u8 data[0x310 - sizeof(Operator)]; };
    Instance op;
    op.methods = &C_OP_ControlpointLight_Methods_1414CFA60;
    *reinterpret_cast<u32*>(op.data + 0x81 - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0xB5 - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0xE9 - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0x11D - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0x1A8 - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0x218 - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0x288 - sizeof(Operator)) = 0;
    *reinterpret_cast<u32*>(op.data + 0x2F8 - sizeof(Operator)) = 0;
    return ConvertAttributes(C_OP_ControlpointLight_Methods_1414CFA60.AttributeMask(&op));
}

extern "C" const Methods C_OP_ColorInterpolate_Methods_1414CD2F0;

// @decomp va=0x140ae88d0 symbol=C_OP_ColorInterpolate_QueryAttributeMask_140AE88D0 status=cleaned name=CParticleOperatorDefinition::vfunc_4 subsys=particles
extern "C" DECOMP_NOINLINE u32 C_OP_ColorInterpolate_QueryAttributeMask_140AE88D0()
{
    struct Instance : Operator { u8 data[0x90 - sizeof(Operator)]; };
    Instance op;
    op.methods = &C_OP_ColorInterpolate_Methods_1414CD2F0;
    *reinterpret_cast<u32*>(op.data + 0x70 - sizeof(Operator)) = 0;
    return ConvertAttributes(C_OP_ColorInterpolate_Methods_1414CD2F0.AttributeMask(&op));
}
