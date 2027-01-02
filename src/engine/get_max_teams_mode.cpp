#include "tier0/pointer_bits.h"

struct TeamModeConVar
{
    u8 pad00[0x38];
    u32 flags;          // +0x38
    u8 pad3c[0x1c];
    const char* str;    // +0x58
    u8 pad60[0x0c];
    s32 intVal;         // +0x6c
};

struct KeyValues;

extern "C" u8 g_KvFastFlag_14B37C844;
extern "C" u8 g_KvAltFlag_1666ED406;
extern "C" TeamModeConVar* g_pKvCvar_14173D868;
extern "C" KeyValues* g_pKvPrimary_16705B9F0;
extern "C" KeyValues* g_pKvSecondary_1666EDE98;

extern "C"
{
    KeyValues* KV_FindKey_1404744E0(KeyValues* kv, const char* name, bool create);
    const char* KV_GetString_140474AE0(KeyValues* kv, const char* key, const char* def);
    s32 Crt_atoi_1411ADD80(const char* s);
    s32 GetTeamMode_140249B10(u8 flag);
}

static DECOMP_FORCEINLINE KeyValues* FindMaxTeams(KeyValues* kv)
{
    KeyValues* vars = KV_FindKey_1404744E0(kv, "vars", false);
    return vars ? KV_FindKey_1404744E0(vars, "max_teams", false) : nullptr;
}

// @decomp va=0x140249f70 symbol=Engine_GetMaxTeamsMode status=cleaned name=sub_140249f70 subsys=engine_core
extern "C" DECOMP_NOINLINE s32 Engine_GetMaxTeamsMode()
{
    if (g_KvFastFlag_14B37C844)
        return 2;
    if (g_KvAltFlag_1666ED406 && g_pKvCvar_14173D868->intVal == 1)
        return GetTeamMode_140249B10(0);
    KeyValues* kv = g_pKvPrimary_16705B9F0;
    if (kv)
    {
        KeyValues* kv2 = g_pKvSecondary_1666EDE98;
        KeyValues* maxTeams = FindMaxTeams(kv);
        if (!maxTeams && kv2)
        {
            KeyValues* vars = KV_FindKey_1404744E0(kv2, "vars", false);
            if (!vars)
                goto fallback;
            maxTeams = KV_FindKey_1404744E0(vars, "max_teams", false);
        }
        maxTeams = PointerOps::ThroughCarry(maxTeams);
        if (maxTeams)
        {
            const char* val = KV_GetString_140474AE0(maxTeams, nullptr, "");
            if (val && static_cast<u8>(Crt_atoi_1411ADD80(val)) == 1)
                return 2;
        }
    }

fallback:
    return GetTeamMode_140249B10(1);
}
