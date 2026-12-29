// Source Engine game/shared: ScriptQuery implementation.
#include "tier0/platform.h"

namespace
{
struct ScreenConfig
{
    u8 pad_00[0x13e4];
    s32 firstValue;
    s32 secondValue;
    s32 thirdValue;
    s32 firstFloatValue;
    s32 secondFloatValue;
    s32 thirdFloatValue;
};
}

extern "C" void LogWarning_1408ddb70(const char* fmt, ...);
extern "C" const char g_InvalidScreenIndex_1414BADA8[];

// @decomp va=0x140a61780 symbol=ScriptQuery_140A61780 status=cleaned name=ScriptQuery subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 ScriptQuery_140A61780(void* self, s32 index)
{
    const auto* config = static_cast<const ScreenConfig*>(self);
    if (static_cast<u32>(index) <= 2)
    {
        switch (index)
        {
        case 1:
            return config->secondValue;
        case 2:
            return config->thirdValue;
        default:
            return config->firstValue;
        }
    }
    LogWarning_1408ddb70(g_InvalidScreenIndex_1414BADA8, index);
    return 0;
}

// @decomp va=0x140a617d0 symbol=ScriptQuery_140A617D0 status=cleaned name=ScriptQuery subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE f32 ScriptQuery_140A617D0(void* self, s32 index)
{
    const auto* config = static_cast<const ScreenConfig*>(self);
    if (static_cast<u32>(index) <= 2)
    {
        switch (index)
        {
        case 1:
            return static_cast<f32>(config->secondFloatValue);
        case 2:
            return static_cast<f32>(config->thirdFloatValue);
        default:
            return static_cast<f32>(config->firstFloatValue);
        }
    }
    LogWarning_1408ddb70(g_InvalidScreenIndex_1414BADA8, index);
    return 0.0f;
}
