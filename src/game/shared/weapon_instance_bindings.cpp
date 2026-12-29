// Squirrel native thunks applying or testing typed instance callbacks.
#include "vscript/script_numeric.h"

extern "C" bool InstanceMethod_140A3E560(void*, void*);
extern "C" bool InstanceMethod_140A55980(void*, void*);
extern "C" bool InstanceMethod_141003830(void*, void*);
extern "C" bool InstanceMethod_1410187C0(void*, void*);
extern "C" const u8 g_instanceType_141F30CF0;
extern "C" const u8 g_instanceType_1423A29D0;
extern "C" void InstanceMethod_140980230(void*, void*);
extern "C" void InstanceMethod_140A55820(void*, void*);
extern "C" void InstanceMethod_140FC1B50(void*, void*);
extern "C" void InstanceMethod_141020310(void*, void*);
extern "C" void InstanceMethod_141038200(void*, void*);

// @decomp va=0x1409c0b50 symbol=SQ_ApplyInstance_1409C0B50 status=cleaned name=SQ_ApplyInstance_1409C0B50 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ApplyInstance_1409C0B50(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ApplyInstance(vm, &g_instanceType_141F30CF0, InstanceMethod_140980230);
}

// @decomp va=0x140a65700 symbol=SQ_ApplyInstance_140A65700 status=cleaned name=SQ_ApplyInstance_140A65700 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ApplyInstance_140A65700(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ApplyInstance(vm, &g_instanceType_141F30CF0, InstanceMethod_140A55820);
}

// @decomp va=0x140fe1980 symbol=SQ_ApplyInstance_140FE1980 status=cleaned name=SQ_ApplyInstance_140FE1980 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ApplyInstance_140FE1980(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ApplyInstance(vm, &g_instanceType_1423A29D0, InstanceMethod_140FC1B50);
}

// @decomp va=0x141021ee0 symbol=SQ_ApplyInstance_141021EE0 status=cleaned name=SQ_ApplyInstance_141021EE0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ApplyInstance_141021EE0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ApplyInstance(vm, &g_instanceType_1423A29D0, InstanceMethod_141020310);
}

// @decomp va=0x14103d280 symbol=SQ_ApplyInstance_14103D280 status=cleaned name=SQ_ApplyInstance_14103D280 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_ApplyInstance_14103D280(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ApplyInstance(vm, &g_instanceType_1423A29D0, InstanceMethod_141038200);
}

// @decomp va=0x140a655b0 symbol=SQ_TestInstance_140A655B0 status=cleaned name=SQ_TestInstance_140A655B0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TestInstance_140A655B0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::TestInstance(vm, &g_instanceType_141F30CF0, InstanceMethod_140A55980);
}

// @decomp va=0x140a660b0 symbol=SQ_TestInstance_140A660B0 status=cleaned name=SQ_TestInstance_140A660B0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TestInstance_140A660B0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::TestInstance(vm, &g_instanceType_141F30CF0, InstanceMethod_140A3E560);
}

// @decomp va=0x1410256a0 symbol=SQ_TestInstance_1410256A0 status=cleaned name=SQ_TestInstance_1410256A0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TestInstance_1410256A0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::TestInstance(vm, &g_instanceType_1423A29D0, InstanceMethod_1410187C0);
}

// @decomp va=0x141026290 symbol=SQ_TestInstance_141026290 status=cleaned name=SQ_TestInstance_141026290 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_TestInstance_141026290(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::TestInstance(vm, &g_instanceType_1423A29D0, InstanceMethod_141003830);
}
