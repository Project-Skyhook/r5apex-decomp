// @decomp-remove-flags /GT
// @decomp-flags /GA
// Squirrel registration of server NPC and AI utility script functions.
#include "tier0/platform.h"
#include "vscript/script_binding_entry.h"

namespace NPCScript
{
extern "C" void* g_Script_14D4EA680;
extern "C" void Callback_140D10730();
extern "C" void Callback_140D10770();
extern "C" void Callback_140D107B0();
extern "C" void Callback_140D107F0();
extern "C" void Callback_140D10830();
extern "C" void Callback_140D10870();
extern "C" void Callback_140D108B0();
extern "C" void Callback_140D108F0();
extern "C" void Callback_140D10930();
extern "C" void Callback_140D10970();
extern "C" void Callback_140D109B0();
extern "C" void Callback_140D10BA0();
extern "C" void Callback_140D10BE0();
extern "C" void Callback_140D10C40();
extern "C" void Callback_140D10CA0();
extern "C" void Callback_140D24D60();
extern "C" void Callback_140D24E20();
extern "C" void Callback_140D24E60();
extern "C" void Callback_140D24ED0();
extern "C" void Callback_140D24F60();
extern "C" void Callback_140D24FC0();
extern "C" void Callback_140D25040();
extern "C" void Callback_140D250A0();
extern "C" void Callback_140D25150();
extern "C" void Callback_140D25220();
extern "C" void Callback_140D25320();
extern "C" void Callback_140D25420();
extern "C" void Callback_140D254E0();
extern "C" void Callback_140D25550();
extern "C" void Callback_140D25600();
extern "C" void Callback_140D256B0();
extern "C" void Callback_140D25730();
extern "C" void Callback_140D257B0();
extern "C" void Callback_140D25860();
extern "C" void Callback_140D25980();
extern "C" void Callback_140D25A40();
extern "C" void Callback_140D25B90();
extern "C" void Callback_140D25C30();
extern "C" void Callback_140D25CC0();
extern "C" void Callback_140D25D40();
extern "C" void Callback_140D25DC0();
extern "C" void Callback_140D25E60();
extern "C" void Callback_140D25F20();
extern "C" void Callback_140D25FC0();
extern "C" void Callback_140D26020();
extern "C" void Callback_140D26070();
extern "C" void Callback_140D260C0();
extern "C" void Bind_140D10D00(ScriptRegistration::DefaultBinding*);

static FORCEINLINE void* Append(ScriptRegistration::ParamVec& args, int value)
{
    int index = args.m_Size;
    s64 extra = s64(index + 1) - args.m_Memory.m_nAllocationCount;
    if (extra > 0)
        UtlMem4_Grow(&args, extra);
    args.m_Size++;
    void* vm = g_Script_14D4EA680;
    args.m_Memory[index] = value;
    return vm;
}
}

// @decomp va=0x140cb8ef0 symbol=Script_RegisterNPCFunctions status=cleaned name=Script_RegisterNPCFunctions subsys=server_and_world
extern "C" void Script_RegisterNPCFunctions()
{
    using namespace NPCScript;
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Returns an arbitrary NPC that is selected i.e. npc_select";
        entry.m_pszScriptName = "GetSelectedNPC";
        entry.m_pszFunction = "GetSelectedNPC";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 1;
        entry.m_nReturnType = 13;
        entry.m_pAdapter = (void*)&Callback_140D260C0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Returns true if the map's AIN file is up-to-date.";
        entry.m_pszScriptName = "AINFileIsUpToDate";
        entry.m_pszFunction = "AINFileIsUpToDate";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = (void*)&Callback_140D26070;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Returns AIN file exists";
        entry.m_pszScriptName = "AINExists";
        entry.m_pszFunction = "AINExists";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = (void*)&Callback_140D26020;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Set the maximum distance for considering search paths";
        entry.m_pszScriptName = "NPCSetSearchPathUseDist";
        entry.m_pszFunction = "NPCSetSearchPathUseDist";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(1);
        void* vm = Append(entry.m_ParamVec, 1);
        entry.m_pAdapter = (void*)&Callback_140D25FC0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Get the maximum distance for considering search paths";
        entry.m_pszScriptName = "NPCGetSearchPathUseDist";
        entry.m_pszFunction = "NPCGetSearchPathUseDist";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 1;
        entry.m_pAdapter = (void*)&Callback_140D25F20;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Sets how long it takes AI cone to focus to values in weapon settings, and how much to increase cone by when not focused";
        entry.m_pszScriptName = "NPCSetAimConeFocusParams";
        entry.m_pszFunction = "NPCSetAimConeFocusParams";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(2);
        Append(entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 1);
        entry.m_pAdapter = (void*)&Callback_140D25E60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Sets how long it takes AI spread pattern to focus to values in weapon settings, and also for when the AI is not in players FOV, and multiplier for not in FOV";
        entry.m_pszScriptName = "NPCSetAimPatternFocusParams";
        entry.m_pszFunction = "NPCSetAimPatternFocusParams";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(3);
        Append(entry.m_ParamVec, 1);
        Append(entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 1);
        entry.m_pAdapter = (void*)&Callback_140D25DC0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Sets how long it takes AI to not see enemy before considering enemy to be reacquired. Set time to prevent reacquire if AI has been suppressing enemy";
        entry.m_pszScriptName = "NPCSetReacquireParams";
        entry.m_pszFunction = "NPCSetReacquireParams";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(2);
        Append(entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 1);
        entry.m_pAdapter = (void*)&Callback_140D25D40;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Sets distance and member percent fraction (0 - 1) for not using flanking";
        entry.m_pszScriptName = "NPCSetSquadNoFlankThreshold";
        entry.m_pszFunction = "NPCSetSquadNoFlankThreshold";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(3);
        Append(entry.m_ParamVec, 34);
        Append(entry.m_ParamVec, 1);
        void* vm = Append(entry.m_ParamVec, 1);
        entry.m_pAdapter = (void*)&Callback_140D25CC0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Creates an empty NPC Squad";
        entry.m_pszScriptName = "CreateNPCSquad";
        entry.m_pszFunction = "CreateNPCSquad";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(1);
        void* vm = Append(entry.m_ParamVec, 34);
        entry.m_pAdapter = (void*)&Callback_140D25C30;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Gets the nearest node to a position";
        entry.m_pszScriptName = "NavMeshNode_GetNearestNodeToPos";
        entry.m_pszFunction = "NavMeshNode_GetNearestNodeToPos";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.ReserveParameters(1);
        void* vm = Append(entry.m_ParamVec, 3);
        entry.m_pAdapter = (void*)&Callback_140D25B90;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Gets the best node in a wedge shape, taking distance from a given point into account, that has the given script data bits set";
        entry.m_pszScriptName = "NavMeshNode_GetBestNodeForPosInWedge";
        entry.m_pszFunction = "NavMeshNode_GetBestNodeForPosInWedge";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.ReserveParameters(8);
        Append(entry.m_ParamVec, 3);
        Append(entry.m_ParamVec, 3);
        Append(entry.m_ParamVec, 1);
        Append(entry.m_ParamVec, 1);
        Append(entry.m_ParamVec, 1);
        Append(entry.m_ParamVec, 1);
        Append(entry.m_ParamVec, 5);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_140D25A40;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Gets the best node closest to an origin, that has the given script data bits set";
        entry.m_pszScriptName = "NavMeshNode_GetBestNodeForPos";
        entry.m_pszFunction = "NavMeshNode_GetBestNodeForPos";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.ReserveParameters(3);
        Append(entry.m_ParamVec, 3);
        Append(entry.m_ParamVec, 5);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_140D25980;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_pszDescription = "Gets a list of valid data slots for the node in given range (dataSlotsCount slots starting from dataSlotsStart).";
        entry.m_pszReturnType = "array< int >";
        entry.m_pszArgTypes = "int nodeIndex, int dataSlotsStart, int dataSlotsCount";
        entry.m_pszScriptName = "NavmeshNode_GetValidDataSlots";
        entry.m_pszFunction = "NavmeshNode_GetValidDataSlots";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140D10730;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Gets the position of a node";
        entry.m_pszScriptName = "NavMeshNode_GetNodePos";
        entry.m_pszFunction = "NavMeshNode_GetNodePos";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 3;
        entry.m_ParamVec.ReserveParameters(1);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_140D25860;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Gets the number of nodes in the level";
        entry.m_pszScriptName = "NavMeshNode_GetNodeCount";
        entry.m_pszFunction = "NavMeshNode_GetNodeCount";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_pAdapter = (void*)&Callback_140D257B0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::DefaultBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Returns boolean data on an AI node at a given slot";
        entry.m_pszScriptName = "NavMeshNode_GetBooleanData";
        entry.m_pszFunction = "NavMeshNode_GetBooleanData";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(2);
        Append(entry.m_ParamVec, 5);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_140D25730;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Sets boolean data on an AI node at a given slot";
        entry.m_pszScriptName = "NavMeshNode_SetBooleanData";
        entry.m_pszFunction = "NavMeshNode_SetBooleanData";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(3);
        Append(entry.m_ParamVec, 5);
        Append(entry.m_ParamVec, 5);
        void* vm = Append(entry.m_ParamVec, 6);
        entry.m_pAdapter = (void*)&Callback_140D256B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Returns what the currently loaded AINs script version is";
        entry.m_pszScriptName = "GetAINScriptVersion";
        entry.m_pszFunction = "GetAINScriptVersion";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_pAdapter = (void*)&Callback_140D25600;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Sets what the currently loaded AINs script version is for later serialization to file";
        entry.m_pszScriptName = "SetAINScriptVersion";
        entry.m_pszFunction = "SetAINScriptVersion";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(1);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_140D25550;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Returns true if the map's navmesh is up-to-date.";
        entry.m_pszScriptName = "NavMesh_IsUpToDate";
        entry.m_pszFunction = "NavMesh_IsUpToDate";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = (void*)&Callback_140D254E0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_pszDescription = "Clamps a goal point to the NavMesh for a given AI. Uses AIs hull size as test extents";
        entry.m_pszReturnType = "vector ornull";
        entry.m_pszArgTypes = "vector pointToClamp, entity contextAI";
        entry.m_pszScriptName = "NavMesh_ClampPointForAI";
        entry.m_pszFunction = "NavMesh_ClampPointForAI";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140D10770;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_pszDescription = "Clamps a goal point to the NavMesh for a given AI. As extents increase in size more possible clamp positions become available, but too large and the clamped position may be very far from the original point";
        entry.m_pszReturnType = "vector ornull";
        entry.m_pszArgTypes = "vector pointToClamp, entity contextAI, vector extents";
        entry.m_pszScriptName = "NavMesh_ClampPointForAIWithExtents";
        entry.m_pszFunction = "NavMesh_ClampPointForAIWithExtents";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140D107B0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_pszDescription = "Clamps a goal point to the NavMesh for a given hull";
        entry.m_pszReturnType = "vector ornull";
        entry.m_pszArgTypes = "vector pointToClamp, int hull";
        entry.m_pszScriptName = "NavMesh_ClampPointForHull";
        entry.m_pszFunction = "NavMesh_ClampPointForHull";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140D107F0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_pszDescription = "Clamps a goal point to the NavMesh for a given hull. As extents increase in size more possible clamp positions become available, but too large and the clamped position may be very far from the original point";
        entry.m_pszReturnType = "vector ornull";
        entry.m_pszArgTypes = "vector pointToClamp, int hull, vector extents";
        entry.m_pszScriptName = "NavMesh_ClampPointForHullWithExtents";
        entry.m_pszFunction = "NavMesh_ClampPointForHullWithExtents";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140D10830;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_pszDescription = "Get nearby ground positions by following the NavMesh graph";
        entry.m_pszReturnType = "array< vector >";
        entry.m_pszArgTypes = "vector startPos, int hull, int numPositionsRequested";
        entry.m_pszScriptName = "NavMesh_GetNeighborPositions";
        entry.m_pszFunction = "NavMesh_GetNeighborPositions";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140D10870;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_pszDescription = "Get n ( < 64) ground positions around a spot within minDist and maxDist";
        entry.m_pszReturnType = "array< vector >";
        entry.m_pszArgTypes = "vector startPos, int hull, int numPositionsRequested, float minDist, float maxDist";
        entry.m_pszScriptName = "NavMesh_RandomPositions";
        entry.m_pszFunction = "NavMesh_RandomPositions";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140D108B0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_pszDescription = "Get upto n ground positions around a spot within minDist and maxDist. Gets center of random polygons";
        entry.m_pszReturnType = "array< vector >";
        entry.m_pszArgTypes = "vector startPos, int hull, int numPositionsRequested, float minDist, float maxDist";
        entry.m_pszScriptName = "NavMesh_RandomPositions_LargeArea";
        entry.m_pszFunction = "NavMesh_RandomPositions_LargeArea";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140D108F0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_pszDescription = "Finds a path from startPos to goalPos using the navmesh for hullType. If both ends are valid but no path exists, it returns the closest path found. Returns a result struct with the centers of the polygons of the path, which may not match the path an AI unit would take. Long paths may be truncated.";
        entry.m_pszReturnType = "NavMesh_FindMeshPath_Result";
        entry.m_pszArgTypes = "vector startPos, int hull, vector goalPos";
        entry.m_pszScriptName = "NavMesh_FindMeshPath";
        entry.m_pszFunction = "NavMesh_FindMeshPath";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140D10930;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Return if a position is reachable for an AI from it's current position. Only checks static pathing.";
        entry.m_pszScriptName = "NavMesh_IsPosReachableForAI";
        entry.m_pszFunction = "NavMesh_IsPosReachableForAI";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_ParamVec.ReserveParameters(2);
        Append(entry.m_ParamVec, 13);
        void* vm = Append(entry.m_ParamVec, 3);
        entry.m_pAdapter = (void*)&Callback_140D25420;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Get minimum bounds for a HULL type";
        entry.m_pszScriptName = "GetBoundsMin";
        entry.m_pszFunction = "ScriptGetBoundsMin";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 3;
        entry.m_ParamVec.ReserveParameters(1);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_140D25320;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Get maximum bounds for a HULL type";
        entry.m_pszScriptName = "GetBoundsMax";
        entry.m_pszFunction = "ScriptGetBoundsMax";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 3;
        entry.m_ParamVec.ReserveParameters(1);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_140D25220;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Gets the number of members in a squad";
        entry.m_pszScriptName = "GetNPCSquadSize";
        entry.m_pszFunction = "GetNPCSquadSize";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_ParamVec.ReserveParameters(1);
        void* vm = Append(entry.m_ParamVec, 34);
        entry.m_pAdapter = (void*)&Callback_140D25150;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Set squad mode";
        entry.m_pszScriptName = "SetNPCSquadMode";
        entry.m_pszFunction = "SetNPCSquadMode";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(2);
        Append(entry.m_ParamVec, 34);
        void* vm = Append(entry.m_ParamVec, 5);
        entry.m_pAdapter = (void*)&Callback_140D250A0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_pszDescription = "Get array of all NPCs of squad";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "string squadname";
        entry.m_pszScriptName = "GetNPCArrayBySquad";
        entry.m_pszFunction = "ScriptGetNPCArrayBySquad";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140D10970;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Get a dump of enemies from all teammate AI";
        entry.m_pszScriptName = "UpdateEnemyMemoryFromTeammates";
        entry.m_pszFunction = "UpdateEnemyMemoryFromTeammates";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(1);
        void* vm = Append(entry.m_ParamVec, 13);
        entry.m_pAdapter = (void*)&Callback_140D25040;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Get all enemy information within radius";
        entry.m_pszScriptName = "UpdateEnemyMemoryWithinRadius";
        entry.m_pszFunction = "UpdateEnemyMemoryWithinRadius";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(2);
        Append(entry.m_ParamVec, 13);
        void* vm = Append(entry.m_ParamVec, 1);
        entry.m_pAdapter = (void*)&Callback_140D24FC0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Enable or disable AI in the level";
        entry.m_pszScriptName = "SetEnableNPCs";
        entry.m_pszFunction = "SetEnableNPCs";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(1);
        void* vm = Append(entry.m_ParamVec, 6);
        entry.m_pAdapter = (void*)&Callback_140D24F60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Enable or disable pathing for collision of an entity";
        entry.m_pszScriptName = "ToggleNPCPathsForEntity";
        entry.m_pszFunction = "ToggleNPCPathsForEntity";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(2);
        Append(entry.m_ParamVec, 13);
        void* vm = Append(entry.m_ParamVec, 6);
        entry.m_pAdapter = (void*)&Callback_140D24ED0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Transition pathing from moving collision to end state of the moving collision or vice versa";
        entry.m_pszScriptName = "TransitionNPCPathsForEntity";
        entry.m_pszFunction = "TransitionNPCPathsForEntity";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_ParamVec.ReserveParameters(2);
        Append(entry.m_ParamVec, 13);
        void* vm = Append(entry.m_ParamVec, 6);
        entry.m_pAdapter = (void*)&Callback_140D24E60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Initialize distance to nearest hard point";
        entry.m_pszScriptName = "SkitSetDistancesToClosestHarpoints";
        entry.m_pszFunction = "AISkit_SetDistancesToClosestHardpoints";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = (void*)&Callback_140D24E20;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_pszDescription = "Get skit nodes sorted by nearest to average player position with some randomization";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetSkitNodeArray_NearPlayers";
        entry.m_pszFunction = "GetSkitNodeArray_NearPlayers";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140D109B0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_pszDescription = "Get skit nodes sorted by nearest to hardpoints with some randomization";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetSkitNodeArray_NearHardpoints";
        entry.m_pszFunction = "GetSkitNodeArray_NearHardpoints";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140D10BA0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_pszDescription = "Get skit nodes sorted by nearest to pos with some randomization";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "GetSkitNodeArray_NearPos";
        entry.m_pszFunction = "GetSkitNodeArray_NearPos";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140D10BE0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_pszDescription = "Create a known dangerous area that AI should avoid if necessary. The lifetime of the danger is tied to an entity";
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "entity lifetimeEnt, entity weaponOrProjectile, float radius, int safeTeam, bool affectsNormalArmor, bool affectsHeavyArmor";
        entry.m_pszScriptName = "AI_CreateDangerousArea";
        entry.m_pszFunction = "AI_CreateDangerousAreaScript";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140D10C40;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_pszDescription = "Same as AI_CreateDangerousArea except the origin is always in a single place";
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "entity lifetimeEnt, entity weaponOrProjectile, float radius, int safeTeam, bool affectsNormalArmor, bool affectsHeavyArmor, vector staticOrigin";
        entry.m_pszScriptName = "AI_CreateDangerousArea_Static";
        entry.m_pszFunction = "AI_CreateDangerousArea_StaticScript";
        entry.m_b28 = 0;
        entry.m_nFlags = 0;
        entry.m_pAdapter = (void*)&Callback_140D10CA0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static ScriptRegistration::RuntimeBinding entry;
        entry.m_ParamVec.m_Size = 0;
        entry.m_pszDescription = "Create dangerous area using damage def";
        entry.m_pszArgTypes = "int damageDef, entity lifetimeEnt, int safeTeam, bool affectsNormalArmor, bool affectsHeavyArmor";
        entry.m_pszScriptName = "AI_CreateDangerousArea_DamageDef";
        entry.m_pszFunction = "AI_CreateDangerousArea_DamageDef";
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_nFlags = 0;
        Bind_140D10D00(&entry);
        entry.m_pAdapter = (void*)&Callback_140D24D60;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
}
