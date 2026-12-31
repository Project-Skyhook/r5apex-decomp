#include "materialsystem/shader_config.h"
#include "tier0/pointer_bits.h"

using namespace ShaderConfig;
extern "C" u64 g_FormatMasks_1413626D0[];

// @decomp va=0x14041c550 size=95 status=cleaned symbol=ConstantColor_Configure subsys=rendering
extern "C" DECOMP_NOINLINE s32 ConstantColor_Configure(void*, ShaderCfg* cfg, ShaderObj* __restrict obj, ShaderParams* params)
{
    const u8 mode = cfg->idx;
    obj->flags = 0;
    const u64 flags = g_FormatMasks_1413626D0[mode] & 0x7003ull;
    u32* out = &obj->dynamicState;
    if (out)
        *out = ((flags & 3u) == 2u) ? 1u : 0u;

    PointerOps::ThroughCarry(params)->vertexFormat = flags;
    params->vsName = "basic_vs40";
    params->psName = "constant_color_ps40";
    params->extra74 = 0x1800;
    params->extra70 = 3;
    return 1;
}
