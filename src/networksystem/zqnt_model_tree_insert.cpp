// Network: inserts a 72-byte node into the model red-black tree.
#include "tier0/platform.h"

namespace
{
struct TreeNodeData
{
    u16 key;
    byte padding[6];
    volatile u64 storage;
    volatile u64 capacity;
    volatile u64 growth;
    volatile u64 comparator;
    volatile u16 root;
    volatile u16 count;
    volatile u16 free;
    u16 last;
    volatile u64 elements;
};

struct TreeNode
{
    union
    {
        u32 children;
        struct
        {
            u16 left;
            u16 right;
        };
    };
    u16 parent;
    u16 color;
    TreeNodeData data;
    byte padding[8];
};

struct ModelTree
{
    bool (*less)(const TreeNodeData*, const TreeNodeData*);
    TreeNode* nodes;
    s64 capacity;
    s64 grow;
    u16 root;
    u16 count;
};

extern "C" TreeNode* TreeLinks_1402CE560(ModelTree*, u16);
extern "C" u16 AllocateShortTreeNode72_1402CE360(ModelTree*);
extern "C" void BalanceTreeInsertion_1402CF260(ModelTree*, u16);

template <typename T>
__forceinline void Exchange(volatile T& a, volatile T& b)
{
    const T temporary = a;
    const T replacement = b;
    b = temporary;
    a = replacement;
}
}

// @decomp va=0x1402cdbb0 symbol=InsertModelTreeNode_1402CDBB0 status=cleaned name=InsertModelTreeNode subsys=network
extern "C" DECOMP_NOINLINE u16 InsertModelTreeNode_1402CDBB0(ModelTree* tree, TreeNodeData* data)
{
    constexpr u16 invalid = 0xffff;
    u16 parent = invalid;
    bool left = false;
    for (u16 child = tree->root; child != invalid;)
    {
        parent = child;
        const bool isLess = tree->less(data, &tree->nodes[child].data);
        auto* node = TreeLinks_1402CE560(tree, child);
        if (isLess)
        {
            child = node->left;
            left = true;
        }
        else
        {
            child = node->right;
            left = false;
        }
    }

    const u16 index = AllocateShortTreeNode72_1402CE360(tree);
    auto* node = &tree->nodes[index];
    node->parent = parent;
    node->children = ~0u;
    node->color = 0;
    if (parent != invalid)
    {
        if (left)
            tree->nodes[parent].left = index;
        else
            tree->nodes[parent].right = index;
    }
    else
        tree->root = index;
    BalanceTreeInsertion_1402CF260(tree, index);
    ++tree->count;

    auto& value = tree->nodes[index].data;
    value.key = data->key;
    value.storage = 0;
    value.capacity = 0;
    value.growth = 0;
    value.comparator = 0;
    value.elements = value.capacity;
    *reinterpret_cast<volatile u32*>(&value.root) = invalid;
    *reinterpret_cast<volatile u32*>(&value.free) = ~0u;

    Exchange(value.comparator, data->comparator);
    Exchange(value.capacity, data->capacity);
    Exchange(value.growth, data->growth);
    const auto oldStorage = value.storage;
    const auto newStorage = data->storage;
    data->storage = oldStorage;
    value.storage = newStorage;
    Exchange(value.root, data->root);
    Exchange(value.count, data->count);
    Exchange(value.free, data->free);
    Exchange(value.elements, data->elements);
    const u16 replacement = value.last;
    const u16 last = static_cast<volatile TreeNodeData*>(data)->last;
    static_cast<volatile TreeNodeData*>(data)->last = replacement;
    value.last = last;
    return index;
}
