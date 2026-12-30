#include "materialsystem/antialiasing_modes.h"
#include <string.h>

namespace
{
struct Device
{
    struct Vtbl
    {
        void* pad0[30];
        s32 (*CheckMultisampleQualityLevels)(Device*, u32 format, u32 samples, u32* levels); // +0xf0
        void* pad1[6];
        s32 (*GetFeatureLevel)(Device*);                       // +0x128
    }* vtbl;
};

struct AdapterDesc
{
    u8 pad00[0x200];
    u32 vendorId;
    u8 pad204[0x20];
};
static_assert(sizeof(AdapterDesc) == 0x224, "AdapterDesc");

extern "C" Device* g_pD3DDevice_14D3F7F08;
extern "C" s32 g_adapterIdx_163F0F324;
extern "C" AdapterDesc g_adapterDescs_163F0EA70[];
}

// @decomp va=0x140405e40 symbol=SupportsAntiAliasingMode_140405E40 status=cleaned name=SupportsAntiAliasingMode subsys=rendering
extern "C" DECOMP_NOINLINE bool SupportsAntiAliasingMode_140405E40(u8 mode)
{
    if (!mode)
        return true;
    if (g_pD3DDevice_14D3F7F08->vtbl->GetFeatureLevel(g_pD3DDevice_14D3F7F08) <= 0xa000)
        return false;
    AdapterDesc desc = g_adapterDescs_163F0EA70[g_adapterIdx_163F0F324];
    if (g_AntiAliasingModes_14171AC70[mode].vendorId && g_AntiAliasingModes_14171AC70[mode].vendorId != desc.vendorId)
        return false;
    // Skip the two TXAA entries.
    if (unsigned(mode) - 10 <= 1)
        return false;
    constexpr u32 rgba8Srgb = 29;
    u32 support = 0;
    if (g_pD3DDevice_14D3F7F08->vtbl->CheckMultisampleQualityLevels(
            g_pD3DDevice_14D3F7F08, rgba8Srgb, g_AntiAliasingModes_14171AC70[mode].sampleCount, &support) >= 0 &&
        support >= g_AntiAliasingModes_14171AC70[mode].requiredQuality)
        return true;
    return false;
}

extern "C" const u8 g_AntiAliasingModeOrder_14130AA00[13];

// @decomp va=0x1403c94f0 symbol=MaterialSystem_NextAntiAliasingMode status=cleaned name=CMaterialSystem::NextAntiAliasingMode subsys=rendering
extern "C" DECOMP_NOINLINE bool MaterialSystem_NextAntiAliasingMode(
    void* self, s32* index, u8* outMode, char* outName, u32 maxLen)
{
    bool success = false;
    for (s32 i = *index; i < 13; ++i)
    {
        u8 mode = g_AntiAliasingModeOrder_14130AA00[i];
        if (SupportsAntiAliasingMode_140405E40(mode))
        {
            size_t cap = maxLen;
            strncpy(outName, g_AntiAliasingModes_14171AC70[mode].name, cap);
            if (cap)
                outName[cap - 1] = 0;
            *outMode = mode;
            *index = ++i;

            success = true;
            break;
        }
    }
    if (!success)
        *index = -1;
    return success;
}
