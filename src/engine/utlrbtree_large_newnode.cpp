// Source Engine: CUtlRBTree::NewNode allocators for large node sizes (0x88 and 0xA8 bytes).

#include "tier0/platform.h"

namespace TreeNodeStorage
{
struct Allocator
{
    virtual void Unknown0() = 0;
    virtual void* Alloc(u64) = 0;
    virtual void Unknown2() = 0;
    virtual void* Realloc(void*, u64) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
static FORCEINLINE Allocator* MemAlloc()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}
template<size_t N>
struct Tree
{
    struct Node { byte value[N - 8]; u16 left, right, parent, tag; };
    Node* nodes;
    s64 count, grow;
    u32 reserved;
    u16 freeHead, root, used, last;
    Node* base;
    struct Iterator
    {
        u16 value;
        FORCEINLINE Iterator(u16 i) : value(i) {}
        FORCEINLINE operator u16() const { return value; }
    };
    FORCEINLINE bool Valid(u16 i) const { return i < u16(count); }
    FORCEINLINE Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
    FORCEINLINE Iterator After(u16 i) const { return Valid(i + 1) ? Iterator(i + 1) : Iterator(-1); }
    FORCEINLINE Iterator Next() const
    {
        return Valid(last) ? After(last) : First();
    }
    FORCEINLINE void Grow()
    {
        if (grow < 0) return;
        s64 size = count, wanted = count + 1;
        if (grow)
            size = (1 + (wanted - 1) / grow) * grow;
        else
        {
            if (!size) size = (31 + sizeof(Node)) / sizeof(Node);
            while (size < wanted) size *= 2;
        }
        if (u16(size) < wanted)
        {
            if (!u16(size) && wanted <= 65535)
                --size;
            else
            {
                if (u16(wanted) != wanted) return;
                while (u16(size) < wanted)
                    size = (size + wanted) / 2;
            }
        }
        count = size;
        if (nodes)
            nodes = static_cast<Node*>(MemAlloc()->Realloc(nodes, count * sizeof(Node)));
        else
        {
            auto bytes = count * sizeof(Node);
            nodes = static_cast<Node*>(MemAlloc()->Alloc(bytes));
        }
    }
};
}
using namespace TreeNodeStorage;

extern "C" int g_GrowFailures_1696A9CB8;
extern "C" int g_IndexFailures_1696A9C94;

// @decomp va=0x14026c8e0 symbol=TreeNewNode_14026C8E0 status=cleaned name=TreeNewNode_14026C8E0 subsys=engine_core
extern "C" DECOMP_NOINLINE u16 TreeNewNode_14026C8E0(Tree<0x88>* __restrict tree)
{
    u16 index;
    if (tree->freeHead == 0xffff)
    {
        Tree<0x88>::Iterator it = tree->Next();
        if (!tree->Valid(it))
        {
            tree->Grow();
            tree->base = tree->nodes;
            it = tree->Next();
            if (!tree->Valid(it))
            {
                if (g_GrowFailures_1696A9CB8 < 10) ++g_GrowFailures_1696A9CB8;
                return 0xffff;
            }
        }
        index = it;
        if (index == 0xffff)
        {
            if (g_IndexFailures_1696A9C94 < 10) ++g_IndexFailures_1696A9C94;
            return 0xffff;
        }
        tree->last = it;
        ++tree->used;
    }
    else
    {
        index = tree->freeHead;
        tree->freeHead = tree->nodes[tree->freeHead].right;
    }
    tree->nodes[index].left = tree->nodes[index].right = index;
    return index;
}

extern "C" int g_GrowFailures_1696A9DB8;
extern "C" int g_IndexFailures_1696A9DC0;

// @decomp va=0x1402ac800 symbol=TreeNewNode_1402AC800 status=cleaned name=TreeNewNode_1402AC800 subsys=engine_core
extern "C" DECOMP_NOINLINE u16 TreeNewNode_1402AC800(Tree<0xa8>* __restrict tree)
{
    u16 index;
    if (tree->freeHead == 0xffff)
    {
        Tree<0xa8>::Iterator it = tree->Next();
        if (!tree->Valid(it))
        {
            tree->Grow();
            tree->base = tree->nodes;
            it = tree->Next();
            if (!tree->Valid(it))
            {
                if (g_GrowFailures_1696A9DB8 < 10) ++g_GrowFailures_1696A9DB8;
                return 0xffff;
            }
        }
        index = it;
        if (index == 0xffff)
        {
            if (g_IndexFailures_1696A9DC0 < 10) ++g_IndexFailures_1696A9DC0;
            return 0xffff;
        }
        tree->last = it;
        ++tree->used;
    }
    else
    {
        index = tree->freeHead;
        tree->freeHead = tree->nodes[tree->freeHead].right;
    }
    tree->nodes[index].left = tree->nodes[index].right = index;
    return index;
}
