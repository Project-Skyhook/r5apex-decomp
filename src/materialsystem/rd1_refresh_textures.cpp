#include "tier0/platform.h"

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
    volatile u64 rootStorage;
};

extern "C" TextureTree g_MaterialTree_141986B60;
extern "C" Links* LookupEntry_1403E7710(TextureTree*, u16);

FORCEINLINE u16 Leftmost(u16 index)
{
    auto* tree = &g_MaterialTree_141986B60;
    while (LookupEntry_1403E7710(tree, index)->left != 0xffff)
        index = LookupEntry_1403E7710(tree, index)->left;
    return index;
}

FORCEINLINE u16 NextTexture(u16 index)
{
    auto* tree = &g_MaterialTree_141986B60;
    const u16 right = LookupEntry_1403E7710(tree, index)->right;
    const auto* links = LookupEntry_1403E7710(tree, index);
    if (right != 0xffff)
        return Leftmost(links->right);

    u16 parent = links->parent;
    while (LookupEntry_1403E7710(tree, LookupEntry_1403E7710(tree, index)->parent)->right == index)
    {
        index = parent;
        if (index == 0xffff)
            break;
        parent = LookupEntry_1403E7710(tree, index)->parent;
    }
    return parent;
}
}

// @decomp va=0x1403e5690 symbol=RefreshRegisteredTextures_1403E5690 status=matched name=sub_1403e5690 subsys=rendering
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

