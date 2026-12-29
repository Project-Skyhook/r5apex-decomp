// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flag /GT
// Particles purge RB-tree with 56-byte nodes and element destructor.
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
