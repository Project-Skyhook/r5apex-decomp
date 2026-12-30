#include "tier0/platform.h"

namespace ScriptMethods
{
struct SQVM;
using ScriptMethod = int (*)(SQVM*);
extern "C" int Method_Clear_140B1F7E0(SQVM*);
extern "C" int ChangeStringCase_140B22060(SQVM*, int);
extern "C" int InvokeWithArray_140B22580(SQVM*, int);

// @decomp va=0x140b1fb20 symbol=CheckClearMethod_140B1FB20 status=cleaned name=CheckClearMethod subsys=particles
extern "C" DECOMP_NOINLINE int CheckClearMethod_140B1FB20(ScriptMethod method, bool* valid)
{
    if (method != Method_Clear_140B1F7E0)
        *valid = false;
    return 0;
}

// @decomp va=0x140b22280 symbol=ToLower_140B22280 status=cleaned name=ToLower subsys=particles
extern "C" DECOMP_NOINLINE int ToLower_140B22280(SQVM* vm)
{
    return ChangeStringCase_140B22060(vm, 1);
}

// @decomp va=0x140b22290 symbol=ToUpper_140B22290 status=cleaned name=ToUpper subsys=particles
extern "C" DECOMP_NOINLINE int ToUpper_140B22290(SQVM* vm)
{
    return ChangeStringCase_140B22060(vm, 0);
}

// @decomp va=0x140b226b0 symbol=ArrayCall_140B226B0 status=cleaned name=ArrayCall subsys=particles
extern "C" DECOMP_NOINLINE int ArrayCall_140B226B0(SQVM* vm)
{
    return InvokeWithArray_140B22580(vm, 1);
}

// @decomp va=0x140b226c0 symbol=ProtectedArrayCall_140B226C0 status=cleaned name=ProtectedArrayCall subsys=particles
extern "C" DECOMP_NOINLINE int ProtectedArrayCall_140B226C0(SQVM* vm)
{
    return InvokeWithArray_140B22580(vm, 0);
}
} // namespace ScriptMethods
