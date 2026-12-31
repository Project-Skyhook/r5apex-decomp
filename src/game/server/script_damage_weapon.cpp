// @decomp-flags /d2SSAOptimizer-
#include "script_damage_info.h"

#include <intrin.h>

using namespace ScriptDamage;

// @decomp va=0x140bb3230 symbol=ScriptDamageInfo_GetWeaponName_140BB3230 status=cleaned name=ScriptDamageInfo_GetWeaponName subsys=particles
extern "C" DECOMP_NOINLINE const char** ScriptDamageInfo_GetWeaponName_140BB3230(const char** out, const void* arg)
{
    auto* info = arg ? static_cast<ScriptDamageInfo*>(SQUserData_CastType(out, arg, &g_ScriptDamageInfoType_142348D70)) : nullptr;
    if (!info)
    {
        DevWarning_1408DDB70("first parameter is not a ScriptDamageInfo object");
        *out = nullptr;
        return out;
    }
    DamageSource* source = info->source;
    if (source)
    {
        const u16 index = source->weaponIndex;
        if (index != Server_GetInvalidId_140C73030())
        {
            const char* data = g_Weapons_142391238[index].data;
            *out = data ? data + 6 : nullptr;
            _WriteBarrier();
            return out;
        }
    }
    *out = nullptr;
    _WriteBarrier();
    return out;
}
