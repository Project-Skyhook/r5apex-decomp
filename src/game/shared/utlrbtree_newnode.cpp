// CUtlRBTree node allocation and pool growth helpers.
#include "tier0/platform.h"

namespace TreeStorage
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
struct Node { u64 value; u16 left, right, parent, tag; };

struct Tree
{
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
            if (!size) size = 2;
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
using namespace TreeStorage;

extern "C" int g_GrowFailures_1696ED740;
extern "C" int g_IndexFailures_1696ECF30;

// @decomp va=0x140a1e290 symbol=TreeNewNode_140A1E290 status=cleaned name=TreeNewNode_140A1E290 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u16 TreeNewNode_140A1E290(Tree* __restrict tree)
{
    u16 index;
    if (tree->freeHead == 0xffff)
    {
        Tree::Iterator it = tree->Next();
        if (!tree->Valid(it))
        {
            tree->Grow();
            tree->base = tree->nodes;
            it = tree->Next();
            if (!tree->Valid(it))
            {
                if (g_GrowFailures_1696ED740 < 10) ++g_GrowFailures_1696ED740;
                return 0xffff;
            }
        }
        index = it;
        if (index == 0xffff)
        {
            if (g_IndexFailures_1696ECF30 < 10) ++g_IndexFailures_1696ECF30;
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

extern "C" int g_GrowFailures_1696F11E0;
extern "C" int g_IndexFailures_1696F11E4;

// @decomp va=0x140a68700 symbol=TreeNewNode_140A68700 status=cleaned name=TreeNewNode_140A68700 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u16 TreeNewNode_140A68700(Tree* __restrict tree)
{
    u16 index;
    if (tree->freeHead == 0xffff)
    {
        Tree::Iterator it = tree->Next();
        if (!tree->Valid(it))
        {
            tree->Grow();
            tree->base = tree->nodes;
            it = tree->Next();
            if (!tree->Valid(it))
            {
                if (g_GrowFailures_1696F11E0 < 10) ++g_GrowFailures_1696F11E0;
                return 0xffff;
            }
        }
        index = it;
        if (index == 0xffff)
        {
            if (g_IndexFailures_1696F11E4 < 10) ++g_IndexFailures_1696F11E4;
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

extern "C" int g_GrowFailures_169924FD0;
extern "C" int g_IndexFailures_169924FD4;

// @decomp va=0x140fe4840 symbol=TreeNewNode_140FE4840 status=cleaned name=TreeNewNode_140FE4840 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u16 TreeNewNode_140FE4840(Tree* __restrict tree)
{
    u16 index;
    if (tree->freeHead == 0xffff)
    {
        Tree::Iterator it = tree->Next();
        if (!tree->Valid(it))
        {
            tree->Grow();
            tree->base = tree->nodes;
            it = tree->Next();
            if (!tree->Valid(it))
            {
                if (g_GrowFailures_169924FD0 < 10) ++g_GrowFailures_169924FD0;
                return 0xffff;
            }
        }
        index = it;
        if (index == 0xffff)
        {
            if (g_IndexFailures_169924FD4 < 10) ++g_IndexFailures_169924FD4;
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

extern "C" int g_GrowFailures_169924FE0;
extern "C" int g_IndexFailures_169924FDC;

// @decomp va=0x141029210 symbol=TreeNewNode_141029210 status=cleaned name=TreeNewNode_141029210 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u16 TreeNewNode_141029210(Tree* __restrict tree)
{
    u16 index;
    if (tree->freeHead == 0xffff)
    {
        Tree::Iterator it = tree->Next();
        if (!tree->Valid(it))
        {
            tree->Grow();
            tree->base = tree->nodes;
            it = tree->Next();
            if (!tree->Valid(it))
            {
                if (g_GrowFailures_169924FE0 < 10) ++g_GrowFailures_169924FE0;
                return 0xffff;
            }
        }
        index = it;
        if (index == 0xffff)
        {
            if (g_IndexFailures_169924FDC < 10) ++g_IndexFailures_169924FDC;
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
