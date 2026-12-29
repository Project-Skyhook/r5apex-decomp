// Source Engine game/shared: InvokePointerFloat implementation.
#include "tier0/platform.h"

namespace
{
struct ScriptArg
{
    union
    {
        void* pointer;
        u64 bits;
        float number;
    };
    u32 reserved;
    u32 type;
};

extern "C" void InvokeCallback_141055BF0(void*, void*, ScriptArg*, int, void*, void*);
}

// @decomp va=0x140a1b090 symbol=InvokePointerFloat_140A1B090 status=cleaned name=InvokePointerFloat subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InvokePointerFloat_140A1B090(
    void* vm, void* callback, ScriptArg*, int, void* result, void* object, float number)
{
    ScriptArg args[2];
    args[1].bits = 0;
    args[0].pointer = object;
    args[1].number = number;
    args[0].type = 0x230000;
    args[1].type = 0x10000;
    InvokeCallback_141055BF0(vm, callback, args, 2, result, nullptr);
}
