#include <intrin.h>
// @decomp-ltcg
#include "tier1/stricmp.h"

namespace
{
struct ShaderParamDesc
{
    byte pad[0x72];
    u16 refractVarOffset;
    u16 refractTexOffset;
    byte refractTexType;
};
struct ShaderParams
{
    u32 flags;
    u32 flags2;
    byte reserved[0xa8];
    const char* refractTexName;
    byte padding[0x48];
    u32 refractFlag;
};
struct ShaderMaterial
{
    ShaderParamDesc* desc;
    ShaderParams* params;
};
struct ShaderFlags
{
    byte reserved[0x13];
    byte f13;
};
extern "C" void SetShaderFlag_1403DD8C0(ShaderMaterial*, int);
extern "C" const char* GetVarString_1403DD040(void*, void*);

static DECOMP_NOINLINE int StrCmpIC_140466D30(const char* a, const char* b)
{
    return V_stricmp_Unrolled(a, b);
}
}

extern "C" __declspec(dllexport) bool ShaderNameEquals(const char* a, const char* b)
{
    return !StrCmpIC_140466D30(a, b);
}

extern "C" u8 g_RefractCheck_14D3F143C;

// @decomp va=0x140421ae0 symbol=Refract_InitParams status=cleaned name=Refract_InitParams subsys=rendering
extern "C" DECOMP_NOINLINE void Refract_InitParams(void*, ShaderMaterial* mat, ShaderFlags* flags)
{
    ShaderParams* params = mat->params;
    params->flags2 |= 0x4040040;
    if (!params->refractFlag)
    {
        params->flags |= 2;
        params->flags2 |= 0x4000;
    }
    ShaderParams* current = reinterpret_cast<ShaderParams*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(params))));

    if (g_RefractCheck_14D3F143C && flags->f13 && !(params->flags & 0x4000)
        && ShaderNameEquals(params->refractTexName, "env_cubemap"))
    {
        SetShaderFlag_1403DD8C0(mat, 0x13);
        current = mat->params;
        flags->f13 = 0;
    }
    ShaderParamDesc* desc = mat->desc;
    auto* value = reinterpret_cast<u8*>(current) + desc->refractTexOffset;
    const char* name = desc->refractTexType == 7
        ? *reinterpret_cast<const char**>(value)
        : GetVarString_1403DD040(&desc->refractVarOffset, value);
    if (name && ShaderNameEquals(name, "env_cubemap"))
        mat->params->flags2 |= 0x20;
}
