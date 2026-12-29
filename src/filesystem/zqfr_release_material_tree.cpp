// Material system: releases all nodes and backing storage in a material/texture tree.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>
#include <new>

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
    u16 freeIndex;
    u16 nextFree;
    u32 reserved;
    Texture* texture;
    Links links;
};
struct TextureTree
{
    void* less;
    Node* nodes;
    u8 reserved[16];
    u16 root;
    u16 size;
    u16 freeHead;
};

static FORCEINLINE Node& NodeAt(TextureTree* tree, u16 index)
{
    u64 base = _mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(tree->nodes)));
    return reinterpret_cast<Node*>(base)[index];
}

extern "C" Links* TreeLinks_1403B2D20(TextureTree*, u16);
extern "C" void Tree_Unlink_1403B28A0(TextureTree*, u16);
extern "C" void TreeRemoveAll_1403B2740(TextureTree*);

FORCEINLINE u16 Leftmost(TextureTree* tree, u16 index)
{
    while (TreeLinks_1403B2D20(tree, index)->left != 0xffff)
        index = TreeLinks_1403B2D20(tree, index)->left;
    return index;
}

FORCEINLINE u16 NextTexture(TextureTree* tree, u16 index)
{
    const u16 right = TreeLinks_1403B2D20(tree, index)->right;
    const auto* links = TreeLinks_1403B2D20(tree, index);
    if (right != 0xffff)
        return Leftmost(tree, links->right);

    u16 parent = links->parent;
    while (TreeLinks_1403B2D20(tree, TreeLinks_1403B2D20(tree, index)->parent)->right == index)
    {
        index = parent;
        if (index == 0xffff)
            break;
        parent = TreeLinks_1403B2D20(tree, index)->parent;
    }
    return parent;
}
}

// @decomp va=0x1403b2460 symbol=ReleaseMaterialTree_1403B2460 status=cleaned name=ReleaseMaterialTree subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReleaseMaterialTree_1403B2460(TextureTree* tree)
{
    for (u16 index = Leftmost(tree, tree->root); index != 0xffff;)
    {
        u16 next = NextTexture(tree, index);
        Texture* material = NodeAt(tree, index).texture;
        if (reinterpret_cast<Texture* (*)(Texture*)>(material->methods[0x58 / 8])(material) != material)
        {
            reinterpret_cast<void (*)(Texture*, int)>(material->methods[0x4b8 / 8])(material, 1);
            if (index != 0xffff)
            {
                Tree_Unlink_1403B28A0(tree, index);
                tree->nodes[index].freeIndex = index;
                NodeAt(tree, index).nextFree = tree->freeHead;
                --tree->size;
                tree->freeHead = index;
            }
        }
        index = next;
    }
    for (u16 index = Leftmost(tree, tree->root); index != 0xffff; index = NextTexture(tree, index))
    {
        Texture* material = tree->nodes[index].texture;
        if (material)
            reinterpret_cast<void (*)(Texture*, int)>(material->methods[0x4b8 / 8])(material, 1);
    }
    TreeRemoveAll_1403B2740(tree);
}
