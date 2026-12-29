// Source Engine: Dispatches queued block and integer callbacks and stores their results.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Queue
{
    void* reserved;
    u8* data;
    u32 size;
    u32 position;
};

struct BlockCall
{
    u64 (*invoke)(void*);
    u64* result;
    u8 args[64];
};

struct IntCall
{
    int (*invoke)(void*, int);
    int* result;
    void* object;
    int arg;
};
}

// @decomp va=0x1402a0910 symbol=Queue_InvokeBlock status=cleaned name=Queue_InvokeBlock subsys=engine_core
extern "C" DECOMP_NOINLINE void Queue_InvokeBlock(void* buffer)
{
    Queue* queue = static_cast<Queue*>(buffer);
    u64 address;
    _addcarry_u64(0, queue->position, reinterpret_cast<u64>(queue->data), &address);
    auto* call = reinterpret_cast<BlockCall*>(address);
    u64 value = call->invoke(call->args);
    auto out = call->result;
    queue->position += sizeof(BlockCall);
    *out = value;
}

// @decomp va=0x1402a0940 symbol=Queue_InvokeInt status=cleaned name=Queue_InvokeInt subsys=engine_core
extern "C" DECOMP_NOINLINE void Queue_InvokeInt(void* buffer)
{
    Queue* queue = static_cast<Queue*>(buffer);
    u64 address;
    _addcarry_u64(0, queue->position, reinterpret_cast<u64>(queue->data), &address);
    auto* call = reinterpret_cast<IntCall*>(address);
    int value = call->invoke(call->object, call->arg);
    auto out = call->result;
    queue->position += sizeof(IntCall);
    *out = value;
}
