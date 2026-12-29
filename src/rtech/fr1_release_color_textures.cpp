// @decomp-flags /d2SSAOptimizer-
// Source Engine rtech: CColorCorrectionSystem::ReleaseTextures implementation.
#include "tier0/platform.h"

namespace
{
struct Texture
{
    struct Methods
    {
        void* reserved[37];
        void (*Release)(Texture*);
    }* methods;
};

struct Lookup
{
    int handle;
    Texture* texture;
};

struct ColorCorrection
{
    void* methods;
    Lookup** entries;
    size_t capacity;
    ptrdiff_t growth;
    int count;
};

struct TextureSlot
{
    byte reserved[0x10];
    void* resource;
    byte tail[0x40];
};

extern "C" s16 g_TextureFirst_141322DF8;
extern "C" s16 g_TextureBase_141322F68;
extern "C" int g_TextureCount_167200564;
extern "C" TextureSlot** g_TexturePages_167200588;
extern "C" void* Clear_14119FFD0(void*, int, size_t);
}

// @decomp va=0x1403aa0a0 symbol=ReleaseColorCorrectionTextures_1403AA0A0 status=cleaned name=CColorCorrectionSystem::ReleaseTextures subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReleaseColorCorrectionTextures_1403AA0A0(ColorCorrection* correction)
{
    const u16 first = g_TextureFirst_141322DF8;
    int lookup = 0;
    const u16 base = g_TextureBase_141322F68;
    u32 i = lookup;
    do
    {
        if (g_TextureCount_167200564)
        {
            const int index = static_cast<s16>(first + i) - static_cast<s16>(base) + 23;
            const u32 row = static_cast<u32>(index) & 127;
            const size_t page = static_cast<u32>(index) >> 7;
            TextureSlot* slots = g_TexturePages_167200588[page];
            Clear_14119FFD0(reinterpret_cast<byte*>(slots) + sizeof(TextureSlot) * row + 0x10, 0, 0x50);
        }
        ++i;
    } while (i < 3);

    if (lookup < correction->count)
    {
        size_t offset = 0;
        do
        {
            auto* item = *reinterpret_cast<Lookup**>(offset + reinterpret_cast<uintptr_t>(correction->entries));
            Texture* texture = item->texture;
            texture->methods->Release(texture);
            ++lookup;
            offset += sizeof(Lookup*);
        } while (lookup < correction->count);
    }
}