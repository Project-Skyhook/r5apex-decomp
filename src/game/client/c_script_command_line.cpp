#include "vscript/script_instance.h"

using namespace ScriptBinding;

namespace
{
struct CommandLine
{
    struct Methods
    {
        void* slots[5];
        void (*RemoveParm)(CommandLine*, const char*);
        void (*AppendParm)(CommandLine*, const char*, const char*);
    }* methods;
};
// Script bindings run after command-line initialization.
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_CommandLineReady_167208B0D;

static FORCEINLINE const char* StringArgument(const Value& value)
{
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(value.stringObject + 0x40), 0, &address);
    return reinterpret_cast<const char*>(address);
}
}

// @decomp va=0x1408f7980 symbol=SQ_AppendCommandLineParm_1408F7980 status=cleaned name=SQ_AppendCommandLineParm subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_AppendCommandLineParm_1408F7980(VM* vm)
{
    Value* args = vm->args;
    const char* value = StringArgument(args[2]);
    const char* name = StringArgument(args[1]);
    CommandLine* command = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
    command->methods->AppendParm(command, name, value);
    return Finish(vm, 0);
}

// @decomp va=0x1408f7a00 symbol=ScriptCommandLine_1408F7A00 status=cleaned name=ScriptCommandLine subsys=client_entities
extern "C" DECOMP_NOINLINE s32 ScriptCommandLine_1408F7A00(VM* vm)
{
    const char* name = StringArgument(vm->args[1]);
    CommandLine* pCmd = !g_CommandLineReady_167208B0D ? nullptr : &g_CommandLine_141F07600;
    pCmd->methods->RemoveParm(pCmd, name);
    return Finish(vm, 0);
}
