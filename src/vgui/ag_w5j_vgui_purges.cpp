// VGui RBTree purge destructors (0x14049ccf0, 0x140534730).
#include "tier1/utl_tree_clear.h"

namespace VguiTreePurgeW5J
{
using namespace UtlTree;

struct Allocator { void (**vtable)(Allocator*, void*); };
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

struct Storage
{
    void* data; size_t capacity; s64 growSize;
    FORCEINLINE void Purge()
    {
        if (growSize < 0) return;
        if (data)
        {
            auto* allocator = g_Allocator_14D40B538;
            void* ptr = data;
            if (!allocator)
            {
                allocator = GetAllocator_140462930();
                ptr = data;
                g_Allocator_14D40B538 = allocator;
            }
            allocator->vtable[5](allocator, ptr);
            data = nullptr;
        }
        capacity = 0;
    }
};

// --- 0x14049ccf0: Tree20 purge + tail call 0x1404c3050 ---
using Tree20 = CUtlRBTree<u16, 20>;
struct TreeOwner20 { u8 pad00[0x280]; Tree20 tree; };
extern "C" RBNode<u16, 20>* TreeLinks20_14049D570(Tree20*, u16);
extern "C" void BaseDtor_1404C3050(TreeOwner20*);

// @decomp va=0x14049ccf0 size=350 symbol=VguiPanel280_Dtor_14049CCF0 status=cleaned name=sub_14049ccf0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VguiPanel280_Dtor_14049CCF0(TreeOwner20* self)
{
    Tree20* tree = &self->tree;
    RemoveAll<u16, u16, 20, TreeLinks20_14049D570>(tree);
    tree->m_FirstFree = 0xffff;
    auto* storage = reinterpret_cast<Storage*>(&tree->m_pElements);
    storage->Purge();
    tree->m_LastAlloc = 0xffff;
    storage->Purge();
    BaseDtor_1404C3050(self);
}

// --- 0x140534730: Tree24 dtor ---
using Tree24 = CUtlRBTree<u16, 24>;
struct TreeOwner24 { void* vtbl; void* ptr8; u8 pad10[0x10]; Tree24 tree; };
extern "C" u8 g_Vtbl_141399B00;
extern "C" void ReleasePtr_140001B90(void*);
extern "C" RBNode<u16, 24>* TreeLinks24_140535740(Tree24*, u16);

static FORCEINLINE void RemoveAll24(Tree24* tree)
{
    constexpr u16 invalid = 0xffff;
    if (tree->m_LastAlloc == invalid)
        return;

    u16 index = 0;
    index = index >= static_cast<u16>(tree->m_nNumAllocated) ? invalid : index;
    while (index != invalid)
    {
        if (index < static_cast<u16>(tree->m_nNumAllocated)
            && index <= tree->m_LastAlloc && TreeLinks24_140535740(tree, index)->m_Left != index)
        {
            reinterpret_cast<u16*>(&tree->m_pElements[index])[1] = tree->m_FirstFree;
            reinterpret_cast<u16*>(&tree->m_pElements[index])[0] = index;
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

// @decomp va=0x140534730 size=341 symbol=VguiTree24_Dtor_140534730 status=cleaned name=sub_140534730 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VguiTree24_Dtor_140534730(TreeOwner24* self)
{
    self->vtbl = &g_Vtbl_141399B00;
    if (self->ptr8)
    {
        ReleasePtr_140001B90(self->ptr8);
        self->ptr8 = nullptr;
    }
    Tree24* tree = &self->tree;
    RemoveAll24(tree);
    tree->m_FirstFree = 0xffff;
    auto* storage = reinterpret_cast<Storage*>(&tree->m_pElements);
    storage->Purge();
    tree->m_LastAlloc = 0xffff;
    storage->Purge();
}
} // namespace VguiTreePurgeW5J
