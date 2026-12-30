#include "script_damage_info.h"

using namespace ScriptDamage;

extern "C" Vector g_vecZero_167215060;

// @decomp va=0x140bb3120 symbol=ScriptDamageInfo_GetForce_140BB3120 status=cleaned name=ScriptDamageInfo_GetForce subsys=particles
extern "C" DECOMP_NOINLINE Vector* ScriptDamageInfo_GetForce_140BB3120(Vector* __restrict out, const void* arg)
{
    auto* info = arg ? static_cast<ScriptDamageInfo*>(SQUserData_CastType(out, arg, &g_ScriptDamageInfoType_142348D70)) : nullptr;
    if (!info)
    {
        DevWarning_1408DDB70("first parameter is not a ScriptDamageInfo object");
        *out = g_vecZero_167215060;
        return out;
    }
    const auto* source = info->source;
    out->x = source->scale * source->direction.x;
    out->y = source->scale * source->direction.y;
    out->z = source->scale * source->direction.z;
    return out;
}
