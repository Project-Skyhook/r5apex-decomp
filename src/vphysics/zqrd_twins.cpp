// Source Engine: Searches an integer-keyed red-black tree and returns the node index.
#include "tier0/platform.h"

namespace
{
struct Links
{
    u16 left, right, parent, color;
};

struct Entry
{
    Links links;
    int key, value;
};

struct Tree
{
    bool (*less)(const int&, const int&);
    Entry* nodes;
    s64 capacity, grow;
    u16 root;
};

extern "C" Links* TreeLinks_14059dff0(Tree*, u16);
}

// @decomp va=0x14059dc60 symbol=FindIntegerKey_14059DC60 status=cleaned name=FindIntegerKey subsys=physics
extern "C" DECOMP_NOINLINE u16 FindIntegerKey_14059DC60(Tree* tree, const int& key)
{
    int search = key;
    u16 index = tree->root;
    while (index != 0xffff)
    {
        if (tree->less(search, tree->nodes[index].key))
            index = TreeLinks_14059dff0(tree, index)->left;
        else if (tree->less(tree->nodes[index].key, search))
            index = TreeLinks_14059dff0(tree, index)->right;
        else
            break;
    }
    return index;
}

extern "C" void* g_LockMethods_1413AA328[];
extern "C" void (*DeleteCriticalSection_1412969A0)(void*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);

// @decomp va=0x14059ff40 symbol=DeleteLock_14059FF40 status=matched name=sub_14059ff40 subsys=physics
extern "C" DECOMP_NOINLINE void* DeleteLock_14059FF40(u64* self, u32 flags)
{
    self[0] = reinterpret_cast<u64>(g_LockMethods_1413AA328);
    DeleteCriticalSection_1412969A0(self + 2);
    if (flags & 1)
        SizedDelete_14117FCF0(self, 0x38);
    return self;
}
