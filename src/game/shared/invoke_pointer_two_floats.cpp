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
    u32 reserved;  // Only array arguments have an element count.
    u32 type;
};

extern "C" void ScriptCall_141055BF0(void*, void*, ScriptArg*, int, void*, void*);
}

// @decomp va=0x140a1b010 size=121 symbol=InvokePointerTwoFloats_140A1B010 status=cleaned name=InvokePointerTwoFloats subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InvokePointerTwoFloats_140A1B010(
    void* vm, void* callback, ScriptArg*, int, void* result, void* object, volatile float first, volatile float second)
{
    const float firstNumber = first;
    ScriptArg args[3];
    args[1].bits = 0;
    args[2].bits = 0;
    args[0].pointer = object;
    args[1].number = firstNumber;
    args[2].number = second;
    args[0].type = 0x230000;
    args[1].type = 0x10000;
    args[2].type = 0x10000;
    ScriptCall_141055BF0(vm, callback, args, 3, result, nullptr);
}
