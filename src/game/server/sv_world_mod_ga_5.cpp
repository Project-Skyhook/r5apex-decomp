// @decomp-remove-flags /GT
// @decomp-flags /GA
#include <cstring>

namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    using Set = void (*)(IConVar*, const char*);
    Set* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x20];
    float value;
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

    void Set(const char* value) { object->methods[3](object, value); }

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        IConVar* result = found;
        object = result;
        if (!result)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};
struct Command
{
    int source;
    int count;
    char gap[0x410 - 8];
    const char* args[64];
};
}

// @decomp va=0x140c7a520 symbol=SetBotLoadout_140C7A520 status=cleaned name=SetBotLoadout subsys=server_and_world
extern "C" __declspec(noinline) void SetBotLoadout_140C7A520(const Command& command)
{
    static ConVarRef pilot_primary("bot_force_pilot_primary");
    static ConVarRef pilot_secondary("bot_force_pilot_secondary");
    static ConVarRef pilot_sidearm("bot_force_pilot_sidearm");
    static ConVarRef pilot_ordnance("bot_force_pilot_ordnance");
    static ConVarRef pilot_ability("bot_force_pilot_ability");
    static ConVarRef titan_primary("bot_force_titan_primary");
    static ConVarRef titan_ordnance("bot_force_titan_ordnance");
    static ConVarRef titan_ability("bot_force_titan_ability");

    if (command.count < 2)
        return;
    const char* slot = command.args[1];
    if (!strcmp(slot, "reset"))
    {
        pilot_primary.Set("");
        pilot_secondary.Set("");
        pilot_sidearm.Set("");
        pilot_ordnance.Set("");
        pilot_ability.Set("");
        titan_primary.Set("");
        titan_ordnance.Set("");
        titan_ability.Set("");
        return;
    }
    if (command.count < 3)
        return;
    const char* value = command.args[2];
    if (!strcmp(slot, "pilot_primary"))
        pilot_primary.Set(value);
    else if (!strcmp(slot, "pilot_secondary"))
        pilot_secondary.Set(value);
    else if (!strcmp(slot, "pilot_sidearm"))
        pilot_sidearm.Set(value);
    else if (!strcmp(slot, "pilot_ordnance"))
        pilot_ordnance.Set(value);
    else if (!strcmp(slot, "pilot_ability"))
        pilot_ability.Set(value);
    else if (!strcmp(slot, "titan_primary"))
        titan_primary.Set(value);
    else if (!strcmp(slot, "titan_ordnance"))
        titan_ordnance.Set(value);
    else if (!strcmp(slot, "titan_ability"))
        titan_ability.Set(value);
}
