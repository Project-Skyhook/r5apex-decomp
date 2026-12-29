// Server set script arguments.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerParameters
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

using namespace ServerParameters;

// @decomp va=0x140e5f250 symbol=SetScriptArguments_140E5F250 status=cleaned name=SetScriptArguments subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetScriptArguments_140E5F250(Entry* entry)
{
    entry->type = 0;
    entry->args.growth = 1;
    Reserve_140317430(&entry->args, 12);
    Append(entry->args, 3);
    Append(entry->args, 13);
    Append(entry->args, 13);
    Append(entry->args, 1);
    Append(entry->args, 1);
    Append(entry->args, 1);
    Append(entry->args, 1);
    Append(entry->args, 5);
    Append(entry->args, 1);
    Append(entry->args, 1);
    Append(entry->args, 5);
    Append(entry->args, 5);
}
