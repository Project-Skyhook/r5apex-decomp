// @decomp-ltcg
#include "tier1/utlmemory.h"
#include "tier1/utl_tree_ops.h"

namespace
{
using Node = UtlTree::RBNode<u16, 76>;
struct Tree
{
    bool (*less)(const void*, const void*);
    CUtlMemory<Node> memory;
    u16 root, count, firstFree, last;
    Node* elements;
};
static_assert(sizeof(Node) == 76, "Tree node size");
extern "C" void Error_140464C60(const char*, ...);
extern "C" void ClearTree_1402A6630(Tree*);
extern "C" void* Copy_14119E100(void*, const void*, size_t);
}

// @decomp va=0x1402a6540 symbol=CopyEngineTree_1402A6540 status=cleaned name=CopyEngineTree subsys=engine_core
extern "C" DECOMP_NOINLINE void CopyEngineTree_1402A6540(Tree* tree, const Tree* source)
{
    ClearTree_1402A6630(tree);
    auto& memory = tree->memory;
    s64 count = source->memory.NumAllocated();
    if (memory.m_nAllocationCount < count)
    {
        if (memory.m_nGrowSize < 0)
            Error_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", count, memory.m_nAllocationCount);
        memory.m_nAllocationCount = count;
        if (memory.m_pMemory)
            memory.m_pMemory = static_cast<Node*>(MemAlloc_Get()->ReallocImpl(memory.m_pMemory, memory.m_nAllocationCount * sizeof(Node)));
        else
        {
            size_t size = memory.m_nAllocationCount * sizeof(Node);
            memory.m_pMemory = static_cast<Node*>(MemAlloc_Get()->AllocImpl(size));
        }
    }
    Copy_14119E100(memory.Base(), source->memory.Base(), source->memory.NumAllocated() * sizeof(Node));
    tree->less = source->less;
    tree->root = source->root;
    tree->count = source->count;
    tree->firstFree = source->firstFree;
    tree->last = source->last;
    tree->elements = memory.Base();
}
