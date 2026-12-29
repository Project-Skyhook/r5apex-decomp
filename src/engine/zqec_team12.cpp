// Engine core: computes the maximum allowed team size from playlist settings.
#include "tier0/platform.h"
#include <stdlib.h>

namespace { struct KeyValues; }
extern "C" bool g_FixedSize_14B37C52E;
extern "C" bool g_SingleTeam_14B37C844;
extern "C" KeyValues* g_current_16705B9F0;
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" KeyValues* g_currentMode_1666EDE98;
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);

static FORCEINLINE const char* FindVariable(KeyValues* playlist, KeyValues* mode, const char* name)
{
    KeyValues* vars = FindKey_1404744E0(playlist, "vars", false);
    KeyValues* value = vars;
    if (value)
        value = FindKey_1404744E0(value, name, false);
    if (!value)
    {
        if (mode)
        {
            vars = FindKey_1404744E0(mode, "vars", false);
            if (!vars)
                return nullptr;
            value = FindKey_1404744E0(vars, name, false);
        }
        if (!value)
            return nullptr;
    }
    return GetString_140474AE0(value, nullptr, "");
}

template<typename T>
static FORCEINLINE T PlaylistInt(const char* key, T fallback)
{
    if (!g_current_16705B9F0)
        return fallback;
    const char* value = FindVariable(g_current_16705B9F0, g_currentMode_1666EDE98, key);
    return value ? T(atoi(value)) : fallback;
}

// @decomp va=0x140249d40 symbol=MaxTeamSize_140249D40 status=cleaned name=MaxTeamSize subsys=engine_core
extern "C" DECOMP_NOINLINE s64 MaxTeamSize_140249D40()
{
    if (g_FixedSize_14B37C52E)
        return PlaylistInt<s64>("max_team_size", 3);
    int players;
    const char* text;
    if (g_current_16705B9F0 && (text = FindVariable(g_current_16705B9F0, g_currentMode_1666EDE98, "max_players")))
        players = u8(atoi(text));
    else
        players = 2;
    u8 teams = g_SingleTeam_14B37C844 ? 1 : PlaylistInt<int>("max_teams", 2);
    int count = unsigned(u8(players)) / teams;
    return count < 1 ? 1 : count;
}
