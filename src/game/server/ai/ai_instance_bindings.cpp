// Server AI script instance method bindings and type checks.
#include "vscript/script_numeric.h"

extern "C" bool InstanceMethod_140EBF730(void*, void*);
extern "C" const u8 g_instanceType_1423A29D0;
extern "C" void InstanceMethod_140EA41C0(void*, void*);
extern "C" void InstanceMethod_140EBF710(void*, void*);
extern "C" void InstanceMethod_140EC0E90(void*, void*);
extern "C" void InstanceMethod_140EC0F00(void*, void*);

// @decomp va=0x140f3ab10 symbol=SQ_ApplyInstance_140F3AB10 status=cleaned name=SQ_ApplyInstance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SQ_ApplyInstance_140F3AB10(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ApplyInstance(vm, &g_instanceType_1423A29D0, InstanceMethod_140EA41C0);
}

// @decomp va=0x140f3acf0 symbol=SQ_ApplyInstance_140F3ACF0 status=cleaned name=SQ_ApplyInstance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SQ_ApplyInstance_140F3ACF0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ApplyInstance(vm, &g_instanceType_1423A29D0, InstanceMethod_140EC0F00);
}

// @decomp va=0x140f3ad70 symbol=SQ_ApplyInstance_140F3AD70 status=cleaned name=SQ_ApplyInstance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SQ_ApplyInstance_140F3AD70(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ApplyInstance(vm, &g_instanceType_1423A29D0, InstanceMethod_140EC0E90);
}

// @decomp va=0x140f3be20 symbol=SQ_ApplyInstance_140F3BE20 status=cleaned name=SQ_ApplyInstance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SQ_ApplyInstance_140F3BE20(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::ApplyInstance(vm, &g_instanceType_1423A29D0, InstanceMethod_140EBF710);
}

// @decomp va=0x140f3bda0 symbol=SQ_TestInstance_140F3BDA0 status=cleaned name=SQ_TestInstance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SQ_TestInstance_140F3BDA0(ScriptNumeric::VM* vm)
{
    return ScriptNumeric::TestInstance(vm, &g_instanceType_1423A29D0, InstanceMethod_140EBF730);
}
