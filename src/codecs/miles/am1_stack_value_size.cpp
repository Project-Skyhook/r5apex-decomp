// Source Engine codecs/miles: Miles_GetStackValueSize implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
extern "C" int GetSize_1410615D0(VM*, u32);
}

// @decomp va=0x141063a80 symbol=Miles_GetStackValueSize_141063A80 status=cleaned name=Miles_GetStackValueSize subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_GetStackValueSize_141063A80(VM* vm, int index)
{
    const Value* value;
    if (index >= 0)
        value = reinterpret_cast<const Value*>(reinterpret_cast<uintptr_t>(vm->args) - sizeof(Value) + size_t(index) * sizeof(Value));
    else
        value = vm->stack + (vm->top + index);
    const u32 type = value->type;
    switch (static_cast<int>(type))
    {
    case 0x08000010:
    case 0x08000400:
        return *reinterpret_cast<const int*>(reinterpret_cast<const u8*>(value->object) + 0x30);
    case 0x08000040:
        return *reinterpret_cast<const int*>(reinterpret_cast<const u8*>(value->object) + 0x50);
    case 0x0a000020:
        return *reinterpret_cast<const int*>(reinterpret_cast<const u8*>(value->object) + 0x54);
    case 0x0a000080:
        return *reinterpret_cast<const int*>(reinterpret_cast<const u8*>(value->object) + 0x48);
    default:
        return GetSize_1410615D0(vm, type);
    }
}
