// Server spawner registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"

namespace SpawnerScript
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
    int type = 33;
    Arguments args;
    void (*callback)();
};

extern "C" void* g_ServerVM_14D4EA680;
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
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

extern "C" void Callback_140E5D0E0();
extern "C" void Callback_140E5D280();
extern "C" void Callback_140E67F40();

// @decomp va=0x140e0bde0 symbol=RegisterSpawner_140E0BDE0 status=cleaned name=RegisterSpawner subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterSpawner_140E0BDE0()
{
    using namespace SpawnerScript;
    void* vm = g_ServerVM_14D4EA680;
    {
        static Entry entry;
        entry.flags = 0;
        entry.help = "Get array of spawners matching a class name";
        entry.returnType = "array< entity >";
        entry.params = "string name";
        entry.name = "GetSpawnerArrayByClassName";
        entry.native = "GetSpawnerArrayByClassName";
        entry.paramCount = 0;
        entry.callback = Callback_140E5D0E0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Get array of spawners matching a script name";
        entry.returnType = "array< entity >";
        entry.params = "string name";
        entry.flags = 0;
        entry.name = "GetSpawnerArrayByScriptName";
        entry.native = "GetSpawnerArrayByScriptName";
        entry.paramCount = 0;
        entry.callback = Callback_140E5D280;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Get spawner matching the given script name. It will script error if no spawner is found or more than one entity is found.";
        entry.name = "GetSpawnerByScriptName";
        entry.native = "GetSpawnerByScriptName";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 34);
        entry.callback = Callback_140E67F40;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
