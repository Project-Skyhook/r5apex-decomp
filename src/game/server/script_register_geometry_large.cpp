// @decomp-remove-flags /GT
// @decomp-flags /GA
// Squirrel registration of server geometry and trace helper script functions.
#include "tier0/platform.h"
#include "vscript/script_binding_entry.h"
#include <intrin.h>

namespace GeometryScript
{
extern "C" void Callback_1407AEC60();
extern "C" void Callback_1408ED9D0();
extern "C" void Callback_1408EDA10();
extern "C" void Callback_1408EDA50();
extern "C" void Callback_1408FA170();
extern "C" void Callback_1408FA280();
extern "C" void Callback_1408FA340();
extern "C" void Callback_140C7D800();
extern "C" void Callback_140C7D840();
extern "C" void Callback_140C7D880();
extern "C" void Callback_140C7D8C0();
extern "C" void Callback_140C7D900();
extern "C" void Callback_140C7D940();
extern "C" void Callback_140C7DA60();
extern "C" void Callback_140C7DAA0();
extern "C" void Callback_140C7DC70();
extern "C" void Callback_140C7DCB0();
extern "C" void Callback_140C7DCF0();
extern "C" void Callback_140C7DD30();
extern "C" void Callback_140C86790();
}

// @decomp va=0x140c4cc80 symbol=Script_RegisterGeometryFunctions status=cleaned name=Script_RegisterGeometryFunctions subsys=server_and_world
extern "C" void Script_RegisterGeometryFunctions(void* vm)
{
    using namespace GeometryScript;
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_nReturnType = 6;
        entry.m_pszDescription = "Check if two OBBs intersect";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "AABBIntersectsAABB";
        entry.m_pszFunction = "ScriptAABBIntersectsAABB";
        entry.m_nFlags = 0;
        entry.m_ParamVec.ReserveParameters(7);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_1408FA340;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Check if two OBBs intersect";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "OBBIntersectsOBB";
        entry.m_pszFunction = "ScriptOBBIntersectsOBB";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(9);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(1);
        entry.m_pAdapter = (void*)&Callback_1408FA280;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Do multiple LOS checks, early out if any return true. Runs on multiple threads";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = "....ii";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "starts array, ends array, ent ignoreEntity, TRACE_MASK_* mask, TRACE_COLLISION_GROUP_* group";
        entry.m_pszScriptName = "TraceLOSMultiple";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptTraceLOSMultiple )";
        entry.m_nReturnType = 6;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140C7D800;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Does a trace and returns struct of result values.";
        entry.m_pszReturnType = "TraceResults";
        entry.m_pszArgTypes = "vector startPos, vector endPos, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, entity tracingEntity = null";
        entry.m_pszScriptName = "TraceLine";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptTraceLine )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140C7D840;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Does a high-detail (per poly on static models) trace and returns struct of result values.";
        entry.m_pszReturnType = "TraceResults";
        entry.m_pszArgTypes = "vector startPos, vector endPos, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, entity tracingEntity = null";
        entry.m_pszScriptName = "TraceLineHighDetail";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptTraceLineHighDetail )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140C7D880;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Does a hull trace and returns table of result values. Default value of up is <0,0,1>";
        entry.m_pszReturnType = "TraceResults";
        entry.m_pszArgTypes = "vector startPos, vector endPos, vector hullMins, vector hullMaxs, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, vector upDir = null, entity tracingEntity = null";
        entry.m_pszScriptName = "TraceHull";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptTraceHull )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140C7D8C0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Does a hull trace and returns table of result values. Default value of up is <0,0,1>";
        entry.m_pszReturnType = "TraceResults";
        entry.m_pszArgTypes = "vector startPos, vector endPos, vector hullMins, vector hullMaxs, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, vector upDir = null, entity tracingEntity = null";
        entry.m_pszScriptName = "TraceHullEntsOnly";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptTraceHullEntsOnly )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140C7D900;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Does a trace and returns table of result values.";
        entry.m_pszReturnType = "TraceResults";
        entry.m_pszArgTypes = "vector startPos, vector endPos, int traceMask = 0";
        entry.m_pszScriptName = "TraceLineNoEnts";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptTraceLineNoEnts )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140C7D940;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Does a trace for the ping using the given trace mask and collision group none. Team is for friendly team checks that the ping ignores.";
        entry.m_pszReturnType = "TraceResults";
        entry.m_pszArgTypes = "entity player, float traceDist, int traceMask, int collGroup";
        entry.m_pszScriptName = "PingTraceForPlayer";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptPingTraceForPlayer )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140C7DA60;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "vector startPos, vector endPos, entity ignore, entity tracingEntity = null";
        entry.m_pszScriptName = "TraceLineSimple";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptTraceLineSimple )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140C7DAA0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "vector startPos, vector endPos, vector hullMin, vector hullMax, entity ignore, entity tracingEntity = null";
        entry.m_pszScriptName = "TraceHullSimple";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptTraceHullSimple )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140C7DC70;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Enable/Disable coordinate check on trace start/end positions";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DoTraceCoordCheck";
        entry.m_pszFunction = "ScriptDoTraceCoordCheck";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(1);
        entry.m_ParamVec.AddParameter(6);
        entry.m_pAdapter = (void*)&Callback_1407AEC60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Does a trace a returns all ents along a line";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "vector startPos, vector endPos, int traceMask = 0, int collisionGroup = 0, entity tracingEntity = null";
        entry.m_pszScriptName = "TraceGetEntsAlongLine";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptTraceGetEntsAlongLine )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140C7DCB0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CheckPassThroughDir";
        entry.m_pszFunction = "Script_CheckPassThroughDir";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(13);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_pAdapter = (void*)&Callback_140C86790;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Check if point is in front of line defined by point and direction";
        entry.m_ParamVec.m_Size = 0;
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsPointInFrontofLine";
        entry.m_pszFunction = "IsPointInFrontofLine";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_ParamVec.AddParameter(3);
        entry.m_pAdapter = (void*)&Callback_1408FA170;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Gets the distance in units of point p along path points";
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "array< vector > points, vector pos";
        entry.m_pszScriptName = "GetDistanceAlongPath";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptGetDistanceAlongPath )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_1408ED9D0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Returns a position that is the specified distance along path points";
        entry.m_pszReturnType = "vector";
        entry.m_pszArgTypes = "array< vector > points, float dist";
        entry.m_pszScriptName = "GetPointAtDistanceAlongPath";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptGetPointAtDistanceAlongPath )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_1408EDA10;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Returns the total length between path points";
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "array< vector > points";
        entry.m_pszScriptName = "GetPathLength";
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptGetPathLength )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_1408EDA50;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Returns an array of entities that are inside of a cone and visible to the apex";
        entry.m_pszReturnType = "array< VisibleEntityInCone >";
        entry.m_pszArgTypes = "vector coneApex, vector coneAxis, float coneHeight, float coneAngleToAxis, array< entity > ignoredEntities, int traceMask, int flags, entity antilagPlayer, entity weapon = null";
        entry.m_pszScriptName = "FindVisibleEntitiesInCone";
        entry.m_pszFunction = "SHARED_SCRIPT( FindVisibleEntitiesInCone_Script )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140C7DCF0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Check for vortexSphere collisions between two points";
        entry.m_pszReturnType = "VortexBulletHit ornull";
        entry.m_pszArgTypes = "entity attacker, vector startPos, vector endPos";
        entry.m_pszScriptName = reinterpret_cast<decltype(entry.m_pszScriptName)>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>("VortexBulletHitCheck"))));
        entry.m_pszFunction = "SHARED_SCRIPT( ScriptVortexBulletHitCheck )";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140C7DD30;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
}
