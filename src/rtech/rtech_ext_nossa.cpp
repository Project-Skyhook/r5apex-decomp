// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from fr1_bind_color_lookups.cpp ---
namespace src_u0 {
// Source Engine rtech: BindColorLookupTextures implementation.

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
} // namespace src_u0

// --- Merged from fr1_destroy_material_tables.cpp ---
namespace src_u1 {
// Source Engine rtech: MaterialTables_Destroy implementation.

namespace
{
template <class Index>
struct Tree
{
    void* compare;
    void* nodes;
    size_t capacity;
    ptrdiff_t growth;
    Index root;
    Index count;
    Index freeHead;
    Index last;
};

struct MaterialTables
{
    Tree<u16> compact;
    byte pad28[8];
    Tree<int> full;
    byte pad60[8];
    byte mutex[0x30];
};

struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
extern "C" void TreeRemoveAll_1403B2800(Tree<int>*);
extern "C" void TreeRemoveAll_1403B2740(Tree<u16>*);

template<class Index>
FORCEINLINE void Purge(Tree<Index>& tree)
{
    if (tree.growth >= 0)
    {
        void* nodes = tree.nodes;
        if (nodes)
        {
            Allocator* allocator = g_Allocator_14D40B538;
            if (!allocator)
            {
                allocator = CreateAllocator_140462930();
                nodes = tree.nodes;
                _ReadWriteBarrier();
                g_Allocator_14D40B538 = allocator;
            }
            allocator->methods->Free(allocator, nodes);
            tree.nodes = nullptr;
        }
        tree.capacity = 0;
    }
}
}

// @decomp va=0x1403bb310 symbol=MaterialTables_Destroy_1403BB310 status=cleaned name=MaterialTables_Destroy subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void MaterialTables_Destroy_1403BB310(MaterialTables* tables)
{
    DeleteCriticalSection(tables->mutex);
    TreeRemoveAll_1403B2800(&tables->full);
    tables->full.freeHead = -1;
    Purge(tables->full);
    tables->full.last = -1;
    Purge(tables->full);

    TreeRemoveAll_1403B2740(&tables->compact);
    tables->compact.freeHead = 0xffff;
    Purge(tables->compact);
    tables->compact.last = 0xffff;
    Purge(tables->compact);
}
} // namespace src_u1

// --- Merged from fr1_release_color_textures.cpp ---
namespace src_u2 {
// Source Engine rtech: CColorCorrectionSystem::ReleaseTextures implementation.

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
} // namespace src_u2
