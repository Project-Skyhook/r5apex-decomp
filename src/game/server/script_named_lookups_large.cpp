// Server script named key and float lookup helpers.
#include "game/shared/script_vector_getters.h"

using namespace ScriptVector;
extern "C" int Lookup_140C67820(const char*, const char*);
extern "C" float Read_140C19A80(const char*);
extern "C" bool Resolve_140C197B0(const char*, int*);
extern "C" void* g_system_1695075E8;
extern "C" void Read_140C18F50(void*, const char*, int, float*);

// @decomp va=0x140c827f0 symbol=SQ_LookupKey_140C827F0 status=cleaned name=SQ_LookupKey subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_LookupKey_140C827F0(VM* vm)
{
    const char* second = vm->args[2].stringObject + 0x40;
    const char* first = vm->args[1].stringObject + 0x40;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = Lookup_140C67820(first, second);
    return Push(vm, result);
}

// @decomp va=0x140c89bc0 symbol=SQ_ReadNamedFloat_140C89BC0 status=cleaned name=SQ_ReadNamedFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ReadNamedFloat_140C89BC0(VM* vm)
{
    const char* name = vm->args[1].stringObject;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000004;
    result.number = Read_140C19A80(name + 0x40);
    return Push(vm, result);
}

// @decomp va=0x140c89c60 symbol=SQ_GetNamedFloat_140C89C60 status=cleaned name=SQ_GetNamedFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_GetNamedFloat_140C89C60(VM* vm)
{
    const char* name = vm->args[1].stringObject;
    int index;
    float value;
    if (Resolve_140C197B0(name + 0x40, &index))
    {
        float temp = 0;
        Read_140C18F50(g_system_1695075E8, name + 0x40, index, &temp);
        value = temp;
    }
    else
        value = 0;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = value;
    result.tag = 0x05000004;
    return Push(vm, result);
}
