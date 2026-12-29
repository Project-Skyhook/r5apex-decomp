// @decomp-flags /fp:precise
// Source Engine: Script getter returning elapsed charge time for charge-mode weapons.
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;
extern "C" float ChargeFraction_141013470(u8*);

// @decomp va=0x141026ef0 symbol=ScriptWeapon_141026EF0 status=cleaned name=ScriptWeapon_GetChargeTime subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptWeapon_141026EF0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8* weapon = static_cast<u8*>(receiver);
    float duration = *reinterpret_cast<float*>(weapon + 0x1ca4);
    float value = 0.0f;
    if (duration == 0.0f)
        SQ_ReportError_1408DDB70("Weapon does not have a charge fire mode");
    else if (duration > 0.0f)
        value = ChargeFraction_141013470(weapon) * duration;
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = value;
    result.tag = 0x05000004;
    return Push(vm, result);
}
