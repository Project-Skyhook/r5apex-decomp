#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" int ReadNamedValue_140640690(const char* name);

// @decomp va=0x1406a5eb0 symbol=Script_ReadNamedValue_1406A5EB0 status=matched name=sub_1406a5eb0 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_1406A5EB0(VM* vm)
{
    const char* name = static_cast<volatile Value&>(vm->args[1]).stringObject + 0x40;
    return ReadGlobal(vm, [name]() { return ReadNamedValue_140640690(name); });
}

extern "C" int ReadNamedValue_14078D120(const char* name);

// @decomp va=0x1407aa1d0 symbol=Script_ReadNamedValue_1407AA1D0 status=matched name=sub_1407aa1d0 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_1407AA1D0(VM* vm)
{
    const char* name = static_cast<volatile Value&>(vm->args[1]).stringObject + 0x40;
    return ReadGlobal(vm, [name]() { return ReadNamedValue_14078D120(name); });
}

extern "C" int ReadNamedValue_14082CF20(const char* name);

// @decomp va=0x140848430 symbol=Script_ReadNamedValue_140848430 status=matched name=sub_140848430 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_140848430(VM* vm)
{
    const char* name = static_cast<volatile Value&>(vm->args[1]).stringObject + 0x40;
    return ReadGlobal(vm, [name]() { return ReadNamedValue_14082CF20(name); });
}

extern "C" int ReadNamedValue_14082C740(const char* name);

// @decomp va=0x1408489b0 symbol=Script_ReadNamedValue_1408489B0 status=matched name=sub_1408489b0 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_1408489B0(VM* vm)
{
    const char* name = static_cast<volatile Value&>(vm->args[1]).stringObject + 0x40;
    return ReadGlobal(vm, [name]() { return ReadNamedValue_14082C740(name); });
}

extern "C" int ReadNamedValue_1408D46D0(const char* name);

// @decomp va=0x1408f4f60 symbol=Script_ReadNamedValue_1408F4F60 status=matched name=sub_1408f4f60 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_1408F4F60(VM* vm)
{
    const char* name = static_cast<volatile Value&>(vm->args[1]).stringObject + 0x40;
    return ReadGlobal(vm, [name]() { return ReadNamedValue_1408D46D0(name); });
}

extern "C" int ReadNamedValue_1408D4580(const char* name);

// @decomp va=0x1408f5230 symbol=Script_ReadNamedValue_1408F5230 status=matched name=sub_1408f5230 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_1408F5230(VM* vm)
{
    const char* name = static_cast<volatile Value&>(vm->args[1]).stringObject + 0x40;
    return ReadGlobal(vm, [name]() { return ReadNamedValue_1408D4580(name); });
}

extern "C" int ReadNamedValue_1408D4260(const char* name);

// @decomp va=0x1408f5450 symbol=Script_ReadNamedValue_1408F5450 status=matched name=sub_1408f5450 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_1408F5450(VM* vm)
{
    const char* name = static_cast<volatile Value&>(vm->args[1]).stringObject + 0x40;
    return ReadGlobal(vm, [name]() { return ReadNamedValue_1408D4260(name); });
}

extern "C" int ReadNamedValue_1408B37E0(const char* name);

// @decomp va=0x1408f6360 symbol=Script_ReadNamedValue_1408F6360 status=matched name=sub_1408f6360 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_1408F6360(VM* vm)
{
    const char* name = static_cast<volatile Value&>(vm->args[1]).stringObject + 0x40;
    return ReadGlobal(vm, [name]() { return ReadNamedValue_1408B37E0(name); });
}
