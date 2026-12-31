#include "tier0/pointer_bits.h"
#include "vscript/script_instance.h"

using ScriptBinding::VM;
using ScriptBinding::Finish;
using ScriptNumeric::SQ_GetReceiver_1410586E0;
extern "C" void ResetWeaponSelection_14101C950(byte*);
extern "C" void ResetActivity_1410078B0(byte*);

// @decomp va=0x141024b10 symbol=Script_WeaponStep_141024B10 status=cleaned name=Script_WeaponStep subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Script_WeaponStep_141024B10(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(PointerOps::ThroughSimd(vm), PointerOps::ThroughCarry(&receiver)))
        return -1;
    vm = PointerOps::ThroughSimd(vm);
    ResetWeaponSelection_14101C950(static_cast<byte*>(PointerOps::ThroughSimd(receiver)));
    ResetActivity_1410078B0(static_cast<byte*>(receiver));
    return Finish(PointerOps::ThroughCarry(vm), 0);
}
