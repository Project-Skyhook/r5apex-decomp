// Rendering: traverses the material texture tree.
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

extern "C" TextureTree g_MaterialTree_141986B60;
extern "C" Links* LookupEntry_1403E7710(TextureTree*, u16);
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

// @decomp va=0x1403e68d0 symbol=WalkMaterialTree_1403E68D0 status=cleaned name=WalkMaterialTree subsys=rendering
extern "C" DECOMP_NOINLINE void WalkMaterialTree_1403E68D0()
{
    for (u32 cursor = Leftmost(static_cast<u16>(g_MaterialTree_141986B60.rootStorage)); cursor != 0xffff; cursor = NextTexture(static_cast<u16>(cursor)))
    {
    }
}
