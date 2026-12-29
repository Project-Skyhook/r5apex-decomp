// @decomp-flags /fp:precise
// Source Engine: Script getter for weapon armor-type indexed integer values.
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

// @decomp va=0x141023b30 symbol=ScriptWeapon_141023B30 status=cleaned name=ScriptWeapon_GetArmorTypeValue subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptWeapon_141023B30(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8* weapon = static_cast<u8*>(receiver);
    const Value& input = vm->args[1];
    int armorType = input.type == 0x05000002 ? input.integer : int(input.number);
    int value;
    if (u32(armorType) <= 1)
    {
        const int* values = reinterpret_cast<const int*>(weapon + 0x1a18);
        value = armorType == 1 && values[1] >= 0 ? values[1] : values[0];
    }
    else
    {
        SQ_ReportError_1408DDB70("Invalid armortype value.");
        value = 0;
    }
    Value result;
    result.object = nullptr;
    result.integer = value;
    result.tag = 0x05000002;
    return Push(vm, result);
}
