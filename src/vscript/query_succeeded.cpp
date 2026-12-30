// @decomp-flags /d2SSAOptimizer-
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
extern "C" int Query_141064CA0(VM*);

static FORCEINLINE void PushBool(Value& slot, int value)
{
    Value result;
    result.tag = 0x1000008;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = value;
    ReplaceSlot(slot, result);
}
}

// @decomp va=0x140b1fa30 symbol=QuerySucceeded_140B1FA30 status=cleaned name=sub_140b1fa30 subsys=particles
extern "C" DECOMP_NOINLINE int QuerySucceeded_140B1FA30(VM* vm)
{
    int status = Query_141064CA0(vm);
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    _ReadWriteBarrier();
    if (status >= 0)
        PushBool(slot, 1);
    else
    {
        PushBool(slot, 0);
        return 1;
    }
    return 1;
}
