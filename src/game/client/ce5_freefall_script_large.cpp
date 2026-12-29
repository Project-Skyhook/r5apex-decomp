#include <intrin.h>
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: RegisterLandingMode.
// ---------------------------------------------------------------------------

namespace FreefallScript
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

extern "C" void* g_Script_14D4D9700;
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);
extern "C" void Callback_1408FE670();

static FORCEINLINE void* Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    void* vm = g_Script_14D4D9700;
    args.memory[index] = value;
    return vm;
}
}


// @decomp va=0x140871830 symbol=RegisterLandingMode_140871830 status=cleaned name=RegisterLandingMode subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterLandingMode_140871830()
{
    using namespace FreefallScript;
    static Entry entry;
    entry.help = "";
    entry.args.count = 0;
    entry.name = "Freefall_ShouldBeInLandingMode";
    entry.native = "Freefall_ShouldBeInLandingMode_Script_Client";
    entry.signature = nullptr;
    entry.code = 0;
    entry.optional = 0;
    entry.returnType = nullptr;
    entry.params = nullptr;
    entry.paramCount = 0;
    entry.type = 6;
    entry.args.growth = 1;
    Reserve_140317430(&entry.args, 4);
    Append(entry.args, 13);
    Append(entry.args, 1);
    Append(entry.args, 1);
    void* vm = Append(entry.args, 1);
    entry.callback = Callback_1408FE670;
    Register_141058EA0(vm, &entry, nullptr, false, false);
}
