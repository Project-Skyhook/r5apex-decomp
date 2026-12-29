// Rendering: clears and deletes a render list object.
#include "tier1/utl_buffer_purge.h"

namespace
{
struct RenderList
{
    union
    {
        void** methods;
        u32 marker;
    };
    byte reserved[0x68];
    BufferCleanup::Buffer storage;
    int count;
};

static_assert(sizeof(RenderList) == 0x90, "Render list allocation size");
extern "C" void* g_RenderListMethods_14135C9A0[];
extern "C" void* g_RenderBaseMethods_14135CCB0[];
extern "C" void ClearList_1403D5BC0(RenderList*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
}

// @decomp va=0x1403d5920 symbol=DeleteRenderList_1403D5920 status=cleaned name=DeleteRenderList subsys=rendering
extern "C" DECOMP_NOINLINE RenderList* DeleteRenderList_1403D5920(RenderList* list, unsigned flags)
{
    list->methods = g_RenderListMethods_14135C9A0;
    ClearList_1403D5BC0(list);
    list->marker = 0xdeadbeef;
    list->count = 0;
    BufferCleanup::Purge(list->storage);
    BufferCleanup::Purge(list->storage);
    list->methods = g_RenderBaseMethods_14135CCB0;
    if (flags & 1)
        SizedDelete_14117FCF0(list, sizeof(RenderList));
    return list;
}
