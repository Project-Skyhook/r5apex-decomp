#include "vscript/script_numeric.h"

// ---------------------------------------------------------------------------
// Source Engine client script bindings: named value lookup readers.
// ---------------------------------------------------------------------------

using namespace ScriptNumeric;

extern "C" int ReadNamedValue_140640690(const char* name);

// @decomp va=0x1406a5eb0 symbol=Script_ReadNamedValue_1406A5EB0 status=cleaned name=Script_ReadNamedValue_1406A5EB0 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_1406A5EB0(VM* vm)
{
    const char* name = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = ReadNamedValue_140640690(name);
    return Push(vm, result);
}

extern "C" int ReadNamedValue_14078D120(const char* name);

// @decomp va=0x1407aa1d0 symbol=Script_ReadNamedValue_1407AA1D0 status=cleaned name=Script_ReadNamedValue_1407AA1D0 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_1407AA1D0(VM* vm)
{
    const char* name = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = ReadNamedValue_14078D120(name);
    return Push(vm, result);
}

extern "C" int ReadNamedValue_14082CF20(const char* name);

// @decomp va=0x140848430 symbol=Script_ReadNamedValue_140848430 status=cleaned name=Script_ReadNamedValue_140848430 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_140848430(VM* vm)
{
    const char* name = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = ReadNamedValue_14082CF20(name);
    return Push(vm, result);
}

extern "C" int ReadNamedValue_14082C740(const char* name);

// @decomp va=0x1408489b0 symbol=Script_ReadNamedValue_1408489B0 status=cleaned name=Script_ReadNamedValue_1408489B0 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_1408489B0(VM* vm)
{
    const char* name = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = ReadNamedValue_14082C740(name);
    return Push(vm, result);
}

extern "C" int ReadNamedValue_1408D46D0(const char* name);

// @decomp va=0x1408f4f60 symbol=Script_ReadNamedValue_1408F4F60 status=cleaned name=Script_ReadNamedValue_1408F4F60 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_1408F4F60(VM* vm)
{
    const char* name = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = ReadNamedValue_1408D46D0(name);
    return Push(vm, result);
}

extern "C" int ReadNamedValue_1408D4580(const char* name);

// @decomp va=0x1408f5230 symbol=Script_ReadNamedValue_1408F5230 status=cleaned name=Script_ReadNamedValue_1408F5230 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_1408F5230(VM* vm)
{
    const char* name = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = ReadNamedValue_1408D4580(name);
    return Push(vm, result);
}

extern "C" int ReadNamedValue_1408D4260(const char* name);

// @decomp va=0x1408f5450 symbol=Script_ReadNamedValue_1408F5450 status=cleaned name=Script_ReadNamedValue_1408F5450 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_1408F5450(VM* vm)
{
    const char* name = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = ReadNamedValue_1408D4260(name);
    return Push(vm, result);
}

extern "C" int ReadNamedValue_1408B37E0(const char* name);

// @decomp va=0x1408f6360 symbol=Script_ReadNamedValue_1408F6360 status=cleaned name=Script_ReadNamedValue_1408F6360 subsys=client_entities
extern "C" DECOMP_NOINLINE int Script_ReadNamedValue_1408F6360(VM* vm)
{
    const char* name = vm->args[1].stringObject + 0x40;
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = ReadNamedValue_1408B37E0(name);
    return Push(vm, result);
}
