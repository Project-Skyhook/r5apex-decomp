#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client script bindings: typed string, indexed float/int, and entity int methods.
// ---------------------------------------------------------------------------

extern "C" const ScriptBinding::SQTypeTag g_typeTag_141F30CF0;
extern "C" float TypedMethod_14089DD90(void*, int);
extern "C" float TypedMethod_14089DE10(void*, int);
extern "C" float TypedMethod_14089DE90(void*, int);
extern "C" float TypedMethod_14089DF10(void*, int);
extern "C" int TypedMethod_1407BE970(void*, void*);
extern "C" int TypedMethod_1408CE710(void*);
extern "C" void TypedMethod_1406EE2E0(void*, const char*);
extern "C" void TypedMethod_1406EE400(void*, const char*);
extern "C" void TypedMethod_140701580(void*, const char*);
extern "C" void TypedMethod_1407015F0(void*, const char*);
extern "C" void TypedMethod_1407CF8D0(void*, int, void*);
extern "C" void TypedMethod_1409D5460(void*, const char*);

// @decomp va=0x14070b690 symbol=SQ_TypedApplyString_14070B690 status=cleaned name=SQ_TypedApplyString_14070B690 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TypedApplyString_14070B690(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ApplyString(vm, &g_typeTag_141F30CF0, TypedMethod_1407015F0);
}

// @decomp va=0x14070b700 symbol=SQ_TypedApplyString_14070B700 status=cleaned name=SQ_TypedApplyString_14070B700 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TypedApplyString_14070B700(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ApplyString(vm, &g_typeTag_141F30CF0, TypedMethod_140701580);
}

// @decomp va=0x1407b0000 symbol=SQ_TypedApplyString_1407B0000 status=cleaned name=SQ_TypedApplyString_1407B0000 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TypedApplyString_1407B0000(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ApplyString(vm, &g_typeTag_141F30CF0, TypedMethod_1406EE400);
}

// @decomp va=0x1407b0070 symbol=SQ_TypedApplyString_1407B0070 status=cleaned name=SQ_TypedApplyString_1407B0070 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TypedApplyString_1407B0070(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ApplyString(vm, &g_typeTag_141F30CF0, TypedMethod_1406EE2E0);
}

// @decomp va=0x1408f7db0 symbol=SQ_TypedApplyString_1408F7DB0 status=cleaned name=SQ_TypedApplyString_1408F7DB0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TypedApplyString_1408F7DB0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ApplyString(vm, &g_typeTag_141F30CF0, TypedMethod_1409D5460);
}

// @decomp va=0x1408fa8e0 symbol=SQ_TypedReadIndexedFloat_1408FA8E0 status=cleaned name=SQ_TypedReadIndexedFloat_1408FA8E0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TypedReadIndexedFloat_1408FA8E0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadIndexedFloat(vm, &g_typeTag_141F30CF0, TypedMethod_14089DF10);
}

// @decomp va=0x1408fa9b0 symbol=SQ_TypedReadIndexedFloat_1408FA9B0 status=cleaned name=SQ_TypedReadIndexedFloat_1408FA9B0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TypedReadIndexedFloat_1408FA9B0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadIndexedFloat(vm, &g_typeTag_141F30CF0, TypedMethod_14089DE90);
}

// @decomp va=0x1408faef0 symbol=SQ_TypedReadIndexedFloat_1408FAEF0 status=cleaned name=SQ_TypedReadIndexedFloat_1408FAEF0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TypedReadIndexedFloat_1408FAEF0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadIndexedFloat(vm, &g_typeTag_141F30CF0, TypedMethod_14089DE10);
}

// @decomp va=0x1408fafc0 symbol=SQ_TypedReadIndexedFloat_1408FAFC0 status=cleaned name=SQ_TypedReadIndexedFloat_1408FAFC0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TypedReadIndexedFloat_1408FAFC0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadIndexedFloat(vm, &g_typeTag_141F30CF0, TypedMethod_14089DD90);
}

// @decomp va=0x1408f81f0 symbol=SQ_TypedReadInteger_1408F81F0 status=cleaned name=SQ_TypedReadInteger subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TypedReadInteger_1408F81F0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadInteger(vm, &g_typeTag_141F30CF0, TypedMethod_1408CE710);
}

// @decomp va=0x1406ae9f0 symbol=SQ_TypedSetIndexed_1406AE9F0 status=cleaned name=SQ_TypedSetIndexed subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TypedSetIndexed_1406AE9F0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetIndexed(vm, &g_typeTag_141F30CF0, TypedMethod_1407CF8D0);
}

// @decomp va=0x1406b1e80 symbol=SQ_TypedReadEntityInt_1406B1E80 status=cleaned name=SQ_TypedReadEntityInt subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_TypedReadEntityInt_1406B1E80(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadEntityInt(vm, &g_typeTag_141F30CF0, TypedMethod_1407BE970);
}
