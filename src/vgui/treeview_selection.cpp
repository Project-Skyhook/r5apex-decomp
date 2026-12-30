#include "tier1/utlvector.h"

namespace
{
struct KeyValuesAllocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(KeyValuesAllocator*, int);
    }* methods;
};
extern "C" KeyValuesAllocator g_KeyValuesMemAlloc_141F105C0;
extern "C" void* KeyValues_CtorInt_140472FB0(void*, const char*, const char*, int);
extern "C" void UtlVector_Remove_14038D5C0(void*, int);

struct ItemList
{
    struct Entry
    {
        void* item;
        int previous, next;
    }* entries;
    int capacity;
    byte reserved[0x20];
    int maxElement;

    bool IsValidIndex(int i) const
    {
        return unsigned(i) < unsigned(capacity) && i <= maxElement &&
               (entries[i].previous != i || entries[i].next == i);
    }
    void* Element(int i) const { return entries[i].item; }
};

struct SelectedItems : CUtlVector<void*>
{
    int Find(void* const& item) const
    {
        for (int i = 0; i < m_Size; ++i)
            if (Base()[i] == item)
                return i;
        return -1;
    }
};

struct VGuiTree
{
    struct Methods
    {
        void* slots[56];
        void (*PostActionSignal)(VGuiTree*, void*);
    }* methods;
    byte pad08[0x278];
    ItemList m_Items;
    byte pad2b0[0x40];
    SelectedItems m_Selected;
    byte pad310[8];
    int m_nLastItem;
};
static_assert(offsetof(VGuiTree, m_nLastItem) == 0x318, "Tree view selection");
}

// @decomp va=0x140509c90 symbol=TreeView_DeselectItem status=cleaned name=TreeView::DeselectItem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeView_DeselectItem(VGuiTree* self, int itemIndex)
{
    s64 itemID = itemIndex;
    if (!self->m_Items.IsValidIndex(itemID))
        return;
    int idx = self->m_Selected.Find(self->m_Items.Element(itemID));
    if (idx != -1)
    {
        UtlVector_Remove_14038D5C0(&self->m_Selected, idx);
        auto& allocator = g_KeyValuesMemAlloc_141F105C0;
        void* mem = allocator.methods->Alloc(&allocator, 0x50);
        void* kv = mem ? KeyValues_CtorInt_140472FB0(mem, "TreeViewItemDeselected", "itemIndex", itemID) : nullptr;
        self->methods->PostActionSignal(self, kv);
        self->m_nLastItem = itemID;
    }
}
