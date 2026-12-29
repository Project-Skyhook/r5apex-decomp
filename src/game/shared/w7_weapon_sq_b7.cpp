// @decomp-flags /fp:precise
// Shared weapon Squirrel name getter binding.

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" const char g_ErrMissingWeaponName[];
extern "C" void ScriptLogWarning(const char* fmt, ...);
extern "C" void SQ_PushString_141061A50(VM* vm, const char* s, s32 len);

static FORCEINLINE s32 FinishOne(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// Pushes the string at (+0x1228) + 6, logging a warning and pushing null if the pointer is null.
// @decomp va=0x140fe30d0 symbol=SQ_Weapon_GetSubName1228 status=cleaned name=SQ_Weapon_GetSubName1228 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_GetSubName1228(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const char* p = *reinterpret_cast<const char**>(static_cast<u8*>(raw) + 0x1228);
    if (!p)
        ScriptLogWarning(g_ErrMissingWeaponName);
    SQ_PushString_141061A50(vm, !p ? nullptr : (p + 6), -1);
    return FinishOne(vm);
}
