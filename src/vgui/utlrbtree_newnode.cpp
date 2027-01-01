// CUtlRBTree stores byte-sized links after the 112-byte payload.

#include "tier0/platform.h"

namespace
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
    struct Node { byte value[N - 8]; u8 left, right, parent, tag; byte reserved[4]; };
    static_assert(sizeof(Node) == N, "Tree node stride");
    Node* nodes;
    s64 count, grow;
    u16 reserved;
    u8 freeHead, root, used, last;
    u16 reserved1E;
    Node* base;
    struct Iterator
    {
        u8 value;
        FORCEINLINE Iterator(u8 i) : value(i) {}
        FORCEINLINE operator u8() const { return value; }
    };
    FORCEINLINE bool Valid(u8 i) const { return i < u8(count); }
    FORCEINLINE Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(-1); }
    FORCEINLINE Iterator After(u8 i) const { return Valid(i + 1) ? Iterator(i + 1) : Iterator(-1); }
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
        if (u8(size) < wanted)
        {
            if (!u8(size) && wanted <= 255)
                --size;
            else
            {
                if (u8(wanted) != wanted) return;
                while (u8(size) < wanted)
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

extern "C" int g_GrowFailures_1696CC82C;
extern "C" int g_IndexFailures_1696CC828;

// @decomp va=0x1404b6db0 symbol=TreeNewNode_1404B6DB0 status=cleaned name=TreeNewNode_1404B6DB0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u8 TreeNewNode_1404B6DB0(Tree<0x78>* __restrict tree)
{
    u8 index;
    if (tree->freeHead == 0xff)
    {
        Tree<0x78>::Iterator it = tree->Next();
        if (!tree->Valid(it))
        {
            tree->Grow();
            tree->base = tree->nodes;
            it = tree->Next();
            if (!tree->Valid(it))
            {
                if (g_GrowFailures_1696CC82C < 10) ++g_GrowFailures_1696CC82C;
                return 0xff;
            }
        }
        index = it;
        if (index == 0xff)
        {
            if (g_IndexFailures_1696CC828 < 10) ++g_IndexFailures_1696CC828;
            return 0xff;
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
