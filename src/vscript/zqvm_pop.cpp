#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

static FORCEINLINE void PopOne(VM* vm)
{
    // Clear the object pointer before releasing its previous owner.
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    u32 top = vm->top - 1;
    vm->top = top;
    Value& slot = vm->stack[top];
    u32 flags = slot.type & 0x08000000;
    slot.tag = 0x01000001;
    if (flags)
    {
        RefCounted* old = slot.object;
        slot.object = reinterpret_cast<RefCounted*>(zero);
        --old->refs;
        if (!old->refs)
            old->Release();
    }
    else
        slot.object = reinterpret_cast<RefCounted*>(zero);
}

// @decomp va=0x1410a2700 symbol=sq_endconsttable status=matched name=sq_endconsttable subsys=squirrel_vm
extern "C" void sq_endconsttable(VM* vm)
{
    PopOne(vm);
}
