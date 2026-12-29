// Source Engine: Script getter returning clamped non-negative weapon capacity.
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

// @decomp va=0x141028190 symbol=ScriptWeapon_141028190 status=cleaned name=ScriptWeapon_GetCapacity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptWeapon_141028190(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8* weapon = static_cast<u8*>(receiver);
    int cap = *reinterpret_cast<int*>(weapon + 0x1ac8);
    int value = cap > 0 ? cap : 0;
    Value result;
    result.tag = 0x05000002;
    result.object = nullptr;
    result.integer = value;
    return Push(vm, result);
}
