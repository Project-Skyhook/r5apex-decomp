// CParticleOperatorDefinition virtual parameter descriptor accessor
#include "tier0/platform.h"

#pragma pack(push, 1)
struct PackedOption
{
    u8 first;
    u32 value;
    u8 last;
};
#pragma pack(pop)

struct ParticleParamGroup
{
    u32 header[4];
    PackedOption option;
    u32 values[7];
};

struct ParticleParams
{
    ParticleParamGroup groups[4];
    u32 extra;
    u8 flags[4];
};

struct ParticleOperator
{
    u8 base[0x70];
    ParticleParams params;
};

static DECOMP_FORCEINLINE void CopyGroup(ParticleParamGroup& dst, const ParticleParamGroup& src)
{
    dst.header[0] = src.header[0];
    dst.header[1] = src.header[1];
    dst.header[2] = src.header[2];
    dst.header[3] = src.header[3];
    dst.option.first = src.option.first;
    dst.option.value = src.option.value;
    dst.option.last = src.option.last;
    dst.values[0] = src.values[0];
    dst.values[1] = src.values[1];
    dst.values[2] = src.values[2];
    dst.values[3] = src.values[3];
    dst.values[4] = src.values[4];
    dst.values[5] = src.values[5];
    dst.values[6] = src.values[6];
}

// @decomp va=0x140ae8450 symbol=CParticleOperatorDefinition_vfunc_2 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOperatorDefinition_vfunc_2(void*, ParticleOperator* op, const ParticleParams* src)
{
    ParticleParams& dst = op->params;
    CopyGroup(dst.groups[0], src->groups[0]);
    CopyGroup(dst.groups[1], src->groups[1]);
    CopyGroup(dst.groups[2], src->groups[2]);
    CopyGroup(dst.groups[3], src->groups[3]);
    dst.extra = src->extra;
    dst.flags[0] = src->flags[0];
    dst.flags[1] = src->flags[1];
    dst.flags[2] = src->flags[2];
    dst.flags[3] = src->flags[3];
}
