// Source Engine networksystem: AllocateSpatialNode implementation.
#include "tier0/platform.h"

namespace
{
struct Tree
{
    byte reserved[0x38];
    int capacity;
    byte pad[0x14];
    void* resizeLock;
};

extern "C" unsigned AllocateSlot_1404363F0(Tree*);
extern "C" void Resize_1402EE270(Tree*, int, bool);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void**);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void**);
}

// @decomp va=0x1402ee960 symbol=AllocateSpatialNode_1402EE960 status=cleaned name=AllocateSpatialNode subsys=network
extern "C" DECOMP_NOINLINE u16 AllocateSpatialNode_1402EE960(Tree* tree)
{
    unsigned index = AllocateSlot_1404363F0(tree);
    if (index == ~0u)
    {
        const int capacity = tree->capacity + 200;
        AcquireSRWLockExclusive(&tree->resizeLock);
        Resize_1402EE270(tree, capacity, true);
        ReleaseSRWLockExclusive(&tree->resizeLock);
        index = AllocateSlot_1404363F0(tree);
    }
    return static_cast<u16>(index) & 0x7fff;
}
