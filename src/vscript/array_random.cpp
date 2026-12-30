#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
namespace
{
struct SQArray
{
    u8 pad[0x48];
    Value* data;
    s32 size;
};
}

extern "C" s32 SQ_ThrowError_1410651E0(VM*, const char*, ...);

// @decomp va=0x140b20e30 symbol=SQ_ArrayGetRandom_140B20E30 status=cleaned name=sub_140b20e30 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_ArrayGetRandom_140B20E30(VM* vm)
{
    SQArray* arr = reinterpret_cast<SQArray*>(vm->args->object);
    auto randFn = *reinterpret_cast<u32 (__fastcall**)(u32)>(reinterpret_cast<u8*>(vm->shared) + 0x4390);
    if (arr->size == 0)
        return SQ_ThrowError_1410651E0(vm, "getrandom(): Array is empty");
    u32 idx = randFn(static_cast<u32>(arr->size));
    Value& src = arr->data[idx];
    u32 top = vm->top++;
    Value& dst = vm->stack[top];
    if (src.type & 0x08000000)
        ++src.object->refs;
    ReplaceSlot(dst, src);
    return 1;
}
