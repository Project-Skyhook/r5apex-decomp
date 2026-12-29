#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client script bindings: entity queries taking two or four vector arguments.
// ---------------------------------------------------------------------------

using namespace ScriptBinding;

extern "C" bool EntityMethod_1408DE750(void*, void*, void*, const float*, const float*);
extern "C" bool EntityMethod_1408DF180(void*, void*, void*, const float*, const float*, const float*, const float*);
extern "C" bool EntityMethod_1408DF310(void*, void*, void*, const float*, const float*);
extern "C" bool EntityMethod_1408DF680(void*, void*, void*, const float*, const float*);
extern "C" const SQTypeTag g_entityTag_141F30CF0;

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
    void* last = CastType(vm, &arg, &g_entityTag_141F30CF0);
    arg = vm->args[2];
    void* middle = CastType(arg.tagLane, &arg, &g_entityTag_141F30CF0);
    arg = vm->args[1];
    void* first = CastType(arg.tagLane, &arg, &g_entityTag_141F30CF0);
    const float* a = VectorData(args[4]);
    const float* b = VectorData(args[5]);
    SQ_PushBool_141061CD0(vm, method(first, middle, last, a, b));
    return Finish(vm, 1);
}

// @decomp va=0x1408f8ac0 symbol=SQ_TestTwoVectors_1408F8AC0 status=cleaned name=SQ_TestTwoVectors_1408F8AC0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TestTwoVectors_1408F8AC0(VM* vm)
{
    return TestTwoVectors(vm, EntityMethod_1408DF310);
}

// @decomp va=0x1408f8b90 symbol=SQ_TestTwoVectors_1408F8B90 status=cleaned name=SQ_TestTwoVectors_1408F8B90 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TestTwoVectors_1408F8B90(VM* vm)
{
    return TestTwoVectors(vm, EntityMethod_1408DF680);
}

// @decomp va=0x1408f8d50 symbol=SQ_TestTwoVectors_1408F8D50 status=cleaned name=SQ_TestTwoVectors_1408F8D50 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TestTwoVectors_1408F8D50(VM* vm)
{
    return TestTwoVectors(vm, EntityMethod_1408DE750);
}

template<class Method>
static FORCEINLINE int TestFourVectors(VM* vm, Method method)
{
    Value* args = vm->args;
    Value arg = args[3];
    void* last = CastType(vm, &arg, &g_entityTag_141F30CF0);
    arg = vm->args[2];
    void* middle = CastType(arg.tagLane, &arg, &g_entityTag_141F30CF0);
    arg = vm->args[1];
    void* first = CastType(arg.tagLane, &arg, &g_entityTag_141F30CF0);
    const float* a = VectorData(args[4]);
    const float* b = VectorData(args[5]);
    SQ_PushBool_141061CD0(vm, method(first, middle, last, a, b, VectorData(args[6]), VectorData(args[7])));
    return Finish(vm, 1);
}

// @decomp va=0x1408f8c60 symbol=SQ_TestFourVectors_1408F8C60 status=cleaned name=SQ_TestFourVectors subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TestFourVectors_1408F8C60(VM* vm)
{
    return TestFourVectors(vm, EntityMethod_1408DF180);
}
