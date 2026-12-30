#include "vscript/script_instance.h"

using namespace ScriptBinding;
extern "C" void WeaponSetSettings_141035F90(void*, const char*);

// @decomp va=0x141037d30 size=92 symbol=SQ_SetWeaponSettings_141037D30 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_SetWeaponSettings_141037D30(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value* args = vm->args;
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(args), sizeof(Value), &address);
    const char* name = reinterpret_cast<const Value*>(address)->stringObject + 0x40;
    WeaponSetSettings_141035F90(receiver, name);
    return Finish(vm, 0);
}
