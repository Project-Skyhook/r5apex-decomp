// @decomp-flags /fp:precise
// Server-side Squirrel global entity float getter and bounded notified setter.

#include "vscript/script_numeric.h"
#include <intrin.h>

using namespace ScriptNumeric;

struct NetworkChangeListener
{
    virtual void NetworkStateChanged(void* field) = 0;
};

extern "C" u8** g_ppGlobalEnts;
extern "C" s32 g_nGlobalEntCount;
extern "C" const char g_ErrEntIndexInvalid[];
extern "C" const char g_ErrBoundedInt8[];
extern "C" void ScriptLogWarning(const char* fmt, ...);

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

static FORCEINLINE s32 PushFloat(VM* vm, f32 v)
{
    Value res = {};
    res.tag = 0x05000004;
    res.number = v;
    return Push(vm, res);
}

// Bounds-checks idx against g_nGlobalEntCount and returns float at entry+0xC88 (or 0.0f with warning).
// @decomp va=0x140e61870 symbol=SQ_Server_GetGlobalEntFloat status=cleaned name=SQ_Server_GetGlobalEntFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_GetGlobalEntFloat(VM* vm)
{
    const Value& arg = vm->args[1];
    s32 idx = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    f32 val;
    if (idx < 0 || idx >= g_nGlobalEntCount || !g_ppGlobalEnts[idx])
    {
        ScriptLogWarning(g_ErrEntIndexInvalid, idx);
        val = 0.0f;
    }
    else
    {
        val = *reinterpret_cast<f32*>(g_ppGlobalEnts[idx] + 0xc88);
    }
    return PushFloat(vm, val);
}

// Validates val in [0, 8], updates field +0x6EE0, and notifies listener at +0x6EC0 if changed.
// @decomp va=0x140e726f0 symbol=SQ_Server_SetBoundedListener6EE0 status=cleaned name=SQ_Server_SetBoundedListener6EE0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetBoundedListener6EE0(VM* vm)
{
    void* raw;
    if (!SQ_GetReceiver_1410586E0(vm, &raw))
        return -1;
    const Value& arg = vm->args[1];
    s32 val = (arg.type == 0x05000002) ? arg.integer : static_cast<s32>(arg.number);
    if (val < 0 || val > 8)
    {
        ScriptLogWarning(g_ErrBoundedInt8, val, 9);
    }
    else
    {
        struct Entity { u8 reserved[0x6ee0]; s32 field; };
        auto* entity = static_cast<Entity*>(raw);
        if (entity->field != val)
        {
            auto* listener = reinterpret_cast<NetworkChangeListener*>(entity->reserved + 0x6ec0);
            listener->NetworkStateChanged(&KeepPtr(entity)->field);
            entity->field = val;
        }
    }
    return FinishVoid(vm);
}
