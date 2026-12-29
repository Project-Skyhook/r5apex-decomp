// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine: Registers client grapple auto-aim functions with the script VM.
#include "tier0/platform.h"

namespace CombatScript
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
    byte flags;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type;
    Arguments args;
    void (*callback)();
};

extern "C" void Reserve_140317430(Arguments*, int);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_140A1D5A0();
extern "C" void Callback_140A1D500();
extern "C" void Register_141058EA0(void*, Entry*, void*, void*, bool);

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

// @decomp va=0x1409d8da0 symbol=GrappleAutoAim_RegisterScriptFunctions_1409D8DA0 status=cleaned name=Client_GrappleAutoAim_RegisterScriptFunctions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GrappleAutoAim_RegisterScriptFunctions_1409D8DA0(void* vm)
{
    using namespace CombatScript;
    {
        static Entry entry;
        entry.type = 6;
        entry.args.count = 0;
        entry.help = "Returns true if the given entity is marked as a grapple auto-aim target.";
        entry.returnType = "bool";
        entry.params = "entity target";
        entry.name = "GrappleAutoAim_IsTarget";
        entry.native = "Client_GrappleAutoAim_IsTarget";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140A1D5A0;
        Register_141058EA0(vm, &entry, nullptr, nullptr, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Searches for the closest, grapple auto-aim target. Returns null if not found.";
        entry.returnType = "entity";
        entry.params = "entity player";
        entry.name = "GrappleAutoAim_FindTarget";
        entry.native = "Client_GrappleAutoAim_FindTargetScript";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140A1D500;
        Register_141058EA0(vm, &entry, nullptr, nullptr, false);
    }
}
