// Source Engine particles: SetRootTableNative implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
extern "C" int Miles_SetRootTable_1410638A0(VM*);
}

// @decomp va=0x140b1dd80 symbol=SetRootTableNative_140B1DD80 status=cleaned name=SetRootTableNative subsys=particles
extern "C" DECOMP_NOINLINE int SetRootTableNative_140B1DD80(VM* vm)
{
    const Value* args = vm->args;
    if (Miles_SetRootTable_1410638A0(vm) < 0)
        return -1;

    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    const Value& result = args[1];
    if (result.type & 0x08000000u)
        ++result.object->refs;
    ReplaceSlot(*reinterpret_cast<Value*>(address), result);
    return 1;
}
