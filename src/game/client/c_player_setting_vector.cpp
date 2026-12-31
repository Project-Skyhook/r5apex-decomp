#include "mathlib/vector.h"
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

struct PlayerSettingsData { const u8* value; };

// @decomp va=0x1408eb7c0 symbol=GetPlayerSettingVector_1408EB7C0 status=cleaned name=GetPlayerSettingVector subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* GetPlayerSettingVector_1408EB7C0(Vector* __restrict output, PlayerSettingsData settings, void* table, const char* name)
{
    const u8* data = settings.value;
    const Setting* settingInput = FindSetting_140FB3E00(table, name);
    unsigned __int64 settingBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<unsigned __int64>(settingInput)));
    const Setting* setting = reinterpret_cast<const Setting*>(settingBits);
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(setting), 0, &address);
    setting = reinterpret_cast<const Setting*>(address);

    if (setting)
    {
        u64 offset;
        _addcarry_u64(0, setting->offset, 0, &offset);
        if (setting->type != 4)
        {
            ScriptError_1408DDB70("Player setting \"%s\" is not of type %s", name, g_TypeNames_14131FDF0[4]);
            return output;
        }
        *output = *reinterpret_cast<const Vector*>(data + offset);
        return output;
    }
    ScriptError_1408DDB70("Player setting \"%s\" does not exist", name);
    return output;
}
