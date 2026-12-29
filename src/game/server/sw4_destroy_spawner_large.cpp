// Server destroy spawner.
#include "tier1/utl_tree_ops.h"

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

struct Vector
{
    void* elements;
    size_t capacity;
    intptr_t grow;
    s64 count;

    FORCEINLINE void PurgeStorage()
    {
        if (grow < 0)
            return;
        if (elements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, elements);
            elements = nullptr;
        }
        capacity = 0;
    }

};
using namespace UtlTree;
using Node = RBNode<u16, 72>;
using Tree = CUtlRBTree<u16, 72>;
extern "C" Node* Links_14052EC30(Tree*, u16);
extern "C" void DestroyPair_14044F540(void*);
extern "C" void DestroyBase_140CE49C0(byte*);
extern "C" void Release_140B34440(byte*, void*);
extern "C" byte* vm_14D4EA680;
extern "C" byte methods_1415460E0[];
struct List { byte* data[65536]; s64 count; };
extern "C" List list_165D2D670;

static FORCEINLINE s64 Find(byte* self)
{
    for (s64 i = 0; i < list_165D2D670.count; ++i)
        if (list_165D2D670.data[i] == self)
            return i;
    return -1;
}

template<typename Index, typename Count, size_t Size,
    RBNode<Index, Size>* (*Links)(CUtlRBTree<Index, Size>*, Index)>
static FORCEINLINE void RemoveKeys(CUtlRBTree<Index, Size>* tree)
{
    constexpr Index invalid = static_cast<Index>(-1);
    if (tree->m_LastAlloc == invalid)
        return;

    Index index = 0;
    index = static_cast<Count>(index) >= static_cast<Count>(tree->m_nNumAllocated) ? invalid : index;
    while (index != invalid)
    {
        if (static_cast<Count>(index) < static_cast<Count>(tree->m_nNumAllocated)
            && index <= tree->m_LastAlloc && Links(tree, index)->m_Left != index)
        {
            DestroyPair_14044F540(tree->m_pElements[index].m_pad);
            static_assert(Size % sizeof(Index) == 0, "Node stride must be a multiple of the index size");
            const size_t offset = index * (Size / sizeof(Index));
            reinterpret_cast<Index*>(tree->m_pElements)[offset + 1] = tree->m_FirstFree;
            reinterpret_cast<Index*>(tree->m_pElements)[offset] = index;
            tree->m_FirstFree = index;
        }

        if (index == tree->m_LastAlloc)
            break;
        Index candidate = index + 1;
        if (sizeof(Index) == 2)
        {
            Index next = invalid;
            if (static_cast<Count>(candidate) < static_cast<Count>(tree->m_nNumAllocated))
                next = candidate;
            index = next;
        }
        else
            index = static_cast<Count>(candidate) < static_cast<Count>(tree->m_nNumAllocated) ? candidate : invalid;
    }
    tree->m_Root = invalid;
    tree->m_NumElements = 0;
}
}

// @decomp va=0x140e0c170 symbol=DestroySpawner_140E0C170 status=cleaned name=DestroySpawner subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroySpawner_140E0C170(byte* self)
{
    *reinterpret_cast<byte**>(self) = methods_1415460E0;
    s64 slot = Find(self);
    auto& list = list_165D2D670;
    if (slot != -1 && list.count > 0)
    {
        if (slot != list.count - 1)
            list.data[slot] = list.data[list.count - 1];
        --list.count;
    }

    auto script = *reinterpret_cast<u32**>(self + 0xb18);
    if (script && (*script & 0x08000000))
    {
        byte* vm = *reinterpret_cast<byte**>(vm_14D4EA680 + 8);
        byte* shared = *reinterpret_cast<byte**>(vm + 0x60);
        Release_140B34440(shared + 0x4050, script);
    }

    auto tree = reinterpret_cast<Tree*>(self + 0xb40);
    RemoveKeys<u16, u16, 72, Links_14052EC30>(tree);
    tree->m_FirstFree = 0xffff;
    auto nodes = reinterpret_cast<Vector*>(&tree->m_pElements);
    nodes->PurgeStorage();
    tree->m_LastAlloc = 0xffff;
    nodes->PurgeStorage();
    auto links = reinterpret_cast<Vector*>(self + 0xb20);
    links->count = 0;
    links->PurgeStorage();
    DestroyBase_140CE49C0(self);
}
