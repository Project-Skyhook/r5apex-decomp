// @decomp-flags /d2SSAOptimizer-
// Squirrel stack invocation dispatchers
#include "tier0/platform.h"
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" int SQ_StackOp_141063470(VM* vm, int index);

// @decomp va=0x140b226d0 symbol=SQStack_Invoke_140B226D0 status=cleaned name=SQStack_Invoke subsys=particles
extern "C" DECOMP_NOINLINE int SQStack_Invoke_140B226D0(VM* vm)
{
    return SQ_StackOp_141063470(vm, 1) < 0 ? -1 : 1;
}

extern "C" int SQ_StackOp_141065930(VM* vm);

// @decomp va=0x140b23fc0 symbol=SQStack_Invoke_140B23FC0 status=cleaned name=SQStack_Invoke_2 subsys=particles
extern "C" DECOMP_NOINLINE int SQStack_Invoke_140B23FC0(VM* vm)
{
    return SQ_StackOp_141065930(vm) >= 0 ? 1 : -1;
}

extern "C" int SQ_StackOp_141065730(VM* vm);

// @decomp va=0x140b23fe0 symbol=SQStack_Invoke_140B23FE0 status=cleaned name=SQStack_Invoke_3 subsys=particles
extern "C" DECOMP_NOINLINE int SQStack_Invoke_140B23FE0(VM* vm)
{
    return SQ_StackOp_141065730(vm) >= 0 ? 1 : -1;
}

extern "C" int SQ_StackOp_141065B40(VM* vm);

// @decomp va=0x140b24000 symbol=SQStack_Invoke_140B24000 status=cleaned name=SQStack_Invoke_4 subsys=particles
extern "C" DECOMP_NOINLINE int SQStack_Invoke_140B24000(VM* vm)
{
    return SQ_StackOp_141065B40(vm) >= 0 ? 1 : -1;
}
