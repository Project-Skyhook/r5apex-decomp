#include "vscript/script_numeric.h"

extern "C" float ScriptQuery_140BB2FA0(ScriptNumeric::Value*);

// @decomp va=0x140bc5420 symbol=SQ_ReadOptionalFloat_140BC5420 status=matched name=sub_140bc5420 subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ReadOptionalFloat_140BC5420(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadOptionalFloat(vm, ScriptQuery_140BB2FA0);
}
