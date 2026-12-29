// Source Engine engine: CTraceListData::deleting_destructor implementation.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct TraceBuffer
{
    BufferCleanup::Buffer storage;
    size_t position;
    byte scratch[0x400];
    size_t count;
    byte reserved[0x30];

    FORCEINLINE void Destroy()
    {
        count = 0;
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }
};

struct TraceList
{
    void** methods;
    TraceBuffer buffer;
};

static_assert(sizeof(TraceList) == 0x460, "Trace list allocation size");

extern "C" void* g_TraceMethods_141329D60[];
extern "C" void* g_BaseMethods_141329A98[];
extern "C" void SizedDelete_14117FCF0(void*, size_t);
}

// @decomp va=0x1401f99a0 symbol=DeleteTraceList_1401F99A0 status=cleaned name=CTraceListData::deleting_destructor subsys=engine_core
extern "C" DECOMP_NOINLINE TraceList* DeleteTraceList_1401F99A0(TraceList* list, unsigned flags)
{
    list->methods = g_TraceMethods_141329D60;
    list->buffer.Destroy();
    list->methods = g_BaseMethods_141329A98;
    if (flags & 1)
        SizedDelete_14117FCF0(list, sizeof(TraceList));
    return list;
}

