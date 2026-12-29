// VGui: clears panel backing buffers.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct Vector
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Destroy()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};

struct PanelBuffer
{
    void* owner;
    Vector values;
};

struct PanelBuffers
{
    PanelBuffer* entries;
    s64 capacity;
    s64 growSize;
    int count;
};
}

// @decomp va=0x140489ff0 symbol=ClearPanelBuffers_140489ff0 status=cleaned name=ClearPanelBuffers subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ClearPanelBuffers_140489ff0(PanelBuffers* buffers)
{
    for (int index = buffers->count - 1; index >= 0; --index)
        buffers->entries[index].values.Destroy();
    buffers->count = 0;
}
