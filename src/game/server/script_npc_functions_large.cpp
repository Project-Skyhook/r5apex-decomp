// @decomp-remove-flags /GT
// @decomp-flags /GA
// Squirrel registration of server NPC and AI utility script functions.
#include "tier0/platform.h"

namespace NPCScript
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

extern "C" void* g_Script_14D4EA680;
extern "C" void Reserve_140317430(Arguments*, int);
extern "C" void Grow_1401E9C50(Arguments*, s64);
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
extern "C" void Bind_140D10D00(Entry*);
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void* Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    void* vm = g_Script_14D4EA680;
    args.memory[index] = value;
    return vm;
}
}

// @decomp va=0x140cb8ef0 symbol=Script_RegisterNPCFunctions status=cleaned name=Script_RegisterNPCFunctions subsys=server_and_world
extern "C" void Script_RegisterNPCFunctions()
{
    using namespace NPCScript;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns an arbitrary NPC that is selected i.e. npc_select";
        entry.name = "GetSelectedNPC";
        entry.native = "GetSelectedNPC";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 1;
        entry.type = 13;
        entry.callback = Callback_140D260C0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns true if the map's AIN file is up-to-date.";
        entry.name = "AINFileIsUpToDate";
        entry.native = "AINFileIsUpToDate";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Callback_140D26070;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns AIN file exists";
        entry.name = "AINExists";
        entry.native = "AINExists";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Callback_140D26020;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Set the maximum distance for considering search paths";
        entry.name = "NPCSetSearchPathUseDist";
        entry.native = "NPCSetSearchPathUseDist";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 1);
        entry.callback = Callback_140D25FC0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Get the maximum distance for considering search paths";
        entry.name = "NPCGetSearchPathUseDist";
        entry.native = "NPCGetSearchPathUseDist";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.callback = Callback_140D25F20;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Sets how long it takes AI cone to focus to values in weapon settings, and how much to increase cone by when not focused";
        entry.name = "NPCSetAimConeFocusParams";
        entry.native = "NPCSetAimConeFocusParams";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 1);
        void* vm = Append(entry.args, 1);
        entry.callback = Callback_140D25E60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Sets how long it takes AI spread pattern to focus to values in weapon settings, and also for when the AI is not in players FOV, and multiplier for not in FOV";
        entry.name = "NPCSetAimPatternFocusParams";
        entry.native = "NPCSetAimPatternFocusParams";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 1);
        Append(entry.args, 1);
        void* vm = Append(entry.args, 1);
        entry.callback = Callback_140D25DC0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Sets how long it takes AI to not see enemy before considering enemy to be reacquired. Set time to prevent reacquire if AI has been suppressing enemy";
        entry.name = "NPCSetReacquireParams";
        entry.native = "NPCSetReacquireParams";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 1);
        void* vm = Append(entry.args, 1);
        entry.callback = Callback_140D25D40;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Sets distance and member percent fraction (0 - 1) for not using flanking";
        entry.name = "NPCSetSquadNoFlankThreshold";
        entry.native = "NPCSetSquadNoFlankThreshold";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 34);
        Append(entry.args, 1);
        void* vm = Append(entry.args, 1);
        entry.callback = Callback_140D25CC0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Creates an empty NPC Squad";
        entry.name = "CreateNPCSquad";
        entry.native = "CreateNPCSquad";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 34);
        entry.callback = Callback_140D25C30;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Gets the nearest node to a position";
        entry.name = "NavMeshNode_GetNearestNodeToPos";
        entry.native = "NavMeshNode_GetNearestNodeToPos";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 3);
        entry.callback = Callback_140D25B90;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Gets the best node in a wedge shape, taking distance from a given point into account, that has the given script data bits set";
        entry.name = "NavMeshNode_GetBestNodeForPosInWedge";
        entry.native = "NavMeshNode_GetBestNodeForPosInWedge";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 8);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 5);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_140D25A40;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Gets the best node closest to an origin, that has the given script data bits set";
        entry.name = "NavMeshNode_GetBestNodeForPos";
        entry.native = "NavMeshNode_GetBestNodeForPos";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 5);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_140D25980;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Gets a list of valid data slots for the node in given range (dataSlotsCount slots starting from dataSlotsStart).";
        entry.returnType = "array< int >";
        entry.params = "int nodeIndex, int dataSlotsStart, int dataSlotsCount";
        entry.name = "NavmeshNode_GetValidDataSlots";
        entry.native = "NavmeshNode_GetValidDataSlots";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140D10730;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Gets the position of a node";
        entry.name = "NavMeshNode_GetNodePos";
        entry.native = "NavMeshNode_GetNodePos";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 3;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_140D25860;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Gets the number of nodes in the level";
        entry.name = "NavMeshNode_GetNodeCount";
        entry.native = "NavMeshNode_GetNodeCount";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.callback = Callback_140D257B0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns boolean data on an AI node at a given slot";
        entry.name = "NavMeshNode_GetBooleanData";
        entry.native = "NavMeshNode_GetBooleanData";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 5);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_140D25730;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Sets boolean data on an AI node at a given slot";
        entry.name = "NavMeshNode_SetBooleanData";
        entry.native = "NavMeshNode_SetBooleanData";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 5);
        Append(entry.args, 5);
        void* vm = Append(entry.args, 6);
        entry.callback = Callback_140D256B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Returns what the currently loaded AINs script version is";
        entry.name = "GetAINScriptVersion";
        entry.native = "GetAINScriptVersion";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.callback = Callback_140D25600;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Sets what the currently loaded AINs script version is for later serialization to file";
        entry.name = "SetAINScriptVersion";
        entry.native = "SetAINScriptVersion";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_140D25550;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Returns true if the map's navmesh is up-to-date.";
        entry.name = "NavMesh_IsUpToDate";
        entry.native = "NavMesh_IsUpToDate";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.callback = Callback_140D254E0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Clamps a goal point to the NavMesh for a given AI. Uses AIs hull size as test extents";
        entry.returnType = "vector ornull";
        entry.params = "vector pointToClamp, entity contextAI";
        entry.name = "NavMesh_ClampPointForAI";
        entry.native = "NavMesh_ClampPointForAI";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140D10770;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Clamps a goal point to the NavMesh for a given AI. As extents increase in size more possible clamp positions become available, but too large and the clamped position may be very far from the original point";
        entry.returnType = "vector ornull";
        entry.params = "vector pointToClamp, entity contextAI, vector extents";
        entry.name = "NavMesh_ClampPointForAIWithExtents";
        entry.native = "NavMesh_ClampPointForAIWithExtents";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140D107B0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Clamps a goal point to the NavMesh for a given hull";
        entry.returnType = "vector ornull";
        entry.params = "vector pointToClamp, int hull";
        entry.name = "NavMesh_ClampPointForHull";
        entry.native = "NavMesh_ClampPointForHull";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140D107F0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Clamps a goal point to the NavMesh for a given hull. As extents increase in size more possible clamp positions become available, but too large and the clamped position may be very far from the original point";
        entry.returnType = "vector ornull";
        entry.params = "vector pointToClamp, int hull, vector extents";
        entry.name = "NavMesh_ClampPointForHullWithExtents";
        entry.native = "NavMesh_ClampPointForHullWithExtents";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140D10830;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Get nearby ground positions by following the NavMesh graph";
        entry.returnType = "array< vector >";
        entry.params = "vector startPos, int hull, int numPositionsRequested";
        entry.name = "NavMesh_GetNeighborPositions";
        entry.native = "NavMesh_GetNeighborPositions";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140D10870;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Get n ( < 64) ground positions around a spot within minDist and maxDist";
        entry.returnType = "array< vector >";
        entry.params = "vector startPos, int hull, int numPositionsRequested, float minDist, float maxDist";
        entry.name = "NavMesh_RandomPositions";
        entry.native = "NavMesh_RandomPositions";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140D108B0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Get upto n ground positions around a spot within minDist and maxDist. Gets center of random polygons";
        entry.returnType = "array< vector >";
        entry.params = "vector startPos, int hull, int numPositionsRequested, float minDist, float maxDist";
        entry.name = "NavMesh_RandomPositions_LargeArea";
        entry.native = "NavMesh_RandomPositions_LargeArea";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140D108F0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Finds a path from startPos to goalPos using the navmesh for hullType. If both ends are valid but no path exists, it returns the closest path found. Returns a result struct with the centers of the polygons of the path, which may not match the path an AI unit would take. Long paths may be truncated.";
        entry.returnType = "NavMesh_FindMeshPath_Result";
        entry.params = "vector startPos, int hull, vector goalPos";
        entry.name = "NavMesh_FindMeshPath";
        entry.native = "NavMesh_FindMeshPath";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140D10930;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Return if a position is reachable for an AI from it's current position. Only checks static pathing.";
        entry.name = "NavMesh_IsPosReachableForAI";
        entry.native = "NavMesh_IsPosReachableForAI";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        void* vm = Append(entry.args, 3);
        entry.callback = Callback_140D25420;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Get minimum bounds for a HULL type";
        entry.name = "GetBoundsMin";
        entry.native = "ScriptGetBoundsMin";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 3;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_140D25320;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Get maximum bounds for a HULL type";
        entry.name = "GetBoundsMax";
        entry.native = "ScriptGetBoundsMax";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 3;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_140D25220;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Gets the number of members in a squad";
        entry.name = "GetNPCSquadSize";
        entry.native = "GetNPCSquadSize";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 34);
        entry.callback = Callback_140D25150;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Set squad mode";
        entry.name = "SetNPCSquadMode";
        entry.native = "SetNPCSquadMode";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 34);
        void* vm = Append(entry.args, 5);
        entry.callback = Callback_140D250A0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Get array of all NPCs of squad";
        entry.returnType = "array< entity >";
        entry.params = "string squadname";
        entry.name = "GetNPCArrayBySquad";
        entry.native = "ScriptGetNPCArrayBySquad";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140D10970;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Get a dump of enemies from all teammate AI";
        entry.name = "UpdateEnemyMemoryFromTeammates";
        entry.native = "UpdateEnemyMemoryFromTeammates";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 13);
        entry.callback = Callback_140D25040;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Get all enemy information within radius";
        entry.name = "UpdateEnemyMemoryWithinRadius";
        entry.native = "UpdateEnemyMemoryWithinRadius";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        void* vm = Append(entry.args, 1);
        entry.callback = Callback_140D24FC0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Enable or disable AI in the level";
        entry.name = "SetEnableNPCs";
        entry.native = "SetEnableNPCs";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 6);
        entry.callback = Callback_140D24F60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Enable or disable pathing for collision of an entity";
        entry.name = "ToggleNPCPathsForEntity";
        entry.native = "ToggleNPCPathsForEntity";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        void* vm = Append(entry.args, 6);
        entry.callback = Callback_140D24ED0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Transition pathing from moving collision to end state of the moving collision or vice versa";
        entry.name = "TransitionNPCPathsForEntity";
        entry.native = "TransitionNPCPathsForEntity";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        void* vm = Append(entry.args, 6);
        entry.callback = Callback_140D24E60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Initialize distance to nearest hard point";
        entry.name = "SkitSetDistancesToClosestHarpoints";
        entry.native = "AISkit_SetDistancesToClosestHardpoints";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_140D24E20;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Get skit nodes sorted by nearest to average player position with some randomization";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.name = "GetSkitNodeArray_NearPlayers";
        entry.native = "GetSkitNodeArray_NearPlayers";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140D109B0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Get skit nodes sorted by nearest to hardpoints with some randomization";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.name = "GetSkitNodeArray_NearHardpoints";
        entry.native = "GetSkitNodeArray_NearHardpoints";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140D10BA0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Get skit nodes sorted by nearest to pos with some randomization";
        entry.returnType = "array< entity >";
        entry.params = "";
        entry.name = "GetSkitNodeArray_NearPos";
        entry.native = "GetSkitNodeArray_NearPos";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140D10BE0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Create a known dangerous area that AI should avoid if necessary. The lifetime of the danger is tied to an entity";
        entry.returnType = "void";
        entry.params = "entity lifetimeEnt, entity weaponOrProjectile, float radius, int safeTeam, bool affectsNormalArmor, bool affectsHeavyArmor";
        entry.name = "AI_CreateDangerousArea";
        entry.native = "AI_CreateDangerousAreaScript";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140D10C40;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static RuntimeEntry entry;
        entry.help = "Same as AI_CreateDangerousArea except the origin is always in a single place";
        entry.returnType = "void";
        entry.params = "entity lifetimeEnt, entity weaponOrProjectile, float radius, int safeTeam, bool affectsNormalArmor, bool affectsHeavyArmor, vector staticOrigin";
        entry.name = "AI_CreateDangerousArea_Static";
        entry.native = "AI_CreateDangerousArea_StaticScript";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140D10CA0;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, true, false);
    }
    {
        static RuntimeEntry entry;
        entry.args.count = 0;
        entry.help = "Create dangerous area using damage def";
        entry.params = "int damageDef, entity lifetimeEnt, int safeTeam, bool affectsNormalArmor, bool affectsHeavyArmor";
        entry.name = "AI_CreateDangerousArea_DamageDef";
        entry.native = "AI_CreateDangerousArea_DamageDef";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.paramCount = 0;
        Bind_140D10D00(&entry);
        entry.callback = Callback_140D24D60;
        Register_141058EA0(g_Script_14D4EA680, &entry, nullptr, false, false);
    }
}
