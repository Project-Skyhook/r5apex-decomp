// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Source Engine materialsystem: CreateRasterizerState implementation.
#include "tier0/platform.h"

namespace
{
struct ConsoleValue
{
    u8 reserved[0x68];
    float number;
    int integer;
};
struct RasterizerDesc
{
    u32 fillMode;
    u32 cullMode;
    u32 counterClockwise;
    int depthBias;
    float depthBiasClamp;
    float slopeDepthBias;
    u32 depthClip;
    u32 scissor;
    u32 multisample;
    u32 antialiasedLine;
};
struct Device
{
    void** methods;
};

extern "C" Device* g_Device_14D3F7F08;
extern "C" ConsoleValue* g_DefaultDepthBias_141F040C8;
extern "C" ConsoleValue* g_DefaultSlopeBias_141F03BC8;
extern "C" ConsoleValue* g_DefaultBiasClamp_141F04348;
extern "C" ConsoleValue* g_Bias10_141F03EE8;
extern "C" ConsoleValue* g_Slope10_141F042A8;
extern "C" ConsoleValue* g_Clamp10_141F03948;
extern "C" ConsoleValue* g_Bias20_141F03DA8;
extern "C" ConsoleValue* g_Bias40_141F03F88;
extern "C" ConsoleValue* g_Slope2040_141F04208;
extern "C" ConsoleValue* g_Clamp2040_141F03B28;
extern "C" ConsoleValue* g_Bias50_141F03A88;
extern "C" ConsoleValue* g_Slope50_141F03E48;
extern "C" ConsoleValue* g_Clamp50_141F03D08;
extern "C" ConsoleValue* g_BiasFallback_141F04028;
extern "C" ConsoleValue* g_SlopeFallback_141F04168;
extern "C" ConsoleValue* g_ClampFallback_141F03C68;
}

// @decomp va=0x14041a5f0 symbol=CreateRasterizerState_14041A5F0 status=cleaned name=CreateRasterizerState subsys=rendering
extern "C" DECOMP_NOINLINE void* CreateRasterizerState_14041A5F0(u16 flags)
{
    RasterizerDesc desc;
    desc.fillMode = 3 - (flags & 1);
    desc.cullMode = (flags >> 1) & 3;
    desc.counterClockwise = (flags >> 3) & 1;
    switch (flags & 0x70)
    {
    case 0:
        desc.depthBias = static_cast<int>(static_cast<float>(g_DefaultDepthBias_141F040C8->integer) * -1.0f);
        desc.slopeDepthBias = g_DefaultSlopeBias_141F03BC8->number * -1.0f;
        desc.depthBiasClamp = g_DefaultBiasClamp_141F04348->number * -1.0f;
        break;
    case 0x10:
        desc.depthBias = static_cast<int>(static_cast<float>(g_Bias10_141F03EE8->integer) * -1.0f);
        desc.slopeDepthBias = g_Slope10_141F042A8->number * -1.0f;
        desc.depthBiasClamp = g_Clamp10_141F03948->number * -1.0f;
        break;
    case 0x20:
        desc.depthBias = g_Bias20_141F03DA8->integer;
        desc.slopeDepthBias = g_Slope2040_141F04208->number;
        desc.depthBiasClamp = g_Clamp2040_141F03B28->number;
        break;
    case 0x40:
        desc.depthBias = g_Bias40_141F03F88->integer;
        desc.slopeDepthBias = g_Slope2040_141F04208->number;
        desc.depthBiasClamp = g_Clamp2040_141F03B28->number;
        break;
    case 0x50:
        desc.depthBias = static_cast<int>(static_cast<float>(g_Bias50_141F03A88->integer) * -1.0f);
        desc.slopeDepthBias = g_Slope50_141F03E48->number * -1.0f;
        desc.depthBiasClamp = g_Clamp50_141F03D08->number * -1.0f;
        break;
    default:
        desc.depthBias = static_cast<int>(static_cast<float>(g_BiasFallback_141F04028->integer) * -1.0f);
        desc.slopeDepthBias = g_SlopeFallback_141F04168->number * -1.0f;
        desc.depthBiasClamp = g_ClampFallback_141F03C68->number * -1.0f;
        break;
    }
    desc.depthClip = 1;
    desc.scissor = (flags >> 7) & 1;
    desc.multisample = 1;
    desc.antialiasedLine = 1;

    void* output;
    auto* device = g_Device_14D3F7F08;
    using CreateState = int (*)(Device*, const RasterizerDesc*, void**);
    reinterpret_cast<CreateState>(device->methods[0xb0 / 8])(device, &desc, &output);
    return output;
}

