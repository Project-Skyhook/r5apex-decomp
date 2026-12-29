// Squirrel bindings reading float and scalar arrays from server entities.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern const char g_indexError_14145B828[];

template<int Count, int Offset>
static FORCEINLINE int ReadIntArray(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    int value;
    if (unsigned(index) <= Count - 1)
        value = reinterpret_cast<int*>(static_cast<u8*>(entity) + Offset)[index];
    else
    {
        ScriptError_1408DDB70(g_indexError_14145B828, index, Count);
        value = 0;
    }
    Value result;
    result.object = nullptr;
    result.tag = 0x5000002;
    result.integer = value;
    return Push(vm, result);
}

template<int Count, int Offset>
static FORCEINLINE int ReadFloatArray(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    const Value& arg = vm->args[1];
    int index = arg.type == 0x05000002 ? arg.integer : int(arg.number);
    float value;
    if (unsigned(index) <= Count - 1)
        value = reinterpret_cast<float*>(static_cast<u8*>(entity) + Offset)[index];
    else
    {
        ScriptError_1408DDB70(g_indexError_14145B828, index, Count);
        value = 0;
    }
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x5000004;
    result.number = value;
    return Push(vm, result);
}

// @decomp va=0x140c8aa60 symbol=Script_ReadFloatArray_140C8AA60 status=cleaned name=Script_ReadFloatArray_140C8AA60 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadFloatArray_140C8AA60(VM* vm)
{
    return ReadFloatArray<8, 0xbd8>(vm);
}

// @decomp va=0x140c8ac30 symbol=Script_ReadFloatArray_140C8AC30 status=cleaned name=Script_ReadFloatArray_140C8AC30 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadFloatArray_140C8AC30(VM* vm)
{
    return ReadFloatArray<8, 0xb98>(vm);
}

// @decomp va=0x140c8ba60 symbol=Script_ReadFloatArray_140C8BA60 status=cleaned name=Script_ReadFloatArray_140C8BA60 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadFloatArray_140C8BA60(VM* vm)
{
    return ReadFloatArray<13, 0xc84>(vm);
}

// @decomp va=0x140c8bc30 symbol=Script_ReadFloatArray_140C8BC30 status=cleaned name=Script_ReadFloatArray_140C8BC30 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadFloatArray_140C8BC30(VM* vm)
{
    return ReadFloatArray<13, 0xc1c>(vm);
}

// @decomp va=0x140c8ab50 symbol=Script_ReadIntArray_140C8AB50 status=cleaned name=Script_ReadIntArray_140C8AB50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadIntArray_140C8AB50(VM* vm)
{
    return ReadIntArray<8, 0xbb8>(vm);
}

// @decomp va=0x140c8bb50 symbol=Script_ReadIntArray_140C8BB50 status=cleaned name=Script_ReadIntArray_140C8BB50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadIntArray_140C8BB50(VM* vm)
{
    return ReadIntArray<13, 0xc50>(vm);
}

// @decomp va=0x140c8bd20 symbol=Script_ReadIntArray_140C8BD20 status=cleaned name=Script_ReadIntArray_140C8BD20 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadIntArray_140C8BD20(VM* vm)
{
    return ReadIntArray<13, 0xbe8>(vm);
}

// @decomp va=0x140c8be00 symbol=Script_ReadIntArray_140C8BE00 status=cleaned name=Script_ReadIntArray_140C8BE00 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadIntArray_140C8BE00(VM* vm)
{
    return ReadIntArray<13, 0xbb4>(vm);
}

// @decomp va=0x140c8bee0 symbol=Script_ReadIntArray_140C8BEE0 status=cleaned name=Script_ReadIntArray_140C8BEE0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadIntArray_140C8BEE0(VM* vm)
{
    return ReadIntArray<13, 0xb80>(vm);
}

// @decomp va=0x140c8bfc0 symbol=Script_ReadIntArray_140C8BFC0 status=cleaned name=Script_ReadIntArray_140C8BFC0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadIntArray_140C8BFC0(VM* vm)
{
    return ReadIntArray<13, 0xb4c>(vm);
}

// @decomp va=0x140c8c0a0 symbol=Script_ReadIntArray_140C8C0A0 status=cleaned name=Script_ReadIntArray_140C8C0A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_ReadIntArray_140C8C0A0(VM* vm)
{
    return ReadIntArray<13, 0xb18>(vm);
}
