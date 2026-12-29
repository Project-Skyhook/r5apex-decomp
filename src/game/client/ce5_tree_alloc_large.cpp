#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: TreeNewNode.
// ---------------------------------------------------------------------------

namespace ClientTreeStorage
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
using namespace ClientTreeStorage;

extern "C" int g_GrowFailures_1696E31E8;
extern "C" int g_IndexFailures_1696E26C0;

// @decomp va=0x1407b3bd0 symbol=TreeNewNode_1407B3BD0 status=cleaned name=TreeNewNode subsys=client_entities
extern "C" DECOMP_NOINLINE u16 TreeNewNode_1407B3BD0(Tree<0x10>* __restrict tree)
{
    u16 index;
    if (tree->freeHead == 0xffff)
    {
        Tree<0x10>::Iterator it = tree->Next();
        if (!tree->Valid(it))
        {
            tree->Grow();
            tree->base = tree->nodes;
            it = tree->Next();
            if (!tree->Valid(it))
            {
                if (g_GrowFailures_1696E31E8 < 10) ++g_GrowFailures_1696E31E8;
                return 0xffff;
            }
        }
        index = it;
        if (index == 0xffff)
        {
            if (g_IndexFailures_1696E26C0 < 10) ++g_IndexFailures_1696E26C0;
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

extern "C" int g_GrowFailures_1696E50B8;
extern "C" int g_IndexFailures_1696E50B0;

// @decomp va=0x14084af30 symbol=TreeNewNode_14084AF30 status=cleaned name=TreeNewNode subsys=client_entities
extern "C" DECOMP_NOINLINE u16 TreeNewNode_14084AF30(Tree<0x10>* __restrict tree)
{
    u16 index;
    if (tree->freeHead == 0xffff)
    {
        Tree<0x10>::Iterator it = tree->Next();
        if (!tree->Valid(it))
        {
            tree->Grow();
            tree->base = tree->nodes;
            it = tree->Next();
            if (!tree->Valid(it))
            {
                if (g_GrowFailures_1696E50B8 < 10) ++g_GrowFailures_1696E50B8;
                return 0xffff;
            }
        }
        index = it;
        if (index == 0xffff)
        {
            if (g_IndexFailures_1696E50B0 < 10) ++g_IndexFailures_1696E50B0;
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

