#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Page { byte data[0x2c10]; };
struct Allocator
{
    void* (*Allocate)(Allocator*, size_t, size_t);
    void (*Free)(Allocator*, void*);
};
extern "C" Allocator g_Allocator_14171C180;
extern "C" Page** g_TexturePages_167200588;
extern "C" u32 g_Used_167200560, g_PageCount_167200564;
extern "C" u64 g_Available_167200568[4];
extern "C" u64 AllocateFromPage_140412C50(u16*, u64, u64);
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);
}

// @decomp va=0x140412d40 symbol=AllocateHandles_140412D40 status=cleaned name=AllocateHandles subsys=rendering
extern "C" DECOMP_NOINLINE void AllocateHandles_140412D40(u16* out, u64 count)
{
    g_Used_167200560 += u32(count);
    u64 done = 0;
    for (size_t word = 0; word < 4; ++word)
    {
        while (u64 bits = g_Available_167200568[word])
        {
            // Count the zeroes below the first available page bit.
            u64 index = 64 * word + u32(__popcnt64((bits - 1) & ~bits));
            done += AllocateFromPage_140412C50(out + done, count - done, index);
            if (done == count)
                return;
        }
    }
    auto& alloc = g_Allocator_14171C180;
    do
    {
        if (!(g_PageCount_167200564 & 31))
        {
            u64 capacity;
            _addcarry_u64(0, 0, g_PageCount_167200564 + 32, &capacity);
            auto** pages = static_cast<Page**>(alloc.Allocate(&alloc,
                capacity * sizeof(Page*), alignof(Page*)));
            if (g_TexturePages_167200588)
            {
                MoveBytes_14119E100(pages, g_TexturePages_167200588, g_PageCount_167200564 * sizeof(Page*));
                if (g_TexturePages_167200588)
                    alloc.Free(&alloc, g_TexturePages_167200588);
            }
            g_TexturePages_167200588 = pages;
        }
        Page* page = static_cast<Page*>(alloc.Allocate(&alloc, sizeof(Page), 0));
        memset(page, 0, sizeof(Page));
        u64 index = g_PageCount_167200564++;
        g_TexturePages_167200588[index] = page;
        g_Available_167200568[index >> 6] |= 1ull << (index & 63);
        done += AllocateFromPage_140412C50(out + done, count - done, index);
    } while (done != count);
}
