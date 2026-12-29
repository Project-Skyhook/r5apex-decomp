// Server init script signature.
#include "tier0/platform.h"

namespace ScriptSignature
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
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
    const int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[index] = value;
}
}

using namespace ScriptSignature;

// @decomp va=0x140e5ecb0 symbol=InitScriptSignature_140E5ECB0 status=cleaned name=InitScriptSignature subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitScriptSignature_140E5ECB0(Entry* entry)
{
    entry->type = 0;
    entry->args.growth = 1;
    Arguments& args = entry->args;
    Reserve_140317430(&args, 13);
    Append(args, 3);
    Append(args, 13);
    Append(args, 13);
    Append(args, 1);
    Append(args, 1);
    Append(args, 1);
    Append(args, 1);
    Append(args, 5);
    Append(args, 3);
    Append(args, 1);
    Append(args, 5);
    Append(args, 5);
    Append(args, 34);
}
