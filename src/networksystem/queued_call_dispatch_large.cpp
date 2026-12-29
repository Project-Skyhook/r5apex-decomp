// Source Engine networksystem: CallQueue_Dispatch implementation.
#include "tier0/platform.h"

struct QueuedCall
{
    void (*invoke)(void*, int, int, int, int, byte, float, float, float, float,
                   int, int, void*, int, int, float, int);
    void* context;
    int arg1, arg2, arg3, arg4;
    byte flags;
    float x, y, z, w;
    int arg5, arg6;
    void* payload;
    int arg7, arg8;
    float scale;
    int arg9;
};

struct CallQueue
{
    void* owner;
    byte* data;
    unsigned int size, readOffset;
};

// @decomp va=0x140337e30 symbol=CallQueue_Dispatch_140337E30 status=cleaned name=CallQueue_Dispatch subsys=network
extern "C" DECOMP_NOINLINE void CallQueue_Dispatch_140337E30(CallQueue* queue)
{
    const auto* call = reinterpret_cast<const QueuedCall*>(queue->data + queue->readOffset);
    call->invoke(call->context, call->arg1, call->arg2, call->arg3, call->arg4,
                 call->flags, call->x, call->y, call->z, call->w, call->arg5,
                 call->arg6, call->payload, call->arg7, call->arg8, call->scale, call->arg9);
    queue->readOffset += sizeof(QueuedCall);
}
