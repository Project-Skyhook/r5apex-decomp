// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct StencilSettings
{
    u8 enabled;
    u8 pad01[3];
    u32 failOp;
    u32 depthFailOp;
    u32 passOp;
    u32 comparison;
    u8 reference;
    u8 pad15[3];
    u8 testMask;
    u8 pad19[3];
    u8 writeMask;
};

extern "C" u64 g_StencilKey_163FEA320;
extern "C" s32 g_StencilMode_163FEA314;
}

// @decomp va=0x14041b290 symbol=Render_PackStencilKey_14041B290 status=cleaned name=Render_PackStencilKey subsys=rendering
extern "C" DECOMP_NOINLINE void Render_PackStencilKey_14041B290(const StencilSettings* cfg)
{
    if (!cfg->enabled)
    {
        g_StencilKey_163FEA320 = 0;
        g_StencilMode_163FEA314 = 0;
        return;
    }

    g_StencilKey_163FEA320 = 0x80ull;
    const u64 frontFail = (cfg->failOp - 1) << 8;
    g_StencilKey_163FEA320 = frontFail | 0x80ull;
    const u64 frontDepthFail = ((cfg->depthFailOp - 1) << 11) | frontFail;
    g_StencilKey_163FEA320 = frontDepthFail | 0x80ull;
    const u64 frontPass = (cfg->passOp - 1) << 14;
    g_StencilKey_163FEA320 = frontPass | frontDepthFail | 0x80ull;
    const u64 frontComparison = (cfg->comparison - 1) << 17;
    g_StencilKey_163FEA320 = frontComparison | frontPass | frontDepthFail | 0x80ull;

    const u64 front = g_StencilKey_163FEA320;
    const u64 backFail = (cfg->failOp - 1) << 20;
    g_StencilKey_163FEA320 = backFail | front;
    const u32 backDepthFail = ((cfg->depthFailOp - 1) << 23) | static_cast<u32>(backFail);
    g_StencilKey_163FEA320 = backDepthFail | front;
    const u32 backPass = (cfg->passOp - 1) << 26;
    g_StencilKey_163FEA320 = static_cast<u64>(backPass) | backDepthFail | front;
    const u64 backComparison = (cfg->comparison - 1) << 29;
    g_StencilKey_163FEA320 = backComparison | static_cast<u64>(backPass) | backDepthFail | front;

    const u64 withTestMask = (static_cast<u64>(cfg->testMask) << 32) | g_StencilKey_163FEA320;
    g_StencilKey_163FEA320 = withTestMask;
    const u64 withWriteMask = (static_cast<u64>(cfg->writeMask) << 40) | withTestMask;
    g_StencilKey_163FEA320 = withWriteMask;
    const u64 withReference = (static_cast<u64>(cfg->reference) << 48) | withWriteMask;
    g_StencilKey_163FEA320 = withReference;

    const int mode = (cfg->depthFailOp == 1 && (cfg->comparison == 1 || (cfg->failOp == 1 && cfg->passOp == 1))) ? 0 : 8;
    g_StencilMode_163FEA314 = mode;
}
