#include "tier0/platform.h"

namespace
{
struct SettingKey { byte pad[0x28]; byte dataType; };
extern "C" s32 FindSetting_140F82F80(const char*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" const char g_Empty_141324120[];
extern "C" byte* g_Settings_165E4B850;
extern "C" SettingKey* FindKey_1404744E0(void*, const char*, bool);
extern "C" const char* GetString_140474AE0(SettingKey*, const char*, const char*);
}

// @decomp va=0x140c47bc0 symbol=GetAISettingAsset_140C47BC0 status=cleaned name=sub_140c47bc0 subsys=server_and_world
extern "C" DECOMP_NOINLINE const char** GetAISettingAsset_140C47BC0(const char** out, const char* setting, const char* key)
{
    s32 idx = FindSetting_140F82F80(setting);
    if (idx < 0)
    {
        ScriptError_1408DDB70("Invalid setting '%s'", setting);
        *out = g_Empty_141324120;
        return out;
    }
    void* kv = *(void**)(g_Settings_165E4B850 + (s64)idx * 0x1e10 + 0x1e08);
    if (!kv)
    {
        ScriptError_1408DDB70("AI setting not loaded for '%s'", setting);
        *out = g_Empty_141324120;
        return out;
    }
    SettingKey* entry = FindKey_1404744E0(kv, key, false);
    if (!entry)
    {
        *out = g_Empty_141324120;
        return out;
    }
    if (entry->dataType != 1)
    {
        ScriptError_1408DDB70("AI settings value not valid asset for key %s for '%s'", key, setting);
        *out = g_Empty_141324120;
        return out;
    }
    *out = GetString_140474AE0(entry, nullptr, g_Empty_141324120);
    return out;
}
