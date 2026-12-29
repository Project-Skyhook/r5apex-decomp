// Rendering: removes a display entry.
#include "tier0/platform.h"

namespace
{
struct CallbackList
{
    void** entries;
    u8 reserved[16];
    int count;
};
struct RenderState
{
    byte reserved[0x998];
    CallbackList displays;
};

extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

static FORCEINLINE int Find(const CallbackList& list, void* callback)
{
    for (int i = 0; i < list.count; ++i)
        if (list.entries[i] == callback)
            return i;
    return -1;
}

static FORCEINLINE void Remove(CallbackList& list, void* callback)
{
    int index = Find(list, callback);
    if (index != -1)
    {
        s64 tail = list.count - index - 1;
        if (tail > 0)
            MoveBytes_14119E100(list.entries + index, list.entries + (index + 1), tail * sizeof(void*));
        --list.count;
    }
}
}

// @decomp va=0x1403c9a80 symbol=RemoveDisplay_1403C9A80 status=cleaned name=RemoveDisplay subsys=rendering
extern "C" DECOMP_NOINLINE void RemoveDisplay_1403C9A80(RenderState* self, void* display)
{
    Remove(self->displays, display);
}
