#pragma once
#include "vscript/script_instance.h"

namespace ScriptBinding
{
template<class Query>
static FORCEINLINE s32 QueryEntity(VM* vm, Query query)
{
    Value* base = vm->args;
    Value arg;
    s32 index;
    if (base[2].type == 0x05000002u)
    {
        _ReadBarrier();
        arg = base[1];
        index = base[2].integer;
    }
    else
    {
        _ReadBarrier();
        arg = base[1];
        index = static_cast<s32>(base[2].number);
    }
    s32 result = query(arg.type == 0x01000001u ? nullptr : &arg, index);
    Value value;
    value.tag = 0x05000002u;
    value.object = nullptr;
    value.integer = result;
    PushValue(vm, value);
    return Finish(vm, 1);
}
}
