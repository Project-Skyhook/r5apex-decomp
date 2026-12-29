// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <malloc.h>
#include <string.h>

// --- Merged from rd1_prepare_texture_large.cpp ---
namespace src_u0 {
// Source Engine materialsystem: PrepareTextureCopy implementation.

namespace
{
struct Texture
{
    void* reserved;
    const char* name;
};
struct TextureDesc
{
    unsigned width, height, levels, slices, format;
    unsigned options[6];
};
struct Job
{
    void* data;
    byte viewDesc[24];
    TextureDesc desc;
    Texture* texture;
    void* allocation;
    unsigned source, destination, count;
    void* resource;
    void* view;
    unsigned frame;
};
struct Device
{
    struct Methods
    {
        void* slots[5];
        int (*CreateTexture2D)(Device*, TextureDesc*, void*, void**);
        void* slot6;
        int (*CreateShaderResourceView)(Device*, void*, void*, void**);
    }* methods;
};
struct Pool
{
    void* state;
    void (*Free)(Pool*, void*);
};
extern "C" Device* g_Device_14D3F7F08;
extern "C" Pool g_Storage_14171C180;
extern "C" unsigned g_Completed_14C1E13D8;
extern "C" unsigned g_Frame_14C1E13D0;
extern "C" void Error_1401EAF50(int, const char*, ...);

static FORCEINLINE const char* Name(Job* job)
{
    return job->texture->name ? job->texture->name : "(no debug name)";
}

static FORCEINLINE void CreateTexture(Job* job, void* data)
{
    int result = g_Device_14D3F7F08->methods->CreateTexture2D(g_Device_14D3F7F08,
        &job->desc, data, &job->resource);
    if (result < 0)
        Error_1401EAF50(5, "CreateTexture2D failed for Gfx_TextureAsset_ResizeAndCopy on '%s' with HRESULT 0x%x width: %d  height: %d  mips: %d  imgFormat: 0x%08x\n",
            Name(job), result, job->desc.width, job->desc.height, job->desc.levels, job->desc.format);
}
}

// @decomp va=0x1403eff70 symbol=PrepareTextureCopy_1403EFF70 status=cleaned name=PrepareTextureCopy subsys=rendering
extern "C" DECOMP_NOINLINE void PrepareTextureCopy_1403EFF70(Job* job)
{
    if (job->allocation)
    {
        CreateTexture(job, job->data);
        if (job->data)
        {
            job->data = nullptr;
            ++g_Completed_14C1E13D8;
        }
        g_Storage_14171C180.Free(&g_Storage_14171C180, job->allocation);
        job->allocation = nullptr;
    }
    else
        CreateTexture(job, nullptr);

    int result = g_Device_14D3F7F08->methods->CreateShaderResourceView(g_Device_14D3F7F08,
        job->resource, job->viewDesc, &job->view);
    if (result < 0)
        Error_1401EAF50(5, "CreateShaderResourceView failed in Gfx_TextureAsset_ResizeAndCopy on '%s' with HRESULT 0x%x\n",
            Name(job), result);
    job->frame = g_Frame_14C1E13D0;
}
} // namespace src_u0

// --- Merged from rd1_purge_tables.cpp ---
namespace src_u1 {
// Source Engine materialsystem: PurgeShaderTables implementation.

namespace
{
struct Allocator
{
    void** methods;
};

struct ArrayStorage
{
    void* allocation;
    size_t capacity;
    ptrdiff_t growth;
};

struct ShaderTables
{
    u8 prefix[0x28];
    ArrayStorage lookup;
    u8 middle[0x40];
    ArrayStorage vertex;
    int vertexCount;
    u32 pad;
    ArrayStorage pixel;
    int pixelCount;
};

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

FORCEINLINE void Purge(ArrayStorage& storage)
{
    if (storage.growth >= 0)
    {
        if (void* memory = storage.allocation)
        {
            Allocator* allocator = g_pMemAlloc_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                memory = storage.allocation;
                _ReadWriteBarrier();
                g_pMemAlloc_14D40B538 = allocator;
            }
            reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, memory);
            storage.allocation = nullptr;
        }
        storage.capacity = 0;
    }
}
}

// @decomp va=0x140417f20 symbol=PurgeShaderTables_140417F20 status=cleaned name=PurgeShaderTables subsys=rendering
extern "C" DECOMP_NOINLINE void PurgeShaderTables_140417F20(ShaderTables* tables)
{
    tables->pixelCount = 0;
    Purge(tables->pixel);
    Purge(tables->pixel);

    tables->vertexCount = 0;
    Purge(tables->vertex);
    Purge(tables->vertex);

    Purge(tables->lookup);
}
} // namespace src_u1

// --- Merged from rd1_queries.cpp ---
namespace src_u2 {
// Source Engine materialsystem: CreateRenderQueries implementation.

namespace
{
struct QueryDevice
{
    void** methods;
};
extern "C" QueryDevice* g_Device_14D3F7F08;
}

union RenderQueryStorage
{
    void** queries;
    u64 description;
};

// @decomp va=0x1403ddd10 symbol=CreateRenderQueries_1403DDD10 status=cleaned name=CreateRenderQueries subsys=rendering
extern "C" DECOMP_NOINLINE void CreateRenderQueries_1403DDD10(void*, RenderQueryStorage storage)
{
    auto* queries = storage.queries;
    for (int i = 0; i < 4; ++i)
    {
        storage.description = 1;
        void* query = nullptr;
        auto* device = g_Device_14D3F7F08;
        reinterpret_cast<void (*)(QueryDevice*, const u64*, void**)>(device->methods[0xc0 / 8])(device, &storage.description, &query);
        queries[i] = query;
    }
}
} // namespace src_u2

// --- Merged from rd1_raw_buffers_large.cpp ---
namespace src_u3 {
// Source Engine materialsystem: CreateVertexBuffer and CreateIndexBuffer helpers.

namespace
{
struct BufferDesc
{
    unsigned width, usage, bind, cpu, misc, stride;
};
struct InitialData
{
    const void* data;
    unsigned pitch, depthPitch;
};
struct Device
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual int CreateBuffer(const BufferDesc*, const InitialData*, void**) = 0;
};
extern "C" Device* g_Device_14D3F7F08;

static FORCEINLINE void* CreateBuffer(unsigned size, unsigned bind)
{
    BufferDesc desc;
    desc.width = size;
    desc.usage = 0;
    desc.bind = bind;
    desc.cpu = 0;
    desc.misc = 32;
    desc.stride = 0;
    void* data = _alloca((size + 15) & ~15u);
    memset(data, 0, size);
    InitialData initial = { data, size, size };
    void* buffer;
    int result = g_Device_14D3F7F08->CreateBuffer(&desc, &initial, &buffer);
    void* out = nullptr;
    if (result >= 0)
        out = buffer;
    return out;
}
}

// @decomp va=0x1403efd20 symbol=CreateVertexBuffer_1403EFD20 status=cleaned name=CreateVertexBuffer subsys=rendering
extern "C" DECOMP_NOINLINE void* CreateVertexBuffer_1403EFD20(unsigned size)
{
    return CreateBuffer(size, 0x81);
}

// @decomp va=0x1403efdd0 symbol=CreateIndexBuffer_1403EFDD0 status=cleaned name=CreateIndexBuffer subsys=rendering
extern "C" DECOMP_NOINLINE void* CreateIndexBuffer_1403EFDD0(unsigned size)
{
    return CreateBuffer(size, 0x82);
}
} // namespace src_u3

// --- Merged from rd1_raw_texture.cpp ---
namespace src_u4 {
// Source Engine materialsystem: CreateTexRaw implementation.

namespace
{
struct Texture
{
    void** methods;
    u16 name;
    u16 reserved;
    int id;
    int state;
    u8 padding[8];
    long refCount;
};
struct Allocator
{
    void** methods;
};
struct ImageFormat
{
    const char* name;
    u8 beforeLayout[4];
    u8 layout;
    u8 afterLayout[3];
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" Texture* ConstructTexture_1403D5890(void*);
extern "C" const char* NormalizeTextureName_1403D5380(const char*, char*);
extern "C" void InitSymbol_14047FE40(u16*, const char*);
extern "C" const ImageFormat g_Formats_141716900[128];
extern "C" void TexAlloc_1403D5A10(Texture*, int, int, int, int, int, int, int);
}

// @decomp va=0x1403d5620 symbol=CreateTexRaw_1403D5620 status=cleaned name=CreateTexRaw subsys=rendering
extern "C" DECOMP_NOINLINE Texture* CreateTexRaw_1403D5620(
    const char* name, int id, int width, int height, int depth, int format, int flags)
{
    Allocator* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
    {
        allocator = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = allocator;
    }
    void* memory = reinterpret_cast<void* (*)(Allocator*, size_t)>(allocator->methods[1])(allocator, 0x90);
    Texture* texture = memory ? ConstructTexture_1403D5890(memory) : nullptr;
    char normalizedName[260];
    InitSymbol_14047FE40(&texture->name, NormalizeTextureName_1403D5380(name, normalizedName));
    flags = (flags & ~0x20) | 0x800;
    const u8 layout = g_Formats_141716900[format + 1].layout;
    if (layout > 1)
        flags |= 0x2000;
    else if (layout == 1)
        flags |= 0x1000;
    TexAlloc_1403D5A10(texture, width, height, depth, 0, format, flags, 1);
    texture->id = id;
    texture->state = 0;
    _InterlockedIncrement(&texture->refCount);
    return texture;
}
} // namespace src_u4

// --- Merged from rd1_refresh_textures.cpp ---
namespace src_u5 {
// Source Engine materialsystem: RefreshRegisteredTextures, DiscardRegisteredTextureData, ReloadRegisteredTargetData, and 4 more helpers.

namespace
{
struct Texture
{
    void** methods;
};
struct Links
{
    u16 left;
    u16 right;
    u16 parent;
    u16 tag;
};
struct Node
{
    Links links;
    void* key;
    Texture* texture;
};
struct TextureTree
{
    void* less;
    Node* nodes;
    u8 reserved[16];
    union
    {
        volatile u64 rootStorage;
        struct
        {
            u16 root;
            u16 size;
            u16 firstFree;
            u16 last;
        };
    };
    u8 pendingPadding[0x248];
    Texture* deferredRelease[256];
    volatile long deferredCount;
};

struct MaterialSystem
{
    void** methods;
};
struct RenderContext
{
    void** methods;
};

extern "C" MaterialSystem g_MaterialSystem_1635A6540;
extern "C" int ContextMode_14171A9B4;
extern "C" TextureTree g_MaterialTree_141986B60;
extern "C" Links* LookupEntry_1403E7710(TextureTree*, u16);
struct Allocator
{
    void** methods;
};

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void Tree_Unlink_1403E7140(TextureTree*, u16);
extern "C" Links* LookupEntry_1403E7B80(TextureTree*, u16);
extern "C" TextureTree g_RenderTextureNameTree_141986B90;
extern "C" void TreeFreeValues_1403E6B60(TextureTree*);
extern "C" void TreeFreeValues_1403E6D20(TextureTree*);
extern "C" void W7Q_ShutdownMRTs();
extern "C" void sub_1403e6860();
extern "C" Texture* g_SpecialTarget_141986BD0;
extern "C" Texture* g_SpecialTarget_141986BC8;
extern "C" Texture* g_SpecialTarget_141986BD8;
extern "C" Texture* g_SpecialTarget_141986BE0;
extern "C" Texture* g_SpecialTarget_14C1DF3A8;
extern "C" Texture* g_SpecialTarget_141986BE8;
extern "C" Texture* g_SpecialTarget_141986BF0;
extern "C" Texture* g_SpecialTarget_141986BF8;
extern "C" Texture* g_ShadowBuffer_141986DC8;

FORCEINLINE void ReleaseTarget(Texture*& target)
{
    if (target)
    {
        reinterpret_cast<void (*)(Texture*, int)>(target->methods[0x78 / 8])(target, -1);
        target = nullptr;
    }
}
struct ConsoleVar
{
    u8 reserved[0x6c];
    int enabled;
};
extern "C" ConsoleVar* g_DeferRelease_141986B08;

template<Links* (*Lookup)(TextureTree*, u16)>
FORCEINLINE u16 Leftmost(TextureTree* tree, u16 index)
{
    while (Lookup(tree, index)->left != 0xffff)
        index = Lookup(tree, index)->left;
    return index;
}

template<Links* (*Lookup)(TextureTree*, u16)>
FORCEINLINE u16 NextTexture(TextureTree* tree, u16 index)
{
    const u16 right = Lookup(tree, index)->right;
    const auto* links = Lookup(tree, index);
    if (right != 0xffff)
        return Leftmost<Lookup>(tree, links->right);

    u16 parent = links->parent;
    while (Lookup(tree, Lookup(tree, index)->parent)->right == index)
    {
        index = parent;
        if (index == 0xffff)
            break;
        parent = Lookup(tree, index)->parent;
    }
    return parent;
}
}

namespace
{
FORCEINLINE u16 Leftmost(TextureTree* tree, u16 index)
{
    return Leftmost<LookupEntry_1403E7710>(tree, index);
}

FORCEINLINE u16 NextTexture(TextureTree* tree, u16 index)
{
    return NextTexture<LookupEntry_1403E7710>(tree, index);
}

FORCEINLINE u16 Leftmost(u16 index)
{
    return Leftmost(&g_MaterialTree_141986B60, index);
}

FORCEINLINE u16 NextTexture(u16 index)
{
    return NextTexture(&g_MaterialTree_141986B60, index);
}
}

// @decomp va=0x1403e5690 symbol=RefreshRegisteredTextures_1403E5690 status=cleaned name=RefreshRegisteredTextures subsys=rendering
extern "C" DECOMP_NOINLINE void RefreshRegisteredTextures_1403E5690()
{
    for (u32 cursor = Leftmost(static_cast<u16>(g_MaterialTree_141986B60.rootStorage)); cursor != 0xffff; cursor = NextTexture(static_cast<u16>(cursor)))
    {
        const u16 index = static_cast<u16>(cursor);
        auto* texture = g_MaterialTree_141986B60.nodes[index].texture;
        if (!reinterpret_cast<bool (*)(Texture*)>(texture->methods[0x68 / 8])(texture))
        {
            texture = g_MaterialTree_141986B60.nodes[index].texture;
            reinterpret_cast<void (*)(Texture*, int, int, int)>(texture->methods[0x88 / 8])(texture, 0, 0, 0);
        }
    }
}


// @decomp va=0x1403e50d0 symbol=DiscardRegisteredTextureData_1403E50D0 status=cleaned name=DiscardRegisteredTextureData subsys=rendering
extern "C" DECOMP_NOINLINE void DiscardRegisteredTextureData_1403E50D0()
{
    if (ContextMode_14171A9B4 < 2)
    {
        auto& materials = g_MaterialSystem_1635A6540;
        auto* context = reinterpret_cast<RenderContext* (*)(MaterialSystem*)>(materials.methods[0x3f0 / 8])(&materials);
        reinterpret_cast<void (*)(RenderContext*, u32, u32)>(context->methods[2])(context, 0, 0xffff);
    }
    for (u32 cursor = Leftmost(static_cast<u16>(g_MaterialTree_141986B60.rootStorage)); cursor != 0xffff; cursor = NextTexture(static_cast<u16>(cursor)))
    {
        const u16 index = static_cast<u16>(cursor);
        auto* texture = g_MaterialTree_141986B60.nodes[index].texture;
        if (reinterpret_cast<bool (*)(Texture*)>(texture->methods[0xc0 / 8])(texture))
        {
            texture = g_MaterialTree_141986B60.nodes[index].texture;
            reinterpret_cast<void (*)(Texture*)>(texture->methods[0x128 / 8])(texture);
        }
    }
}

// @decomp va=0x1403e54b0 symbol=ReloadRegisteredTargetData_1403E54B0 status=cleaned name=ReloadRegisteredTargetData subsys=rendering
extern "C" DECOMP_NOINLINE void ReloadRegisteredTargetData_1403E54B0()
{
    auto& materials = g_MaterialSystem_1635A6540;
    auto* context = reinterpret_cast<RenderContext* (*)(MaterialSystem*)>(materials.methods[0x3f0 / 8])(&materials);
    reinterpret_cast<void (*)(RenderContext*, u32, u32)>(context->methods[2])(context, 0, 0xffff);

    for (u32 cursor = Leftmost(static_cast<u16>(g_MaterialTree_141986B60.rootStorage)); cursor != 0xffff; cursor = NextTexture(static_cast<u16>(cursor)))
    {
        const u16 index = static_cast<u16>(cursor);
        auto* texture = g_MaterialTree_141986B60.nodes[index].texture;
        if (reinterpret_cast<bool (*)(Texture*)>(texture->methods[0xc0 / 8])(texture))
        {
            texture = g_MaterialTree_141986B60.nodes[index].texture;
            reinterpret_cast<void (*)(Texture*)>(texture->methods[0x130 / 8])(texture);
            reinterpret_cast<void (*)(Texture*, int, int, int)>(texture->methods[0x88 / 8])(texture, 0, 0, 0);
        }
    }
}

// @decomp va=0x1403e52a0 symbol=ReloadRegisteredTextureContents_1403E52A0 status=cleaned name=ReloadRegisteredTextureContents subsys=rendering
extern "C" DECOMP_NOINLINE void ReloadRegisteredTextureContents_1403E52A0(int mode, void (*flush)())
{
    for (u32 cursor = Leftmost(static_cast<u16>(g_MaterialTree_141986B60.rootStorage)); cursor != 0xffff; cursor = NextTexture(static_cast<u16>(cursor)))
    {
        const u16 index = static_cast<u16>(cursor);
        auto* texture = g_MaterialTree_141986B60.nodes[index].texture;
        if (!reinterpret_cast<bool (*)(Texture*)>(texture->methods[0xc0 / 8])(texture))
        {
            if (mode == 0)
            {
                const bool loaded = reinterpret_cast<bool (*)(Texture*)>(texture->methods[0x68 / 8])(texture);
                auto** methods = texture->methods;
                if (!loaded)
                    reinterpret_cast<void (*)(Texture*)>(methods[0x130 / 8])(texture);
                else
                {
                    reinterpret_cast<void (*)(Texture*)>(methods[0x60 / 8])(texture);
                    continue;
                }
            }
            else
            {
                if (mode != 1 || !reinterpret_cast<bool (*)(Texture*)>(texture->methods[0x58 / 8])(texture))
                    continue;
                if (flush)
                    flush();
                reinterpret_cast<void (*)(Texture*)>(texture->methods[0x130 / 8])(texture);
            }
            reinterpret_cast<void (*)(Texture*, int, int, int)>(texture->methods[0x88 / 8])(texture, 0, 0, 0);
        }
    }
}

// @decomp va=0x1403e63f0 symbol=RefreshRenderTargets_1403E63F0 status=cleaned name=RefreshRenderTargets subsys=rendering
extern "C" DECOMP_NOINLINE void RefreshRenderTargets_1403E63F0()
{
    constexpr u16 invalid = 0xffff;
    auto& tree = g_MaterialTree_141986B60;
    for (u32 cursor = Leftmost(tree.root); cursor != invalid;)
    {
        const u16 index = static_cast<u16>(cursor);
        cursor = NextTexture(index);
        auto* texture = tree.nodes[index].texture;
        if (reinterpret_cast<int (*)(Texture*)>(texture->methods[0x120 / 8])(texture) > 0)
            continue;
        texture = tree.nodes[index].texture;
        if (texture)
            reinterpret_cast<void (*)(Texture*, u32)>(texture->methods[0x168 / 8])(texture, 1);
        auto* allocator = g_pMemAlloc_14D40B538;
        if (!allocator)
            g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
        reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, tree.nodes[index].key);
        if (index != invalid)
        {
            Tree_Unlink_1403E7140(&tree, index);
            tree.nodes[index].links.left = index;
            tree.nodes[index].links.right = tree.firstFree;
            --tree.size;
            tree.firstFree = index;
        }
    }
}

// @decomp va=0x1403e6620 symbol=RemoveRegisteredTexture_1403E6620 status=cleaned name=RemoveRegisteredTexture subsys=rendering
extern "C" DECOMP_NOINLINE void RemoveRegisteredTexture_1403E6620(Texture* target)
{
    auto* tree = &g_MaterialTree_141986B60;
    constexpr u16 invalid = 0xffff;
    for (u32 cursor = Leftmost(tree, tree->root); cursor != invalid; cursor = NextTexture(tree, static_cast<u16>(cursor)))
    {
        const u64 index = static_cast<u16>(cursor);
        if (tree->nodes[index].texture != target)
            continue;

        u32 slot;
        if (g_DeferRelease_141986B08->enabled && (slot = _InterlockedExchangeAdd(&tree->deferredCount, 1)) < 256)
            tree->deferredRelease[static_cast<long>(slot)] = tree->nodes[index].texture;
        else
        {
            auto* texture = tree->nodes[index].texture;
            if (texture)
                reinterpret_cast<void (*)(Texture*, u32)>(texture->methods[0x168 / 8])(texture, 1);
        }

        auto* allocator = g_pMemAlloc_14D40B538;
        if (!allocator)
            g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
        reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, tree->nodes[index].key);
        if (static_cast<u16>(index) != invalid)
        {
            Tree_Unlink_1403E7140(tree, index);
            tree->nodes[index].links.left = index;
            tree->nodes[index].links.right = tree->firstFree;
            --tree->size;
            tree->firstFree = index;
        }
        return;
    }
}

// @decomp va=0x1403e33b0 symbol=DestroyRegisteredRenderTargets_1403E33B0 status=cleaned name=DestroyRegisteredRenderTargets subsys=rendering
extern "C" DECOMP_NOINLINE void DestroyRegisteredRenderTargets_1403E33B0()
{
    W7Q_ShutdownMRTs();
    ReleaseTarget(g_SpecialTarget_141986BD0);
    ReleaseTarget(g_SpecialTarget_141986BC8);
    ReleaseTarget(g_SpecialTarget_141986BD8);
    ReleaseTarget(g_SpecialTarget_141986BE0);
    ReleaseTarget(g_SpecialTarget_14C1DF3A8);
    ReleaseTarget(g_SpecialTarget_141986BE8);
    ReleaseTarget(g_SpecialTarget_141986BF0);
    ReleaseTarget(g_SpecialTarget_141986BF8);
    DiscardRegisteredTextureData_1403E50D0();
    if (g_ShadowBuffer_141986DC8)
    {
        reinterpret_cast<void (*)(Texture*)>(g_ShadowBuffer_141986DC8->methods[2])(g_ShadowBuffer_141986DC8);
        g_ShadowBuffer_141986DC8 = nullptr;
    }
    sub_1403e6860();

    auto* tree = &g_MaterialTree_141986B60;
    for (u32 cursor = Leftmost<LookupEntry_1403E7710>(tree, static_cast<u16>(tree->rootStorage));
        cursor != 0xffff; cursor = NextTexture<LookupEntry_1403E7710>(tree, static_cast<u16>(cursor)))
    {
        const u16 index = static_cast<u16>(cursor);
        auto* texture = tree->nodes[index].texture;
        if (texture)
            reinterpret_cast<void (*)(Texture*, u32)>(texture->methods[0x168 / 8])(texture, 1);
    }
    TreeFreeValues_1403E6B60(tree);

    auto* names = &g_RenderTextureNameTree_141986B90;
    for (u32 cursor = Leftmost<LookupEntry_1403E7B80>(names, static_cast<u16>(names->rootStorage));
        cursor != 0xffff; cursor = NextTexture<LookupEntry_1403E7B80>(names, static_cast<u16>(cursor)))
    {
        const u16 index = static_cast<u16>(cursor);
        void* value = names->nodes[index].texture;
        auto* allocator = g_pMemAlloc_14D40B538;
        if (!allocator)
            g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
        reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, value);
    }
    TreeFreeValues_1403E6D20(names);
}
} // namespace src_u5
