#include "vscript/script_instance.h"
#include <intrin.h>

using namespace ScriptBinding;

namespace
{
struct CmdObj
{
    struct Methods
    {
        void* reserved[5];
        void (*Fn28)(void*, const char*);
    }* vtbl;
};
extern "C" CmdObj g_CommandLine_141F07600;
extern "C" bool g_CommandLineReady_167208B0D;
}

// @decomp va=0x1408f7a00 symbol=ScriptCommandLine_1408F7A00 status=cleaned name=ScriptCommandLine subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ScriptCommandLine_1408F7A00(VM* vm)
{
    const char* nameInput = vm->args[1].stringObject + 0x40;
    u64 nameBits;
    _addcarry_u64(0, reinterpret_cast<u64>(nameInput), 0, &nameBits);
    const char* name = reinterpret_cast<const char*>(nameBits);
    // The command line must be initialized before running this binding.
    CmdObj* pCmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
    pCmd->vtbl->Fn28(pCmd, name);
    return Finish(vm, 0);
}
