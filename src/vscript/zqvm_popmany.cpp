// Squirrel VM: pops multiple slots from the VM stack.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

static FORCEINLINE void PopOne(VM* vm)
{
    u32 top = vm->top - 1;
    vm->top = top;
    Value& slot = vm->stack[top];
    u32 flags = slot.type & 0x08000000;
    slot.tag = 0x01000001;
    if (flags)
    {
        RefCounted* old = slot.object;
        slot.object = nullptr;
        --old->refs;
        if (!old->refs)
            old->Release();
    }
    else
        slot.object = nullptr;
}

// @decomp va=0x1410a2750 symbol=SQPopMany status=cleaned name=SQPopMany subsys=squirrel_vm
extern "C" void SQPopMany(VM* vm, int count)
{
    u32 n;
    _addcarry_u32(0, count, 0, &n);
    for (int i = 0; i < static_cast<int>(n); ++i)
        PopOne(vm);
}
