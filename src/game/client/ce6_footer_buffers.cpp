#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: FooterBuffers_Destroy.
// ---------------------------------------------------------------------------

namespace {
struct Allocator;
struct AllocatorMethods {
    void* pad00[5];
    void (*Free)(Allocator*, void*);
};
struct Allocator { AllocatorMethods* methods; };
struct Buffer {
    void* data;
    uint64 capacity;
    int64 allocationFlags;
    uint64 size;
};
struct FooterBuffers {
    Buffer buffers[6];
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE void Clear(Buffer& buffer, uint64 empty) {
    buffer.size = empty;
    if (buffer.allocationFlags >= static_cast<int64>(empty)) {
        void* data = buffer.data;
        if (data) {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator) {
                allocator = GetAllocator_140462930();
                data = buffer.data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, data);
            buffer.data = nullptr;
        }
        buffer.capacity = empty;
    }
}
}

// @decomp va=0x14093e430 symbol=FooterBuffers_Destroy status=cleaned name=FooterBuffers_Destroy subsys=client_entities
extern "C" void FooterBuffers_Destroy(FooterBuffers* buffers) {
    const uint64 empty = 0;
    Clear(buffers->buffers[5], empty);
    Clear(buffers->buffers[4], empty);
    Clear(buffers->buffers[3], empty);
    Clear(buffers->buffers[2], empty);
    Clear(buffers->buffers[1], empty);
    Clear(buffers->buffers[0], empty);
}
