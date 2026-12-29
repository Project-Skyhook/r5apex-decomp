// Client script named key and float lookup helpers.
#include "game/shared/script_vector_getters.h"

using namespace ScriptVector;
extern "C" bool Resolve_14088ADF0(const char*, int*);
extern "C" void* g_system_16859E480;
extern "C" void Read_1408899D0(void*, const char*, int, float*);

// @decomp va=0x1408fc1d0 symbol=SQ_GetNamedFloat_1408FC1D0 status=cleaned name=sub_1408fc1d0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_GetNamedFloat_1408FC1D0(VM* vm)
{
    const char* name = vm->args[1].stringObject;
    int index;
    float value;
    if (Resolve_14088ADF0(name + 0x40, &index))
    {
        float temp = 0;
        Read_1408899D0(g_system_16859E480, name + 0x40, index, &temp);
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
