// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine game/shared: GrappleAutoAim_RegisterScriptFunctions implementation.
#include "tier0/platform.h"

namespace ServerGrappleAutoAimScript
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

extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_140FE36F0();
extern "C" void Callback_140FE3690();
extern "C" void Callback_140FE3600();
extern "C" void Callback_140FE3550();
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

// @decomp va=0x140fa05c0 symbol=GrappleAutoAim_RegisterScriptFunctions_140FA05C0 status=cleaned name=GrappleAutoAim_RegisterScriptFunctions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GrappleAutoAim_RegisterScriptFunctions_140FA05C0(void* vm)
{
    using namespace ServerGrappleAutoAimScript;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Mark given entity as a target for grapple auto-aim.";
        entry.signature = nullptr;
        entry.code = 0;
        entry.type = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "entity target";
        entry.name = "GrappleAutoAim_AddTarget";
        entry.native = "GrappleAutoAim_AddTarget";
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE36F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Unmark given entity as a target for grapple auto-aim.";
        entry.signature = nullptr;
        entry.name = "GrappleAutoAim_RemoveTarget";
        entry.native = "GrappleAutoAim_RemoveTarget";
        entry.code = 0;
        entry.type = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "entity target";
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE3690;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns true if the given entity is marked as a grapple auto-aim target.";
        entry.signature = nullptr;
        entry.returnType = "bool";
        entry.code = 0;
        entry.name = "GrappleAutoAim_IsTarget";
        entry.native = "GrappleAutoAim_IsTarget";
        entry.optional = 0;
        entry.params = "entity target";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE3600;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Searches for the closest, grapple auto-aim target. Returns null if not found.";
        entry.signature = nullptr;
        entry.returnType = "entity";
        entry.code = 0;
        entry.params = "entity player";
        entry.name = "GrappleAutoAim_FindTarget";
        entry.native = "GrappleAutoAim_FindTargetScript";
        entry.optional = 0;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE3550;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
