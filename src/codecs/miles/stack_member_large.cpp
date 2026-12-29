// Source Engine vscript (codecs/miles): Miles_SetStackMember implementation.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
static FORCEINLINE void Pop(VM* vm)
{
    u32 index = vm->top - 1;
    vm->top = index;
    Value& slot = vm->stack[index];
    RefCounted* empty = nullptr;
    u32 previous;
    _addcarry_u32(0, slot.type & 0x08000000, 0, &previous);
    slot.tag = 0x01000001;
    if (previous)
    {
        RefCounted* old = slot.object;
        slot.object = empty;
        if (--old->refs == 0)
            old->Release();
    }
    else
        slot.object = empty;
}

extern "C" bool Set_1410A1C90(VM*, Value*, Value*, Value*, bool);
extern "C" void Report_1410834B0(VM*, Value*, Value*);
}

// @decomp va=0x141064490 symbol=Miles_SetStackMember_141064490 status=cleaned name=Miles_SetStackMember subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_SetStackMember_141064490(VM* vm)
{
    Value* target = &vm->stack[vm->top - 3];
    if (Set_1410A1C90(vm, target, &vm->stack[vm->top - 2], &vm->stack[vm->top - 1], false))
    {
        for (size_t i = 2; i; --i)
            Pop(vm);
        return 0;
    }
    Report_1410834B0(vm, target, &vm->stack[vm->top - 2]);
    return -1;
}
