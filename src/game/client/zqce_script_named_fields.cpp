// Client script named key and float lookup helpers.
#include "game/shared/script_vector_getters.h"

using namespace ScriptVector;
extern "C" float Read_14088AFC0(const char*);
extern "C" float Read_1408D4770(const char*);
extern "C" int Lookup_1408D4310(const char*, const char*);

// @decomp va=0x1408fc130 symbol=SQ_ReadNamedFloat_1408FC130 status=cleaned name=sub_1408fc130 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadNamedFloat_1408FC130(VM* vm)
{
    const char* name = vm->args[1].stringObject;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = Read_14088AFC0(name + 0x40);
    return Push(vm, result);
}

// @decomp va=0x1408f4ec0 symbol=SQ_ReadNamedFloat_1408F4EC0 status=cleaned name=sub_1408f4ec0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ReadNamedFloat_1408F4EC0(VM* vm)
{
    const char* name = vm->args[1].stringObject;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = Read_1408D4770(name + 0x40);
    return Push(vm, result);
}

// @decomp va=0x1408f53a0 symbol=SQ_LookupKey_1408F53A0 status=cleaned name=sub_1408f53a0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_LookupKey_1408F53A0(VM* vm)
{
    const char* second = vm->args[2].stringObject + 0x40;
    const char* first = vm->args[1].stringObject + 0x40;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = Lookup_1408D4310(first, second);
    return Push(vm, result);
}
