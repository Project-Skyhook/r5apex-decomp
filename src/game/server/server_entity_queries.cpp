// Server script bindings testing pairs and quadruples of entity vectors.
#include "vscript/script_instance.h"

using namespace ScriptBinding;

extern "C" bool EntityMethod_140C6FF30(void*, void*, void*, const float*, const float*);
extern "C" bool EntityMethod_140C70B80(void*, void*, void*, const float*, const float*, const float*, const float*);
extern "C" bool EntityMethod_140C70C50(void*, void*, void*, const float*, const float*);
extern "C" bool EntityMethod_140C71010(void*, void*, void*, const float*, const float*);
extern "C" const SQTypeTag g_entityTag_1423A29D0;

// Vector components occupy the three words following the type tag.
static FORCEINLINE const float* VectorData(const Value& value)
{
    return reinterpret_cast<const float*>(reinterpret_cast<const u8*>(&value) + sizeof(u32));
}

template<class Method>
static FORCEINLINE int TestTwoVectors(VM* vm, Method method)
{
    Value* args = vm->args;
    Value arg = args[3];
    void* last = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg = vm->args[2];
    void* middle = CastType(arg.tagLane, &arg, &g_entityTag_1423A29D0);
    arg = vm->args[1];
    void* first = CastType(arg.tagLane, &arg, &g_entityTag_1423A29D0);
    const float* a = VectorData(args[4]);
    const float* b = VectorData(args[5]);
    SQ_PushBool_141061CD0(vm, method(first, middle, last, a, b));
    return Finish(vm, 1);
}

// @decomp va=0x140c85680 symbol=SQ_TestTwoVectors_140C85680 status=cleaned name=SQ_TestTwoVectors_140C85680 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TestTwoVectors_140C85680(VM* vm)
{
    return TestTwoVectors(vm, EntityMethod_140C70C50);
}

// @decomp va=0x140c85750 symbol=SQ_TestTwoVectors_140C85750 status=cleaned name=SQ_TestTwoVectors_140C85750 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TestTwoVectors_140C85750(VM* vm)
{
    return TestTwoVectors(vm, EntityMethod_140C71010);
}

// @decomp va=0x140c85910 symbol=SQ_TestTwoVectors_140C85910 status=cleaned name=SQ_TestTwoVectors_140C85910 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TestTwoVectors_140C85910(VM* vm)
{
    return TestTwoVectors(vm, EntityMethod_140C6FF30);
}

template<class Method>
static FORCEINLINE int TestFourVectors(VM* vm, Method method)
{
    Value* args = vm->args;
    Value arg = args[3];
    void* last = CastType(vm, &arg, &g_entityTag_1423A29D0);
    arg = vm->args[2];
    void* middle = CastType(arg.tagLane, &arg, &g_entityTag_1423A29D0);
    arg = vm->args[1];
    void* first = CastType(arg.tagLane, &arg, &g_entityTag_1423A29D0);
    const float* a = VectorData(args[4]);
    const float* b = VectorData(args[5]);
    SQ_PushBool_141061CD0(vm, method(first, middle, last, a, b, VectorData(args[6]), VectorData(args[7])));
    return Finish(vm, 1);
}

// @decomp va=0x140c85820 symbol=SQ_TestFourVectors_140C85820 status=cleaned name=SQ_TestFourVectors subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TestFourVectors_140C85820(VM* vm)
{
    return TestFourVectors(vm, EntityMethod_140C70B80);
}
