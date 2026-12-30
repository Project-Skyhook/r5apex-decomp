#include "vscript/script_numeric.h"
#include "vscript/native_calls.h"

using namespace ScriptNumeric;

namespace
{
struct WeaponNames
{
    struct Methods
    {
        void* reserved[10];
        const char* (*GetName)(WeaponNames*, u32);
    }* methods;
};
extern "C" WeaponNames* g_WeaponNames_14D4EC3A0;
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void SQ_PushString(VM*, const char*, int);
}

// @decomp va=0x140e69850 size=182 symbol=SQ_GetSurvivalPropWeaponName_140E69850 status=cleaned name=sub_140e69850 subsys=server_and_world
extern "C" s32 SQ_GetSurvivalPropWeaponName_140E69850(VM* vm)
{
    void* ent;
    if (!SQ_GetReceiver_1410586E0(vm, &ent))
        return -1;
    u32 index = *reinterpret_cast<u32*>(static_cast<u8*>(ent) + 0x11fc);
    if (index == 0xff)
        DevWarning_8ddb70("Tried to get weapon name for survival prop with invalid weapon name index %d. Did you try and get a weapon name for a non-weapon survival prop?", index);
    const char* name = index == 0xff || index == 0xffff
        ? "" : g_WeaponNames_14D4EC3A0->methods->GetName(g_WeaponNames_14D4EC3A0, index);
    int result = -1;
    SQ_PushString(vm, name, -1);
    if (!vm->shared->hasError)
        result = 1;
    else
        ScriptNative::PopPendingError(vm->shared->errorHandler, vm);
    return result;
}
