#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Setting
{
    u16 type;
    u16 pad;
    u32 offset : 24;
    u32 flags : 8;
};
extern "C" const Setting* FindSetting_140FB3E00(void*, const char*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" const char* g_TypeNames_14131FDF0[];
}

// @decomp va=0x1408eb730 symbol=GetPlayerSettingFloat_1408EB730 status=cleaned name=GetPlayerSettingFloat subsys=client_entities
extern "C" DECOMP_NOINLINE float GetPlayerSettingFloat_1408EB730(const u8* data, void* table, const char* name)
{
    const Setting* settingInput = FindSetting_140FB3E00(table, name);
    u64 settingBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(settingInput)));
    const Setting* setting = reinterpret_cast<const Setting*>(settingBits);
    if (setting)
    {
        u64 dataAddress;
        _addcarry_u64(0, reinterpret_cast<u64>(data), 0, &dataAddress);
        data = reinterpret_cast<const u8*>(dataAddress);
        u64 offset = setting->offset;

        if (setting->type != 2)
        {
            ScriptError_1408DDB70("Player setting \"%s\" is not of type %s", name, g_TypeNames_14131FDF0[2]);
            return 0.0f;
        }
        return *reinterpret_cast<const float*>(offset + data);
    }
    ScriptError_1408DDB70("Player setting \"%s\" does not exist", name);
    return 0.0f;
}
