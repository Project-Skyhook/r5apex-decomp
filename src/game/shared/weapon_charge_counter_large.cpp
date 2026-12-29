// @decomp-flags /fp:precise
// Source Engine: Script getter returning the charge counter for charge-mode weapons.
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;
extern "C" int ChargeCounter_1410138A0(u8*);

// @decomp va=0x141026bd0 symbol=ScriptWeapon_141026BD0 status=cleaned name=ScriptWeapon_GetChargeCounter subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptWeapon_141026BD0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8* weapon = static_cast<u8*>(receiver);
    int value;
    if (*reinterpret_cast<float*>(weapon + 0x1ca4) != 0.0f ||
        (*reinterpret_cast<float*>(weapon + 0x1d58) > 0.0f && weapon[0x1d65]))
        value = ChargeCounter_1410138A0(weapon);
    else
    {
        SQ_ReportError_1408DDB70("Weapon does not have a charge fire mode");
        value = 0;
    }
    Value result;
    result.object = nullptr;
    result.integer = value;
    result.tag = 0x05000002;
    return Push(vm, result);
}
