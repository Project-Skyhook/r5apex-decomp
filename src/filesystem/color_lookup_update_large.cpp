// Source Engine filesystem/input layer: updates color lookup table entries.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Lookup
{
    u8 pad[0x20];
    float weight;
    float nextWeight;
    u16 texture;
    u16 flags;
};
struct Lookups
{
    void* vtable;
    int active[32];
    Lookup entries[32];
    u16 indices[32];
    u32 count;
};
struct Texture
{
    u8 data[80];
    u8 pad[8];
};
struct Page
{
    u8 pad[16];
    Texture textures[128];
};

extern "C" Lookups g_Lookups_14C199FC0;
extern "C" const short g_TextureBase_141322DF8;
extern "C" const short g_FirstTexture_141322F68;
extern "C" int g_NumTextures_167200564;
extern "C" Page** g_Pages_167200588;
extern "C" void SortLookups_1403AAF50(u16*, u16*, u16*);
extern "C" void BindTexture_140411680(u32, u16);
}

// @decomp va=0x1403aab10 symbol=UpdateColorLookups_1403AAB10 status=cleaned name=UpdateColorLookups subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void UpdateColorLookups_1403AAB10()
{
    Lookups& lookups = g_Lookups_14C199FC0;
    for (u32 i = 0; i != 32; ++i)
    {
        if (lookups.active[i])
            lookups.entries[i].weight = lookups.entries[i].nextWeight;
    }

    u32 count = 0;
    for (u32 i = 0; i != 32; ++i)
    {
        if (lookups.active[i])
            lookups.indices[count++] = static_cast<u16>(i);
    }
    u32 used = count > 3 ? 3 : count;
    lookups.count = count;
    SortLookups_1403AAF50(lookups.indices, lookups.indices + used, lookups.indices + count);
    u32 i = 0;
    if (used) do
        BindTexture_140411680(i + 27, lookups.entries[lookups.indices[i]].texture);
    while (++i < used);

    if (i >= 3)
        return;

    short base = g_TextureBase_141322DF8;
    short first = g_FirstTexture_141322F68;
    if (i < 3) do
    {
        if (g_NumTextures_167200564)
        {
            u32 index;
            _addcarry_u32(0, short(base + i) - first, 27, &index);
            Page* page = g_Pages_167200588[size_t(index) >> 7];
            auto& texture = page->textures[size_t(index) & 127];
            memset(texture.data, 0, sizeof(texture.data));
        }
    } while (++i < 3);
}
