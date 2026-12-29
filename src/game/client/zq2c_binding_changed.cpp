#include "tier1/utl_tree_ops.h"
#include <intrin.h>
#include <emmintrin.h>

namespace
{
using Tree = UtlTree::CUtlRBTree<int, 56>;
using Links = UtlTree::RBNode<int, 56>;

struct ListenerList
{
    void** entries;
    s64 capacity, growth;
    int count;
};

struct Binding
{
    const char* name;
    ListenerList listeners;
};

struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" Links* TreeLinks_1406BA860(Tree*, int);
struct Listener
{
    struct Methods
    {
        void (*OnBindingChanged)(Listener*, int, int, const char*, const char*);
    }* methods;
};

extern "C" ListenerList g_KeyListeners_141F30D78[];
extern "C" Tree g_NamedBindings_141F33438;

FORCEINLINE void InitializeBinding(Binding& binding, const char* name)
{
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&binding.listeners.entries), _mm_setzero_si128());
    binding.listeners.count = 0;
    binding.name = name;
    binding.listeners.growth = 0;
}

FORCEINLINE Binding& NodeBinding(Tree& tree, int index)
{
    return *reinterpret_cast<Binding*>(tree.m_pElements[index].m_pad);
}

FORCEINLINE int FindBinding(Tree& tree, const Binding& value)
{
    int index = tree.m_Root;
    while (index != -1)
    {
        if (tree.m_LessFunc(&value, &NodeBinding(tree, index)))
            index = TreeLinks_1406BA860(&tree, index)->m_Left;
        else if (tree.m_LessFunc(&NodeBinding(tree, index), &value))
            index = TreeLinks_1406BA860(&tree, index)->m_Right;
        else
            break;
    }
    return index;
}

FORCEINLINE void FreeEntries(ListenerList& list)
{
    void** entries = list.entries;
    if (entries)
    {
        Allocator* allocator = g_pMemAlloc_14D40B538;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            entries = list.entries;
            g_pMemAlloc_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, entries);
        list.entries = reinterpret_cast<void**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
    }
    list.capacity = 0;
}

FORCEINLINE void Destroy(ListenerList& list)
{
    list.count = 0;
    if (list.growth >= 0)
    {
        FreeEntries(list);
        if (list.growth >= 0)
            FreeEntries(list);
    }
}

}

// @decomp va=0x1405c1560 symbol=NotifyBindingChanged_1405C1560 status=cleaned name=NotifyBindingChanged subsys=client_entities
extern "C" DECOMP_NOINLINE void NotifyBindingChanged_1405C1560(void*, int key, const char* previous, const char* current)
{
    ListenerList& keyListeners = g_KeyListeners_141F30D78[key];
    for (int index = 0; index < keyListeners.count; ++index)
    {
        auto* listener = static_cast<Listener*>(keyListeners.entries[index]);
        listener->methods->OnBindingChanged(listener, 0, key, previous, current);
    }
    if (!current)
        return;

    Binding query;
    InitializeBinding(query, current);
    int binding = FindBinding(g_NamedBindings_141F33438, query);
    Destroy(query.listeners);

    if (binding != -1)
    {
        ListenerList& listeners = NodeBinding(g_NamedBindings_141F33438, binding).listeners;
        for (int index = 0; index < listeners.count; ++index)
        {
            auto* listener = static_cast<Listener*>(listeners.entries[index]);
            listener->methods->OnBindingChanged(listener, 0, key, previous, current);
        }
    }
}
