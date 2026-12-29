#include <emmintrin.h>
#include <intrin.h>
#include "tier1/utl_tree_ops.h"

namespace {
using Tree = UtlTree::CUtlRBTree<int, 32>;
using Node = UtlTree::RBNode<int, 32>;

struct Entry
{
    const char* name;
    void* value;
};

DECOMP_FORCEINLINE Entry* Payload(Tree* tree, int index)
{
    return reinterpret_cast<Entry*>(
        reinterpret_cast<uint8*>(tree->m_pElements) + offsetof(Node, m_pad) + sizeof(Node) * index);
}
}

extern "C" void* GetManager_4CF280();
extern "C" Node* TreeLinks_1404D52E0(Tree*, int);
extern "C" int TreeAllocate_1402262F0(Tree*);
extern "C" void UtlTree_InsertRebalance_1404D5490(Tree*, int);
extern "C" char* CopyString_1401B3310(const char*);

// @decomp va=0x1404cf3b0 symbol=InsertManagerEntry_1404CF3B0 status=matched name=sub_1404cf3b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void InsertManagerEntry_1404CF3B0(const char* name, void* value)
{
    auto* tree = static_cast<Tree*>(GetManager_4CF280());
    Entry entry;
    int index;
    if (name)
    {
        index = tree->m_Root;
        entry.name = name;
        while (index != -1)
        {
            if (tree->m_LessFunc(&entry, Payload(tree, index)))
            {
                index = TreeLinks_1404D52E0(tree, index)->m_Left;
            }
            else
            {
                if (!tree->m_LessFunc(Payload(tree, index), &entry))
                    break;
                index = TreeLinks_1404D52E0(tree, index)->m_Right;
            }
        }
    }
    else
        index = -1;
    GetManager_4CF280();
    if (index == -1)
    {
        tree = static_cast<Tree*>(GetManager_4CF280());
        char* copiedName = CopyString_1401B3310(name);
        int current = tree->m_Root;
        int parent = index;
        bool insertLeft = false;
        entry.name = copiedName;
        entry.value = value;
        while (current != -1)
        {
            parent = current;
            const bool less = tree->m_LessFunc(&entry, Payload(tree, current));
            const Node* links = TreeLinks_1404D52E0(tree, current);
            if (less)
            {
                current = links->m_Left;
                insertLeft = true;
            }
            else
            {
                current = links->m_Right;
                insertLeft = false;
            }
        }
        const int newIndex = TreeAllocate_1402262F0(tree);
        Node& node = tree->m_pElements[newIndex];
        node.m_Parent = parent;
        node.m_Left = node.m_Right = -1;
        node.m_Tag = 0;
        if (parent != -1)
        {
            Node* parentNode = &tree->m_pElements[parent];
            if (insertLeft)
                parentNode->m_Left = newIndex;
            else
                parentNode->m_Right = newIndex;
        }
        else
        {
            tree->m_Root = newIndex;
        }
        UtlTree_InsertRebalance_1404D5490(tree, newIndex);
        s64 off = sizeof(Node) * static_cast<ptrdiff_t>(newIndex);
        auto storedName = entry.name;
        _ReadWriteBarrier();
        Node* elements = tree->m_pElements;
        _ReadWriteBarrier();
        ++tree->m_NumElements;
        reinterpret_cast<Entry*>(off + (uintptr_t)elements + offsetof(Node, m_pad))->name = storedName;
        reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((uintptr_t)elements)) + off + offsetof(Node, m_pad))->value = entry.value;
    }
}
