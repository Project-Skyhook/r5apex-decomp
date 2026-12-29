// Squirrel VM binary math native bindings (mod, degree trig, atan2, pow)
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace MathBindings
{
extern float Mod_141201D94(float, float);
extern float Sin_141203360(float);
extern float Cos_141200FF0(float);
extern float Atan2_1412003A4(float, float);
extern float Pow_1411C57C0(float, float);
static FORCEINLINE int Integer(const Value& value)
{
    return value.type == 0x05000002 ? value.integer : int(value.number);
}
static FORCEINLINE float Number(const Value& value)
{
    return value.type == 0x05000004 ? value.number : float(value.integer);
}
}
using namespace MathBindings;

// @decomp va=0x14105cfd0 symbol=SQ_Mod_14105CFD0 status=cleaned name=SQ_Mod_14105CFD0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_Mod_14105CFD0(VM* vm)
{
    float x = Number(vm->args[1]);
    float y = Number(vm->args[2]);
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = Mod_141201D94(x, y);
    PushValue(vm, result);
    return 1;
}

// @decomp va=0x14105d230 symbol=SQ_DegSin_14105D230 status=cleaned name=SQ_DegSin_14105D230 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_DegSin_14105D230(VM* vm)
{
    float radians = Number(vm->args[1]) * 0.01745329238474369f;
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = Sin_141203360(radians);
    PushValue(vm, result);
    return 1;
}

// @decomp va=0x14105d2d0 symbol=SQ_DegCos_14105D2D0 status=cleaned name=SQ_DegCos_14105D2D0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_DegCos_14105D2D0(VM* vm)
{
    float radians = Number(vm->args[1]) * 0.01745329238474369f;
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = Cos_141200FF0(radians);
    PushValue(vm, result);
    return 1;
}

// @decomp va=0x14105d9b0 symbol=SQ_Atan2_14105D9B0 status=cleaned name=SQ_Atan2_14105D9B0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_Atan2_14105D9B0(VM* vm)
{
    float x = Number(vm->args[1]);
    float y = Number(vm->args[2]);
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = Atan2_1412003A4(x, y);
    PushValue(vm, result);
    return 1;
}

// @decomp va=0x14105da60 symbol=SQ_Pow_14105DA60 status=cleaned name=SQ_Pow_14105DA60 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_Pow_14105DA60(VM* vm)
{
    float x = Number(vm->args[1]);
    float y = Number(vm->args[2]);
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = Pow_1411C57C0(x, y);
    PushValue(vm, result);
    return 1;
}

// @decomp va=0x14105d120 symbol=SQ_ModInt_14105D120 status=cleaned name=SQ_ModInt_14105D120 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_ModInt_14105D120(VM* vm)
{
    int x = Integer(vm->args[1]);
    int y = Integer(vm->args[2]);
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    result.integer = (x % y + y) % y;
    PushValue(vm, result);
    return 1;
}
