#include "vscript/script_numeric.h"

extern "C" float ScriptQuery_140B658A0(void*, int);

// @decomp va=0x140bca0c0 symbol=SQ_ReadIndexedFloat_140BCA0C0 status=matched name=sub_140bca0c0 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ReadIndexedFloat_140BCA0C0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadIndexedFloat(vm, ScriptQuery_140B658A0);
}
