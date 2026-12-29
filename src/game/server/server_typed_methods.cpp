// Squirrel typed method bindings forwarding string and scalar arguments to server entities.
#include "vscript/script_instance.h"

extern "C" bool TypedMethod_140BFD2E0(void*);
extern "C" bool TypedMethod_140C44F20(void*);
extern "C" bool TypedMethod_140C5D730(void*);
extern "C" bool TypedMethod_140C61DE0(void*);
extern "C" bool TypedMethod_140C68030(void*);
extern "C" bool TypedMethod_140E49300(void*, void*);
extern "C" const ScriptBinding::SQTypeTag g_typeTag_1423A29D0;
extern "C" float TypedMethod_140C350F0(void*, int);
extern "C" float TypedMethod_140C35170(void*, int);
extern "C" float TypedMethod_140C351F0(void*, int);
extern "C" float TypedMethod_140C35270(void*, int);
extern "C" int TypedMethod_140C619A0(void*);
extern "C" void TypedMethod_140B53590(void*, int, void*);
extern "C" void TypedMethod_140C037F0(void*, int, void*);
extern "C" void TypedMethod_140C075E0(void*, int, void*);
extern "C" void TypedMethod_140CDA8E0(void*, void*, int);
extern "C" void TypedMethod_140D093E0(void*, int, void*);
extern "C" void TypedMethod_140D095B0(void*, int, void*);
extern "C" void TypedMethod_140D09780(void*, int, void*);
extern "C" void TypedMethod_140D0C4D0(void*, const char*, void*);
extern "C" void TypedMethod_140D748A0(void*, int, void*);
extern "C" void TypedMethod_140DD9DD0(void*, const char*, void*);
extern "C" void TypedMethod_140DDB740(void*, const char*);
extern "C" void TypedMethod_140DDB7B0(void*, const char*);
extern "C" void TypedMethod_140DDD7E0(void*, void*, int);
extern "C" void TypedMethod_140E460D0(void*, bool, u32);
extern "C" void TypedMethod_140E49040(void*, const char*);
extern "C" void TypedMethod_140F9CB50(void*, const char*);

// @decomp va=0x140c83e00 symbol=SQ_TypedApplyString_140C83E00 status=cleaned name=SQ_TypedApplyString_140C83E00 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedApplyString_140C83E00(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ApplyString(vm, &g_typeTag_1423A29D0, TypedMethod_140F9CB50);
}

// @decomp va=0x140e61360 symbol=SQ_TypedApplyString_140E61360 status=cleaned name=SQ_TypedApplyString_140E61360 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedApplyString_140E61360(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ApplyString(vm, &g_typeTag_1423A29D0, TypedMethod_140DDB7B0);
}

// @decomp va=0x140e61490 symbol=SQ_TypedApplyString_140E61490 status=cleaned name=SQ_TypedApplyString_140E61490 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedApplyString_140E61490(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ApplyString(vm, &g_typeTag_1423A29D0, TypedMethod_140DDB740);
}

// @decomp va=0x140e62ff0 symbol=SQ_TypedApplyString_140E62FF0 status=cleaned name=SQ_TypedApplyString_140E62FF0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedApplyString_140E62FF0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ApplyString(vm, &g_typeTag_1423A29D0, TypedMethod_140E49040);
}

// @decomp va=0x140c86c10 symbol=SQ_TypedReadIndexedFloat_140C86C10 status=cleaned name=SQ_TypedReadIndexedFloat_140C86C10 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedReadIndexedFloat_140C86C10(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadIndexedFloat(vm, &g_typeTag_1423A29D0, TypedMethod_140C35270);
}

// @decomp va=0x140c86ce0 symbol=SQ_TypedReadIndexedFloat_140C86CE0 status=cleaned name=SQ_TypedReadIndexedFloat_140C86CE0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedReadIndexedFloat_140C86CE0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadIndexedFloat(vm, &g_typeTag_1423A29D0, TypedMethod_140C351F0);
}

// @decomp va=0x140c87310 symbol=SQ_TypedReadIndexedFloat_140C87310 status=cleaned name=SQ_TypedReadIndexedFloat_140C87310 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedReadIndexedFloat_140C87310(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadIndexedFloat(vm, &g_typeTag_1423A29D0, TypedMethod_140C35170);
}

// @decomp va=0x140c873e0 symbol=SQ_TypedReadIndexedFloat_140C873E0 status=cleaned name=SQ_TypedReadIndexedFloat_140C873E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedReadIndexedFloat_140C873E0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadIndexedFloat(vm, &g_typeTag_1423A29D0, TypedMethod_140C350F0);
}

// @decomp va=0x140e616a0 symbol=SQ_TypedTestPair_140E616A0 status=cleaned name=SQ_TypedTestPair_140E616A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedTestPair_140E616A0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::TestPair(vm, &g_typeTag_1423A29D0, &g_typeTag_1423A29D0, TypedMethod_140E49300);
}

// @decomp va=0x140c842b0 symbol=SQ_TypedReadInteger_140C842B0 status=cleaned name=SQ_TypedReadInteger_140C842B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedReadInteger_140C842B0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::ReadInteger(vm, &g_typeTag_1423A29D0, TypedMethod_140C619A0);
}

// @decomp va=0x140c82440 symbol=SQ_TypedTest_140C82440 status=cleaned name=SQ_TypedTest_140C82440 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedTest_140C82440(ScriptNumeric::VM* vm)
{
    return ScriptBinding::Test(vm, &g_typeTag_1423A29D0, TypedMethod_140C68030);
}

// @decomp va=0x140c841d0 symbol=SQ_TypedTest_140C841D0 status=cleaned name=SQ_TypedTest_140C841D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedTest_140C841D0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::Test(vm, &g_typeTag_1423A29D0, TypedMethod_140C5D730);
}

// @decomp va=0x140c859e0 symbol=SQ_TypedTest_140C859E0 status=cleaned name=SQ_TypedTest_140C859E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedTest_140C859E0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::Test(vm, &g_typeTag_1423A29D0, TypedMethod_140C61DE0);
}

// @decomp va=0x140c85da0 symbol=SQ_TypedTest_140C85DA0 status=cleaned name=SQ_TypedTest_140C85DA0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedTest_140C85DA0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::Test(vm, &g_typeTag_1423A29D0, TypedMethod_140C44F20);
}

// @decomp va=0x140e612f0 symbol=SQ_TypedTest_140E612F0 status=cleaned name=SQ_TypedTest_140E612F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedTest_140E612F0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::Test(vm, &g_typeTag_1423A29D0, TypedMethod_140BFD2E0);
}

// @decomp va=0x140e630e0 symbol=SQ_TypedSetValidFlag_140E630E0 status=cleaned name=SQ_TypedSetValidFlag_140E630E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetValidFlag_140E630E0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetValidFlag(vm, &g_typeTag_1423A29D0, 0x800000, TypedMethod_140E460D0);
}

// @decomp va=0x140e631e0 symbol=SQ_TypedSetValidFlag_140E631E0 status=cleaned name=SQ_TypedSetValidFlag_140E631E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetValidFlag_140E631E0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetValidFlag(vm, &g_typeTag_1423A29D0, 0x200000, TypedMethod_140E460D0);
}

// @decomp va=0x140e63260 symbol=SQ_TypedSetValidFlag_140E63260 status=cleaned name=SQ_TypedSetValidFlag_140E63260 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetValidFlag_140E63260(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetValidFlag(vm, &g_typeTag_1423A29D0, 0x200, TypedMethod_140E460D0);
}

// @decomp va=0x140e632e0 symbol=SQ_TypedSetValidFlag_140E632E0 status=cleaned name=SQ_TypedSetValidFlag_140E632E0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetValidFlag_140E632E0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetValidFlag(vm, &g_typeTag_1423A29D0, 0x100, TypedMethod_140E460D0);
}

// @decomp va=0x140e633d0 symbol=SQ_TypedSetFlag_140E633D0 status=cleaned name=SQ_TypedSetFlag_140E633D0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetFlag_140E633D0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetFlag(vm, &g_typeTag_1423A29D0, 0x20, TypedMethod_140E460D0);
}

// @decomp va=0x140e63440 symbol=SQ_TypedSetFlag_140E63440 status=cleaned name=SQ_TypedSetFlag_140E63440 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetFlag_140E63440(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetFlag(vm, &g_typeTag_1423A29D0, 8, TypedMethod_140E460D0);
}

// @decomp va=0x140e634b0 symbol=SQ_TypedSetFlag_140E634B0 status=cleaned name=SQ_TypedSetFlag_140E634B0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetFlag_140E634B0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetFlag(vm, &g_typeTag_1423A29D0, 2, TypedMethod_140E460D0);
}

// @decomp va=0x140e63520 symbol=SQ_TypedSetFlag_140E63520 status=cleaned name=SQ_TypedSetFlag_140E63520 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetFlag_140E63520(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetFlag(vm, &g_typeTag_1423A29D0, 1, TypedMethod_140E460D0);
}

// @decomp va=0x140c8b5c0 symbol=SQ_TypedSetIndexed_140C8B5C0 status=cleaned name=SQ_TypedSetIndexed_140C8B5C0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetIndexed_140C8B5C0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetIndexed(vm, &g_typeTag_1423A29D0, TypedMethod_140C075E0);
}

// @decomp va=0x140c8c240 symbol=SQ_TypedSetIndexed_140C8C240 status=cleaned name=SQ_TypedSetIndexed_140C8C240 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetIndexed_140C8C240(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetIndexed(vm, &g_typeTag_1423A29D0, TypedMethod_140C037F0);
}

// @decomp va=0x140d16b30 symbol=SQ_TypedSetIndexed_140D16B30 status=cleaned name=SQ_TypedSetIndexed_140D16B30 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetIndexed_140D16B30(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetIndexed(vm, &g_typeTag_1423A29D0, TypedMethod_140D09780);
}

// @decomp va=0x140d16bc0 symbol=SQ_TypedSetIndexed_140D16BC0 status=cleaned name=SQ_TypedSetIndexed_140D16BC0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetIndexed_140D16BC0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetIndexed(vm, &g_typeTag_1423A29D0, TypedMethod_140D095B0);
}

// @decomp va=0x140d16c50 symbol=SQ_TypedSetIndexed_140D16C50 status=cleaned name=SQ_TypedSetIndexed_140D16C50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetIndexed_140D16C50(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetIndexed(vm, &g_typeTag_1423A29D0, TypedMethod_140D093E0);
}

// @decomp va=0x140d20520 symbol=SQ_TypedSetIndexed_140D20520 status=cleaned name=SQ_TypedSetIndexed_140D20520 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetIndexed_140D20520(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetIndexed(vm, &g_typeTag_1423A29D0, TypedMethod_140B53590);
}

// @decomp va=0x140d865a0 symbol=SQ_TypedSetIndexed_140D865A0 status=cleaned name=SQ_TypedSetIndexed_140D865A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetIndexed_140D865A0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetIndexed(vm, &g_typeTag_1423A29D0, TypedMethod_140D748A0);
}

// @decomp va=0x140d12cb0 symbol=SQ_TypedSetNamed_140D12CB0 status=cleaned name=SQ_TypedSetNamed_140D12CB0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetNamed_140D12CB0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetNamed(vm, &g_typeTag_1423A29D0, TypedMethod_140D0C4D0);
}

// @decomp va=0x140e6c0a0 symbol=SQ_TypedSetNamed_140E6C0A0 status=cleaned name=SQ_TypedSetNamed_140E6C0A0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetNamed_140E6C0A0(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetNamed(vm, &g_typeTag_1423A29D0, TypedMethod_140DD9DD0);
}

// @decomp va=0x140d20720 symbol=SQ_TypedSetInstanceIndex_140D20720 status=cleaned name=SQ_TypedSetInstanceIndex_140D20720 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetInstanceIndex_140D20720(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetInstanceIndex(vm, &g_typeTag_1423A29D0, TypedMethod_140CDA8E0);
}

// @decomp va=0x140e6a300 symbol=SQ_TypedSetInstanceIndex_140E6A300 status=cleaned name=SQ_TypedSetInstanceIndex_140E6A300 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_TypedSetInstanceIndex_140E6A300(ScriptNumeric::VM* vm)
{
    return ScriptBinding::SetInstanceIndex(vm, &g_typeTag_1423A29D0, TypedMethod_140DDD7E0);
}
