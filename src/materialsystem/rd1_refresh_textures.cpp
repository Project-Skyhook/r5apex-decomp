// Source Engine materialsystem: RefreshRegisteredTextures, DiscardRegisteredTextureData, ReloadRegisteredTargetData, and 4 more helpers.
#include "tier0/platform.h"
#include <intrin.h>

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


