#include "tier1/convar_ref.h"

extern "C" u32 g_NetCvarFlagsA_1418708D8;
extern "C" ConsoleVariable::ConVar* g_NetCvarA_1418708E8;
extern "C" u32 g_NetCvarFlagsB_141873FE8;
extern "C" ConsoleVariable::ConVar* g_NetCvarB_141873FF8;
extern "C" const char g_NetEmptyStr_141324120[];
extern "C" ConsoleVariable::ConVar* g_NetNegCvar_14173F668;
extern "C" u8 g_NetStateDirty_14C1174D8;
extern "C" float g_NetStateVal_141716E58;

// @decomp va=0x14033cfa0 symbol=Net_CheckConVarNegate status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void Net_CheckConVarNegate()
{
    const char* empty = g_NetEmptyStr_141324120;
    if ((g_NetCvarFlagsA_1418708D8 & 0x1000) == 0)
    {
        const char* value = g_NetCvarA_1418708E8->text;
        if ((value ? value : empty)[0] == 0)
            return;
    }
    const char* value = empty;
    if (g_NetCvarFlagsB_141873FE8 & 0x1000)
    {
        value = "FCVAR_NEVER_AS_STRING";
    }
    else
    {
        const char* stored = g_NetCvarB_141873FF8->text;
        if (stored)
            value = stored;
    }
    const char compared = *static_cast<const volatile char*>(value);
    if (compared != g_NetEmptyStr_141324120[0])
    {
        auto* negated = g_NetNegCvar_14173F668;
        g_NetStateDirty_14C1174D8 = 1;
        g_NetStateVal_141716E58 = -negated->number;
    }
}
