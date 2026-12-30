// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include "vscript/script_registration.h"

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

namespace ClientScript
{
using Arguments = ScriptRegistration::ParamVec;

struct Entry : ScriptRegistration::StaticBinding
{
    Entry()
    {
        m_b28 = 1;
        m_nReturnType = 0x21;
    }
};

extern "C" void* g_Script_14D4D9700;

static FORCEINLINE void* Append(Arguments& args, int value)
{
    int index = args.m_Size;
    s64 extra = s64(index + 1) - args.m_Memory.m_nAllocationCount;
    if (extra > 0)
        UtlMem4_Grow(&args, extra);
    args.m_Size++;
    void* vm = g_Script_14D4D9700;
    args.m_Memory[index] = value;
    return vm;
}
}

// --- Merged from ce5_freefall_script_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RegisterLandingMode.
// ---------------------------------------------------------------------------

namespace FreefallScript
{
using namespace ClientScript;

extern "C" void Callback_1408FE670();

}

// @decomp va=0x140871830 symbol=RegisterLandingMode_140871830 status=cleaned name=RegisterLandingMode subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterLandingMode_140871830()
{
    using namespace FreefallScript;
    static Entry entry;
    entry.m_pszDescription = "";
    entry.m_ParamVec.m_Size = 0;
    entry.m_pszScriptName = "Freefall_ShouldBeInLandingMode";
    entry.m_pszFunction = "Freefall_ShouldBeInLandingMode_Script_Client";
    entry.m_pParamTypes = nullptr;
    entry.m_nParamCount = 0;
    entry.m_bIsStatic = 0;
    entry.m_pszReturnType = nullptr;
    entry.m_pszArgTypes = nullptr;
    entry.m_nFlags = 0;
    entry.m_nReturnType = 6;
    entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
    EnsureCapacity_140317430(&entry.m_ParamVec, 4);
    Append(entry.m_ParamVec, 13);
    Append(entry.m_ParamVec, 1);
    Append(entry.m_ParamVec, 1);
    void* vm = Append(entry.m_ParamVec, 1);
    entry.m_pAdapter = (void*)&Callback_1408FE670;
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
using namespace ClientScript;

extern "C" void InitArguments_1401E9980(Arguments*, int, int);

struct RuntimeEntry : Entry
{
    RuntimeEntry()
    {
        InitArguments_1401E9980(&m_ParamVec, 0, 0);
        m_ParamVec.m_Size = 0;
        m_pszFunction = nullptr;
        m_pszDescription = nullptr;
        m_pszReturnType = nullptr;
        m_pszArgTypes = nullptr;
        m_b28 = 1;
        m_bIsStatic = 0;
        m_nReturnType = 0x21;
        m_pParamTypes = nullptr;
        m_nParamCount = 0;
    }
};

struct InlineEntry : Entry
{
    InlineEntry()
    {
        __readeflags();
        m_ParamVec.m_Memory.m_pMemory = nullptr;
        m_ParamVec.m_Memory.m_nAllocationCount = 0;
        m_ParamVec.m_Memory.m_nGrowSize = 0;
        m_ParamVec.m_Size = 0;
        m_pszFunction = nullptr;
        m_pszDescription = nullptr;
        m_pszReturnType = nullptr;
        m_pszArgTypes = nullptr;
        m_b28 = 1;
        m_bIsStatic = 0;
        m_nReturnType = 0x21;
        m_pParamTypes = nullptr;
        m_nParamCount = 0;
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

}

// @decomp va=0x140834fe0 symbol=GameRules_RegisterScriptFunctions_140834FE0 status=cleaned name=C_GameRules::RegisterScriptFunctions subsys=client_entities
extern "C" DECOMP_NOINLINE void GameRules_RegisterScriptFunctions_140834FE0(void* context)
{
    using namespace GameRulesScript;
    {
        static Entry entry;
        entry.m_pszDescription = "Is this a reloaded save game?";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "IsGameFromReload";
        entry.m_pszFunction = "Client_ScriptIsGameFromReload";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = (void*)&Callback_00_140845130;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    Register_14082DA70(g_Script_14D4D9700);
    Register_140830850(g_Script_14D4D9700);
    Register_140833EA0(g_Script_14D4D9700);
    Register_140834A00(g_Script_14D4D9700);
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "IsEnemyTeam";
        entry.m_pszFunction = "Client_Script_IsEnemyTeam";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "int teamNumber, int otherTeam";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 2);
        Append(entry.m_ParamVec, 5);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_01_1408450B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "IsFriendlyTeam";
        entry.m_pszFunction = "Client_Script_IsFriendlyTeam";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "int teamNumber, int otherTeam";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 2);
        Append(entry.m_ParamVec, 5);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_02_140845030;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "IsTeamCivil";
        entry.m_pszFunction = "Client_Script_IsTeamCivil";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "int teamNum";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_03_140844FA0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "IsTeamRabid";
        entry.m_pszFunction = "Client_Script_IsTeamRabid";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "int teamNum";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_04_140844F10;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Sets the current playlist";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "SetCurrentPlaylist";
        entry.m_pszFunction = "Client_SetCurrentPlaylist";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x22);
        entry.m_pAdapter = (void*)&Callback_05_140844E70;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    void* itemVM = g_Script_14D4D9700;
    {
        static InlineEntry entry;
        entry.m_pszDescription = "Clear set of cached item names per-type used for bot_loadout auto-complete";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "ClearItemTypes";
        entry.m_pszFunction = "ClearItemTypes";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = (void*)&Callback_06_1407AEC60;
        Register_141058EA0(itemVM, &entry, nullptr, false, false);
    }
    {
        static InlineEntry entry;
        entry.m_pszDescription = "Register an item type so the bot_loadout auto-complete knows about it";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "RegisterItemType";
        entry.m_pszFunction = "RegisterItemType";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 2);
        Append(entry.m_ParamVec, 5);
        Append(entry.m_ParamVec, 0x22);
        entry.m_pAdapter = (void*)&Callback_07_1407AEC60;
        Register_141058EA0(itemVM, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns the current party";
        entry.m_pszReturnType = "Party";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetParty";
        entry.m_pszFunction = "UIClientScript_GetParty";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_08_1407A7580;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "returns true if we are the leader of our party, or true if we aren't in a party";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "IsPartyLeader";
        entry.m_pszFunction = "UIClientScript_IsPartyLeader";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = (void*)&Callback_09_1407AA580;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "returns the number of players current in our party";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "GetPartySize";
        entry.m_pszFunction = "UIClientScript_GetPartySize";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_pAdapter = (void*)&Callback_10_1407AA4D0;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns the name of the party leader";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "GetPartyLeaderName";
        entry.m_pszFunction = "UIClientScript_GetPartyLeaderName";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0x22;
        entry.m_pAdapter = (void*)&Callback_11_1407AA450;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns the CommunityUserInfo for the specified hardware + userId";
        entry.m_pszScriptName = "GetUserInfo";
        entry.m_pszFunction = "UIClientScript_GetCommunityUserInfo";
        entry.m_pszReturnType = "CommunityUserInfo ornull";
        entry.m_pszArgTypes = "string, string";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_12_1407A79C0;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns the CommunityUserInfo for the local player";
        entry.m_pszScriptName = "GetMyUserInfo";
        entry.m_pszFunction = "UIClientScript_GetMyUserInfo";
        entry.m_pszReturnType = "CommunityUserInfo ornull";
        entry.m_pszArgTypes = "string, string";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_13_1407A7BA0;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if we're going to ATTEMPT to join it";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "JoinUserParty";
        entry.m_pszFunction = "SCRIPT_Party_JoinUserParty";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 3);
        Append(entry.m_ParamVec, 0x22);
        Append(entry.m_ParamVec, 0x22);
        void* vm = Append(entry.m_ParamVec, 6);
        entry.m_pAdapter = (void*)&Callback_14_1407A9750;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    Register_1408A36D0();
    {
        static Entry entry;
        entry.m_pszDescription = "Get the base, game mode name";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "GameRules_GetGameMode";
        entry.m_pszFunction = "Client_Script_GameRules_GetGameMode";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0x22;
        entry.m_pAdapter = (void*)&Callback_15_140844E10;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get a team's score, given a team index.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "GameRules_GetTeamScore";
        entry.m_pszFunction = "Client_Script_GameRules_GetTeamScore";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_16_140844D60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get a team's second score, given a team index.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "GameRules_GetTeamScore2";
        entry.m_pszFunction = "Client_Script_GameRules_GetTeamScore2";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_17_140844CB0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get a team's score, given a team index.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "GameRules_GetTeamKills";
        entry.m_pszFunction = "Client_Script_GameRules_GetTeamKills";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_18_140844C00;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get a team's score, given a team index.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "GameRules_GetTeamDeaths";
        entry.m_pszFunction = "Client_Script_GameRules_GetTeamDeaths";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_19_140844B50;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get a team's name, given a team index.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "GameRules_GetTeamName";
        entry.m_pszFunction = "Client_Script_GameRules_GetTeamName";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0x22;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_20_140844AE0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Returns true if the time limit should be enabled";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "GameRules_TimeLimitEnabled";
        entry.m_pszFunction = "Client_Script_GameRules_TimeLimitEnabled";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = (void*)&Callback_21_140844A90;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Returns true if the match can end";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "GameRules_AllowMatchEnd";
        entry.m_pszFunction = "Client_Script_GameRules_AllowMatchEnd";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = (void*)&Callback_22_140844A40;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Return the attacker that inflicted this damage";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetAttacker";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetAttacker";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0xd;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_23_1408449D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Return the entity that inflicted this damage (projectile, etc...)";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetInflictor";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetInflictor";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0xd;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_24_140844960;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Return the weapon that the attacker was using";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetWeapon";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetWeapon";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0xd;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_25_1408448F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Return whether this damage should force a kill";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetForceKill";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetForceKill";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_26_140844860;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Return the amount of damage";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetDamage";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetDamage";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_27_140844780;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Gets the scale that critical hit damage should be multiplied by.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetDamageCriticalHitScale";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetDamageCriticalHitScale";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_28_1408446A0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Gets the scale that damage to shields should be multiplied by";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetDamageShieldScale";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetDamageShieldScale";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_29_1408445C0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Gets the world position where the damage was dealt";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetDamagePosition";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetDamagePosition";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 3;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_30_1408444B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Get the section group being damaged";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetHitGroup";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetHitGroup";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_31_1408443D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Get the section being damaged";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetHitBox";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetHitBox";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_32_1408442F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Returns what death package you have set, if any.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetDeathPackage";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetDeathPackage";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0x22;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_33_140844250;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Gets the code damage type";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetDamageType";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetDamageType";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_34_140844170;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Gets the damage type that was set by script when firing the weapon.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetCustomDamageType";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetCustomDamageType";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_35_140844090;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Gets the damage source identifier that was set by script when this damage mechanism was created.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetDamageSourceIdentifier";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetDamageSourceIdentifier";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_36_140843FB0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Gets the view punch multiplier";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetViewPunchMultiplier";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetViewPunchMultiplier";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_37_140843F00;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Get the distance from where the bullet/projectile was fired.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetDistFromAttackOrigin";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetDistFromAttackOrigin";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_38_140843E20;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "If it's a radius damage, gives the distance from the center of the blast. Otherwise defaults to zero.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetDistFromExplosionCenter";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetDistFromExplosionCenter";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_39_140843D40;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Get damage force vector.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetDamageForce";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetDamageForce";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 3;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_40_140843C30;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Get damage direction vector.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetDamageForceDirection";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetDamageForceDirection";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 3;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_41_140843B20;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Checks if code is allowing this entity to ragdoll on death";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_IsRagdollAllowed";
        entry.m_pszFunction = "Client_Script_DamageInfo_IsRagdollAllowed";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_42_140843A90;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Get all DAMAGEFLAG_* flags.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetDamageFlags";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetDamageFlags";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_43_1408439B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Returns true if contains all given DAMAGEFLAG_* flags.";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_HasDamageFlags";
        entry.m_pszFunction = "Client_Script_DamageInfo_HasDamageFlags";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 2);
        Append(entry.m_ParamVec, 0x23);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_44_140843900;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Returns weapon name, even if weapon entity is gone";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_GetDamageWeaponName";
        entry.m_pszFunction = "Client_Script_DamageInfo_GetDamageWeaponName";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0x2a;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_45_140843840;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Returns if stats should be recorded for damage weapon";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_ShouldRecordStatsForWeapon";
        entry.m_pszFunction = "Client_Script_DamageInfo_ShouldRecordStatsForWeapon";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 0x23);
        entry.m_pAdapter = (void*)&Callback_46_1408437D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Stores text for damage diagnostics";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_Print";
        entry.m_pszFunction = "Client_Script_DamageInfo_Print";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 2);
        *reinterpret_cast<int*>(&context) = 0x23;
        Push_1401E9540(&entry.m_ParamVec, *reinterpret_cast<int*>(&context));
        *reinterpret_cast<int*>(&context) = 0x22;
        Push_1401E9540(&entry.m_ParamVec, *reinterpret_cast<int*>(&context));
        entry.m_pAdapter = (void*)&Callback_47_140843750;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Sets that damage was done for damage diagnostics";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_SetDidDamage";
        entry.m_pszFunction = "Client_Script_DamageInfo_SetDidDamage";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 2);
        *reinterpret_cast<int*>(&context) = 0x23;
        Push_1401E9540(&entry.m_ParamVec, *reinterpret_cast<int*>(&context));
        *reinterpret_cast<int*>(&context) = 5;
        Push_1401E9540(&entry.m_ParamVec, *reinterpret_cast<int*>(&context));
        entry.m_pAdapter = (void*)&Callback_48_140843750;
        Register_141058EA0(g_Script_14D4D9700, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.m_pszDescription = "Sets that damage was done for damage diagnostics";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszScriptName = "DamageInfo_FlagTypicalCase";
        entry.m_pszFunction = "Client_Script_DamageInfo_FlagTypicalCase";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.m_Memory.m_nGrowSize = 1;
        EnsureCapacity_140317430(&entry.m_ParamVec, 1);
        *reinterpret_cast<int*>(&context) = 0x23;
        Push_1401E9540(&entry.m_ParamVec, *reinterpret_cast<int*>(&context));
        entry.m_pAdapter = (void*)&Callback_49_140843750;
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
