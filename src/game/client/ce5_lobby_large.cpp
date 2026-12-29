// @decomp-remove-flags /GT
// @decomp-flags /GA

// ---------------------------------------------------------------------------
// Source Engine client entities: DisplayBalancedTeams, GetLobbyType.
// ---------------------------------------------------------------------------

namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x20];
    float number;
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

using Query = bool (*)(void*);
extern "C" void* g_Engine_14D415040;
extern "C" int g_FovOverride_14D4D96E4;

static __forceinline bool EngineQuery(unsigned offset)
{
    return (*static_cast<Query**>(g_Engine_14D415040))[offset / 8](g_Engine_14D415040);
}
}

// @decomp va=0x14082d300 symbol=DisplayBalancedTeams_14082D300 status=cleaned name=DisplayBalancedTeams subsys=client_entities
extern "C" __declspec(noinline) bool DisplayBalancedTeams_14082D300()
{
    if (EngineQuery(0x350))
        return true;
    static ConVarRef balanced("match_teamsDisplayAsBalanced");
    return balanced.variable->value != 0;
}

// @decomp va=0x14082d400 symbol=GetLobbyType_14082D400 status=cleaned name=GetLobbyType subsys=client_entities
extern "C" __declspec(noinline) const char* GetLobbyType_14082D400()
{
    static ConVarRef lobby("sv_lobbyType");
    switch (lobby.variable->value)
    {
    case 0: return "party";
    case 1: return "game";
    default: return "";
    }
}
