#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" float MathFunction_1412007E4(float);
extern "C" float MathFunction_1412009E0(float);
extern "C" float MathFunction_141200FF0(float);
extern "C" float MathFunction_1412014F0(float);
extern "C" float MathFunction_141201848(float);
extern "C" float MathFunction_141202510(float);
extern "C" float MathFunction_1412029F0(float);
extern "C" float MathFunction_141203360(float);
extern "C" float MathFunction_1412042B0(float);

template<class Operation>
static FORCEINLINE int ApplyMath(VM* vm, Operation op)
{
    const Value& arg = vm->args[1];
    float x = arg.type == 0x05000004 ? arg.number : float(arg.integer);
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = op(x);
    PushValue(vm, result);
    return 1;
}

// @decomp va=0x14105d650 symbol=SQ_Math_14105D650 status=matched name=sub_14105d650 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_Math_14105D650(VM* vm)
{
    return ApplyMath(vm, MathFunction_141203360);
}

// @decomp va=0x14105d6e0 symbol=SQ_Math_14105D6E0 status=matched name=sub_14105d6e0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_Math_14105D6E0(VM* vm)
{
    return ApplyMath(vm, MathFunction_141200FF0);
}

// @decomp va=0x14105d770 symbol=SQ_Math_14105D770 status=matched name=sub_14105d770 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_Math_14105D770(VM* vm)
{
    return ApplyMath(vm, MathFunction_1412029F0);
}

// @decomp va=0x14105d800 symbol=SQ_Math_14105D800 status=matched name=sub_14105d800 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_Math_14105D800(VM* vm)
{
    return ApplyMath(vm, MathFunction_141202510);
}

// @decomp va=0x14105d890 symbol=SQ_Math_14105D890 status=matched name=sub_14105d890 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_Math_14105D890(VM* vm)
{
    return ApplyMath(vm, MathFunction_1412042B0);
}

// @decomp va=0x14105d920 symbol=SQ_Math_14105D920 status=matched name=sub_14105d920 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_Math_14105D920(VM* vm)
{
    return ApplyMath(vm, MathFunction_1412007E4);
}

// @decomp va=0x14105db10 symbol=SQ_Math_14105DB10 status=matched name=sub_14105db10 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_Math_14105DB10(VM* vm)
{
    return ApplyMath(vm, MathFunction_141201848);
}

// @decomp va=0x14105dba0 symbol=SQ_Math_14105DBA0 status=matched name=sub_14105dba0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_Math_14105DBA0(VM* vm)
{
    return ApplyMath(vm, MathFunction_1412009E0);
}

// @decomp va=0x14105dc30 symbol=SQ_Math_14105DC30 status=matched name=sub_14105dc30 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_Math_14105DC30(VM* vm)
{
    return ApplyMath(vm, MathFunction_1412014F0);
}
