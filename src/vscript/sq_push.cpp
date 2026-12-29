// @decomp-flags /volatile:iso
// Squirrel VM primitive stack push helpers (int, bool, float, vector, userpointer)
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

// @decomp va=0x141061c70 symbol=sq_pushinteger status=cleaned name=sq_pushinteger subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void sq_pushinteger(VM* vm, int value)
{
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = value;
    PushValue(vm, result);
}

// @decomp va=0x141061cd0 symbol=SQ_PushBool_141061CD0 status=cleaned name=sq_pushbool subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_PushBool_141061CD0(VM* vm, int value)
{
    Value result;
    result.tag = 0x01000008;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = value != 0;
    PushValue(vm, result);
}

// @decomp va=0x141061da0 symbol=sq_pushfloat status=cleaned name=sq_pushfloat subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void sq_pushfloat(VM* vm, float value)
{
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = value;
    PushValue(vm, result);
}

// @decomp va=0x141061d30 symbol=sq_pushvector_141061D30 status=cleaned name=sq_pushvector_141061D30 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void sq_pushvector_141061D30(VM* vm, const float* vector)
{
    struct VectorValue { u32 type; volatile float x; volatile float y; volatile float z; };
    VectorValue result = { 0x40000, vector[0], vector[1], vector[2] };
    PushValue(vm, reinterpret_cast<Value&>(result));
}

// @decomp va=0x141061e00 symbol=sq_pushuserpointer status=cleaned name=sq_pushuserpointer subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void sq_pushuserpointer(VM* vm, void* value)
{
    Value result;
    result.tag = 0x800;
    static_cast<volatile Value&>(result).object = static_cast<RefCounted*>(value);
    PushValue(vm, result);
}
