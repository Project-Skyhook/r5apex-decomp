// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"

// --- Merged from ce4_particle_cpu_level_large.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ParticleCpuLevel.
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
    char data[0x24];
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
}

// @decomp va=0x140772a20 symbol=ParticleCpuLevel_140772A20 status=cleaned name=ParticleCpuLevel subsys=client_entities
extern "C" __declspec(noinline) int ParticleCpuLevel_140772A20()
{
    static ConVarRef cpuLevel("particle_cpu_level");
    return cpuLevel.variable->value;
}
} // namespace src_u0

// --- Merged from ce5_freefall_script_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RegisterLandingMode.
// ---------------------------------------------------------------------------

namespace FreefallScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags = 1;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type = 0x21;
    Arguments args;
    void (*callback)();
};

extern "C" void* g_Script_14D4D9700;
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);
extern "C" void Callback_1408FE670();

static FORCEINLINE void* Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    void* vm = g_Script_14D4D9700;
    args.memory[index] = value;
    return vm;
}
}


// @decomp va=0x140871830 symbol=RegisterLandingMode_140871830 status=cleaned name=RegisterLandingMode subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterLandingMode_140871830()
{
    using namespace FreefallScript;
    static Entry entry;
    entry.help = "";
    entry.args.count = 0;
    entry.name = "Freefall_ShouldBeInLandingMode";
    entry.native = "Freefall_ShouldBeInLandingMode_Script_Client";
    entry.signature = nullptr;
    entry.code = 0;
    entry.optional = 0;
    entry.returnType = nullptr;
    entry.params = nullptr;
    entry.paramCount = 0;
    entry.type = 6;
    entry.args.growth = 1;
    Reserve_140317430(&entry.args, 4);
    Append(entry.args, 13);
    Append(entry.args, 1);
    Append(entry.args, 1);
    void* vm = Append(entry.args, 1);
    entry.callback = Callback_1408FE670;
    Register_141058EA0(vm, &entry, nullptr, false, false);
}
} // namespace src_u1

// --- Merged from ce5_gamerules_large.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_GameRules::RegisterScriptFunctions.
// ---------------------------------------------------------------------------

namespace GameRulesScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags = 1;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type = 0x21;
    Arguments args;
    void (*callback)();
};

extern "C" void InitArguments_1401E9980(Arguments*, int, int);

struct RuntimeEntry : Entry
{
    RuntimeEntry()
    {
        InitArguments_1401E9980(&args, 0, 0);
        args.count = 0;
        native = nullptr;
        help = nullptr;
        returnType = nullptr;
        params = nullptr;
        flags = 1;
        optional = 0;
        type = 0x21;
        signature = nullptr;
        code = 0;
    }
};

extern "C" void* g_Script_14D4D9700;
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
struct InlineEntry : Entry
{
    InlineEntry()
    {
        __readeflags();
        args.memory = nullptr;
        args.capacity = 0;
        args.growth = 0;
        args.count = 0;
        native = nullptr;
        help = nullptr;
        returnType = nullptr;
        params = nullptr;
        flags = 1;
        optional = 0;
        type = 0x21;
        signature = nullptr;
        code = 0;
    }
};

extern "C" void Register_14082DA70(void*);
extern "C" void Register_140830850(void*);
extern "C" void Register_140833EA0(void*);
extern "C" void Register_140834A00(void*);
extern "C" void Register_1408A36D0();
extern "C" void Push_1401E9540(Arguments*, const int&);
extern "C" void Callback_00_140845130();
extern "C" void Callback_01_1408450B0();
extern "C" void Callback_02_140845030();
extern "C" void Callback_03_140844FA0();
extern "C" void Callback_04_140844F10();
extern "C" void Callback_05_140844E70();
extern "C" void Callback_06_1407AEC60();
extern "C" void Callback_07_1407AEC60();
extern "C" void Callback_08_1407A7580();
extern "C" void Callback_09_1407AA580();
extern "C" void Callback_10_1407AA4D0();
extern "C" void Callback_11_1407AA450();
extern "C" void Callback_12_1407A79C0();
extern "C" void Callback_13_1407A7BA0();
extern "C" void Callback_14_1407A9750();
extern "C" void Callback_15_140844E10();
extern "C" void Callback_16_140844D60();
extern "C" void Callback_17_140844CB0();
extern "C" void Callback_18_140844C00();
extern "C" void Callback_19_140844B50();
extern "C" void Callback_20_140844AE0();
extern "C" void Callback_21_140844A90();
extern "C" void Callback_22_140844A40();
extern "C" void Callback_23_1408449D0();
extern "C" void Callback_24_140844960();
extern "C" void Callback_25_1408448F0();
extern "C" void Callback_26_140844860();
extern "C" void Callback_27_140844780();
extern "C" void Callback_28_1408446A0();
extern "C" void Callback_29_1408445C0();
extern "C" void Callback_30_1408444B0();
extern "C" void Callback_31_1408443D0();
extern "C" void Callback_32_1408442F0();
extern "C" void Callback_33_140844250();
extern "C" void Callback_34_140844170();
extern "C" void Callback_35_140844090();
extern "C" void Callback_36_140843FB0();
extern "C" void Callback_37_140843F00();
extern "C" void Callback_38_140843E20();
extern "C" void Callback_39_140843D40();
extern "C" void Callback_40_140843C30();
extern "C" void Callback_41_140843B20();
extern "C" void Callback_42_140843A90();
extern "C" void Callback_43_1408439B0();
extern "C" void Callback_44_140843900();
extern "C" void Callback_45_140843840();
extern "C" void Callback_46_1408437D0();
extern "C" void Callback_47_140843750();
extern "C" void Callback_48_140843750();
extern "C" void Callback_49_140843750();
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void* Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    void* vm = g_Script_14D4D9700;
    args.memory[index] = value;
    return vm;
}
}

// @decomp va=0x140834fe0 symbol=GameRules_RegisterScriptFunctions_140834FE0 status=cleaned name=C_GameRules::RegisterScriptFunctions subsys=client_entities
extern "C" DECOMP_NOINLINE void GameRules_RegisterScriptFunctions_140834FE0(void* context)
{
    using namespace GameRulesScript;
    {
        static Entry entry;
        entry.help = "Is this a reloaded save game?";
        entry.args.count = 0;
        entry.name = "IsGameFromReload";
        entry.native = "Client_ScriptIsGameFromReload";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Callback_00_140845130;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    Register_14082DA70(g_Script_14D4D9700);
    Register_140830850(g_Script_14D4D9700);
    Register_140833EA0(g_Script_14D4D9700);
    Register_140834A00(g_Script_14D4D9700);
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.name = "IsEnemyTeam";
        entry.native = "Client_Script_IsEnemyTeam";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "int teamNumber, int otherTeam";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 5);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_01_1408450B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.name = "IsFriendlyTeam";
        entry.native = "Client_Script_IsFriendlyTeam";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "int teamNumber, int otherTeam";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 5);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_02_140845030;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.name = "IsTeamCivil";
        entry.native = "Client_Script_IsTeamCivil";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "int teamNum";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_03_140844FA0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.name = "IsTeamRabid";
        entry.native = "Client_Script_IsTeamRabid";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "int teamNum";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_04_140844F10;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Sets the current playlist";
        entry.args.count = 0;
        entry.name = "SetCurrentPlaylist";
        entry.native = "Client_SetCurrentPlaylist";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x22);
        entry.callback = Callback_05_140844E70;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    void* itemVM = g_Script_14D4D9700;
    {
        static InlineEntry entry;
        entry.help = "Clear set of cached item names per-type used for bot_loadout auto-complete";
        entry.args.count = 0;
        entry.name = "ClearItemTypes";
        entry.native = "ClearItemTypes";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_06_1407AEC60;
        Register_141058EA0(itemVM, &entry, nullptr, false, false);
    }
    {
        static InlineEntry entry;
        entry.help = "Register an item type so the bot_loadout auto-complete knows about it";
        entry.args.count = 0;
        entry.name = "RegisterItemType";
        entry.native = "RegisterItemType";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 5);
        Append(entry.args, 0x22);
        entry.callback = Callback_07_1407AEC60;
        Register_141058EA0(itemVM, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Returns the current party";
        entry.returnType = "Party";
        entry.params = "";
        entry.name = "GetParty";
        entry.native = "UIClientScript_GetParty";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_08_1407A7580;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "returns true if we are the leader of our party, or true if we aren't in a party";
        entry.args.count = 0;
        entry.name = "IsPartyLeader";
        entry.native = "UIClientScript_IsPartyLeader";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Callback_09_1407AA580;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "returns the number of players current in our party";
        entry.args.count = 0;
        entry.name = "GetPartySize";
        entry.native = "UIClientScript_GetPartySize";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.callback = Callback_10_1407AA4D0;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Returns the name of the party leader";
        entry.args.count = 0;
        entry.name = "GetPartyLeaderName";
        entry.native = "UIClientScript_GetPartyLeaderName";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0x22;
        entry.callback = Callback_11_1407AA450;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Returns the CommunityUserInfo for the specified hardware + userId";
        entry.name = "GetUserInfo";
        entry.native = "UIClientScript_GetCommunityUserInfo";
        entry.returnType = "CommunityUserInfo ornull";
        entry.params = "string, string";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_12_1407A79C0;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Returns the CommunityUserInfo for the local player";
        entry.name = "GetMyUserInfo";
        entry.native = "UIClientScript_GetMyUserInfo";
        entry.returnType = "CommunityUserInfo ornull";
        entry.params = "string, string";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_13_1407A7BA0;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Returns true if we're going to ATTEMPT to join it";
        entry.args.count = 0;
        entry.name = "JoinUserParty";
        entry.native = "SCRIPT_Party_JoinUserParty";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 0x22);
        Append(entry.args, 0x22);
        void* vm = Append(entry.args, 6);
        entry.callback = Callback_14_1407A9750;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    Register_1408A36D0();
    {
        static Entry entry;
        entry.help = "Get the base, game mode name";
        entry.args.count = 0;
        entry.name = "GameRules_GetGameMode";
        entry.native = "Client_Script_GameRules_GetGameMode";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0x22;
        entry.callback = Callback_15_140844E10;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Get a team's score, given a team index.";
        entry.args.count = 0;
        entry.name = "GameRules_GetTeamScore";
        entry.native = "Client_Script_GameRules_GetTeamScore";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_16_140844D60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Get a team's second score, given a team index.";
        entry.args.count = 0;
        entry.name = "GameRules_GetTeamScore2";
        entry.native = "Client_Script_GameRules_GetTeamScore2";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_17_140844CB0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Get a team's score, given a team index.";
        entry.args.count = 0;
        entry.name = "GameRules_GetTeamKills";
        entry.native = "Client_Script_GameRules_GetTeamKills";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_18_140844C00;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Get a team's score, given a team index.";
        entry.args.count = 0;
        entry.name = "GameRules_GetTeamDeaths";
        entry.native = "Client_Script_GameRules_GetTeamDeaths";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_19_140844B50;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Get a team's name, given a team index.";
        entry.args.count = 0;
        entry.name = "GameRules_GetTeamName";
        entry.native = "Client_Script_GameRules_GetTeamName";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0x22;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_20_140844AE0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Returns true if the time limit should be enabled";
        entry.args.count = 0;
        entry.name = "GameRules_TimeLimitEnabled";
        entry.native = "Client_Script_GameRules_TimeLimitEnabled";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Callback_21_140844A90;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Returns true if the match can end";
        entry.args.count = 0;
        entry.name = "GameRules_AllowMatchEnd";
        entry.native = "Client_Script_GameRules_AllowMatchEnd";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Callback_22_140844A40;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Return the attacker that inflicted this damage";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetAttacker";
        entry.native = "Client_Script_DamageInfo_GetAttacker";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0xd;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_23_1408449D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Return the entity that inflicted this damage (projectile, etc...)";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetInflictor";
        entry.native = "Client_Script_DamageInfo_GetInflictor";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0xd;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_24_140844960;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Return the weapon that the attacker was using";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetWeapon";
        entry.native = "Client_Script_DamageInfo_GetWeapon";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0xd;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_25_1408448F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Return whether this damage should force a kill";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetForceKill";
        entry.native = "Client_Script_DamageInfo_GetForceKill";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_26_140844860;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Return the amount of damage";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetDamage";
        entry.native = "Client_Script_DamageInfo_GetDamage";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_27_140844780;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Gets the scale that critical hit damage should be multiplied by.";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetDamageCriticalHitScale";
        entry.native = "Client_Script_DamageInfo_GetDamageCriticalHitScale";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_28_1408446A0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Gets the scale that damage to shields should be multiplied by";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetDamageShieldScale";
        entry.native = "Client_Script_DamageInfo_GetDamageShieldScale";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_29_1408445C0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Gets the world position where the damage was dealt";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetDamagePosition";
        entry.native = "Client_Script_DamageInfo_GetDamagePosition";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 3;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_30_1408444B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Get the section group being damaged";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetHitGroup";
        entry.native = "Client_Script_DamageInfo_GetHitGroup";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_31_1408443D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Get the section being damaged";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetHitBox";
        entry.native = "Client_Script_DamageInfo_GetHitBox";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_32_1408442F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Returns what death package you have set, if any.";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetDeathPackage";
        entry.native = "Client_Script_DamageInfo_GetDeathPackage";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0x22;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_33_140844250;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Gets the code damage type";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetDamageType";
        entry.native = "Client_Script_DamageInfo_GetDamageType";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_34_140844170;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Gets the damage type that was set by script when firing the weapon.";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetCustomDamageType";
        entry.native = "Client_Script_DamageInfo_GetCustomDamageType";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_35_140844090;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Gets the damage source identifier that was set by script when this damage mechanism was created.";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetDamageSourceIdentifier";
        entry.native = "Client_Script_DamageInfo_GetDamageSourceIdentifier";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_36_140843FB0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Gets the view punch multiplier";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetViewPunchMultiplier";
        entry.native = "Client_Script_DamageInfo_GetViewPunchMultiplier";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_37_140843F00;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Get the distance from where the bullet/projectile was fired.";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetDistFromAttackOrigin";
        entry.native = "Client_Script_DamageInfo_GetDistFromAttackOrigin";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_38_140843E20;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "If it's a radius damage, gives the distance from the center of the blast. Otherwise defaults to zero.";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetDistFromExplosionCenter";
        entry.native = "Client_Script_DamageInfo_GetDistFromExplosionCenter";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_39_140843D40;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Get damage force vector.";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetDamageForce";
        entry.native = "Client_Script_DamageInfo_GetDamageForce";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 3;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_40_140843C30;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Get damage direction vector.";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetDamageForceDirection";
        entry.native = "Client_Script_DamageInfo_GetDamageForceDirection";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 3;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_41_140843B20;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Checks if code is allowing this entity to ragdoll on death";
        entry.args.count = 0;
        entry.name = "DamageInfo_IsRagdollAllowed";
        entry.native = "Client_Script_DamageInfo_IsRagdollAllowed";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_42_140843A90;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Get all DAMAGEFLAG_* flags.";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetDamageFlags";
        entry.native = "Client_Script_DamageInfo_GetDamageFlags";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_43_1408439B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Returns true if contains all given DAMAGEFLAG_* flags.";
        entry.args.count = 0;
        entry.name = "DamageInfo_HasDamageFlags";
        entry.native = "Client_Script_DamageInfo_HasDamageFlags";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 0x23);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_44_140843900;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Returns weapon name, even if weapon entity is gone";
        entry.args.count = 0;
        entry.name = "DamageInfo_GetDamageWeaponName";
        entry.native = "Client_Script_DamageInfo_GetDamageWeaponName";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0x2a;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_45_140843840;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Returns if stats should be recorded for damage weapon";
        entry.args.count = 0;
        entry.name = "DamageInfo_ShouldRecordStatsForWeapon";
        entry.native = "Client_Script_DamageInfo_ShouldRecordStatsForWeapon";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 0x23);
        entry.callback = Callback_46_1408437D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Stores text for damage diagnostics";
        entry.args.count = 0;
        entry.name = "DamageInfo_Print";
        entry.native = "Client_Script_DamageInfo_Print";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        *reinterpret_cast<int*>(&context) = 0x23;
        Push_1401E9540(&entry.args, *reinterpret_cast<int*>(&context));
        *reinterpret_cast<int*>(&context) = 0x22;
        Push_1401E9540(&entry.args, *reinterpret_cast<int*>(&context));
        entry.callback = Callback_47_140843750;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Sets that damage was done for damage diagnostics";
        entry.args.count = 0;
        entry.name = "DamageInfo_SetDidDamage";
        entry.native = "Client_Script_DamageInfo_SetDidDamage";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        *reinterpret_cast<int*>(&context) = 0x23;
        Push_1401E9540(&entry.args, *reinterpret_cast<int*>(&context));
        *reinterpret_cast<int*>(&context) = 5;
        Push_1401E9540(&entry.args, *reinterpret_cast<int*>(&context));
        entry.callback = Callback_48_140843750;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Sets that damage was done for damage diagnostics";
        entry.args.count = 0;
        entry.name = "DamageInfo_FlagTypicalCase";
        entry.native = "Client_Script_DamageInfo_FlagTypicalCase";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        *reinterpret_cast<int*>(&context) = 0x23;
        Push_1401E9540(&entry.args, *reinterpret_cast<int*>(&context));
        entry.callback = Callback_49_140843750;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
}
} // namespace src_u2

// --- Merged from ce5_lobby_large.cpp ---
namespace src_u3 {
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

// @decomp va=0x140860f40 symbol=GetFovScale_140860F40 status=cleaned name=GetFovScale subsys=client_entities
extern "C" DECOMP_NOINLINE float GetFovScale_140860F40()
{
    if (EngineQuery(0x6a0))
        return 1.0f;
    if (g_FovOverride_14D4D96E4 > 0)
        return 1.0f;
    static ConVarRef scale("cl_fovScale");
    float value = scale.variable->number;
    float lower = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(value), _mm_set_ss(1.0f)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(lower), _mm_set_ss(1.7f)));
}
} // namespace src_u3
