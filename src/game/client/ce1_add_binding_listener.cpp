#include "tier1/utl_tree_ops.h"
#include <intrin.h>
#include <emmintrin.h>

// ---------------------------------------------------------------------------
// Source Engine client entities: CKeyBindingListenerMgr::AddListenerForBinding.
// ---------------------------------------------------------------------------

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

struct KeyBindingListenerManager
{
    void** methods;
    ListenerList listeners[310];
    Tree namedBindings;
};

struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" Links* TreeLinks_1406BA860(Tree*, int);
extern "C" char* CopyString_1401B3310(const char*);
extern "C" int InsertNamedBinding_1406B3300(Tree*, const Binding&);
extern "C" void GrowListenerList_1401EE690(ListenerList*, int);

FORCEINLINE void InitializeBinding(Binding& binding, const char* name)
{
    binding.listeners.growth = 0;
    binding.listeners.count = 0;
    binding.name = name;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&binding.listeners.entries), _mm_setzero_si128());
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
        Allocator* allocator = g_pMemAlloc;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            entries = list.entries;
            g_pMemAlloc = allocator;
        }
        allocator->methods->Free(allocator, entries);
        list.entries = nullptr;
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

FORCEINLINE int FindListener(const ListenerList& list, int count, const void* listener)
{
    if (count <= 0)
        return -1;
    int index = 0;
    void** entries = list.entries;
    for (s64 offset = 0; offset < count; ++index, ++offset, ++entries)
    {
        if (*entries == listener)
            return index;
    }
    return -1;
}
}

// @decomp va=0x1405c10f0 symbol=AddListenerForBinding_1405C10F0 status=cleaned name=CKeyBindingListenerMgr::AddListenerForBinding subsys=client_entities
extern "C" DECOMP_NOINLINE void AddListenerForBinding_1405C10F0(KeyBindingListenerManager* manager, void* listener, const char* name)
{
    int index = -1;
    if (name)
    {
        Binding key;
        key.listeners.growth = 0;
        key.listeners.count = 0;
        key.name = name;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&key.listeners.entries), _mm_setzero_si128());
        index = FindBinding(manager->namedBindings, key);
        Destroy(key.listeners);
    }

    if (index == -1)
    {
        const char* copied = CopyString_1401B3310(name);
        Binding key;
        key.listeners.growth = 0;
        key.listeners.count = 0;
        key.name = copied;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&key.listeners.entries), _mm_setzero_si128());
        index = InsertNamedBinding_1406B3300(&manager->namedBindings, key);
        Destroy(key.listeners);
    }

    const s64 offset = s64(index) * sizeof(Links);
    auto* entry = reinterpret_cast<byte*>(manager->namedBindings.m_pElements) + offset;
    auto& list = reinterpret_cast<Binding*>(entry + 16)->listeners;
    const int count = list.count;
    if (FindListener(list, count, listener) == -1)
    {
        GrowListenerList_1401EE690(&list, 1);
        list.entries[count] = listener;
    }
}
