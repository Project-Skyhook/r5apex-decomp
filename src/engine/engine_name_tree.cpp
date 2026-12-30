// @decomp-flags /GA
// @decomp-ltcg
// @decomp-remove-flags /GT
#include "tier1/utl_tree_storage.h"
#include <intrin.h>
#include <cstring>

namespace EngineTree
{
namespace Detail
{
using IdxT = s32;
using Node = UtlTree::RBNode<s32, 32>;

struct InvalidLinks32
{
    s32 left, right, parent, tag;
    InvalidLinks32()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi32(-1, -1, -1, 1));
    }
};

using TreeIterator = UtlTree::TreeIterator<s32>;
using TreeType = UtlTree::TreeStorage<s32, Node>;
static_assert(sizeof(TreeType) == 0x38, "Unexpected name tree layout");
} // namespace Detail

using namespace Detail;

extern "C"
{
    extern TreeType g_Tree_14173CB90; // base 0x14173cb90, m_pElements at 0x14173cb98
}

namespace Detail
{
// @decomp va=0x14026e7c0 symbol=TreeLinks_14026E7C0 status=cleaned linkage=internal name=EngineTree::Links subsys=engine_core
static DECOMP_NOINLINE Node* TreeLinks_14026E7C0(TreeType*, s32 index)
{
    static InvalidLinks32 nil;
    if (index != -1)
        return &g_Tree_14173CB90.m_pElements[index];
    return reinterpret_cast<Node*>(&nil);
}

static FORCEINLINE void RemoveAll_Tree32()
{
    TreeType& t = g_Tree_14173CB90;
    if (t.m_LastAlloc.index == -1)
        return;

    s32 i = (static_cast<u32>(t.m_nAllocationCount) > 0) ? 0 : -1;
    while (i != -1)
    {
        if (static_cast<u32>(i) < static_cast<u32>(t.m_nAllocationCount) && i <= t.m_LastAlloc.index)
        {
            Node* n = TreeLinks_14026E7C0(nullptr, i);
            if (n->m_Left != i)
            {
                t.m_pElements[i].m_Right = t.m_FirstFree;
                t.m_pElements[i].m_Left = i;
                t.m_FirstFree = i;
            }
        }
        if (i == t.m_LastAlloc.index)
            break;
        s32 next = i + 1;
        i = (static_cast<u32>(next) < static_cast<u32>(t.m_nAllocationCount)) ? next : -1;
    }
    t.m_Root = -1;
    t.m_NumElements = 0;
}

static FORCEINLINE void RotateLeft_Tree32(s32 elem)
{
    s32 right = TreeLinks_14026E7C0(nullptr, elem)->m_Right;
    g_Tree_14173CB90.m_pElements[elem].m_Right = TreeLinks_14026E7C0(nullptr, right)->m_Left;
    if (TreeLinks_14026E7C0(nullptr, right)->m_Left != -1)
    {
        s32 child = TreeLinks_14026E7C0(nullptr, right)->m_Left;
        reinterpret_cast<Node*>(child * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_14173CB90).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != -1)
    {
        s32 oldParent = TreeLinks_14026E7C0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node*>(right * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_14173CB90).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = -1;

    if (elem != g_Tree_14173CB90.m_Root)
    {
        if (TreeLinks_14026E7C0(nullptr, TreeLinks_14026E7C0(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_14173CB90.m_pElements[TreeLinks_14026E7C0(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_14173CB90.m_pElements[TreeLinks_14026E7C0(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_14173CB90.m_Root = right;

    static_cast<volatile TreeType&>(g_Tree_14173CB90).m_pElements[promoted].m_Left = elem;
    if (elem != -1)
    {
        Node* base = static_cast<volatile TreeType&>(g_Tree_14173CB90).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node) + reinterpret_cast<u64>(base) + 8) = right;
    }
}

static FORCEINLINE void RotateRight_Tree32(s32 elem)
{
    s32 left = TreeLinks_14026E7C0(nullptr, elem)->m_Left;
    g_Tree_14173CB90.m_pElements[elem].m_Left = TreeLinks_14026E7C0(nullptr, left)->m_Right;
    if (TreeLinks_14026E7C0(nullptr, left)->m_Right != -1)
    {
        s32 child = TreeLinks_14026E7C0(nullptr, left)->m_Right;
        reinterpret_cast<Node*>(child * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_14173CB90).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != -1)
    {
        s32 oldParent = TreeLinks_14026E7C0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node*>(left * sizeof(Node) +
            reinterpret_cast<u64>(static_cast<volatile TreeType&>(g_Tree_14173CB90).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = -1;

    if (elem != g_Tree_14173CB90.m_Root)
    {
        if (TreeLinks_14026E7C0(nullptr, TreeLinks_14026E7C0(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_14173CB90.m_pElements[TreeLinks_14026E7C0(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_14173CB90.m_pElements[TreeLinks_14026E7C0(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_14173CB90.m_Root = left;

    static_cast<volatile TreeType&>(g_Tree_14173CB90).m_pElements[promoted].m_Right = elem;
    if (elem != -1)
    {
        Node* base = static_cast<volatile TreeType&>(g_Tree_14173CB90).m_pElements;
        *reinterpret_cast<s32*>(elem * sizeof(Node) + reinterpret_cast<u64>(base) + 8) = left;
    }
}
} // namespace Detail

// @decomp va=0x14026b600 size=171 status=cleaned symbol=TreeClear_14026B600
extern "C" DECOMP_NOINLINE void TreeClear_14026B600()
{
    RemoveAll_Tree32();
}

// @decomp va=0x14026fe90 symbol=RotateLeft_14026FE90 status=cleaned name=EngineTree::RotateLeft linkage=internal caller=BalanceTree_14026F560 subsys=engine_core
static DECOMP_NOINLINE void RotateLeft_14026FE90(TreeType*, s32 elem)
{
    RotateLeft_Tree32(elem);
}

// @decomp va=0x14026ffb0 symbol=RotateRight_14026FFB0 status=cleaned name=EngineTree::RotateRight linkage=internal caller=BalanceTree_14026F560 subsys=engine_core
static DECOMP_NOINLINE void RotateRight_14026FFB0(TreeType*, s32 elem)
{
    RotateRight_Tree32(elem);
}

static FORCEINLINE IdxT RootIndex()
{
    // The root index occupies the low half of the root and count pair.
    return static_cast<IdxT>(*reinterpret_cast<const u64*>(&g_Tree_14173CB90.m_Root));
}

// @decomp va=0x14026f560 linkage=internal symbol=BalanceTree_14026F560 status=cleaned name=BalanceEngineTree subsys=engine_core
static DECOMP_NOINLINE void BalanceTree_14026F560(void*, IdxT elem)
{
    while (elem != RootIndex() && TreeLinks_14026E7C0(nullptr, TreeLinks_14026E7C0(nullptr, elem)->m_Parent)->m_Tag == 0)
    {
        IdxT parent = TreeLinks_14026E7C0(nullptr, elem)->m_Parent;
        IdxT grandparent = TreeLinks_14026E7C0(nullptr, parent)->m_Parent;
        IdxT gpLeft = TreeLinks_14026E7C0(nullptr, TreeLinks_14026E7C0(nullptr, parent)->m_Parent)->m_Left;
        if (gpLeft == parent)
        {
            IdxT uncle = TreeLinks_14026E7C0(nullptr, grandparent)->m_Right;
            if (TreeLinks_14026E7C0(nullptr, uncle)->m_Tag == 0)
            {
                g_Tree_14173CB90.m_pElements[parent].m_Tag = 1;
                g_Tree_14173CB90.m_pElements[uncle].m_Tag = 1;
                g_Tree_14173CB90.m_pElements[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (TreeLinks_14026E7C0(nullptr, TreeLinks_14026E7C0(nullptr, elem)->m_Parent)->m_Right == elem)
                {
                    elem = parent;
                    RotateLeft_14026FE90(nullptr, elem);
                    parent = TreeLinks_14026E7C0(nullptr, elem)->m_Parent;
                    grandparent = TreeLinks_14026E7C0(nullptr, parent)->m_Parent;
                }
                g_Tree_14173CB90.m_pElements[parent].m_Tag = 1;
                g_Tree_14173CB90.m_pElements[grandparent].m_Tag = 0;
                RotateRight_14026FFB0(nullptr, grandparent);
            }
        }
        else
        {
            IdxT uncle = TreeLinks_14026E7C0(nullptr, grandparent)->m_Left;
            if (TreeLinks_14026E7C0(nullptr, uncle)->m_Tag == 0)
            {
                g_Tree_14173CB90.m_pElements[parent].m_Tag = 1;
                g_Tree_14173CB90.m_pElements[uncle].m_Tag = 1;
                g_Tree_14173CB90.m_pElements[grandparent].m_Tag = 0;
                elem = grandparent;
            }
            else
            {
                if (TreeLinks_14026E7C0(nullptr, TreeLinks_14026E7C0(nullptr, elem)->m_Parent)->m_Left == elem)
                {
                    elem = parent;
                    RotateRight_14026FFB0(nullptr, elem);
                    parent = TreeLinks_14026E7C0(nullptr, elem)->m_Parent;
                    grandparent = TreeLinks_14026E7C0(nullptr, parent)->m_Parent;
                }
                g_Tree_14173CB90.m_pElements[parent].m_Tag = 1;
                g_Tree_14173CB90.m_pElements[grandparent].m_Tag = 0;
                RotateLeft_14026FE90(nullptr, grandparent);
            }
        }
    }
    g_Tree_14173CB90.m_pElements[RootIndex()].m_Tag = 1;
}

namespace
{
struct Item
{
    const char* key;
    u64 value;
};

extern "C" const char* sub_1401b3310(const void* src);
}

// @decomp va=0x14026e5d0 symbol=AllocateTreeNode_14026E5D0 status=cleaned name=AllocTreeNode subsys=engine_core
extern "C" DECOMP_NOINLINE int AllocateTreeNode_14026E5D0()
{
    auto self = &g_Tree_14173CB90;
    s64 elem;
    int first = self->m_FirstFree;
    if (first == -1)
    {
        int last = self->m_LastAlloc.index;
        int limit = int(self->m_nAllocationCount);
        auto next = [=](int index, int limit) -> TreeIterator {
            if (u32(index) < u32(limit))
            {
                const u32 nextIndex = u32(index) + 1;
                int value = -1;
                if (nextIndex < u32(limit))
                    value = int(nextIndex);
                return TreeIterator(value);
            }
            unsigned result = first;
            if (limit)
            {
                result = 0;
            }
            return TreeIterator(int(result));
        };
        TreeIterator candidate = next(last, limit);
        if (u32(candidate.index) >= u32(limit))
        {
            UtlTree::GrowTree(self, limit, last);
            candidate = next(last, limit);
        }
        elem = candidate.index;
        self->m_LastAlloc = candidate;
    }
    else
    {
        elem = first;
        self->m_FirstFree = self->m_pElements[int(elem)].m_Right;
    }
    reinterpret_cast<Item*>(self->m_pElements[elem].m_pad)->value = 1;
    self->m_pCachedElements = self->m_pElements;
    return int(elem);
}

// @decomp va=0x140269b80 symbol=RBTree20_Insert status=cleaned name=RBTree20_Insert subsys=engine_core
extern "C" DECOMP_NOINLINE s32 RBTree20_Insert(void* unused, const void* keySrc, const u64* val)
{
    (void)unused;

    Item item;
    item.key = sub_1401b3310(keySrc);
    item.value = *val;
    s32 cur = g_Tree_14173CB90.m_Root;
    s32 parent = -1;
    bool leftChild = false;
    while (cur != -1)
    {
        parent = cur;
        if (g_Tree_14173CB90.m_LessFunc(&item, g_Tree_14173CB90.m_pElements[cur].m_pad))
        {
            leftChild = true;
            cur = TreeLinks_14026E7C0(nullptr, cur)->m_Left;
        }
        else
        {
            leftChild = false;
            cur = TreeLinks_14026E7C0(nullptr, cur)->m_Right;
        }
    }
    s32 idx = AllocateTreeNode_14026E5D0();
    Node* node = &g_Tree_14173CB90.m_pElements[idx];
    node->m_Parent = parent;
    node->m_Left = -1;
    node->m_Right = -1;
    node->m_Tag = 0;
    if (parent != -1)
    {
        if (leftChild)
            g_Tree_14173CB90.m_pElements[parent].m_Left = idx;
        else
            g_Tree_14173CB90.m_pElements[parent].m_Right = idx;
    }
    else
    {
        g_Tree_14173CB90.m_Root = idx;
    }
    BalanceTree_14026F560(&g_Tree_14173CB90, idx);
    ++g_Tree_14173CB90.m_NumElements;
    Node* mem = g_Tree_14173CB90.m_pElements;
    Item& data = *reinterpret_cast<Item*>(mem[idx].m_pad);
    data.key = item.key;
    data.value = item.value;
    return idx;
}
} // namespace EngineTree

namespace MapMatching
{
namespace
{
using EngineTree::g_Tree_14173CB90;
extern "C" const char* Search_14047C870(const char*, const char*);

static FORCEINLINE const EngineTree::Item& MapEntry(int i)
{
    const auto& node = g_Tree_14173CB90.m_pElements[i];
    return *reinterpret_cast<const EngineTree::Item*>(node.m_pad);
}

static FORCEINLINE bool Valid(int i)
{
    return unsigned(i) < unsigned(g_Tree_14173CB90.m_nAllocationCount) &&
           i <= g_Tree_14173CB90.m_LastAlloc.index &&
           EngineTree::Detail::TreeLinks_14026E7C0(nullptr, i)->m_Left != i;
}
}

extern "C" void RefreshMaps_14023DA90();

// @decomp va=0x14023dea0 symbol=CountMatchingMaps status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE int CountMatchingMaps(const char* filter, bool twice, volatile int* maxLength)
{
    RefreshMaps_14023DA90();
    *maxLength = 0;
    size_t len = 0;
    if (filter && *filter)
        len = strlen(filter);
    int found = 0;
    for (int pass = twice; pass >= 0; --pass)
    {
        for (int i = 0; i < g_Tree_14173CB90.m_NumElements; ++i)
        {
            const char* path = Valid(i) ? MapEntry(i).key : "Invalid!!!";
            int state = Valid(i) ? int(MapEntry(i).value) : 0;
            if (len && !Search_14047C870(path + 5, filter))
                continue;
            if (!state)
                continue;
            int current = _mm_cvtsi128_si32(_mm_cvtsi32_si128(*maxLength));
            const int next = static_cast<int>(strlen(path + 5)) + 1;
            if (current <= next)
                current = int(strlen(path + 5)) + 1;
            *maxLength = current;
            ++found;
        }
    }
    return found;
}
}
