#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" int ReadNamedValue_140BB5590(const char* name);

// @decomp va=0x140bc6950 symbol=Script_ReadNamedValue_140BC6950 status=matched name=sub_140bc6950 subsys=particles
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_140BC6950(VM* vm)
{
    const char* name = static_cast<volatile Value&>(vm->args[1]).stringObject + 0x40;
    return ReadGlobal(vm, [name]() { return ReadNamedValue_140BB5590(name); });
}

extern "C" int ReadNamedValue_140C67A90(const char* name);

// @decomp va=0x140c82680 symbol=Script_ReadNamedValue_140C82680 status=matched name=sub_140c82680 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_140C82680(VM* vm)
{
    const char* name = static_cast<volatile Value&>(vm->args[1]).stringObject + 0x40;
    return ReadGlobal(vm, [name]() { return ReadNamedValue_140C67A90(name); });
}

extern "C" int ReadNamedValue_140C67770(const char* name);

// @decomp va=0x140c828a0 symbol=Script_ReadNamedValue_140C828A0 status=matched name=sub_140c828a0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_140C828A0(VM* vm)
{
    const char* name = static_cast<volatile Value&>(vm->args[1]).stringObject + 0x40;
    return ReadGlobal(vm, [name]() { return ReadNamedValue_140C67770(name); });
}
