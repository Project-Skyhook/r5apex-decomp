// Source Engine codecs/miles script bridge: typed string setter and float pair reader bindings.
#include "vscript/script_instance.h"

extern "C" const ScriptBinding::SQTypeTag g_typeTag_1423A29D0;
extern "C" float TypedMethod_141045A20(void*, void*);
extern "C" void TypedMethod_141041EE0(void*, const char*);
extern "C" void TypedMethod_141042010(void*, const char*);

// @decomp va=0x141044d40 symbol=SQ_TypedApplyString_141044D40 status=cleaned name=SQ_TypedApplyString subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_TypedApplyString_141044D40(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ApplyString(vm, &g_typeTag_1423A29D0, TypedMethod_141042010);
}

// @decomp va=0x141044db0 symbol=SQ_TypedApplyString_141044DB0 status=cleaned name=SQ_TypedApplyString subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_TypedApplyString_141044DB0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ApplyString(vm, &g_typeTag_1423A29D0, TypedMethod_141041EE0);
}

// @decomp va=0x141047240 symbol=SQ_TypedReadPairFloat_141047240 status=cleaned name=SQ_TypedReadPairFloat subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int SQ_TypedReadPairFloat_141047240(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadPairFloat(vm, &g_typeTag_1423A29D0, &g_typeTag_1423A29D0, TypedMethod_141045A20);
}
