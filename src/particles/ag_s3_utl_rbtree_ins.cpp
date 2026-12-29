// CUtlRBTree::Insert instantiations used by CPhysSaveRestoreBlockHandler.
#include "tier0/platform.h"

struct RBLinks
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
};

template <typename ValT>
struct RBNode
{
    RBLinks m_Links;
    u64 m_Key;
    ValT m_Value;
};
static_assert(sizeof(RBNode<s32>) == 0x18, "RBNode<s32> size");
static_assert(sizeof(RBNode<u64>) == 0x18, "RBNode<u64> size");

template <typename ValT>
struct RBTree
{
    bool (*m_LessFunc)(const void* a, const void* b);
    RBNode<ValT>* m_Elements;
    u8 pad_10[0x10];
    u16 m_Root;
    u16 m_NumElements;
};

extern "C" u16 RBTree_NewNode_1401B5280(void* tree);
extern "C" RBLinks* RBTree_Links3_140C8EC40(void* tree, u16 idx);
extern "C" void RBTree_InsertRebalance3_140C902E0(void* tree, u16 idx);
extern "C" RBLinks* RBTree_Links2_140C8EFA0(void* tree, u16 idx);
extern "C" void RBTree_InsertRebalance2_140C908F0(void* tree, u16 idx);

struct SaveEntry32
{
    u64 key;
    s32 val;
};

struct SaveEntry64
{
    u64 key;
    u64 val;
};

template <typename ValT, typename EntryT,
          RBLinks* (*LinksFn)(void*, u16),
          void (*RebalanceFn)(void*, u16)>
static FORCEINLINE void RBInsert(RBTree<ValT>* tree, u64 key, ValT val)
{
    EntryT entry;
    entry.key = key;
    entry.val = val;

    u16 cur = tree->m_Root;
    u16 parent = 0xffffu;
    bool leftChild = false;
    while (cur != 0xffffu)
    {
        parent = cur;
        leftChild = tree->m_LessFunc(&entry, &tree->m_Elements[cur].m_Key);
        RBLinks* lnk = LinksFn(tree, cur);
        if (leftChild)
        {
            cur = lnk->m_Left;
            leftChild = true;
        }
        else
        {
            cur = lnk->m_Right;
            leftChild = false;
        }
    }

    u16 newIdx = RBTree_NewNode_1401B5280(tree);
    RBNode<ValT>* node = &tree->m_Elements[newIdx];
    node->m_Links.m_Parent = parent;
    node->m_Links.m_Left = 0xffffu;
    node->m_Links.m_Right = 0xffffu;
    node->m_Links.m_Tag = 0;

    if (parent != 0xffffu)
    {
        if (leftChild)
            tree->m_Elements[parent].m_Links.m_Left = newIdx;
        else
            tree->m_Elements[parent].m_Links.m_Right = newIdx;
    }
    else
    {
        tree->m_Root = newIdx;
    }

    RebalanceFn(tree, newIdx);
    ++tree->m_NumElements;
    RBNode<ValT>* dst = &tree->m_Elements[newIdx];
    dst->m_Key = entry.key;
    dst->m_Value = entry.val;
}

// @decomp va=0x140bd5210 symbol=CPhysSaveRestoreBlockHandler_Insert3_140BD5210 status=cleaned name=CPhysSaveRestoreBlockHandler::vfunc_3 subsys=particles
extern "C" DECOMP_NOINLINE void CPhysSaveRestoreBlockHandler_Insert3_140BD5210(u8* self, u64 key, s32 val)
{
    RBInsert<s32, SaveEntry32, RBTree_Links3_140C8EC40, RBTree_InsertRebalance3_140C902E0>(
        reinterpret_cast<RBTree<s32>*>(self + 0x70), key, val);
}

// @decomp va=0x140bd5330 symbol=CPhysSaveRestoreBlockHandler_Insert2_140BD5330 status=cleaned name=CPhysSaveRestoreBlockHandler::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CPhysSaveRestoreBlockHandler_Insert2_140BD5330(u8* self, u64 key, u64 val)
{
    RBInsert<u64, SaveEntry64, RBTree_Links2_140C8EFA0, RBTree_InsertRebalance2_140C908F0>(
        reinterpret_cast<RBTree<u64>*>(self + 0xa0), key, val);
}
