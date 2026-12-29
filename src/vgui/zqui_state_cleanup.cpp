// Destroys VGUI state tables, controls, slots, and panel map buffers.
#include "tier1/utl_tree_clear.h"
#include "tier1/utl_buffer_purge.h"

namespace
{
struct List
{
    BufferCleanup::Buffer storage;
    int count;

    FORCEINLINE void Release()
    {
        BufferCleanup::Purge(storage);
        BufferCleanup::Purge(storage);
    }

    FORCEINLINE void Destroy()
    {
        count = 0;
        Release();
    }
};

using Tree = ContainerPurge::Tree<int>;
using SmallTree = ContainerPurge::Tree<u16>;
using Controls = UtlTree::CUtlRBTree<u16, 20>;
extern "C" UtlTree::RBNode<u16, 20>* GetNode_14054C540(Controls*, u16);
extern "C" void ResetPanelMap_14052CF00(SmallTree*);
extern "C" void ClearPanelMap_14052DE30(SmallTree*);
extern "C" void ResetRegistry_140224560(Tree*);
extern "C" void ClearRegistry_140224700(Tree*);
extern "C" void* g_Graphics_14D40B378;
extern "C" byte Table_14139AA18[], Table_14139A188[], Table_14139A288[], Base_141324A78[];

struct Texture
{
    struct Methods
    {
        void* slots[13];
        void (*Release)(Texture*);
        void* reserved;
        void (*Bind)(Texture*, int);
        void* extra[14];
        void (*Destroy)(Texture*);
    }* methods;
};

struct Resource
{
    Texture* texture;
    bool external;

    FORCEINLINE void Clear()
    {
        if (texture && g_Graphics_14D40B378)
        {
            if (!external)
                texture->methods->Release(texture);
            texture = nullptr;
        }
    }
};
struct VGuiState
{
    byte* tables[3];
    byte pad[0x38];
    Resource background;
    Texture* current;
    Resource primary, secondary;
    void* data;
    BufferCleanup::Buffer buffer;
    s64 size;
    byte gap[0x20];
    List events, pending;
    byte storage[0x100a0];
    List queues[3];
    Tree registry;
    byte extra[16];
    SmallTree panels;
    byte other[0x20];
    Controls controls;
    void* nodes;
    List slots;
};

using namespace UtlTree;
template<typename Index, typename Count, size_t Size,
    RBNode<Index, Size>* (*Links)(CUtlRBTree<Index, Size>*, Index)>
static FORCEINLINE void RemoveControls(CUtlRBTree<Index, Size>* tree)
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
            // The left and right links occupy the first two index slots of each node.
            static_assert(Size % sizeof(Index) == 0, "Node stride must be a multiple of the index size");
            const size_t offset = index * (Size / sizeof(Index));
            tree->m_pElements[index].m_Right = tree->m_FirstFree;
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

static FORCEINLINE void ReleaseControls(Controls& tree)
{
    RemoveControls<u16, u16, 20, GetNode_14054C540>(&tree);
    tree.m_FirstFree = 0xffff;
    auto& memory = *reinterpret_cast<BufferCleanup::Buffer*>(&tree.m_pElements);
    BufferCleanup::Purge(memory);
    tree.m_LastAlloc = 0xffff;
    BufferCleanup::Purge(memory);
}
}

// @decomp va=0x14053d010 symbol=VGuiState_Destroy_14053D010 status=cleaned name=VGuiState_Dtor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGuiState_Destroy_14053D010(VGuiState* self)
{
    self->tables[0] = Table_14139AA18;
    self->tables[1] = Table_14139A188;
    self->tables[2] = Table_14139A288;
    self->slots.Destroy();
    ReleaseControls(self->controls);
    auto& panels = self->panels;
    ResetPanelMap_14052CF00(&panels);
    ClearPanelMap_14052DE30(&panels);
    ClearPanelMap_14052DE30(&panels);
    BufferCleanup::Purge(panels.memory);
    auto& registry = self->registry;
    ResetRegistry_140224560(&registry);
    ClearRegistry_140224700(&registry);
    ClearRegistry_140224700(&registry);
    BufferCleanup::Purge(registry.memory);
    self->queues[2].Destroy();
    self->queues[1].Destroy();
    self->queues[0].Destroy();
    self->pending.Destroy();
    self->events.Destroy();
    self->size = 0;
    BufferCleanup::Purge(self->buffer);
    self->secondary.Clear();
    self->primary.Clear();
    if (self->current && g_Graphics_14D40B378)
    {
        self->current->methods->Bind(self->current, -1);
        self->current->methods->Destroy(self->current);
        self->current = nullptr;
    }
    self->background.Clear();
    self->tables[1] = Base_141324A78;
    self->tables[0] = Base_141324A78;
}
