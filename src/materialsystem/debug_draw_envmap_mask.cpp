// @decomp-ltcg
#include "materialsystem/shader_config.h"
#include <intrin.h>

using namespace ShaderConfig;
extern "C" u64 g_FormatMasks_1413626D0[];

// @decomp va=0x14041d450 size=117 status=cleaned symbol=DebugDrawEnvmapMask_Configure name=DebugDrawEnvmapMask::CShader::vfunc_10 subsys=rendering
extern "C" DECOMP_NOINLINE s32 DebugDrawEnvmapMask_Configure(void*, ShaderCfg* cfg, ShaderObj* obj, ShaderParams* params)
{
    u64 flags = g_FormatMasks_1413626D0[cfg->idx] & 0xf007003u;
    obj->flags = 0;
    u32* out = &obj->dynamicState;
    if (out)
    {
        if ((flags & 0xf000000u) == 0x9000000u)
        {
            *out = 3;
        }
        else
        {
            *out = ((flags & 3u) == 2) ? 1u : 0u;
        }
    }

    params->vertexFormat = flags;

    params->vsName = "basic_vs40";
    u64 paramsValue;
    _addcarry_u64(0, reinterpret_cast<u64>(params), 0, &paramsValue);
    params = reinterpret_cast<ShaderParams*>(paramsValue);
    params->psName = "debugdrawenvmapmask_ps40";
    params->extra74 = 0x1200;
    params->extra70 = 0;
    return 1;
}
