#include "vscript/script_numeric.h"

using ScriptNumeric::VM;

extern "C" s32 SQ_EndSignal_14104A240(VM* vm, s32 offset);
extern "C" s32 SQ_Signal_14104B010(VM* vm, s32 offset);
extern "C" s32 SQ_WaitSignal_14104B2B0(VM* vm, bool option, bool timeout, s32 offset);

// @decomp va=0x14104a3d0 symbol=SQ_EndSignalGlobal status=cleaned name=SQ_EndSignalGlobal subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 SQ_EndSignalGlobal(VM* vm)
{
    return SQ_EndSignal_14104A240(vm, 0);
}

// @decomp va=0x14104a3e0 symbol=SQ_EndSignalMethod status=cleaned name=SQ_EndSignalMethod subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 SQ_EndSignalMethod(VM* vm)
{
    return SQ_EndSignal_14104A240(vm, -1);
}

// @decomp va=0x14104b290 symbol=SQ_SignalGlobal status=cleaned name=SQ_SignalGlobal subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 SQ_SignalGlobal(VM* vm)
{
    return SQ_Signal_14104B010(vm, 0);
}

// @decomp va=0x14104b2a0 symbol=SQ_SignalMethod status=cleaned name=SQ_SignalMethod subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 SQ_SignalMethod(VM* vm)
{
    return SQ_Signal_14104B010(vm, -1);
}

// @decomp va=0x14104b750 symbol=SQ_WaitSignalGlobal status=cleaned name=SQ_WaitSignalGlobal subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 SQ_WaitSignalGlobal(VM* vm, bool option)
{
    return SQ_WaitSignal_14104B2B0(vm, option, false, 0);
}

// @decomp va=0x14104b760 symbol=SQ_WaitSignalTimeoutGlobal status=cleaned name=SQ_WaitSignalTimeoutGlobal subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 SQ_WaitSignalTimeoutGlobal(VM* vm, bool option)
{
    return SQ_WaitSignal_14104B2B0(vm, option, true, 0);
}

// @decomp va=0x14104b770 symbol=SQ_WaitSignalMethod status=cleaned name=SQ_WaitSignalMethod subsys=squirrel_vm
extern "C" DECOMP_NOINLINE s32 SQ_WaitSignalMethod(VM* vm, bool option)
{
    return SQ_WaitSignal_14104B2B0(vm, option, false, -1);
}
