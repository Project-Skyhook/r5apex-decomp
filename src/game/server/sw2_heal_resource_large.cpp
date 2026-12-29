// Server script register healing functions.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>

namespace HealingScript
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

extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_140D12670();
extern "C" void Callback_140D125F0();
extern "C" void Callback_140D124D0();
extern "C" void* g_ServerVM_14D4EA680;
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

// @decomp va=0x140d0baf0 symbol=Script_RegisterHealingFunctions status=cleaned name=Script_RegisterHealingFunctions subsys=server_and_world
extern "C" DECOMP_NOINLINE void Script_RegisterHealingFunctions()
{
    using namespace HealingScript;
    void* vm = g_ServerVM_14D4EA680;
    {
        static Entry entry;
        entry.type = 5;
        entry.help = "Adds a heal resource to an entity. Returns a unique handle to the heal resource if it was successfully added. Returns ENTITY_HEAL_RESOURCE_INVALID if code could not allocate a new heal resource.";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "entity ent, float duration, float healRatePerSecond, float delay, string refName, entity healSource";
        entry.name = "EntityHealResource_Add";
        entry.native = "Script_EntityHealResource_Add";
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 6);
        Append(entry.args, 13);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 34);
        Append(entry.args, 13);
        entry.callback = Callback_140D12670;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Removes a heal resource from an entity.";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "entity ent, int handle";
        entry.name = "EntityHealResource_Remove";
        entry.native = "Script_EntityHealResource_Remove";
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 5);
        entry.callback = Callback_140D125F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Gets the remaining heal value from a heal resource for an entity.";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "entity ent, int handle";
        entry.name = "EntityHealResource_GetRemainingHeals";
        entry.native = "Script_EntityHealResource_GetRemainingHeals";
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 5);
        entry.callback = Callback_140D124D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
