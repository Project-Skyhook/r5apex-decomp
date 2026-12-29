// @decomp-flags /fp:precise
// Squirrel bindings setting networked float fields with edict change notifications.
#include <intrin.h>
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;

namespace
{
struct NetworkChangeListener
{
    virtual void NetworkStateChanged(void* field) = 0;
};

template<typename T>
static FORCEINLINE T* KeepReceiver(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

template<size_t ListenerOffset, size_t FieldOffset>
static FORCEINLINE int SetNetworkFloat(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;

    const Value& arg = vm->args[1];
    float value = arg.type == 0x05000004 ? arg.number : float(arg.integer);
    struct Entity
    {
        u8 reserved[FieldOffset];
        float field;
    };
    auto* entity = static_cast<Entity*>(receiver);
    if (entity->field != value)
    {
        auto* listener = reinterpret_cast<NetworkChangeListener*>(entity->reserved + ListenerOffset);
        listener->NetworkStateChanged(&KeepReceiver(entity)->field);
        entity->field = value;
    }

    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
}

// @decomp va=0x140e6f040 symbol=SQ_SetNetworkFloat_140e6f040 status=cleaned name=SQ_SetNetworkFloat_140e6f040 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e6f040(VM* vm)
{
    return SetNetworkFloat<0x5a90, 0x5cb0>(vm);
}

// @decomp va=0x140e6f7d0 symbol=SQ_SetNetworkFloat_140e6f7d0 status=cleaned name=SQ_SetNetworkFloat_140e6f7d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e6f7d0(VM* vm)
{
    return SetNetworkFloat<0x5a90, 0x5cc0>(vm);
}

// @decomp va=0x140e6f930 symbol=SQ_SetNetworkFloat_140e6f930 status=cleaned name=SQ_SetNetworkFloat_140e6f930 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e6f930(VM* vm)
{
    return SetNetworkFloat<0x5a90, 0x5cbc>(vm);
}

// @decomp va=0x140e71330 symbol=SQ_SetNetworkFloat_140e71330 status=cleaned name=SQ_SetNetworkFloat_140e71330 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e71330(VM* vm)
{
    return SetNetworkFloat<0x5a90, 0x5af8>(vm);
}

// @decomp va=0x140e713e0 symbol=SQ_SetNetworkFloat_140e713e0 status=cleaned name=SQ_SetNetworkFloat_140e713e0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e713e0(VM* vm)
{
    return SetNetworkFloat<0x5a90, 0x5af4>(vm);
}

// @decomp va=0x140e71490 symbol=SQ_SetNetworkFloat_140e71490 status=cleaned name=SQ_SetNetworkFloat_140e71490 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e71490(VM* vm)
{
    return SetNetworkFloat<0x5a90, 0x5af0>(vm);
}

// @decomp va=0x140e77a20 symbol=SQ_SetNetworkFloat_140e77a20 status=cleaned name=SQ_SetNetworkFloat_140e77a20 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e77a20(VM* vm)
{
    return SetNetworkFloat<0x5a90, 0x5ad0>(vm);
}

// @decomp va=0x140e77ad0 symbol=SQ_SetNetworkFloat_140e77ad0 status=cleaned name=SQ_SetNetworkFloat_140e77ad0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e77ad0(VM* vm)
{
    return SetNetworkFloat<0x5a90, 0x5acc>(vm);
}

// @decomp va=0x140e77b80 symbol=SQ_SetNetworkFloat_140e77b80 status=cleaned name=SQ_SetNetworkFloat_140e77b80 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e77b80(VM* vm)
{
    return SetNetworkFloat<0x5a90, 0x5ac8>(vm);
}

// @decomp va=0x140e77e40 symbol=SQ_SetNetworkFloat_140e77e40 status=cleaned name=SQ_SetNetworkFloat_140e77e40 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e77e40(VM* vm)
{
    return SetNetworkFloat<0x6888, 0x689c>(vm);
}

// @decomp va=0x140e78160 symbol=SQ_SetNetworkFloat_140e78160 status=cleaned name=SQ_SetNetworkFloat_140e78160 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e78160(VM* vm)
{
    return SetNetworkFloat<0x6870, 0x6880>(vm);
}

// @decomp va=0x140e78210 symbol=SQ_SetNetworkFloat_140e78210 status=cleaned name=SQ_SetNetworkFloat_140e78210 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e78210(VM* vm)
{
    return SetNetworkFloat<0x6870, 0x687c>(vm);
}

// @decomp va=0x140e7b370 symbol=SQ_SetNetworkFloat_140e7b370 status=cleaned name=SQ_SetNetworkFloat_140e7b370 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e7b370(VM* vm)
{
    return SetNetworkFloat<0x6590, 0x65ec>(vm);
}

// @decomp va=0x140e7b420 symbol=SQ_SetNetworkFloat_140e7b420 status=cleaned name=SQ_SetNetworkFloat_140e7b420 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e7b420(VM* vm)
{
    return SetNetworkFloat<0x6590, 0x65e8>(vm);
}

// @decomp va=0x140e7b4d0 symbol=SQ_SetNetworkFloat_140e7b4d0 status=cleaned name=SQ_SetNetworkFloat_140e7b4d0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e7b4d0(VM* vm)
{
    return SetNetworkFloat<0x6590, 0x65e4>(vm);
}

// @decomp va=0x140e7b580 symbol=SQ_SetNetworkFloat_140e7b580 status=cleaned name=SQ_SetNetworkFloat_140e7b580 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e7b580(VM* vm)
{
    return SetNetworkFloat<0x6590, 0x65e0>(vm);
}

// @decomp va=0x140e7b630 symbol=SQ_SetNetworkFloat_140e7b630 status=cleaned name=SQ_SetNetworkFloat_140e7b630 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e7b630(VM* vm)
{
    return SetNetworkFloat<0x6590, 0x65dc>(vm);
}

// @decomp va=0x140e7b790 symbol=SQ_SetNetworkFloat_140e7b790 status=cleaned name=SQ_SetNetworkFloat_140e7b790 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e7b790(VM* vm)
{
    return SetNetworkFloat<0x6590, 0x65d8>(vm);
}

// @decomp va=0x140e7bb50 symbol=SQ_SetNetworkFloat_140e7bb50 status=cleaned name=SQ_SetNetworkFloat_140e7bb50 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e7bb50(VM* vm)
{
    return SetNetworkFloat<0x6590, 0x65d4>(vm);
}

// @decomp va=0x140e7bc00 symbol=SQ_SetNetworkFloat_140e7bc00 status=cleaned name=SQ_SetNetworkFloat_140e7bc00 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e7bc00(VM* vm)
{
    return SetNetworkFloat<0x6590, 0x65d0>(vm);
}

// @decomp va=0x140e7bcb0 symbol=SQ_SetNetworkFloat_140e7bcb0 status=cleaned name=SQ_SetNetworkFloat_140e7bcb0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e7bcb0(VM* vm)
{
    return SetNetworkFloat<0x6590, 0x65cc>(vm);
}

// @decomp va=0x140e7bd60 symbol=SQ_SetNetworkFloat_140e7bd60 status=cleaned name=SQ_SetNetworkFloat_140e7bd60 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e7bd60(VM* vm)
{
    return SetNetworkFloat<0x6590, 0x65c8>(vm);
}

// @decomp va=0x140e7c370 symbol=SQ_SetNetworkFloat_140e7c370 status=cleaned name=SQ_SetNetworkFloat_140e7c370 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e7c370(VM* vm)
{
    return SetNetworkFloat<0x6590, 0x65c4>(vm);
}

// @decomp va=0x140e7c420 symbol=SQ_SetNetworkFloat_140e7c420 status=cleaned name=SQ_SetNetworkFloat_140e7c420 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_140e7c420(VM* vm)
{
    return SetNetworkFloat<0x6590, 0x65c0>(vm);
}

// @decomp va=0x141022570 symbol=SQ_SetNetworkFloat_141022570 status=cleaned name=SQ_SetNetworkFloat_141022570 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SQ_SetNetworkFloat_141022570(VM* vm)
{
    return SetNetworkFloat<0x1258, 0x12fc>(vm);
}
