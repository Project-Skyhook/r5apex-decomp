// Client entities: clears ModelFX group entries and resets the group tree.
#include "tier1/utl_tree_free_values.h"

namespace
{
using TreeType = UtlTree::CUtlRBTree<int, 32>;
using Node = UtlTree::RBNode<int, 32>;
using GroupTree = ContainerPurge::Tree<int>;

struct Group
{
    void* name;
    GroupTree entries;
    void* owner;
};

extern "C" Node* TreeLinks_140711F50(TreeType*, int);
extern "C" void TreeClear_14070D7B0(TreeType*);
extern "C" void FreeEntries_14070F2C0(GroupTree*);
extern "C" void ClearEntries_14070F460(GroupTree*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);

struct GroupPayload
{
    static FORCEINLINE void Reset(GroupTree& tree)
    {
        ClearEntries_14070F460(&tree);
        tree.freeHead = -1;
        BufferCleanup::Purge(tree.memory);
        tree.lastAllocated = -1;
    }

    static FORCEINLINE void Release(u8* fields)
    {
        auto* group = reinterpret_cast<Group**>(fields)[1];
        if (group)
        {
            FreeEntries_14070F2C0(&group->entries);
            Reset(group->entries);
            Reset(group->entries);
            BufferCleanup::Purge(group->entries.memory);
            SizedDelete_14117FCF0(group, sizeof(Group));
        }
    }
};
}

// @decomp va=0x14070a5b0 symbol=ClearGroups_14070A5B0 status=cleaned name=ModelFX_ClearGroups subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearGroups_14070A5B0(TreeType* tree)
{
    using namespace TreeValueCleanup;
    constexpr int invalid = int(-1);
    int i = tree->m_Root;
    while (TreeLinks_140711F50(tree, i)->m_Left != invalid)
        i = TreeLinks_140711F50(tree, i)->m_Left;

    // Free values in order, keeping the links intact until the final clear.
    while (i != invalid)
    {
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        s64 index = i;
        alloc->Free(*reinterpret_cast<void**>(tree->m_pElements[index].m_pad));
        GroupPayload::Release(tree->m_pElements[index].m_pad);
        int right = TreeLinks_140711F50(tree, index)->m_Right;
        Node* current = TreeLinks_140711F50(tree, i);
        if (right != invalid)
        {
            i = current->m_Right;
            while (TreeLinks_140711F50(tree, i)->m_Left != invalid)
                i = TreeLinks_140711F50(tree, i)->m_Left;
        }
        else
        {
            int parent = current->m_Parent;
            while (TreeLinks_140711F50(tree, TreeLinks_140711F50(tree, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = TreeLinks_140711F50(tree, i)->m_Parent;
            }
            i = parent;
        }
    }
    TreeClear_14070D7B0(tree);
}
