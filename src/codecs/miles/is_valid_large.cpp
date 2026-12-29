// Source Engine vscript (codecs/miles): Miles_IsValid implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Instance : RefCounted
{
    u8 pad[0x40];
    void* userData;
};

inline void PushBool(VM* vm, bool value)
{
    Value result;
    result.tag = 0x01000008;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = value;
    PushValue(vm, result);
}
}

// @decomp va=0x1410589d0 symbol=Miles_IsValid_1410589D0 status=cleaned name=Miles_IsValid subsys=audio_and_miles
extern "C" __declspec(noinline) int Miles_IsValid_1410589D0(VM* vm)
{
    Value& arg = vm->stack[vm->top - 1];
    if (arg.type == 0x01000001 || ((arg.type & 0x8000) && !static_cast<Instance*>(arg.object)->userData))
        PushBool(vm, false);
    else
        PushBool(vm, true);
    return 1;
}
