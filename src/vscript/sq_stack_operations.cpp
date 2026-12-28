// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" int SQ_StackOp_141065C20(VM* vm, int index);
extern "C" int SQ_StackOp_141064AC0(VM* vm);

// @decomp va=0x140b1f7b0 symbol=SQStack_ApplyFirst status=cleaned name=sub_140b1f7b0 subsys=particles
extern "C" DECOMP_NOINLINE int SQStack_ApplyFirst(VM* vm)
{
    return SQ_StackOp_141065C20(vm, 1) < 0 ? -1 : 1;
}

// @decomp va=0x140b1fb00 symbol=SQStack_ApplyPair status=cleaned name=sub_140b1fb00 subsys=particles
extern "C" DECOMP_NOINLINE int SQStack_ApplyPair(VM* vm)
{
    return SQ_StackOp_141064AC0(vm) >= 0 ? 1 : -1;
}
