// Particle operator parameter copies.
#include "tier0/platform.h"

namespace ParticleParams
{
// Copy fields in declaration order, leaving any alignment padding untouched.
template <int N>
struct CopyElements
{
    template <class T>
    static FORCEINLINE void Assign(T* dst, const T* src)
    {
        CopyElements<N - 1>::Assign(dst, src);
        dst[N - 1] = src[N - 1];
    }
};

template <>
struct CopyElements<1>
{
    template <class T>
    static FORCEINLINE void Assign(T* dst, const T* src)
    {
        dst[0] = src[0];
    }
};

struct Params_140AC7250
{
    u32 values_00[9];
    u8 bytes_24[128];
    u32 field_A4;
    u8 field_A8;
};

// @decomp va=0x140ac7250 symbol=CopyParticleParams_140AC7250 status=cleaned name=CParticleOperatorDefinition::CopyParameters_140ac7250 subsys=particles
extern "C" DECOMP_NOINLINE Params_140AC7250* CopyParticleParams_140AC7250(Params_140AC7250* dst, const Params_140AC7250* src)
{
    CopyElements<9>::Assign(dst->values_00, src->values_00);
    CopyElements<128>::Assign(dst->bytes_24, src->bytes_24);
    dst->field_A4 = src->field_A4;
    dst->field_A8 = src->field_A8;
    return dst;
}

struct Params_140AC7700
{
    u32 values_00[7];
    u8 bytes_1C[128];
    u32 field_9C[2];
    u8 field_A4[3];
    u32 field_A8;
    u8 field_AC[2];
    u32 field_B0[2];
};

// @decomp va=0x140ac7700 symbol=CopyParticleParams_140AC7700 status=cleaned name=CParticleOperatorDefinition::CopyParameters_140ac7700 subsys=particles
extern "C" DECOMP_NOINLINE Params_140AC7700* CopyParticleParams_140AC7700(Params_140AC7700* dst, const Params_140AC7700* src)
{
    CopyElements<7>::Assign(dst->values_00, src->values_00);
    CopyElements<128>::Assign(dst->bytes_1C, src->bytes_1C);
    CopyElements<2>::Assign(dst->field_9C, src->field_9C);
    CopyElements<3>::Assign(dst->field_A4, src->field_A4);
    dst->field_A8 = src->field_A8;
    CopyElements<2>::Assign(dst->field_AC, src->field_AC);
    CopyElements<2>::Assign(dst->field_B0, src->field_B0);
    return dst;
}

struct Params_140AC7BE0
{
    u32 values_00[7];
    u8 bytes_1C[128];
    u8 field_9C;
};

// @decomp va=0x140ac7be0 symbol=CopyParticleParams_140AC7BE0 status=cleaned name=CParticleOperatorDefinition::CopyParameters_140ac7be0 subsys=particles
extern "C" DECOMP_NOINLINE Params_140AC7BE0* CopyParticleParams_140AC7BE0(Params_140AC7BE0* dst, const Params_140AC7BE0* src)
{
    CopyElements<7>::Assign(dst->values_00, src->values_00);
    CopyElements<128>::Assign(dst->bytes_1C, src->bytes_1C);
    dst->field_9C = src->field_9C;
    return dst;
}

struct Params_140AC8050
{
    u32 field_00[3];
    u8 field_0C;
    u32 values_10[4];
    u8 bytes_20[128];
};

// @decomp va=0x140ac8050 symbol=CopyParticleParams_140AC8050 status=cleaned name=CParticleOperatorDefinition::CopyParameters_140ac8050 subsys=particles
extern "C" DECOMP_NOINLINE Params_140AC8050* CopyParticleParams_140AC8050(Params_140AC8050* dst, const Params_140AC8050* src)
{
    CopyElements<3>::Assign(dst->field_00, src->field_00);
    dst->field_0C = src->field_0C;
    CopyElements<4>::Assign(dst->values_10, src->values_10);
    CopyElements<128>::Assign(dst->bytes_20, src->bytes_20);
    return dst;
}

struct Params_140AEA670
{
    u32 values_00[8];
    u8 bytes_20[128];
};

// @decomp va=0x140aea670 symbol=CopyParticleParams_140AEA670 status=cleaned name=CParticleOperatorDefinition::CopyParameters_140aea670 subsys=particles
extern "C" DECOMP_NOINLINE Params_140AEA670* CopyParticleParams_140AEA670(Params_140AEA670* dst, const Params_140AEA670* src)
{
    CopyElements<8>::Assign(dst->values_00, src->values_00);
    CopyElements<128>::Assign(dst->bytes_20, src->bytes_20);
    return dst;
}

struct Params_140AEAAF0
{
    u32 values_00[32];
    u8 field_80;
    u32 field_84;
    u8 field_88;
    u32 values_8C[5];
};

// @decomp va=0x140aeaaf0 symbol=CopyParticleParams_140AEAAF0 status=cleaned name=CParticleOperatorDefinition::CopyParameters_140aeaaf0 subsys=particles
extern "C" DECOMP_NOINLINE Params_140AEAAF0* CopyParticleParams_140AEAAF0(Params_140AEAAF0* dst, const Params_140AEAAF0* src)
{
    CopyElements<32>::Assign(dst->values_00, src->values_00);
    dst->field_80 = src->field_80;
    dst->field_84 = src->field_84;
    dst->field_88 = src->field_88;
    CopyElements<5>::Assign(dst->values_8C, src->values_8C);
    return dst;
}

struct Params_140AEAC20
{
    u32 values_00[64];
    u8 field_100;
    u32 field_104;
    u8 field_108[2];
    u32 values_10C[10];
};

// @decomp va=0x140aeac20 symbol=CopyParticleParams_140AEAC20 status=cleaned name=CParticleOperatorDefinition::CopyParameters_140aeac20 subsys=particles
extern "C" DECOMP_NOINLINE Params_140AEAC20* CopyParticleParams_140AEAC20(Params_140AEAC20* dst, const Params_140AEAC20* src)
{
    CopyElements<64>::Assign(dst->values_00, src->values_00);
    dst->field_100 = src->field_100;
    dst->field_104 = src->field_104;
    CopyElements<2>::Assign(dst->field_108, src->field_108);
    CopyElements<10>::Assign(dst->values_10C, src->values_10C);
    return dst;
}

} // namespace ParticleParams
