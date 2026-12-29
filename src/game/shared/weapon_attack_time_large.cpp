// Source Engine: Script getter returning the maximum of two weapon attack timer floats.
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;
// @decomp va=0x141024640 symbol=ScriptWeapon_141024640 status=cleaned name=ScriptWeapon_GetMaxAttackTime subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptWeapon_141024640(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8* weapon = static_cast<u8*>(receiver);
    float* times = reinterpret_cast<float*>(weapon + 0x11f8);
    float value = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(times[0]), _mm_load_ss(times + 1)));
    Value result;
    result.tag = 0x05000004;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = value;
    return Push(vm, result);
}
