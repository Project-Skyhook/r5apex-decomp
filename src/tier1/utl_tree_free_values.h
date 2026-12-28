#pragma once
#include "tier1/utl_tree_ops.h"
#include "tier1/utl_buffer_purge.h"
#include <intrin.h>

namespace TreeValueCleanup
{
using namespace BufferCleanup;

extern "C" __declspec(dllimport) u32 timeBeginPeriod(u32);
extern "C" __declspec(dllimport) void Sleep(u32);
extern "C" {
extern volatile long g_nMemAllocLock;
extern IMemAlloc* g_pGlobalMemAllocInstance;
extern bool g_bTimePeriodSet;
extern u8 g_GlobalMemAllocStorage[256];
extern IMemAlloc* InitGlobalMemAllocStorage(void*);
}

static FORCEINLINE bool TryLock(long& expected)
{
    long old = _InterlockedCompareExchange(&g_nMemAllocLock, 1, expected);
    if (old == expected)
        return true;
    expected = old;
    return false;
}

static FORCEINLINE IMemAlloc* Bootstrap()
{
    long expected = 0;
    if (!TryLock(expected))
    {
        IMemAlloc* pAlloc = g_pGlobalMemAllocInstance;
        while (!pAlloc)
        {
            if (!g_bTimePeriodSet)
            {
                g_bTimePeriodSet = true;
                timeBeginPeriod(1);
            }
            Sleep(0);
            pAlloc = g_pGlobalMemAllocInstance;
        }
        return pAlloc;
    }

    IMemAlloc* pAlloc = InitGlobalMemAllocStorage(g_GlobalMemAllocStorage);
    g_pGlobalMemAllocInstance = pAlloc;
    return pAlloc;
}

struct NoPayload
{
    static FORCEINLINE void Release(u8*) {}
};

template<class Index, size_t Stride,
    UtlTree::RBNode<Index, Stride>* (*Links)(UtlTree::CUtlRBTree<Index, Stride>*, Index),
    void (*Clear)(UtlTree::CUtlRBTree<Index, Stride>*), class Payload = NoPayload>
static FORCEINLINE void FreeValues(UtlTree::CUtlRBTree<Index, Stride>* tree)
{
    using Node = UtlTree::RBNode<Index, Stride>;
    constexpr Index invalid = Index(-1);
    Index i = tree->m_Root;
    while (Links(tree, i)->m_Left != invalid)
        i = Links(tree, i)->m_Left;

    // Free values in order, keeping the links intact until the final clear.
    while (i != invalid)
    {
        IMemAlloc* alloc = g_pMemAlloc;
        if (!alloc)
        {
            alloc = Bootstrap();
            g_pMemAlloc = alloc;
        }
        alloc->Free(*reinterpret_cast<void**>(tree->m_pElements[i].m_pad));
        Payload::Release(tree->m_pElements[i].m_pad);
        Index right = Links(tree, i)->m_Right;
        Node* current = Links(tree, i);
        if (right != invalid)
        {
            i = current->m_Right;
            while (Links(tree, i)->m_Left != invalid)
                i = Links(tree, i)->m_Left;
        }
        else
        {
            Index parent = current->m_Parent;
            while (Links(tree, Links(tree, i)->m_Parent)->m_Right == i)
            {
                i = parent;
                if (parent == invalid)
                    break;
                parent = Links(tree, i)->m_Parent;
            }
            i = parent;
        }
    }
    Clear(tree);
}
}
