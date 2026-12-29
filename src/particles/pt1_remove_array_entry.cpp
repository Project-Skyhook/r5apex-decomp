// Source Engine particles: RemoveScriptArrayEntry implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct ScriptArray
{
    byte reserved[0x48];
    Value* values;
    int count;
};
extern "C" bool SQArray_Remove_140B1D920(ScriptArray*, int);
extern "C" int Miles_RaiseError_1410651E0(VM*, const char*);
extern "C" const char g_IndexOutOfRange_1414D5708[];
}

// @decomp va=0x140b1ff10 symbol=RemoveScriptArrayEntry_140B1FF10 status=cleaned name=RemoveScriptArrayEntry subsys=particles
extern "C" DECOMP_NOINLINE int RemoveScriptArrayEntry_140B1FF10(VM* vm)
{
    const volatile Value* args = vm->args;
    int index = args[1].integer;
    auto* array = reinterpret_cast<ScriptArray*>(args[0].object);
    u32 tag = 0x01000001u;
    RefCounted* object = nullptr;
    int code;
    if (index >= 0 && index < array->count)
    {
        const Value& source = array->values[u32(index)];
        if (source.type & 0x08000000u)
            ++source.object->refs;
        Value result = source;
        Value held = result;
        SQArray_Remove_140B1D920(array, index);
        const u32 top = vm->top++;
        Value& slot = vm->stack[top];
        tag = result.type;
        object = static_cast<volatile Value&>(held).object;
        if (tag & 0x08000000u)
            ++object->refs;
        ReplaceSlot(slot, result);
        code = 1;
    }
    else
        code = Miles_RaiseError_1410651E0(vm, g_IndexOutOfRange_1414D5708);

    if ((tag & 0x08000000u) && --object->refs == 0)
        object->Release();
    return code;
}
