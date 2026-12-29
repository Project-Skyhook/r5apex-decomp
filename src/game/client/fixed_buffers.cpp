// @decomp-flags /volatile:iso
#include "tier0/platform.h"
#include <utility>

// ---------------------------------------------------------------------------
// Source Engine client subsystem: fixed-size client buffer initialization.
// ---------------------------------------------------------------------------

namespace
{
struct FixedBuffer
{
    u8* data;
    u64 capacity;
    s64 index;
    u64 size;
    u8 storage[512];
    u64 tail;

    FORCEINLINE void Init(bool first) volatile
    {
        if (first)
            capacity = 32;
        data = const_cast<u8*>(storage);
        if (!first)
            capacity = 32;
        index = -1;
        size = 0;
        tail = 0;
    }
};

template<size_t... I>
static FORCEINLINE void InitBuffers(volatile FixedBuffer* buffers, std::index_sequence<I...>*)
{
    int reset[] = { (buffers[I].Init(I == 0), 0)... };
    (void)reset;
}
}

// @decomp va=0x14075c4e0 symbol=ClientBuffers_Init_14075C4E0 status=cleaned name=ClientBuffers_Init subsys=client_entities
extern "C" DECOMP_NOINLINE FixedBuffer* ClientBuffers_Init_14075C4E0(FixedBuffer* buffers)
{
    InitBuffers(buffers, static_cast<std::make_index_sequence<8>*>(nullptr));
    return buffers;
}
