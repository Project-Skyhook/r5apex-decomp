// Server refresh entity collision.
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
struct Collision
{
    void* methods;
    void* owner;
    byte pad[0x21];
    bool deferred;
    byte gap[4];
    u16 handle, group;
};
struct Changes { byte pad[64]; volatile short flags[1]; };
struct Globals { byte pad[0x10]; float tick; byte gap[0x64]; Changes* changes; };
struct Entity
{
    struct Methods
    {
        void* reserved[0x3d8 / 8];
        void (*Apply)(Entity*, int);
    } *methods;
    byte gap[0xb8 - 8];
    float lastUpdate;
    byte pad2[0x328 - 0xbc];
    Collision collision;
    byte pad3[0x3a4 - 0x328 - sizeof(Collision)];
    int index;
    byte pad4[0x590 - 0x3a8];
    int state;
};
struct Flags { byte pad[0x804c]; int values[1]; };
extern "C" Flags* g_flags_141724338;
extern "C" void AddFlag_140B59CD0(Entity*, int);
extern "C" Globals* g_Server_14D4EC368;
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
    if (collision->handle == 0)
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

// @decomp va=0x140cfa810 symbol=RefreshEntityCollision_140CFA810 status=cleaned name=RefreshEntityCollision subsys=server_and_world
extern "C" DECOMP_NOINLINE void RefreshEntityCollision_140CFA810(Entity* self)
{
    self->lastUpdate = g_Server_14D4EC368->tick;
    int state = self->state;
    if (state)
        self->methods->Apply(self, state);
    if (!(g_flags_141724338->values[self->index] & 0x100))
        AddFlag_140B59CD0(self, 0x100);
    Refresh(&self->collision);
}
