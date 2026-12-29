// Source Engine: Script getter checking a status flag bit on the resolved weapon owner.
#include "vscript/script_numeric.h"
using namespace ScriptNumeric;

struct WeaponOwnerEntry
{
    u8* entity;
    u32 serial;
    u8 reserved[36];
};
extern WeaponOwnerEntry g_Entities_14241F1A8[];
extern "C" void PushBool_141061CD0(VM*, int);

// @decomp va=0x141027280 symbol=ScriptWeapon_141027280 status=cleaned name=ScriptWeapon_HasOwnerFlag subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int ScriptWeapon_141027280(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8* weapon = static_cast<u8*>(receiver);
    u8* owner = nullptr;
    if (weapon[0x23fc])
    {
        u32 handle = *reinterpret_cast<u32*>(weapon + 0x11f0);
        if (handle != ~0u)
        {
            const WeaponOwnerEntry& entry = g_Entities_14241F1A8[u16(handle)];
            if (entry.serial == (handle >> 16))
                owner = entry.entity;
        }
    }
    PushBool_141061CD0(vm, owner ? ((owner[0x234] >> 3) & 1) : 0);

    if (!vm->shared->hasError)
        return 1;
    SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
    return -1;
}
