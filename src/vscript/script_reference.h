#pragma once

#include "vscript/script_numeric.h"

namespace ScriptNumeric
{
extern "C" Value g_Null_142348B20;

static FORCEINLINE void PushReference(VM* vm, const Value& value)
{
    const u32 index = vm->top++;
    Value& slot = vm->stack[index];
    if (value.type & 0x08000000)
        ++value.object->refs;
    ReplaceSlot(slot, value);
}

static FORCEINLINE void PushReferenceCopy(VM* vm, const Value& value)
{
    Value copy = value;
    if (copy.type & 0x08000000)
        ++copy.object->refs;
    PushReference(vm, copy);
    if ((copy.type & 0x08000000) && --copy.object->refs == 0)
        copy.object->Release();
}
}
