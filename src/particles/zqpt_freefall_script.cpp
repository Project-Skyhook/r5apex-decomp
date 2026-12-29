// Particles/script: registers the landing mode script binding.
#include <intrin.h>
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"

namespace ServerFreefallScript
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

extern "C" void* g_Script_14D4EA680;
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);
extern "C" void Callback_140C8CFB0();

static FORCEINLINE void* Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    void* vm = g_Script_14D4EA680;
    args.memory[index] = value;
    return vm;
}
}


// @decomp va=0x140BFEAB0 symbol=RegisterLandingMode_140BFEAB0 status=cleaned name=RegisterLandingMode subsys=particles
extern "C" DECOMP_NOINLINE void RegisterLandingMode_140BFEAB0()
{
    using namespace ServerFreefallScript;
    static Entry entry;
    entry.help = "";
    entry.args.count = 0;
    entry.name = "Freefall_ShouldBeInLandingMode";
    entry.native = "Freefall_ShouldBeInLandingMode_Script";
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
    entry.callback = Callback_140C8CFB0;
    Register_141058EA0(vm, &entry, nullptr, false, false);
}
