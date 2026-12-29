// @decomp-flags /GA
// Source Engine: Registers leech script functions with the script VM.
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
extern "C" void Leech_IsLeechable_Script_140A1D460();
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

// @decomp va=0x1409d9910 symbol=Leech_RegisterScriptFunctions_1409D9910 status=cleaned name=Leech_RegisterScriptFunctions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Leech_RegisterScriptFunctions_1409D9910(void* vm)
{
    using namespace CombatScript;
    static Entry entry;
    entry.type = 6;
    entry.args.count = 0;
    entry.help = "Mark the entity as able to be leeched";
    entry.name = "Leech_IsLeechable";
    entry.native = "Leech_IsLeechable_Script";
    entry.signature = nullptr;
    entry.code = 0;
    entry.optional = 0;
    entry.returnType = nullptr;
    entry.params = nullptr;
    entry.paramCount = 0;
    entry.args.growth = 1;
    Reserve_140317430(&entry.args, 1);
    Append(entry.args, 13);
    entry.callback = Leech_IsLeechable_Script_140A1D460;
    Register_141058EA0(vm, &entry, nullptr, nullptr, false);
}
