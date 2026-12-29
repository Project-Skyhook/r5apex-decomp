// @decomp-flags /fp:precise
// Particle system Squirrel string lookup bindings.

#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

extern "C" void*** g_pObj_PSQ2;
extern "C" const char g_Empty_bc8600[];
extern "C" void SQ_PushString_141061A50(VM* vm, const char* s, s32 len);

static FORCEINLINE s32 FinishOne_PSQ2(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// Squirrel binding that looks up a string key via vtable +0x2E0, falling back to arg 2 if null.
// @decomp va=0x140bc7ad0 symbol=SQ_LookupStr2e0_bc7ad0 status=cleaned name=SQ_LookupStringOrDefault2E0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_LookupStr2e0_bc7ad0(VM* vm)
{
    const Value* args = vm->args;
    const char* fallback = reinterpret_cast<const char*>(args[2].object) + 0x40;
    const char* key = reinterpret_cast<const char*>(args[1].object) + 0x40;
    const char* res = reinterpret_cast<const char*(*)(void*, const char*)>((*g_pObj_PSQ2)[0x2e0 / 8])(g_pObj_PSQ2, key);
    SQ_PushString_141061A50(vm, res ? res : fallback, -1);
    return FinishOne_PSQ2(vm);
}

// Squirrel binding that looks up a string key via vtable +0x2F0, falling back to arg 2 if null.
// @decomp va=0x140bc7de0 symbol=SQ_LookupStr2f0_bc7de0 status=cleaned name=SQ_LookupStringOrDefault2F0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQ_LookupStr2f0_bc7de0(VM* vm)
{
    const Value* args = vm->args;
    const char* fallback = reinterpret_cast<const char*>(args[2].object) + 0x40;
    const char* key = reinterpret_cast<const char*>(args[1].object) + 0x40;
    const char* res = reinterpret_cast<const char*(*)(void*, const char*)>((*g_pObj_PSQ2)[0x2f0 / 8])(g_pObj_PSQ2, key);
    SQ_PushString_141061A50(vm, res ? res : fallback, -1);
    return FinishOne_PSQ2(vm);
}
