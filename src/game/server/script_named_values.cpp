// Server script named value readers.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" int ReadNamedValue_140BB5590(const char* name);

// @decomp va=0x140bc6950 symbol=Script_ReadNamedValue_140BC6950 status=cleaned name=Script_ReadNamedValue subsys=particles
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_140BC6950(VM* vm)
{
    Value result;
    Value* args = vm->args;
    const char* name = args[1].stringObject + 0x40;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = ReadNamedValue_140BB5590(name);
    return Push(vm, result);
}

extern "C" int ReadNamedValue_140C67A90(const char* name);

// @decomp va=0x140c82680 symbol=Script_ReadNamedValue_140C82680 status=cleaned name=Script_ReadNamedValue subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_140C82680(VM* vm)
{
    Value result;
    Value* args = vm->args;
    const char* name = args[1].stringObject + 0x40;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = ReadNamedValue_140C67A90(name);
    return Push(vm, result);
}

extern "C" int ReadNamedValue_140C67770(const char* name);

// @decomp va=0x140c828a0 symbol=Script_ReadNamedValue_140C828A0 status=cleaned name=Script_ReadNamedValue subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_140C828A0(VM* vm)
{
    Value result;
    Value* args = vm->args;
    const char* name = args[1].stringObject + 0x40;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = ReadNamedValue_140C67770(name);
    return Push(vm, result);
}
