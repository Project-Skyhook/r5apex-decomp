// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine game/shared: Leech_RegisterScriptFunctions implementation.
#include "tier0/platform.h"

namespace ServerLeechScript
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
extern "C" void Callback_140FE34B0();
extern "C" void Callback_140FE3450();
extern "C" void Callback_140FE33F0();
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

// @decomp va=0x140fa15c0 symbol=Leech_RegisterScriptFunctions_140FA15C0 status=cleaned name=Leech_RegisterScriptFunctions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Leech_RegisterScriptFunctions_140FA15C0(void* vm)
{
    using namespace ServerLeechScript;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.name = "Leech_IsLeechable";
        entry.help = "Mark the entity as able to be leeched";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.native = "Leech_IsLeechable_Script";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE34B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Mark the entity as able to be leeched";
        entry.name = "Leech_SetLeechable";
        entry.args.count = 0;
        entry.native = "Leech_SetLeechable_Script";
        entry.signature = nullptr;
        entry.code = 0;
        entry.type = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE3450;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Clear the flag that makes this entity leechable";
        entry.signature = nullptr;
        entry.name = "Leech_ClearLeechable";
        entry.code = 0;
        entry.type = 0;
        entry.native = "Leech_ClearLeechable_Script";
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE33F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
