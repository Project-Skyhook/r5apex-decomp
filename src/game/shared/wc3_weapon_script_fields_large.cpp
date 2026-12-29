// Source Engine game/shared: SetWeaponScriptFields implementation.
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

namespace
{
struct ScriptContext
{
    void* methods;
    VM* vm;
};
extern "C" ScriptContext* g_Script_14D4EA680;
extern "C" int g_Table_1427D4D48;
extern "C" int g_First_1427D4CD8;
extern "C" int g_Second_1427D4D68;
extern "C" int g_Flag_1427D4CB8;
extern "C" int g_Value_1427D4D18;
extern "C" int g_Count_1427D4CF8;
extern "C" void PushTable_141063280(VM*, int);
extern "C" void PushEntity_141061D30(VM*, void*);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" void SetField_1410633B0(VM*, int);

static FORCEINLINE void PushInt(VM* vm, int n)
{
    Value result;
    result.tag = 0x05000002;
    result.object = nullptr;
    result.integer = n;
    PushValue(vm, result);
}
}

// @decomp va=0x14100b0c0 symbol=SetWeaponScriptFields_14100B0C0 status=cleaned name=SetWeaponScriptFields subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetWeaponScriptFields_14100B0C0(void* first, void* second, bool flag, int value, int count)
{
    VM* vm = g_Script_14D4EA680->vm;
    PushTable_141063280(vm, g_Table_1427D4D48);
    PushEntity_141061D30(vm, first);
    SetField_1410633B0(vm, g_First_1427D4CD8);
    PushEntity_141061D30(vm, second);
    SetField_1410633B0(vm, g_Second_1427D4D68);
    PushBool_141061CD0(vm, flag);
    SetField_1410633B0(vm, g_Flag_1427D4CB8);
    PushInt(vm, value);
    SetField_1410633B0(vm, g_Value_1427D4D18);
    PushInt(vm, count);
    SetField_1410633B0(vm, g_Count_1427D4CF8);
}
