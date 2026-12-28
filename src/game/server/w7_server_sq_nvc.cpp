// @decomp-flags /fp:precise
// Server-side Squirrel networked field update bindings.

#include <intrin.h>
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

struct NetworkChangeListener_NVC
{
    virtual void NetworkStateChanged(void* field) = 0;
};

struct CGlobals_NVC
{
    u8 pad00[0x10];
    f32 curtime; // +0x10
};

extern "C" CGlobals_NVC* g_pGlobals_NVC;

template<typename T>
static FORCEINLINE T* KeepPtr_NVC(T* p)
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
        auto* listener = reinterpret_cast<NetworkChangeListener_NVC*>(entity->reserved + ListenerOffset);
        listener->NetworkStateChanged(&KeepPtr_NVC(entity)->field);
        entity->field = value;
    }
}

template<size_t ListenerOffset, size_t FieldOffset>
static FORCEINLINE void SetNetworkIntVal(void* receiver, s32 value)
{
    struct Entity { u8 reserved[FieldOffset]; s32 field; };
    auto* entity = static_cast<Entity*>(receiver);
    if (entity->field != value)
    {
        auto* listener = reinterpret_cast<NetworkChangeListener_NVC*>(entity->reserved + ListenerOffset);
        listener->NetworkStateChanged(&KeepPtr_NVC(entity)->field);
        entity->field = value;
    }
}

static FORCEINLINE s32 FinishVoid_NVC(VM* vm)
{
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

// @decomp va=0x140e7ac30 symbol=SQ_SetNetFloatCurTime_e7ac30 status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_SetNetFloatCurTime_e7ac30(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& arg = vm->args[1];
    f32 delta = (arg.type == 0x05000004) ? arg.number : static_cast<f32>(arg.integer);
    SetNetworkFloatVal<0x5a90, 0x5ca0>(receiver, delta + g_pGlobals_NVC->curtime);
    return FinishVoid_NVC(vm);
}
