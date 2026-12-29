// Source Engine materialsystem: DispatchQueuedRender implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CommandBuffer
{
    void* reserved;
    u8* data;
    u32 writeOffset;
    u32 readOffset;
    volatile s64 progress;
};
extern "C" void Mat_AdvanceLinkCursor(CommandBuffer*);
}

// @decomp va=0x1403deb90 symbol=DispatchQueuedRender_1403DEB90 status=cleaned name=DispatchQueuedRender subsys=rendering
extern "C" DECOMP_NOINLINE void DispatchQueuedRender_1403DEB90(CommandBuffer* buffer)
{
    using Playback = void (*)(CommandBuffer*);
    auto progress = static_cast<u64>(buffer->progress);
    u32 read = static_cast<u32>(progress >> 32);
    if (read != static_cast<u32>(progress))
    {
        do
        {
            _ReadWriteBarrier();
            const u64 offset = buffer->readOffset;
            const auto playback = *reinterpret_cast<Playback*>(buffer->data + offset);
            buffer->readOffset = offset + sizeof(Playback);
            playback(buffer);
            if (playback != Mat_AdvanceLinkCursor)
            {
                const auto advanced = static_cast<u64>(buffer->readOffset) << 32;
                const auto previous = static_cast<u64>(read) << 32;
                progress = static_cast<u64>(_InterlockedExchangeAdd64(&buffer->progress, advanced - previous));
                read = buffer->readOffset;
            }
        } while (read != static_cast<u32>(progress));
    }
}
