#include <intrin.h>
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"

namespace WaypointScript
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


struct VM { void* methods; void* vm; };
extern "C" VM* g_Script_14D4D9700;
extern "C" byte g_Waypoint_1423204B0[];
extern "C" byte g_Entity_141F30CF0[];
extern "C" void RegisterClass_141062CB0(void*, const char*, const char*, void*, void*);
extern "C" void Register_141058EA0(VM*, Entry*, void*, bool, bool);
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_1408FC510();
extern "C" void Callback_1408FC470();
extern "C" void Callback_1408FC430();
extern "C" void Callback_1408EBA50();
extern "C" void Callback_1408FC3F0();

static FORCEINLINE void Append(Arguments& args, int type)
{
    int index = args.count;
    s64 growth = s64(index + 1) - args.capacity;
    if (growth > 0)
        Grow_1401E9C50(&args, growth);
    u64 slot;
    _addcarry_u64(0, (s64)index, 0, &slot);
    ++args.count;
    args.memory[slot] = type;
}
}

// @decomp va=0x14087feb0 symbol=Client_RegisterPlayerWaypointScript status=cleaned name=Client_RegisterPlayerWaypointScript subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_RegisterPlayerWaypointScript()
{
    using namespace WaypointScript;
    VM* vm = g_Script_14D4D9700;
    RegisterClass_141062CB0(vm->vm, "ClientPlayerWaypoint", "wp", g_Waypoint_1423204B0, g_Entity_141F30CF0);
    {
        static Entry entry;
        entry.type = 13;
        entry.returnType = "entity";
        entry.args.count = 0;
        entry.help = "";
        entry.name = "GetFocusedWaypointEnt";
        entry.native = "Script_GetFocusedWaypointEnt";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.params = "";
        entry.paramCount = 0;
        entry.callback = Callback_1408FC510;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.params = "entity wp";
        entry.args.count = 0;
        entry.name = "SetFocusedWaypointForced";
        entry.native = "Script_SetFocusedWaypointForced";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_1408FC470;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.args.count = 0;
        entry.name = "SetFocusedWaypointForcedClear";
        entry.native = "Script_SetFocusedWaypointForcedClear";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "";
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_1408FC430;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Gets all the poi player waypoints within range of the player";
        entry.params = "";
        entry.returnType = "array< entity >";
        entry.flags = 0;
        entry.name = "GetNearbyPlayerWaypointPOIs";
        entry.native = "Script_GetNearbyPlayerWaypointPOIs";
        entry.paramCount = 0;
        entry.callback = Callback_1408EBA50;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Resets all the poi player waypoints to not visible";
        entry.args.count = 0;
        entry.name = "ResetWaypointVisibilities";
        entry.native = "Script_ResetWaypointVisibilities";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.callback = Callback_1408FC3F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
