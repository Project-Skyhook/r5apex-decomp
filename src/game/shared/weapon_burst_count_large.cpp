// Source Engine: Script getter returning remaining shots in the current weapon burst.
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;
// @decomp va=0x141025430 symbol=ScriptWeapon_141025430 status=cleaned name=ScriptWeapon_GetRemainingBurstCount subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptWeapon_141025430(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    u8* weapon = static_cast<u8*>(receiver);
    int* burst = reinterpret_cast<int*>(weapon + 0x155c);
    int value = burst[0] - burst[1];
    result.tag = 0x05000002;
    _ReadWriteBarrier();
    result.integer = value;
    return Push(vm, result);
}
