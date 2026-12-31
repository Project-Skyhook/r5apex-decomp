// @decomp-ltcg
// Source Engine: dlmalloc memory space initialization.
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

extern "C"
{
    struct malloc_segment
    {
        u8* base;
        size_t size;
        malloc_segment* next;
        u32 sflags;
        u32 pad1c;
    };

    struct malloc_state
    {
        u8 pad00[0x10];
        size_t topsize;        // +0x10
        u8* least_addr;        // +0x18
        u8 pad20[0x08];
        u8* top;               // +0x28
        size_t trim_check;     // +0x30
        u64 release_checks;    // +0x38
        u64 magic;             // +0x40
        u8 pad48[0x310];
        size_t footprint;      // +0x358
        size_t max_footprint;  // +0x360
        u32 mflags;            // +0x368
        u8 pad36c[0x1c];
        malloc_segment seg;    // +0x388
        u8 pad3a8[0x28];
    };

    extern size_t g_dlmalloc_trim_thresh_167F4F530;
    extern u64 g_dlmalloc_magic_167F4F510;
    extern u32 g_dlmalloc_mflags_167F4F538;
    extern void dlmalloc_init_bins_1404699D0(malloc_state* m);
    extern void* memset(void* dst, s32 val, size_t n);
}

static FORCEINLINE size_t align_offset(void* p)
{
    size_t rem = (size_t)p & 0xf;
    return rem == 0 ? 0 : ((-(s64)rem) & 0xf);
}

// @decomp va=0x14046bf60 symbol=dlmalloc_init_mspace_14046BF60 status=cleaned name=sub_14046bf60 subsys=engine_core
extern "C" DECOMP_NOINLINE malloc_state* dlmalloc_init_mspace_14046BF60(u8* tbase, size_t tsize)
{
    size_t mpad = align_offset(tbase);
    u8* chunk = tbase + mpad;
    malloc_state* m = (malloc_state*)(chunk + 0x10);
    memset(m, 0, 0x3d0);
    *(size_t*)(chunk + 8) = 0x3d3;
    m->magic = g_dlmalloc_magic_167F4F510;
    m->mflags = g_dlmalloc_mflags_167F4F538 | 4;
    m->least_addr = tbase;
    m->seg.base = tbase;
    m->max_footprint = tsize;
    m->footprint = tsize;
    m->seg.size = tsize;
    m->release_checks = 0xff;
    *(u64*)((u8*)m + 0x3a8) = 0;
    *(u64*)((u8*)m + 0x3b0) = 0;
    dlmalloc_init_bins_1404699D0(m);
    size_t used = (*(size_t*)((u8*)m - 8) & ~(size_t)7) - 0x10;
    u8* top = (u8*)m + used;
    size_t tsz = (tsize - 0x50) + (tbase - top);
    size_t align = align_offset(top);
    top += align;
    tsz -= align;
    m->topsize = tsz;
    m->top = top;
    *(size_t*)(top + 8) = tsz | 1;
    *(size_t*)(PointerOps::ThroughSimd(top) + tsz + 8) = 0x50;
    m->trim_check = g_dlmalloc_trim_thresh_167F4F530;
    return m;
}
