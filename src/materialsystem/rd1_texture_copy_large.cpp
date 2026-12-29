// Source Engine materialsystem: CopyTextureLevels implementation.
#include "tier0/platform.h"

namespace
{
struct Context
{
    struct Methods
    {
        void* slots[46];
        void (*CopySubresourceRegion)(Context*, void*, unsigned, unsigned, unsigned, unsigned,
                                      void*, unsigned, const void*);
    }* methods;
};
struct Texture
{
    byte reserved[0x1e];
    byte slices;
    byte padding[0x141];
    void* resource;
};
struct CopyJob
{
    byte reserved[0x28];
    unsigned levels;
    byte pad[0x24];
    Texture* texture;
    void* view;
    unsigned srcLevel, dstLevel, count;
    void* resource;
    void* newView;
    unsigned frame;
};
static_assert(sizeof(CopyJob) == 0x88, "Texture copy record");
extern "C" Context* g_Context_14D3F7F10;
extern "C" unsigned g_FirstCopy_14C1E13C0;
extern "C" unsigned g_EndCopy_14C1E13C4;
extern "C" unsigned g_Frame_14C1E13D0;
extern "C" CopyJob g_QueuedCopies_14C1E13E8[8192];
}

// @decomp va=0x1403f00d0 symbol=CopyTextureLevels_1403F00D0 status=cleaned name=CopyTextureLevels subsys=rendering
extern "C" DECOMP_NOINLINE void CopyTextureLevels_1403F00D0(CopyJob* job)
{
    void* source = job->texture->resource;
    for (unsigned i = g_FirstCopy_14C1E13C0; i != g_EndCopy_14C1E13C4; ++i)
    {
        CopyJob* prev = &g_QueuedCopies_14C1E13E8[i & 8191];
        if (prev == job)
            break;
        if (prev->texture == job->texture)
            source = prev->resource;
    }

    unsigned count = job->count;
    unsigned srcLevels = job->srcLevel + count;
    byte slices = job->texture->slices;
    for (unsigned i = 0; i != count; ++i)
    {
        unsigned dst = job->dstLevel + i;
        unsigned src = job->srcLevel + i;
        for (unsigned slice = 0; slice < slices; ++slice)
        {
            g_Context_14D3F7F10->methods->CopySubresourceRegion(g_Context_14D3F7F10,
                job->resource, dst, 0, 0, 0, source, src, nullptr);
            dst += job->levels;
            src += srcLevels;
        }
    }
    job->frame = g_Frame_14C1E13D0;
}
