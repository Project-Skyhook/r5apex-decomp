#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Resource
{
    virtual void QueryInterface() = 0;
    virtual u32 AddRef() = 0;
    virtual u32 Release() = 0;
};
struct SliceViews
{
    Resource* views[256];
    bool active;
};
union View
{
    Resource* single;
    SliceViews* slices;
};
struct Entry
{
    Resource* texture;
    View read, write;
    Resource* extra[2];
    View targets[2];
    byte pad[8];
    u16 readCount, writeCount, targetCount;
    byte rest[18];
};
struct Page
{
    u64 used[2];
    Entry entries[128];
};
static_assert(sizeof(Page) == 0x2c10, "Texture page size");
extern "C" Page** g_TexturePages_167200588;
extern "C" s16 g_TextureBase_141322F68;
extern "C" u32 g_Used_167200560;
extern "C" u64 g_Available_167200568[4];

static FORCEINLINE void Release(Resource*& resource)
{
    if (resource)
    {
        resource->Release();
        resource = nullptr;
    }
}
static FORCEINLINE void ReleaseSlices(SliceViews*& slices, const u16& count)
{
    if (slices)
    {
        auto* views = slices->views;
        for (size_t i = 0; i < count; ++i)
            Release(views[i]);
        _ReadBarrier();
        slices->active = false;
        slices = nullptr;
    }
}
static FORCEINLINE void ReleaseView(View& view, const u16& count)
{
    if (count)
        ReleaseSlices(view.slices, count);
    else
    {
        _ReadBarrier();
        Release(view.single);
    }
}
}

// @decomp va=0x140410f80 symbol=ReleaseTexHandle_140410F80 status=cleaned name=ReleaseTexHandle subsys=rendering
extern "C" DECOMP_NOINLINE void ReleaseTexHandle_140410F80(u16 handle, bool freeSlot)
{
    u32 index = s16(handle) - g_TextureBase_141322F68;
    u32 page = index >> 7;
    u32 slot = index & 127;
    Entry& entry = g_TexturePages_167200588[page]->entries[slot];
    Release(entry.texture);

    if (entry.targetCount > 0)
    {
        for (int i = 0; i < 2; ++i)
            ReleaseSlices(entry.targets[i].slices, entry.targetCount);
    }
    else
    {
        for (int i = 0; i < 2; ++i)
            Release(entry.targets[i].single);
    }
    ReleaseView(entry.read, entry.readCount);
    ReleaseView(entry.write, entry.writeCount);
    Release(entry.extra[0]);
    Release(entry.extra[1]);
    if (freeSlot)
    {
        --g_Used_167200560;
        _ReadBarrier();
        u64* bits = g_TexturePages_167200588[page]->used;
        bits[u64(slot) >> 6] &= ~(1ull << (slot & 63));
        g_Available_167200568[u64(page) >> 6] |= 1ull << (page & 63);
    }
}
