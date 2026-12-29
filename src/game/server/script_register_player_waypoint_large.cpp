// @decomp-remove-flags /GT
// @decomp-flags /GA
// Squirrel registration of player waypoint entity script functions.
#include "tier0/platform.h"
#include <intrin.h>

namespace PlayerWaypointScript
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

struct Context
{
    void* vtable;
    void* vm;
};
extern "C" byte g_Waypoint_142391D40;
extern "C" byte g_Entity_1423A29D0;
extern "C" void RegisterClass_141062CB0(void*, const char*, const char*, void*, void*);
extern "C" Context* g_Script_14D4EA680;
extern "C" void Reserve_140317430(Arguments*, int);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_140C7C970();
extern "C" void Callback_140C8A450();
extern "C" void Callback_140C8A560();
extern "C" void Callback_140C8A660();
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[index] = value;
}
}

// @decomp va=0x140c0bb80 symbol=Script_RegisterPlayerWaypointFunctions status=cleaned name=Script_RegisterPlayerWaypointFunctions subsys=server_and_world
extern "C" void Script_RegisterPlayerWaypointFunctions()
{
    using namespace PlayerWaypointScript;
    Context* vm = g_Script_14D4EA680;
    RegisterClass_141062CB0(vm->vm, "ServerPlayerWaypoint", "wp", &g_Waypoint_142391D40, &g_Entity_1423A29D0);
    {
        static Entry entry;
        entry.type = 13;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "entity";
        entry.params = "int waypointType";
        entry.name = "CreatePlayerWaypoint";
        entry.native = "Script_CreatePlayerWaypoint";
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 5);
        entry.callback = Callback_140C8A660;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "int waypointType, int poiType, vector pos, entity ent, int teamNum, int priority, entity realmsEntity";
        entry.name = "CreatePlayerPOI";
        entry.native = "Script_CreatePlayerPOI";
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 7);
        Append(entry.args, 5);
        Append(entry.args, 5);
        Append(entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 5);
        Append(entry.args, 5);
        Append(entry.args, 13);
        entry.callback = Callback_140C8A560;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "entity";
        entry.params = "int waypointType, int poiType, vector pos, entity ent, int teamNum, int priority, entity realmsEntity";
        entry.name = "CreatePlayerPOIAndReturnEntity";
        entry.native = "Script_CreatePlayerPOIAndReturnEntity";
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 7);
        Append(entry.args, 5);
        Append(entry.args, 5);
        Append(entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 5);
        Append(entry.args, 5);
        Append(entry.args, 13);
        entry.callback = Callback_140C8A450;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        void* context = reinterpret_cast<void*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(vm))));
        static Entry entry;
        entry.help = "Gets all the poi clusters within a range of a position";
        entry.returnType = "array< WaypointClusterInfo >";
        entry.params = "vector nearbyPos, float maxClusterDist, int minClusterSize, int teamToIgnore";
        entry.name = "GetServerWaypointClusters";
        entry.native = "Script_GetServerWaypointClusters";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140C7C970;
        Register_141058EA0(context, &entry, nullptr, true, false);
    }
}
