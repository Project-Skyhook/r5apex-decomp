// @decomp-remove-flags /GT
// @decomp-flags /GA
// Squirrel registration of player waypoint entity script functions.
#include "tier0/platform.h"
#include "vscript/script_binding_entry.h"
#include <intrin.h>

namespace PlayerWaypointScript
{
struct Context
{
    void* vtable;
    void* vm;
};
extern "C" byte g_Waypoint_142391D40;
extern "C" byte g_Entity_1423A29D0;
extern "C" void RegisterClass_141062CB0(void*, const char*, const char*, void*, void*);
extern "C" Context* g_Script_14D4EA680;
extern "C" void Callback_140C7C970();
extern "C" void Callback_140C8A450();
extern "C" void Callback_140C8A560();
extern "C" void Callback_140C8A660();
}

// @decomp va=0x140c0bb80 symbol=Script_RegisterPlayerWaypointFunctions status=cleaned name=Script_RegisterPlayerWaypointFunctions subsys=server_and_world
extern "C" void Script_RegisterPlayerWaypointFunctions()
{
    using namespace PlayerWaypointScript;
    Context* vm = g_Script_14D4EA680;
    RegisterClass_141062CB0(vm->vm, "ServerPlayerWaypoint", "wp", &g_Waypoint_142391D40, &g_Entity_1423A29D0);
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_nReturnType = 13;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "entity";
        entry.m_pszArgTypes = "int waypointType";
        entry.m_pszScriptName = "CreatePlayerWaypoint";
        entry.m_pszFunction = "Script_CreatePlayerWaypoint";
        entry.m_nFlags = 0;
        entry.m_ParamVec.ReserveParameters(1);
        entry.m_ParamVec.AddParameter(5);
        entry.m_pAdapter = (void*)&Callback_140C8A660;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "int waypointType, int poiType, vector pos, entity ent, int teamNum, int priority, entity realmsEntity";
        entry.m_pszScriptName = "CreatePlayerPOI";
        entry.m_pszFunction = "Script_CreatePlayerPOI";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(7);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(13);
        entry.m_pAdapter = (void*)&Callback_140C8A560;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "entity";
        entry.m_pszArgTypes = "int waypointType, int poiType, vector pos, entity ent, int teamNum, int priority, entity realmsEntity";
        entry.m_pszScriptName = "CreatePlayerPOIAndReturnEntity";
        entry.m_pszFunction = "Script_CreatePlayerPOIAndReturnEntity";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 13;
        entry.m_ParamVec.ReserveParameters(7);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(5);
        entry.m_ParamVec.AddParameter(13);
        entry.m_pAdapter = (void*)&Callback_140C8A450;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        void* context = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(vm))));
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Gets all the poi clusters within a range of a position";
        entry.m_pszReturnType = "array< WaypointClusterInfo >";
        entry.m_pszArgTypes = "vector nearbyPos, float maxClusterDist, int minClusterSize, int teamToIgnore";
        entry.m_pszScriptName = "GetServerWaypointClusters";
        entry.m_pszFunction = "Script_GetServerWaypointClusters";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140C7C970;
        Register_141058EA0(context, &entry, nullptr, true, false);
    }
}
