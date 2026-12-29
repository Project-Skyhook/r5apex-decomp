// Squirrel typed instance method binding thunks for weapon/combat objects.
#include "vscript/script_instance.h"

extern "C" bool TypedMethod_1409F2F10(void*, void*);
extern "C" bool TypedMethod_1409F2F80(void*, void*);
extern "C" bool TypedMethod_140FB58F0(void*, void*);
extern "C" bool TypedMethod_140FB5960(void*, void*);
extern "C" const ScriptBinding::SQTypeTag g_typeTag_141F30CF0;
extern "C" const ScriptBinding::SQTypeTag g_typeTag_1423A29D0;
extern "C" float TypedMethod_1409F2E90(void*, void*);
extern "C" float TypedMethod_1409F35D0(void*, void*);
extern "C" float TypedMethod_140FB5870(void*, void*);
extern "C" float TypedMethod_140FB5FD0(void*, void*);
extern "C" int TypedMethod_1409F3030(void*);
extern "C" int TypedMethod_140A55950(void*, void*);
extern "C" int TypedMethod_140FB5A20(void*);
extern "C" void TypedMethod_141036360(void*, const char*, void*);

// @decomp va=0x140a1c610 symbol=SQ_TypedReadPairFloat_140A1C610 status=cleaned name=SQ_TypedReadPairFloat_140A1C610 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TypedReadPairFloat_140A1C610(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadPairFloat(vm, &g_typeTag_141F30CF0, &g_typeTag_141F30CF0, TypedMethod_1409F2E90);
}

// @decomp va=0x140a1c6f0 symbol=SQ_TypedReadPairFloat_140A1C6F0 status=cleaned name=SQ_TypedReadPairFloat_140A1C6F0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TypedReadPairFloat_140A1C6F0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadPairFloat(vm, &g_typeTag_141F30CF0, &g_typeTag_141F30CF0, TypedMethod_1409F35D0);
}

// @decomp va=0x140fe1e20 symbol=SQ_TypedReadPairFloat_140FE1E20 status=cleaned name=SQ_TypedReadPairFloat_140FE1E20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TypedReadPairFloat_140FE1E20(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadPairFloat(vm, &g_typeTag_1423A29D0, &g_typeTag_1423A29D0, TypedMethod_140FB5870);
}

// @decomp va=0x140fe1f00 symbol=SQ_TypedReadPairFloat_140FE1F00 status=cleaned name=SQ_TypedReadPairFloat_140FE1F00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TypedReadPairFloat_140FE1F00(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadPairFloat(vm, &g_typeTag_1423A29D0, &g_typeTag_1423A29D0, TypedMethod_140FB5FD0);
}

// @decomp va=0x140a1c4f0 symbol=SQ_TypedTestPair_140A1C4F0 status=cleaned name=SQ_TypedTestPair_140A1C4F0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TypedTestPair_140A1C4F0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::TestPair(vm, &g_typeTag_141F30CF0, &g_typeTag_141F30CF0, TypedMethod_1409F2F80);
}

// @decomp va=0x140a1c580 symbol=SQ_TypedTestPair_140A1C580 status=cleaned name=SQ_TypedTestPair_140A1C580 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TypedTestPair_140A1C580(ScriptNumeric::VM* vm)
{
    return ScriptBinding::TestPair(vm, &g_typeTag_141F30CF0, &g_typeTag_141F30CF0, TypedMethod_1409F2F10);
}

// @decomp va=0x140fe1d00 symbol=SQ_TypedTestPair_140FE1D00 status=cleaned name=SQ_TypedTestPair_140FE1D00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TypedTestPair_140FE1D00(ScriptNumeric::VM* vm)
{
    return ScriptBinding::TestPair(vm, &g_typeTag_1423A29D0, &g_typeTag_1423A29D0, TypedMethod_140FB5960);
}

// @decomp va=0x140fe1d90 symbol=SQ_TypedTestPair_140FE1D90 status=cleaned name=SQ_TypedTestPair_140FE1D90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TypedTestPair_140FE1D90(ScriptNumeric::VM* vm)
{
    return ScriptBinding::TestPair(vm, &g_typeTag_1423A29D0, &g_typeTag_1423A29D0, TypedMethod_140FB58F0);
}

// @decomp va=0x140a1c7d0 symbol=SQ_TypedReadInteger_140A1C7D0 status=cleaned name=SQ_TypedReadInteger_140A1C7D0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TypedReadInteger_140A1C7D0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadInteger(vm, &g_typeTag_141F30CF0, TypedMethod_1409F3030);
}

// @decomp va=0x140fe1fe0 symbol=SQ_TypedReadInteger_140FE1FE0 status=cleaned name=SQ_TypedReadInteger_140FE1FE0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TypedReadInteger_140FE1FE0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadInteger(vm, &g_typeTag_1423A29D0, TypedMethod_140FB5A20);
}

// @decomp va=0x141036cf0 symbol=SQ_TypedSetNamed_141036CF0 status=cleaned name=SQ_TypedSetNamed_141036CF0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TypedSetNamed_141036CF0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetNamed(vm, &g_typeTag_1423A29D0, TypedMethod_141036360);
}

// @decomp va=0x140a65630 symbol=SQ_TypedReadEntityInt_140A65630 status=cleaned name=SQ_TypedReadEntityInt_140A65630 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TypedReadEntityInt_140A65630(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadEntityInt(vm, &g_typeTag_141F30CF0, TypedMethod_140A55950);
}
