// Miles audio: resizes the script VM stack and initializes newly allocated slots to empty.
// @decomp-flags /d2SSAOptimizer-
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
extern "C" Value EmptyValue_142348B20;
extern "C" void SQPopMany(VM*, int);
}

// @decomp va=0x1410641b0 symbol=Miles_SetStackSize_1410641B0 status=cleaned name=Miles_SetStackSize subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void Miles_SetStackSize_1410641B0(VM* vm, int size)
{
    const int base = *reinterpret_cast<int*>(reinterpret_cast<u8*>(vm) + 0x54);
    const int current = vm->top - base;
    if (current > size)
        return SQPopMany(vm, current - size);
    if (current < size)
    {
        u64 count = static_cast<u32>(size - current);
        do
        {
            const u32 index = vm->top++;
            Value& slot = vm->stack[index];
            if (EmptyValue_142348B20.type & 0x08000000)
                ++EmptyValue_142348B20.object->refs;
            ReplaceSlot(slot, EmptyValue_142348B20);
        } while (--count);
    }
}

