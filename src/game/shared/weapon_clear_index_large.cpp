// Source Engine: Script method clearing the networked weapon index field to -1.
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

struct WeaponState { u8 pad[0x1328]; int index; };
struct WeaponChanges
{
    virtual void Changed(void*) = 0;
};

// @decomp va=0x1410217e0 symbol=ScriptWeapon_1410217E0 status=cleaned name=ScriptWeapon_ClearIndex subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptWeapon_1410217E0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8* weapon = static_cast<u8*>(receiver);
    auto state = reinterpret_cast<WeaponState*>(weapon);
    if (state->index != -1)
    {
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(weapon), 0x1328, &address);
        reinterpret_cast<WeaponChanges*>(weapon + 0x1258)->Changed(reinterpret_cast<void*>(address));
        u64 target;
        _addcarry_u64(0, reinterpret_cast<u64>(weapon), 0x1328, &target);
        *reinterpret_cast<int*>(target) = -1;
    }

    int result = -1;
    if (!vm->shared->hasError)
        result = 0;
    else
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
    return result;
}
