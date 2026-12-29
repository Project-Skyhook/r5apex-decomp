// @decomp-flags /GA
// @decomp-ltcg
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include "tier1/utl_tree_clear.h"

// --- Merged from particle_ops_ltcg_ga.cpp ---
namespace ag_u0 {
// Source Engine particles: 16-bit CUtlRBTree node rotations (stride 0x30).

namespace AgW4lRbTree30
{
struct Node48
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad08[0x28];
};

struct Tree16
{
    u8      m_pad00[0x08];
    Node48* m_pElements; // +0x08
    u8      m_pad10[0x10];
    u16     m_Root;      // +0x20
};

struct InvalidLinks16
{
    u16 left, right, parent, tag;
    u32 pad;
    InvalidLinks16()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi16(-1, -1, -1, 1, 0, 0, 0, 0));
    }
};
} // namespace AgW4lRbTree30

using namespace AgW4lRbTree30;

extern "C" Tree16 g_Tree_1427bf0d0;

namespace AgW4lRbTree30
{
static DECOMP_NOINLINE Node48* TreeLinks_140F40580(Tree16*, u16 index)
{
    static InvalidLinks16 nil;
    return (index == 0xFFFFu) ? reinterpret_cast<Node48*>(&nil) : &g_Tree_1427bf0d0.m_pElements[index];
}

static FORCEINLINE void RotateLeft_Tree16(u16 elem)
{
    u16 right = TreeLinks_140F40580(nullptr, elem)->m_Right;
    u16 nr = TreeLinks_140F40580(nullptr, right)->m_Left;
    g_Tree_1427bf0d0.m_pElements[elem].m_Right = nr;
    if (TreeLinks_140F40580(nullptr, right)->m_Left != 0xFFFFu)
    {
        u16 child = TreeLinks_140F40580(nullptr, right)->m_Left;
        reinterpret_cast<Node48*>(child * sizeof(Node48) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_1427bf0d0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140F40580(nullptr, elem)->m_Parent;
        reinterpret_cast<Node48*>(right * sizeof(Node48) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_1427bf0d0).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_1427bf0d0.m_Root)
    {
        if (TreeLinks_140F40580(nullptr, TreeLinks_140F40580(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_1427bf0d0.m_pElements[TreeLinks_140F40580(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_1427bf0d0.m_pElements[TreeLinks_140F40580(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_1427bf0d0.m_Root = right;

    static_cast<volatile Tree16&>(g_Tree_1427bf0d0).m_pElements[promoted].m_Left = elem;
    if (elem != 0xFFFFu)
    {
        Node48* base = static_cast<volatile Tree16&>(g_Tree_1427bf0d0).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node48) + reinterpret_cast<u64>(base) + 4) = right;
    }
}

static FORCEINLINE void RotateRight_Tree16(u16 elem)
{
    u16 left = TreeLinks_140F40580(nullptr, elem)->m_Left;
    u16 nl = TreeLinks_140F40580(nullptr, left)->m_Right;
    g_Tree_1427bf0d0.m_pElements[elem].m_Left = nl;
    if (TreeLinks_140F40580(nullptr, left)->m_Right != 0xFFFFu)
    {
        u16 child = TreeLinks_140F40580(nullptr, left)->m_Right;
        reinterpret_cast<Node48*>(child * sizeof(Node48) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_1427bf0d0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140F40580(nullptr, elem)->m_Parent;
        reinterpret_cast<Node48*>(left * sizeof(Node48) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_1427bf0d0).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_1427bf0d0.m_Root)
    {
        if (TreeLinks_140F40580(nullptr, TreeLinks_140F40580(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_1427bf0d0.m_pElements[TreeLinks_140F40580(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_1427bf0d0.m_pElements[TreeLinks_140F40580(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_1427bf0d0.m_Root = left;

    static_cast<volatile Tree16&>(g_Tree_1427bf0d0).m_pElements[promoted].m_Right = elem;
    if (elem != 0xFFFFu)
    {
        Node48* base = static_cast<volatile Tree16&>(g_Tree_1427bf0d0).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node48) + reinterpret_cast<u64>(base) + 4) = left;
    }
}
} // namespace AgW4lRbTree30

// @decomp va=0x140f429b0 symbol=RbRotateLeft_140F429B0 status=cleaned name=sub_140f429b0 subsys=particles
extern "C" DECOMP_NOINLINE void RbRotateLeft_140F429B0(Tree16*, u16 elem)
{
    RotateLeft_Tree16(elem);
}

// @decomp va=0x140f42b00 symbol=RbRotateRight_140F42B00 status=cleaned name=sub_140f42b00 subsys=particles
extern "C" DECOMP_NOINLINE void RbRotateRight_140F42B00(Tree16*, u16 elem)
{
    RotateRight_Tree16(elem);
}
} // namespace ag_u0

// --- Merged from particle_ops_ltcg_ga_2.cpp ---
namespace ag_u1 {
// Source Engine particles: 16-bit CUtlRBTree node rotations (stride 0x38).

namespace AgW4lRbTree38
{
struct Node56
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad08[0x30];
};

struct Tree16
{
    u8      m_pad00[0x08];
    Node56* m_pElements; // +0x08
    u8      m_pad10[0x10];
    u16     m_Root;      // +0x20
};

struct InvalidLinks16
{
    u16 left, right, parent, tag;
    u32 pad;
    InvalidLinks16()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi16(-1, -1, -1, 1, 0, 0, 0, 0));
    }
};
} // namespace AgW4lRbTree38

using namespace AgW4lRbTree38;

extern "C" Tree16 g_Tree_14234c0b0;

namespace AgW4lRbTree38
{
static DECOMP_NOINLINE Node56* TreeLinks_140BCAAE0(Tree16*, u16 index)
{
    static InvalidLinks16 nil;
    return (index == 0xFFFFu) ? reinterpret_cast<Node56*>(&nil) : &g_Tree_14234c0b0.m_pElements[index];
}

static FORCEINLINE void RotateLeft_Tree16(u16 elem)
{
    u16 right = TreeLinks_140BCAAE0(nullptr, elem)->m_Right;
    u16 nr = TreeLinks_140BCAAE0(nullptr, right)->m_Left;
    g_Tree_14234c0b0.m_pElements[elem].m_Right = nr;
    if (TreeLinks_140BCAAE0(nullptr, right)->m_Left != 0xFFFFu)
    {
        u16 child = TreeLinks_140BCAAE0(nullptr, right)->m_Left;
        reinterpret_cast<Node56*>(child * sizeof(Node56) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140BCAAE0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node56*>(right * sizeof(Node56) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_14234c0b0.m_Root)
    {
        if (TreeLinks_140BCAAE0(nullptr, TreeLinks_140BCAAE0(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_14234c0b0.m_pElements[TreeLinks_140BCAAE0(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_14234c0b0.m_pElements[TreeLinks_140BCAAE0(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_14234c0b0.m_Root = right;

    static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements[promoted].m_Left = elem;
    if (elem != 0xFFFFu)
    {
        Node56* base = static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node56) + reinterpret_cast<u64>(base) + 4) = right;
    }
}

static FORCEINLINE void RotateRight_Tree16(u16 elem)
{
    u16 left = TreeLinks_140BCAAE0(nullptr, elem)->m_Left;
    u16 nl = TreeLinks_140BCAAE0(nullptr, left)->m_Right;
    g_Tree_14234c0b0.m_pElements[elem].m_Left = nl;
    if (TreeLinks_140BCAAE0(nullptr, left)->m_Right != 0xFFFFu)
    {
        u16 child = TreeLinks_140BCAAE0(nullptr, left)->m_Right;
        reinterpret_cast<Node56*>(child * sizeof(Node56) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140BCAAE0(nullptr, elem)->m_Parent;
        reinterpret_cast<Node56*>(left * sizeof(Node56) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_14234c0b0.m_Root)
    {
        if (TreeLinks_140BCAAE0(nullptr, TreeLinks_140BCAAE0(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_14234c0b0.m_pElements[TreeLinks_140BCAAE0(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_14234c0b0.m_pElements[TreeLinks_140BCAAE0(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_14234c0b0.m_Root = left;

    static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements[promoted].m_Right = elem;
    if (elem != 0xFFFFu)
    {
        Node56* base = static_cast<volatile Tree16&>(g_Tree_14234c0b0).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node56) + reinterpret_cast<u64>(base) + 4) = left;
    }
}
} // namespace AgW4lRbTree38

// @decomp va=0x140bcb630 symbol=RbRotateLeft_140BCB630 status=cleaned name=sub_140bcb630 subsys=particles
extern "C" DECOMP_NOINLINE void RbRotateLeft_140BCB630(Tree16*, u16 elem)
{
    RotateLeft_Tree16(elem);
}

// @decomp va=0x140bcb770 symbol=RbRotateRight_140BCB770 status=cleaned name=sub_140bcb770 subsys=particles
extern "C" DECOMP_NOINLINE void RbRotateRight_140BCB770(Tree16*, u16 elem)
{
    RotateRight_Tree16(elem);
}
} // namespace ag_u1

// --- Merged from particle_ops_ltcg_ga_3.cpp ---
namespace ag_u2 {
// Source Engine particles: 16-bit CUtlRBTree node rotations.

namespace AgW4lRbTreeLtcg
{
struct Node24
{
    u16 m_Left;
    u16 m_Right;
    u16 m_Parent;
    u16 m_Tag;
    u8  m_pad08[0x10];
}; // 0x18

struct Tree16
{
    u8      m_pad00[0x08];
    Node24* m_pElements; // +0x08
    u8      m_pad10[0x10];
    u16     m_Root;      // +0x20
};

struct InvalidLinks16
{
    u16 left, right, parent, tag;
    u32 pad;
    InvalidLinks16()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi16(-1, -1, -1, 1, 0, 0, 0, 0));
    }
};
} // namespace AgW4lRbTreeLtcg

using namespace AgW4lRbTreeLtcg;

extern "C"
{
    extern Tree16 g_Tree_142384ba0;
}

namespace AgW4lRbTreeLtcg
{
static DECOMP_NOINLINE Node24* TreeLinks_140BCA810(Tree16*, u16 index)
{
    static InvalidLinks16 nil;
    return (index == 0xFFFFu) ? reinterpret_cast<Node24*>(&nil) : &g_Tree_142384ba0.m_pElements[index];
}

static FORCEINLINE void RotateLeft_Tree16(u16 elem)
{
    u16 right = TreeLinks_140BCA810(nullptr, elem)->m_Right;
    u16 nr = TreeLinks_140BCA810(nullptr, right)->m_Left;
    g_Tree_142384ba0.m_pElements[elem].m_Right = nr;
    if (TreeLinks_140BCA810(nullptr, right)->m_Left != 0xFFFFu)
    {
        u16 child = TreeLinks_140BCA810(nullptr, right)->m_Left;
        reinterpret_cast<Node24*>(child * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (right != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140BCA810(nullptr, elem)->m_Parent;
        reinterpret_cast<Node24*>(right * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements))->m_Parent = oldParent;
        promoted = right;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_142384ba0.m_Root)
    {
        if (TreeLinks_140BCA810(nullptr, TreeLinks_140BCA810(nullptr, elem)->m_Parent)->m_Left == elem)
            g_Tree_142384ba0.m_pElements[TreeLinks_140BCA810(nullptr, elem)->m_Parent].m_Left = right;
        else
            g_Tree_142384ba0.m_pElements[TreeLinks_140BCA810(nullptr, elem)->m_Parent].m_Right = right;
    }
    else
        g_Tree_142384ba0.m_Root = right;

    static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements[promoted].m_Left = elem;
    if (elem != 0xFFFFu)
    {
        Node24* base = static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node24) + reinterpret_cast<u64>(base) + 4) = right;
    }
}

static FORCEINLINE void RotateRight_Tree16(u16 elem)
{
    u16 left = TreeLinks_140BCA810(nullptr, elem)->m_Left;
    u16 nl = TreeLinks_140BCA810(nullptr, left)->m_Right;
    g_Tree_142384ba0.m_pElements[elem].m_Left = nl;
    if (TreeLinks_140BCA810(nullptr, left)->m_Right != 0xFFFFu)
    {
        u16 child = TreeLinks_140BCA810(nullptr, left)->m_Right;
        reinterpret_cast<Node24*>(child * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements))->m_Parent = elem;
    }

    s64 promoted;
    if (left != 0xFFFFu)
    {
        u16 oldParent = TreeLinks_140BCA810(nullptr, elem)->m_Parent;
        reinterpret_cast<Node24*>(left * sizeof(Node24) +
            reinterpret_cast<u64>(static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements))->m_Parent = oldParent;
        promoted = left;
    }
    else
        promoted = 0xFFFFu;

    if (elem != g_Tree_142384ba0.m_Root)
    {
        if (TreeLinks_140BCA810(nullptr, TreeLinks_140BCA810(nullptr, elem)->m_Parent)->m_Right == elem)
            g_Tree_142384ba0.m_pElements[TreeLinks_140BCA810(nullptr, elem)->m_Parent].m_Right = left;
        else
            g_Tree_142384ba0.m_pElements[TreeLinks_140BCA810(nullptr, elem)->m_Parent].m_Left = left;
    }
    else
        g_Tree_142384ba0.m_Root = left;

    static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements[promoted].m_Right = elem;
    if (elem != 0xFFFFu)
    {
        Node24* base = static_cast<volatile Tree16&>(g_Tree_142384ba0).m_pElements;
        *reinterpret_cast<u16*>(elem * sizeof(Node24) + reinterpret_cast<u64>(base) + 4) = left;
    }
}
} // namespace AgW4lRbTreeLtcg

// @decomp va=0x140bcb390 symbol=RbRotateLeft_140BCB390 status=cleaned name=sub_140bcb390 subsys=particles
extern "C" DECOMP_NOINLINE void RbRotateLeft_140BCB390(Tree16*, u16 elem)
{
    RotateLeft_Tree16(elem);
}

// @decomp va=0x140bcb4e0 symbol=RbRotateRight_140BCB4E0 status=cleaned name=sub_140bcb4e0 subsys=particles
extern "C" DECOMP_NOINLINE void RbRotateRight_140BCB4E0(Tree16*, u16 elem)
{
    RotateRight_Tree16(elem);
}
} // namespace ag_u2

// --- Merged from particle_ops_ltcg_ga_4.cpp ---
namespace ag_u3 {
// Particles purge RB-tree.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct InvalidLinks16
{
    u16 left, right, parent, tag;
    u32 pad;
    InvalidLinks16()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi16(-1, -1, -1, 1, 0, 0, 0, 0));
    }
};
} // namespace

extern UtlTree::CUtlRBTree<u16, 24> tree_142384BA0;

namespace
{
static DECOMP_NOINLINE UtlTree::RBNode<u16, 24>* Links_140BCA810(UtlTree::CUtlRBTree<u16, 24>*, u16 index)
{
    static InvalidLinks16 nil;
    return (index == 0xffffu) ? reinterpret_cast<UtlTree::RBNode<u16, 24>*>(&nil) : &tree_142384BA0.m_pElements[index];
}

static FORCEINLINE void RemoveAllGlobal(UtlTree::CUtlRBTree<u16, 24>* tree)
{
    constexpr u16 invalid = 0xffffu;
    if (tree->m_LastAlloc == invalid)
        return;

    u16 index = 0;
    const u16 allocCount = static_cast<u16>(tree->m_nNumAllocated);
    index = index >= allocCount ? invalid : index;
    while (index != invalid)
    {
        if (index < static_cast<u16>(tree->m_nNumAllocated) && index <= tree->m_LastAlloc && Links_140BCA810(tree, index)->m_Left != index)
        {
            const size_t offset = index * (24 / sizeof(u16));
            reinterpret_cast<u16*>(tree->m_pElements)[offset + 1] = tree->m_FirstFree;
            reinterpret_cast<u16*>(tree->m_pElements)[offset] = index;
            tree->m_FirstFree = index;
        }

        if (index == tree->m_LastAlloc)
            break;
        u16 candidate = index + 1;
        u16 next = invalid;
        if (candidate < static_cast<u16>(tree->m_nNumAllocated))
            next = candidate;
        index = next;
    }
    tree->m_Root = invalid;
    tree->m_NumElements = 0;
}
} // namespace

// @decomp va=0x140bc2400 symbol=PurgeParticleTree_140BC2400 status=cleaned name=PurgeParticleTree subsys=particles
extern "C" DECOMP_NOINLINE void PurgeParticleTree_140BC2400()
{
    auto tree = &tree_142384BA0;
    RemoveAllGlobal(tree);
    tree->m_FirstFree = 0xffff;
    const auto grow = *reinterpret_cast<s64*>(reinterpret_cast<byte*>(tree) + 0x18);
    if (grow >= 0)
    {
        if (tree->m_pElements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, tree->m_pElements);
            tree->m_pElements = nullptr;
        }
        *reinterpret_cast<s64*>(&tree->m_nNumAllocated) = 0;
    }
    tree->m_LastAlloc = 0xffff;
}
} // namespace ag_u3

// --- Merged from particle_ops_ltcg_ga_5.cpp ---
namespace ag_u4 {
// Particles purge RB-tree with 56-byte nodes and element destructor.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" void DestroyElem_140BC21E0(void* elem);

struct InvalidLinks16
{
    u16 left, right, parent, tag;
    u32 pad;
    InvalidLinks16()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi16(-1, -1, -1, 1, 0, 0, 0, 0));
    }
};
} // namespace

extern UtlTree::CUtlRBTree<u16, 56> tree_14234C0B0;

namespace
{
static DECOMP_NOINLINE UtlTree::RBNode<u16, 56>* Links_140BCAAE0(UtlTree::CUtlRBTree<u16, 56>*, u16 index)
{
    static InvalidLinks16 nil;
    return (index == 0xffffu) ? reinterpret_cast<UtlTree::RBNode<u16, 56>*>(&nil) : &tree_14234C0B0.m_pElements[index];
}

static FORCEINLINE void RemoveAllGlobal56(UtlTree::CUtlRBTree<u16, 56>* tree)
{
    constexpr u16 invalid = 0xffffu;
    if (tree->m_LastAlloc == invalid)
        return;

    u16 index = 0;
    const u16 allocCount = static_cast<u16>(tree->m_nNumAllocated);
    index = index >= allocCount ? invalid : index;
    while (index != invalid)
    {
        if (index < static_cast<u16>(tree->m_nNumAllocated) && index <= tree->m_LastAlloc && Links_140BCAAE0(tree, index)->m_Left != index)
        {
            DestroyElem_140BC21E0(reinterpret_cast<u8*>(tree->m_pElements) + static_cast<size_t>(index) * 56 + 0x10);
            const size_t offset = index * (56 / sizeof(u16));
            reinterpret_cast<u16*>(tree->m_pElements)[offset + 1] = tree->m_FirstFree;
            reinterpret_cast<u16*>(tree->m_pElements)[offset] = index;
            tree->m_FirstFree = index;
        }

        if (index == tree->m_LastAlloc)
            break;
        u16 candidate = index + 1;
        u16 next = invalid;
        if (candidate < static_cast<u16>(tree->m_nNumAllocated))
            next = candidate;
        index = next;
    }
    tree->m_Root = invalid;
    tree->m_NumElements = 0;
}
} // namespace

// @decomp va=0x140bc26c0 symbol=PurgeParticleTree56_140BC26C0 status=cleaned name=PurgeParticleTree56 subsys=particles
extern "C" DECOMP_NOINLINE void PurgeParticleTree56_140BC26C0()
{
    auto tree = &tree_14234C0B0;
    RemoveAllGlobal56(tree);
    tree->m_FirstFree = 0xffff;
    const auto grow = *reinterpret_cast<s64*>(reinterpret_cast<byte*>(tree) + 0x18);
    if (grow >= 0)
    {
        if (tree->m_pElements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, tree->m_pElements);
            tree->m_pElements = nullptr;
        }
        *reinterpret_cast<s64*>(&tree->m_nNumAllocated) = 0;
    }
    tree->m_LastAlloc = 0xffff;
}
} // namespace ag_u4

// --- Merged from particle_ops_ltcg_ga_6.cpp ---
namespace ag_u5 {
// Source Engine particles: RB-tree lookup on global tree_142384BA0.

namespace AgW4nPartBC2290
{
using Index = unsigned short;

struct Pair
{
    void* key;
    int value;
    int pad;
};
static_assert(sizeof(Pair) == 16, "Pair size");

struct Links
{
    Index left, right, parent, color;
};

struct Node
{
    Links links;
    Pair data;
};
static_assert(sizeof(Node) == 24, "Node size");

struct InvalidLinks16
{
    u16 left, right, parent, tag;
    u32 pad;
    InvalidLinks16()
    {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(this), _mm_setr_epi16(-1, -1, -1, 1, 0, 0, 0, 0));
    }
};

struct Tree
{
    bool (*less)(const Pair&, const Pair&);
    Node* nodes;
    char gap[16];
    Index root;
};
} // namespace AgW4nPartBC2290

using namespace AgW4nPartBC2290;

extern Tree tree_142384BA0;

namespace
{
static DECOMP_NOINLINE Links* Links_140BCA810(Tree*, Index index)
{
    static InvalidLinks16 nil;
    return (index == 0xffffu) ? reinterpret_cast<Links*>(&nil) : &tree_142384BA0.nodes[index].links;
}
} // namespace

// @decomp va=0x140bc2290 size=184 status=cleaned symbol=FindParticleTree_140BC2290 name=sub_140bc2290 subsys=particles
extern "C" DECOMP_NOINLINE Index FindParticleTree_140BC2290(void*, void* const& key)
{
    Pair probe;
    probe.value = -1;
    probe.key = key;
    Index i = tree_142384BA0.root;
    while (i != 0xffff)
    {
        if (tree_142384BA0.less(probe, tree_142384BA0.nodes[i].data))
            i = Links_140BCA810(&tree_142384BA0, i)->left;
        else if (tree_142384BA0.less(tree_142384BA0.nodes[i].data, probe))
            i = Links_140BCA810(&tree_142384BA0, i)->right;
        else
            break;
    }
    return i;
}
} // namespace ag_u5
