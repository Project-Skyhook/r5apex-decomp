// Release the ModelFX groups and reset the global model tree.
// @decomp-ltcg
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include <intrin.h>
#include "tier1/utl_tree_free_values.h"

namespace
{
using Node = UtlTree::RBNode<int, 32>;
using GroupTree = ContainerPurge::Tree<int>;

struct Group
{
    void* name;
    GroupTree entries;
    void* owner;
    void* context;
};

extern "C" Node* g_Nodes_1422C8CF8;
extern "C" int g_Root_1422C8D10;
struct Context {};

struct Nil
{
    int left, right, parent, tag;
    Nil() { _ReadWriteBarrier(); left = right = parent = int(-1); tag = 1; }
};

static DECOMP_NOINLINE Node* Links_1407121A0(Context, int index)
{
    static Nil invalid;
    if (index == int(-1))
        return reinterpret_cast<Node*>(&invalid);
    return &g_Nodes_1422C8CF8[index];
}

extern "C" void TreeClear_14070D820();
extern "C" void FreeEntries_14070F4F0(GroupTree*);
extern "C" void ClearEntries_14070F690(GroupTree*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);

struct GroupPayload
{
    static FORCEINLINE void Reset(GroupTree& tree)
    {
        ClearEntries_14070F690(&tree);
        tree.freeHead = -1;
        BufferCleanup::Purge(tree.memory);
        tree.lastAllocated = -1;
    }

    static FORCEINLINE void Release(u8* fields)
    {
        auto* group = reinterpret_cast<Group**>(fields)[1];
        if (group)
        {
            FreeEntries_14070F4F0(&group->entries);
            Reset(group->entries);
            Reset(group->entries);
            BufferCleanup::Purge(group->entries.memory);
            SizedDelete_14117FCF0(group, sizeof(Group));
        }
    }
};
}

// @decomp va=0x14070a870 symbol=ClearModels_14070A870 status=cleaned name=ModelFX_ClearModels subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearModels_14070A870()
{
    using namespace TreeValueCleanup;
    constexpr int invalid = int(-1);
    int i = g_Root_1422C8D10;
    while (Links_1407121A0(Context{}, i)->m_Left != invalid)
        i = Links_1407121A0(Context{}, i)->m_Left;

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
        alloc->Free(*reinterpret_cast<void**>(g_Nodes_1422C8CF8[index].m_pad));
        GroupPayload::Release(g_Nodes_1422C8CF8[index].m_pad);
        int right = Links_1407121A0(Context{}, index)->m_Right;
        if (right != invalid)
        {
            i = Links_1407121A0(Context{}, i)->m_Right;
            while (Links_1407121A0(Context{}, i)->m_Left != invalid)
                i = Links_1407121A0(Context{}, i)->m_Left;
        }
        else
        {
            int parent = Links_1407121A0(Context{}, i)->m_Parent;
            while (Links_1407121A0(Context{}, Links_1407121A0(Context{}, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = Links_1407121A0(Context{}, i)->m_Parent;
            }
            i = parent;
        }
    }
    TreeClear_14070D820();
}
