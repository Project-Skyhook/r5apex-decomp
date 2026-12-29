// Particle script global service value reader
#include "vscript/script_numeric.h"

extern "C" void*** g_scriptService_14D4EC388;

// @decomp va=0x140bc7fe0 symbol=SQ_ReadGlobal_140BC7FE0 status=cleaned name=SQ_ReadGlobal subsys=particles
extern "C" DECOMP_NOINLINE int SQ_ReadGlobal_140BC7FE0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ReadGlobal(vm, []() {
        using Query = int (*)(void*);
        return reinterpret_cast<Query>((*g_scriptService_14D4EC388)[0x268 / sizeof(void*)])(g_scriptService_14D4EC388);
    });
}
