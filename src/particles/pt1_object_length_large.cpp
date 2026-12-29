// Source Engine particles: ObjectLength implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
extern "C" int sq_aux_invalidtype_w7(VM*, u32);

static FORCEINLINE int Length(VM* vm, const Value& v)
{
    const s32 type = v.type;
    switch (type)
    {
    case 0x8000010:
    case 0x8000400:
        return *reinterpret_cast<const int*>(v.stringObject + 0x30);
    case 0x8000040:
        return *reinterpret_cast<const int*>(v.stringObject + 0x50);
    case 0xA000020:
        return *reinterpret_cast<const int*>(v.stringObject + 0x54);
    case 0xA000080:
        return *reinterpret_cast<const int*>(v.stringObject + 0x48);
    default:
        return sq_aux_invalidtype_w7(vm, type);
    }
}
}

// @decomp va=0x140b1f360 symbol=ObjectLength_140B1F360 status=cleaned name=ObjectLength subsys=particles
extern "C" DECOMP_NOINLINE int ObjectLength_140B1F360(VM* vm)
{
    int length = Length(vm, vm->args[0]);
    Value result;
    result.tag = 0x5000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = length;
    PushValue(vm, result);
    return 1;
}
