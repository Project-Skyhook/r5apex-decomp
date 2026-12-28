// @decomp-flags /d2ssa-sdsu-trees-
#include "vscript/script_numeric.h"

extern "C" void*** g_scriptService_14D4EC388;

// @decomp va=0x140c84430 symbol=SQ_ReadGlobal_140C84430 status=matched name=sub_140c84430 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_140C84430(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D4EC388)[0x528 / sizeof(void*)])(g_scriptService_14D4EC388);
    });
}

// @decomp va=0x140c84bf0 symbol=SQ_ReadGlobal_140C84BF0 status=matched name=sub_140c84bf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_140C84BF0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D4EC388)[0x530 / sizeof(void*)])(g_scriptService_14D4EC388);
    });
}
