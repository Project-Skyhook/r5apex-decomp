// Particles: updates collision flags and allocates a tracking slot if needed.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include <intrin.h>
#include <new>
#include <cstring>
#include "tier0/platform.h"

namespace
{
struct Node
{
    void* links[6];
    int state;
    u16 count, next;
    void* owner;
    Node(void* entity)
    {
        memset(this, 0, 0x34);
        count = 1;
        next = 0xffff;
        owner = entity;
    }
};
struct Tree
{
    byte prefix[0x20];
    Node* nodes;
    byte reserved[0x10];
    int capacity;
    byte pad[0x14];
    void* resizeLock;
};

extern "C" unsigned AllocateSlot_1404363F0(Tree*);
extern "C" void Resize_1402EE270(Tree*, int, bool);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void**);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void**);

struct DirtyList
{
    byte pad[0x18640];
    void* lock;
    byte held[128];
};
static FORCEINLINE bool TestBit(unsigned flags, unsigned bit)
{
    return (_mm_cvtsi128_si32(_mm_cvtsi32_si128(flags >> bit)) & 1) != 0;
}

struct Entity
{
    byte pad[0x58];
    s16 index;
    byte gap[0x22c-0x5a];
    unsigned state, flags;
};
extern "C" void SetEntitySimFlag_140D00470(Entity*, bool);
struct Collision
{
    void (**methods)(Collision*, unsigned*);
    Entity* owner;
    byte pad[0x18];
    unsigned flags;
    byte type;
    byte pad2[3];
    byte changed;
    byte deferred;
    byte gap[4];
    u16 handle, group;
};
extern "C" Tree g_Tree_14C01BB10;
extern "C" DirtyList g_Dirty_14234C4A0;
extern "C" __declspec(thread) unsigned g_ThreadIndex;
extern "C" u16 CurrentGroup_140B74E00(Collision*);
extern "C" void SetPartitionGroup_1402EF030(void*, u16, u16);
extern "C" void UpdateCollisionGroup_140B74FF0(Collision*, u16);
extern "C" void InsertCollision_140B75390(Collision*);

static FORCEINLINE u16 AllocateNode(Tree* tree)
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

static FORCEINLINE void Refresh(Collision* collision)
{
    u16 group = CurrentGroup_140B74E00(collision);
    if (collision->group == group)
        return;
    if (!collision->handle)
    {
        bool locked;
        if (g_Dirty_14234C4A0.held[g_ThreadIndex])
            locked = false;
        else
        {
            g_Dirty_14234C4A0.held[g_ThreadIndex] = 1;
            AcquireSRWLockExclusive(&g_Dirty_14234C4A0.lock);
            locked = true;
        }
        void* owner = collision->owner;
        u16 handle = AllocateNode(&g_Tree_14C01BB10);
        new (&g_Tree_14C01BB10.nodes[handle]) Node(owner);
        collision->handle = handle;
        if (locked)
        {
            g_Dirty_14234C4A0.held[g_ThreadIndex] = 0;
            ReleaseSRWLockExclusive(&g_Dirty_14234C4A0.lock);
        }
        SetPartitionGroup_1402EF030(&g_Tree_14C01BB10, collision->handle, group);
        collision->group = group;
        InsertCollision_140B75390(collision);
    }
    else
    {
        SetPartitionGroup_1402EF030(&g_Tree_14C01BB10, collision->handle, group);
        collision->group = group;
        if (!collision->deferred)
            UpdateCollisionGroup_140B74FF0(collision, group);
    }
}
}



// @decomp va=0x140b72a90 symbol=SetCollisionFlags_140B72A90 status=cleaned name=SetCollisionFlags subsys=particles
extern "C" DECOMP_NOINLINE void SetCollisionFlags_140B72A90(Collision* self, unsigned flags)
{
    unsigned old = self->flags;
    if (flags == old)
        return;
    self->methods[34](self, &self->flags);
    self->flags = flags;
    if ((old ^ flags) & 0x80)
    {
        Entity* owner = self->owner;
        s16 index = owner->index;
        if (index == -1)
            goto checkFlags;
        _WriteBarrier();
        if (!index)
        {
        checkFlags:
            if (!TestBit(owner->flags, 9))
                goto checkGroup;
        }
        self->changed = 1;
        InsertCollision_140B75390(self);
    }
checkGroup:
    if ((old ^ self->flags) & 0x4c)
    {
        Refresh(self);
        if ((!self->type || (self->flags & 0x44)) && !TestBit(self->flags, 3)
            && TestBit(self->owner->state, 1))
            SetEntitySimFlag_140D00470(self->owner, true);
    }
}
