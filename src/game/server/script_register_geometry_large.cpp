// @decomp-remove-flags /GT
// @decomp-flags /GA
// Squirrel registration of server geometry and trace helper script functions.
#include "tier0/platform.h"
#include <intrin.h>

namespace GeometryScript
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

extern "C" void Reserve_140317430(Arguments*, int);
extern "C" void Grow_1401E9C50(Arguments*, s64);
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

// @decomp va=0x140c4cc80 symbol=Script_RegisterGeometryFunctions status=cleaned name=Script_RegisterGeometryFunctions subsys=server_and_world
extern "C" void Script_RegisterGeometryFunctions(void* vm)
{
    using namespace GeometryScript;
    {
        static Entry entry;
        entry.type = 6;
        entry.help = "Check if two OBBs intersect";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "AABBIntersectsAABB";
        entry.native = "ScriptAABBIntersectsAABB";
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 7);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 1);
        entry.callback = Callback_1408FA340;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Check if two OBBs intersect";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "OBBIntersectsOBB";
        entry.native = "ScriptOBBIntersectsOBB";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 9);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 1);
        entry.callback = Callback_1408FA280;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Do multiple LOS checks, early out if any return true. Runs on multiple threads";
        entry.args.count = 0;
        entry.signature = "....ii";
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "bool";
        entry.params = "starts array, ends array, ent ignoreEntity, TRACE_MASK_* mask, TRACE_COLLISION_GROUP_* group";
        entry.name = "TraceLOSMultiple";
        entry.native = "SHARED_SCRIPT( ScriptTraceLOSMultiple )";
        entry.type = 6;
        entry.paramCount = 0;
        entry.callback = Callback_140C7D800;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Does a trace and returns struct of result values.";
        entry.returnType = "TraceResults";
        entry.params = "vector startPos, vector endPos, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, entity tracingEntity = null";
        entry.name = "TraceLine";
        entry.native = "SHARED_SCRIPT( ScriptTraceLine )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140C7D840;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Does a high-detail (per poly on static models) trace and returns struct of result values.";
        entry.returnType = "TraceResults";
        entry.params = "vector startPos, vector endPos, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, entity tracingEntity = null";
        entry.name = "TraceLineHighDetail";
        entry.native = "SHARED_SCRIPT( ScriptTraceLineHighDetail )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140C7D880;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Does a hull trace and returns table of result values. Default value of up is <0,0,1>";
        entry.returnType = "TraceResults";
        entry.params = "vector startPos, vector endPos, vector hullMins, vector hullMaxs, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, vector upDir = null, entity tracingEntity = null";
        entry.name = "TraceHull";
        entry.native = "SHARED_SCRIPT( ScriptTraceHull )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140C7D8C0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Does a hull trace and returns table of result values. Default value of up is <0,0,1>";
        entry.returnType = "TraceResults";
        entry.params = "vector startPos, vector endPos, vector hullMins, vector hullMaxs, var ignoreEntOrArrayOfEnts = null, int traceMask = 0, int collisionGroup = 0, vector upDir = null, entity tracingEntity = null";
        entry.name = "TraceHullEntsOnly";
        entry.native = "SHARED_SCRIPT( ScriptTraceHullEntsOnly )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140C7D900;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Does a trace and returns table of result values.";
        entry.returnType = "TraceResults";
        entry.params = "vector startPos, vector endPos, int traceMask = 0";
        entry.name = "TraceLineNoEnts";
        entry.native = "SHARED_SCRIPT( ScriptTraceLineNoEnts )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140C7D940;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Does a trace for the ping using the given trace mask and collision group none. Team is for friendly team checks that the ping ignores.";
        entry.returnType = "TraceResults";
        entry.params = "entity player, float traceDist, int traceMask, int collGroup";
        entry.name = "PingTraceForPlayer";
        entry.native = "SHARED_SCRIPT( ScriptPingTraceForPlayer )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140C7DA60;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "float";
        entry.params = "vector startPos, vector endPos, entity ignore, entity tracingEntity = null";
        entry.name = "TraceLineSimple";
        entry.native = "SHARED_SCRIPT( ScriptTraceLineSimple )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140C7DAA0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "float";
        entry.params = "vector startPos, vector endPos, vector hullMin, vector hullMax, entity ignore, entity tracingEntity = null";
        entry.name = "TraceHullSimple";
        entry.native = "SHARED_SCRIPT( ScriptTraceHullSimple )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140C7DC70;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Enable/Disable coordinate check on trace start/end positions";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "DoTraceCoordCheck";
        entry.native = "ScriptDoTraceCoordCheck";
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 6);
        entry.callback = Callback_1407AEC60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Does a trace a returns all ents along a line";
        entry.returnType = "array< entity >";
        entry.params = "vector startPos, vector endPos, int traceMask = 0, int collisionGroup = 0, entity tracingEntity = null";
        entry.name = "TraceGetEntsAlongLine";
        entry.native = "SHARED_SCRIPT( ScriptTraceGetEntsAlongLine )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140C7DCB0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "CheckPassThroughDir";
        entry.native = "Script_CheckPassThroughDir";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 3);
        Append(entry.args, 3);
        entry.callback = Callback_140C86790;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Check if point is in front of line defined by point and direction";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.name = "IsPointInFrontofLine";
        entry.native = "IsPointInFrontofLine";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 3);
        Append(entry.args, 3);
        entry.callback = Callback_1408FA170;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Gets the distance in units of point p along path points";
        entry.returnType = "float";
        entry.params = "array< vector > points, vector pos";
        entry.name = "GetDistanceAlongPath";
        entry.native = "SHARED_SCRIPT( ScriptGetDistanceAlongPath )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_1408ED9D0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Returns a position that is the specified distance along path points";
        entry.returnType = "vector";
        entry.params = "array< vector > points, float dist";
        entry.name = "GetPointAtDistanceAlongPath";
        entry.native = "SHARED_SCRIPT( ScriptGetPointAtDistanceAlongPath )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_1408EDA10;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Returns the total length between path points";
        entry.returnType = "float";
        entry.params = "array< vector > points";
        entry.name = "GetPathLength";
        entry.native = "SHARED_SCRIPT( ScriptGetPathLength )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_1408EDA50;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Returns an array of entities that are inside of a cone and visible to the apex";
        entry.returnType = "array< VisibleEntityInCone >";
        entry.params = "vector coneApex, vector coneAxis, float coneHeight, float coneAngleToAxis, array< entity > ignoredEntities, int traceMask, int flags, entity antilagPlayer, entity weapon = null";
        entry.name = "FindVisibleEntitiesInCone";
        entry.native = "SHARED_SCRIPT( FindVisibleEntitiesInCone_Script )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140C7DCF0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Check for vortexSphere collisions between two points";
        entry.returnType = "VortexBulletHit ornull";
        entry.params = "entity attacker, vector startPos, vector endPos";
        entry.name = reinterpret_cast<decltype(entry.name)>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>("VortexBulletHitCheck"))));
        entry.native = "SHARED_SCRIPT( ScriptVortexBulletHitCheck )";
        entry.flags = 0;
        entry.paramCount = 0;
        entry.callback = Callback_140C7DD30;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
}
