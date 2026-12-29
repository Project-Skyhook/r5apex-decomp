// Server CBaseEntity helper: set usable by group.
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
struct Globals { byte pad[0x78]; Changes* changes; };
struct Entity
{
    byte pad[0x58];
    short index;
    byte gap[0x230 - 0x5a];
    unsigned flags;
    byte pad2[0x328 - 0x234];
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
static FORCEINLINE int CompareInline(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

extern "C" void Error_1408DDB70(const char*, ...);

static FORCEINLINE void SetMask(Entity* self, unsigned mask)
{
    if (self->mask != mask)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->changes->flags[self->index], 0x200);
        self->mask = mask;
    }
}
}

// @decomp va=0x140d07dc0 symbol=SetUsableByGroup_140D07DC0 status=cleaned name=CBaseEntity::SetUsableByGroup subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetUsableByGroup_140D07DC0(Entity* self, const char* groups)
{
    unsigned previous = self->mask;
    bool hasClass = false;
    bool hasTeam = false;
    SetMask(self, 0);
    char buffer[128];
    strncpy(buffer, groups, sizeof(buffer));
    buffer[127] = 0;
    for (char* token = strtok(buffer, " "); token; token = strtok(nullptr, " "))
    {
        if (*token == ' ')
            ++token;
        if (!CompareInline(token, "everyone"))
        {
            SetMask(self, self->mask | 27);
            hasClass = true;
            hasTeam = true;
        }
        else if (!Compare_140466D30(token, "friendlies"))
        {
            SetMask(self, self->mask | 8);
            hasTeam = true;
        }
        else if (!Compare_140466D30(token, "enemies"))
        {
            SetMask(self, self->mask | 16);
            hasTeam = true;
        }
        else if (!Compare_140466D30(token, "owner"))
        {
            SetMask(self, self->mask | 4);
            hasTeam = true;
        }
        else if (!Compare_140466D30(token, "pilot"))
        {
            SetMask(self, self->mask | 1);
            hasClass = true;
        }
        else if (!Compare_140466D30(token, "titan"))
        {
            SetMask(self, self->mask | 2);
            hasClass = true;
        }
        else if (!Compare_140466D30(token, "direct"))
        {
            SetMask(self, self->mask | 128);
        }
        else if (!Compare_140466D30(token, "pilot_direct"))
        {
            SetMask(self, self->mask | 32);
        }
        else if (!Compare_140466D30(token, "titan_direct"))
        {
            SetMask(self, self->mask | 64);
        }
        else
            Error_1408DDB70("Class or team %s not recognized", groups);
    }
    if (!hasClass && !hasTeam)
        Error_1408DDB70("SetUsableByGroup needs either a class or team");
    if (!hasClass)
        SetMask(self, self->mask | 3);
    if (!hasTeam)
        SetMask(self, self->mask | 24);
    if (!previous)
        Refresh(&self->collision);
}
