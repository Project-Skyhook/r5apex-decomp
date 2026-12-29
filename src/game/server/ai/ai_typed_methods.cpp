// Server AI script bindings reading typed entity fields and setting instance indices.
#include "vscript/script_instance.h"

extern "C" const ScriptBinding::SQTypeTag g_typeTag_1423A29D0;
extern "C" float TypedMethod_140EBF7C0(void*, void*);
extern "C" float TypedMethod_140EBF820(void*, void*);
extern "C" float TypedMethod_140EBF920(void*, void*);
extern "C" int TypedMethod_140B3D960(void*, void*);
extern "C" void TypedMethod_140EBCCC0(void*, void*, int);
extern "C" void TypedMethod_140EBD080(void*, void*, int);

// @decomp va=0x140f3d3f0 symbol=SQ_TypedSetInstanceIndex_140F3D3F0 status=cleaned name=SQ_TypedSetInstanceIndex_140F3D3F0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SQ_TypedSetInstanceIndex_140F3D3F0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetInstanceIndex(vm, &g_typeTag_1423A29D0, TypedMethod_140EBD080);
}

// @decomp va=0x140f3d590 symbol=SQ_TypedSetInstanceIndex_140F3D590 status=cleaned name=SQ_TypedSetInstanceIndex_140F3D590 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SQ_TypedSetInstanceIndex_140F3D590(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetInstanceIndex(vm, &g_typeTag_1423A29D0, TypedMethod_140EBCCC0);
}

// @decomp va=0x140f3bb30 symbol=SQ_TypedReadEntityFloat_140F3BB30 status=cleaned name=SQ_TypedReadEntityFloat_140F3BB30 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SQ_TypedReadEntityFloat_140F3BB30(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadEntityFloat(vm, &g_typeTag_1423A29D0, TypedMethod_140EBF920);
}

// @decomp va=0x140f3bc00 symbol=SQ_TypedReadEntityFloat_140F3BC00 status=cleaned name=SQ_TypedReadEntityFloat_140F3BC00 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SQ_TypedReadEntityFloat_140F3BC00(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadEntityFloat(vm, &g_typeTag_1423A29D0, TypedMethod_140EBF820);
}

// @decomp va=0x140f3bcd0 symbol=SQ_TypedReadEntityFloat_140F3BCD0 status=cleaned name=SQ_TypedReadEntityFloat_140F3BCD0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SQ_TypedReadEntityFloat_140F3BCD0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadEntityFloat(vm, &g_typeTag_1423A29D0, TypedMethod_140EBF7C0);
}

// @decomp va=0x140f392d0 symbol=SQ_TypedReadEntityInt_140F392D0 status=cleaned name=SQ_TypedReadEntityInt subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SQ_TypedReadEntityInt_140F392D0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadEntityInt(vm, &g_typeTag_1423A29D0, TypedMethod_140B3D960);
}
