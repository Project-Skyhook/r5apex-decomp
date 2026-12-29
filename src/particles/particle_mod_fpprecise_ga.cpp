// @decomp-flags /fp:precise
// @decomp-remove-flags /GT
// @decomp-flags /GA
// Updates an entity collision type, updating partition membership and changed flags.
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
    struct Methods
    {
        void* slots[93];
        bool (*Check)(Entity*);
    }* methods;
    byte pad[0x50];
    s16 index;
    byte gap[0x22c-0x5a];
    unsigned state, flags;
    byte reserved[0x310 - 0x234];
    unsigned parent, child;
    byte reserved318[0x499 - 0x318];
    bool disabled;
    byte reserved49A[0x15b4 - 0x49a];
    float begin, end;
};
extern "C" void SetEntitySimFlag_140D00470(Entity*, bool);
struct Collision
{
    void (**methods)(Collision*, void*);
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

namespace
{
struct Globals { byte reserved[0x28]; float time; };
extern "C" Globals* g_Globals_14D4EC368;
struct Slot { Entity* entity; unsigned serial; byte reserved[36]; };
extern "C" Slot g_Slots_14241F1A8[];
static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle != ~0u)
    {
        Slot& slot = g_Slots_14241F1A8[u16(handle)];
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
struct EntityList
{
    Entity** data;
    s64 capacity, grow;
    int count;

    FORCEINLINE void Purge()
    {
        if (grow < 0) return;
        if (data)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_Allocator_14D40B538->methods->free(g_Allocator_14D40B538, data);
            data = nullptr;
        }
        capacity = 0;
    }
    FORCEINLINE ~EntityList()
    {
        count = 0;
        // Both the list and its backing storage release owned memory.
        Purge();
        Purge();
    }
};
extern "C" void CollectHierarchy(Entity*, EntityList*);
extern "C" void SetCollisionFlags_140B72A90(Collision*, unsigned);
}

static FORCEINLINE bool Solid(Collision* self)
{
    return self->type && !(self->flags & 0x44);
}

// @decomp va=0x140b72690 symbol=SetCollisionType_140B72690 status=cleaned name=SetCollisionType subsys=particles
extern "C" DECOMP_NOINLINE void SetCollisionType_140B72690(Collision* self, int type)
{
    if (self->type == type)
        return;
    bool wasSolid = Solid(self);
    Entity* owner = self->owner;
    Entity* source;
    s16 index = owner->index;
    if (index == -1)
        goto checkFlags;
    _WriteBarrier();
    if (!index)
    {
    checkFlags:
        source = owner;
        if (!TestBit(owner->flags, 9))
            goto update;
    }
    self->changed = 1;
    InsertCollision_140B75390(self);
    owner = self->owner;
    source = reinterpret_cast<Entity*>(
        _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<size_t>(owner))));
update:
    if (type == 1 && !Resolve(source->parent))
    {
        EntityList list;
        list.grow = 0;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&list.data), _mm_setzero_si128());
        list.count = 0;
        if (owner)
            CollectHierarchy(Resolve(owner->child), &list);
        for (s64 i = list.count - 1; i >= 0; --i)
        {
            Collision* child = reinterpret_cast<Collision*>(reinterpret_cast<byte*>(list.data[i]) + 0x328);
            SetCollisionFlags_140B72A90(child, child->flags | 0x100);
        }
    }
    if (self->type != byte(type))
    {
        self->methods[34](self, &self->type);
        self->type = byte(type);
    }
    Refresh(self);
    Entity* entity = self->owner;
    if (entity && entity->methods->Check(entity) && !entity->disabled &&
        g_Globals_14D4EC368->time >= entity->begin && entity->end >= g_Globals_14D4EC368->time)
        return;
    if (wasSolid != Solid(self) &&
        (!self->type || (self->flags & 0x44)) && !TestBit(self->flags, 3) && TestBit(self->owner->state, 1))
        SetEntitySimFlag_140D00470(self->owner, true);
}
