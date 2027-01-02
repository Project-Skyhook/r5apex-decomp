#include "tier1/utl_buffer_purge.h"

namespace
{
using BufferCleanup::Purge;
using Tree = ContainerPurge::Tree<u16>;
struct Vector
{
    BufferCleanup::Buffer memory;
    int count;
};
struct Entry
{
    void* owner;
    Vector items;
    void* data;
};
struct Node
{
    u16 left, right, parent, tag;
    void* key;
    Entry* entry;
};
struct Owner
{
    byte fields[16];
    Vector groups[3];
    Tree tree;
};
extern "C" void Unlink_14070D200(Tree*, u16);
extern "C" Node* Links_14070EDA0(Tree*, u16);
extern "C" void SizedDelete_14117FCF0(void*, size_t);

static FORCEINLINE void Destroy(Vector& list)
{
    list.count = 0;
    Purge(list.memory);
    Purge(list.memory);
}
}

static FORCEINLINE void Reset(Tree& tree)
{
    constexpr u16 invalid = 0xffff;
    if (tree.lastAllocated != invalid)
    {
        u16 index = 0;
        index = index >= static_cast<u16>(tree.memory.allocationCount) ? invalid : index;
        while (index != invalid)
        {
            if (index < static_cast<u16>(tree.memory.allocationCount) && index <= tree.lastAllocated &&
                Links_14070EDA0(&tree, index)->left != index)
            {
                static_cast<Node*>(tree.memory.data)[index].right = tree.freeHead;
                static_cast<Node*>(tree.memory.data)[index].left = index;
                tree.freeHead = index;
            }
            if (index == tree.lastAllocated)
                break;
            u16 candidate = index + 1;
            u16 next = invalid;
            if (candidate < static_cast<u16>(tree.memory.allocationCount))
                next = candidate;
            index = next;
        }
        tree.root = invalid;
        tree.count = 0;
    }
    tree.freeHead = invalid;
    Purge(tree.memory);
    tree.lastAllocated = invalid;
    Purge(tree.memory);
}
// @decomp va=0x1406f1170 symbol=DestroyGroups_1406F1170 status=cleaned name=DestroyGroups subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyGroups_1406F1170(Owner* owner)
{

    constexpr u16 invalid = 0xffff;
    for (s64 i = owner->tree.count - 1; i >= 0; --i)
    {
        u64 index = static_cast<u16>(i);
        const size_t offset = static_cast<u16>(i) * sizeof(Node);
        auto* entry = reinterpret_cast<Node*>(static_cast<byte*>(owner->tree.memory.data) + offset)->entry;
        if (static_cast<u16>(index) != invalid)
        {
            Unlink_14070D200(&owner->tree, index);
            static_cast<Node*>(owner->tree.memory.data)[index].left = index;
            reinterpret_cast<Node*>(static_cast<byte*>(owner->tree.memory.data) + offset)->right = owner->tree.freeHead;
            --owner->tree.count;
            owner->tree.freeHead = index;
        }
        if (entry)
        {
            Destroy(entry->items);
            SizedDelete_14117FCF0(entry, sizeof(Entry));
        }
    }
    Reset(owner->tree);
    Destroy(owner->groups[2]);
    Destroy(owner->groups[1]);
    Destroy(owner->groups[0]);
}
