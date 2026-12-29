// Server CBaseEntity helper: set movement.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include <intrin.h>
#include <new>
#include <cstddef>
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
struct Globals { byte pad[0x78]; Changes* changes; };
struct Entity
{
    struct Methods
    {
        void* slots[0x2e8 / 8];
        bool (*IsPlayer)(Entity*);
        void* gap[(0x6f8 - 0x2f0) / 8];
        void (*Changed)(Entity*, void*);
    } *methods;
    byte pad[0x50];
    short index;
    byte gap[0x22c - 0x5a];
    unsigned flags;
    unsigned state;
    unsigned eflags;
    byte pad2[0x308 - 0x238];
    byte moveType;
    byte moveCollide;
    byte padToCollision[0x328 - 0x30a];
    Collision collision;
    byte pad3[0x624 - 0x328 - sizeof(Collision)];
    unsigned mask;
};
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

struct Vector { float x, y, z; };
struct Listener
{
    struct Methods
    {
        void* pad[2];
        void (*Notify)(Listener*, Entity*);
    } *methods;
};

extern "C" void GetOrigin_140BF1A30(Entity*, Vector*);
extern "C" void SetAbsOrigin_140D01340(Entity*, const Vector*);
extern "C" bool g_active_14D4EBF4C;
extern "C" Listener* g_listener_14238DC98;
extern "C" void ClearFlag_140BCC1D0(Entity*, int);
extern "C" void CancelThink_140B5D130(Entity*);

static FORCEINLINE void Assign(Entity* self, byte& field, byte value)
{
    if (field != value)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->changes->flags[self->index], 0x200);
        field = value;
    }
}

static FORCEINLINE bool Pushable(byte type)
{
    return byte(type - 8) > 1 && type != 0;
}
}

// @decomp va=0x140cfa4a0 symbol=SetMovement_140CFA4A0 status=cleaned name=CBaseEntity::SetMoveType subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetMovement_140CFA4A0(Entity* self, int type, int collide)
{
    if (self->moveType == type)
    {
        Assign(self, self->moveCollide, byte(collide));
        return;
    }
    switch (self->moveType)
    {
    case 9:
    {
        unsigned next = self->eflags & ~0x200;
        if (self->eflags != next)
        {
            unsigned* field = &self->eflags;
            Entity* owner = reinterpret_cast<Entity*>(reinterpret_cast<byte*>(field) - offsetof(Entity, eflags));
            owner->methods->Changed(owner, field);
            self->eflags = next;
        }
        break;
    }
    case 12:
    {
        Entity* player = self->methods->IsPlayer(self) ? self : nullptr;
        Vector origin;
        GetOrigin_140BF1A30(player, &origin);
        SetAbsOrigin_140D01340(player, &origin);
        break;
    }
    }
    byte previous = self->moveType;
    Assign(self, self->moveType, byte(type));
    Assign(self, self->moveCollide, byte(collide));
    if (Pushable(previous) != Pushable(self->moveType))
        Refresh(&self->collision);
    bool active = (self->flags >> 2) & 1;
    if (g_active_14D4EBF4C)
    {
        if (!active)
        {
            self->flags |= 4;
            if (g_listener_14238DC98)
                g_listener_14238DC98->methods->Notify(g_listener_14238DC98, self);
        }
    }
    else if (active)
        ClearFlag_140BCC1D0(self, 2);
    CancelThink_140B5D130(self);
}
