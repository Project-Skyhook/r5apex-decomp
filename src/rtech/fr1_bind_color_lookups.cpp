// @decomp-flags /d2SSAOptimizer-
// Source Engine rtech: BindColorLookupTextures implementation.
#include "tier0/platform.h"

namespace
{
struct Lookup
{
    byte reserved[0x28];
    u16 texture;
    u16 flags;
};
struct Lookups
{
    void* methods;
    int active[32];
    Lookup entries[32];
    u16 indices[32];
    u32 count;
};
struct TextureSlot
{
    byte reserved[0x10];
    void* resource;
    byte tail[0x40];
};

extern "C" Lookups g_Lookups_14C199FC0;
extern "C" s16 g_TextureFirst_141322DF8;
extern "C" s16 g_TextureBase_141322F68;
extern "C" int g_TextureCount_167200564;
extern "C" TextureSlot** g_TexturePages_167200588;
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void SortTopLookupWeights_1403AAF50(u16*, u16*, u16*);
extern "C" void BindLookupTexture_140411680(int, u16);
}

// @decomp va=0x1403aa780 symbol=BindColorLookupTextures_1403AA780 status=cleaned name=BindColorLookupTextures subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void BindColorLookupTextures_1403AA780()
{
    u32 count = 0;
    for (u32 i = 0; i != 32; ++i)
        if (g_Lookups_14C199FC0.active[i])
            g_Lookups_14C199FC0.indices[count++] = static_cast<u16>(i);

    g_Lookups_14C199FC0.count = count;
    u32 active = count;
    if (active > 3)
        active = 3;
    SortTopLookupWeights_1403AAF50(g_Lookups_14C199FC0.indices, g_Lookups_14C199FC0.indices + active,
                                 g_Lookups_14C199FC0.indices + count);
    u32 i = 0;
    for (; i < active; ++i)
        BindLookupTexture_140411680(i + 27, g_Lookups_14C199FC0.entries[g_Lookups_14C199FC0.indices[i]].texture);

    if (i < 3)
    {
        const u16 first = g_TextureFirst_141322DF8;
        const u16 base = g_TextureBase_141322F68;
        do
        {
            if (g_TextureCount_167200564)
            {
                int index = static_cast<s16>(first + i) - static_cast<s16>(base) + 27;
                size_t page = static_cast<u32>(index) >> 7;
                u32 row = static_cast<u32>(index) & 127;
                TextureSlot* slots = g_TexturePages_167200588[page];
                Clear_14119FFD0(reinterpret_cast<byte*>(slots) + 0x10 + sizeof(TextureSlot) * row, 0, 0x50);
            }
            ++i;
        } while (i < 3);
    }
}
