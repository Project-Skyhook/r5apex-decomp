// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// Particles purge RB-tree.
#include "tier1/utl_tree_clear.h"
#include <intrin.h>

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
