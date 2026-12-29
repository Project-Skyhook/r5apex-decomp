#include "tier1/utl_tree_ops.h"

namespace
{
struct Texture
{
    struct Ops
    {
        void* reserved[133];
        void (*Detach)(Texture*, int);
    }* ops;
};

struct TextureNode
{
    u16 left;
    u16 right;
    u16 parent;
    u16 color;
    Texture* texture;
    u64 reserved;
};

struct TextureTree
{
    void* less;
    TextureNode* nodes;
    byte reserved[16];
    u16 root;
    u16 count;
    u16 firstFree;
};

extern "C" TextureNode* TreeLinks_1403B2D20(TextureTree*, u16);
extern "C" void Tree_Unlink_1403B28A0(TextureTree*, u16);

FORCEINLINE u16 First(TextureTree* tree, u16 index)
{
    while (TreeLinks_1403B2D20(tree, index)->left != 0xffff)
        index = TreeLinks_1403B2D20(tree, index)->left;
    return index;
}

FORCEINLINE u16 Next(TextureTree* tree, u16 index)
{
    if (TreeLinks_1403B2D20(tree, index)->right != 0xffff)
        return First(tree, TreeLinks_1403B2D20(tree, index)->right);

    u16 parent = TreeLinks_1403B2D20(tree, index)->parent;
    while (TreeLinks_1403B2D20(tree, TreeLinks_1403B2D20(tree, index)->parent)->right == index)
    {
        index = parent;
        if (parent == 0xffff)
            break;
        parent = TreeLinks_1403B2D20(tree, parent)->parent;
    }
    return parent;
}
}

// @decomp va=0x1403b22c0 symbol=DetachTexture_1403B22C0 status=cleaned name=DetachTexture subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void DetachTexture_1403B22C0(TextureTree* tree, Texture* texture)
{
    u16 index = First(tree, tree->root);
    while (index != 0xffff)
    {
        const u16 next = Next(tree, index);
        if (tree->nodes[index].texture == texture)
        {
            if (index != 0xffff)
            {
                Tree_Unlink_1403B28A0(tree, index);
                tree->nodes[index].left = index;
                tree->nodes[index].right = tree->firstFree;
                --tree->count;
                tree->firstFree = index;
            }
            break;
        }
        index = next;
    }
    texture->ops->Detach(texture, 0xffff);
}
