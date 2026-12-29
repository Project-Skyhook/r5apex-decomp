// @decomp-flags /fp:precise
// Shared weapon Squirrel bounded setter and string lookup bindings.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct NetworkChangeListener
{
    virtual void NetworkStateChanged(void* field) = 0;
};

extern "C" const char g_ErrBoundedInt4[];
extern "C" void*** g_pStringTable;
extern "C" void ScriptLogWarning(const char* fmt, ...);
extern "C" void SQ_PushString_141061A50(VM* vm, const char* s, s32 len);

template<typename T>
static FORCEINLINE T* KeepPtr(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

static FORCEINLINE s32 FinishVoid(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE s32 FinishOne(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// Validates val in [0, 4], updates field +0x12C8, and notifies listener at +0x1258 if changed.
// @decomp va=0x141022dd0 symbol=SQ_Weapon_SetBoundedListener12C8 status=cleaned name=SQ_Weapon_SetBoundedListener12C8 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_SetBoundedListener12C8(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0 || val > 4)
    {
        ScriptLogWarning(g_ErrBoundedInt4, val, 5);
    }
    else
    {
        struct Entity { u8 reserved[0x12c8]; s32 field; };
        auto* entity = static_cast<Entity*>(raw);
        if (entity->field != val)
        {
            auto* listener = reinterpret_cast<NetworkChangeListener*>(entity->reserved + 0x1258);
            listener->NetworkStateChanged(&KeepPtr(entity)->field);
            entity->field = val;
        }
    }
    return FinishVoid(vm);
}

// Looks up the string associated with ID at +0x1328 via g_pStringTable vfunc +0x20 and pushes it.
// @decomp va=0x141021ab0 symbol=SQ_Weapon_GetLookupString1328 status=cleaned name=SQ_Weapon_GetLookupString1328 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Weapon_GetLookupString1328(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    s32 id = *reinterpret_cast<s32*>(static_cast<u8*>(raw) + 0x1328);
    const char* s = reinterpret_cast<const char*(*)(void*, s32)>((*g_pStringTable)[0x20 / 8])(g_pStringTable, id);
    SQ_PushString_141061A50(vm, s, -1);
    return FinishOne(vm);
}
