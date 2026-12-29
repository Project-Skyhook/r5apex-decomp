// @decomp-flags /fp:precise
// Server-side Squirrel networked float update binding using NetworkStateChanged listener.

#include <intrin.h>
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

struct NetworkChangeListener
{
    virtual void NetworkStateChanged(void* field) = 0;
};

struct CGlobalVars
{
    u8 pad00[0x10];
    f32 curtime; // +0x10
};

extern "C" CGlobalVars* g_pGlobals;

template<typename T>
static FORCEINLINE T* KeepPtr(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

template<size_t ListenerOffset, size_t FieldOffset>
static FORCEINLINE void SetNetworkFloatVal(void* receiver, f32 value)
{
    struct Entity { u8 reserved[FieldOffset]; f32 field; };
    auto* entity = static_cast<Entity*>(receiver);
    if (entity->field != value)
    {
        auto* listener = reinterpret_cast<NetworkChangeListener*>(entity->reserved + ListenerOffset);
        listener->NetworkStateChanged(&KeepPtr(entity)->field);
        entity->field = value;
    }
}

static FORCEINLINE s32 FinishVoid(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// Sets networked float at entity+0x5CA0 to (curtime + arg), notifying listener at +0x5A90 if changed.
// @decomp va=0x140e7ac30 symbol=SQ_Server_SetNetFloatCurTime5CA0 status=cleaned name=SQ_Server_SetNetFloatCurTime5CA0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_Server_SetNetFloatCurTime5CA0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& arg = vm->args[1];
    f32 delta = (arg.type == 0x05000004) ? arg.number : static_cast<f32>(arg.integer);
    SetNetworkFloatVal<0x5a90, 0x5ca0>(receiver, delta + g_pGlobals->curtime);
    return FinishVoid(vm);
}
