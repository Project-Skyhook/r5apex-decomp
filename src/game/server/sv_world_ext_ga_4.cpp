// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <new>
#include <cstddef>
#include <cstring>
#include <stdlib.h>
#include <string.h>

// --- Merged from sw2_heal_resource_large.cpp ---
namespace src_u0 {
// Server script register healing functions.

namespace HealingScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags = 1;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type = 0x21;
    Arguments args;
    void (*callback)();
};

extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_140D12670();
extern "C" void Callback_140D125F0();
extern "C" void Callback_140D124D0();
extern "C" void* g_ServerVM_14D4EA680;
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[index] = value;
}
}

// @decomp va=0x140d0baf0 symbol=Script_RegisterHealingFunctions status=cleaned name=Script_RegisterHealingFunctions subsys=server_and_world
extern "C" DECOMP_NOINLINE void Script_RegisterHealingFunctions()
{
    using namespace HealingScript;
    void* vm = g_ServerVM_14D4EA680;
    {
        static Entry entry;
        entry.type = 5;
        entry.help = "Adds a heal resource to an entity. Returns a unique handle to the heal resource if it was successfully added. Returns ENTITY_HEAL_RESOURCE_INVALID if code could not allocate a new heal resource.";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "entity ent, float duration, float healRatePerSecond, float delay, string refName, entity healSource";
        entry.name = "EntityHealResource_Add";
        entry.native = "Script_EntityHealResource_Add";
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 6);
        Append(entry.args, 13);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 1);
        Append(entry.args, 34);
        Append(entry.args, 13);
        entry.callback = Callback_140D12670;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Removes a heal resource from an entity.";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "entity ent, int handle";
        entry.name = "EntityHealResource_Remove";
        entry.native = "Script_EntityHealResource_Remove";
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 5);
        entry.callback = Callback_140D125F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Gets the remaining heal value from a heal resource for an entity.";
        entry.args.count = 0;
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = "int";
        entry.params = "entity ent, int handle";
        entry.name = "EntityHealResource_GetRemainingHeals";
        entry.native = "Script_EntityHealResource_GetRemainingHeals";
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 5);
        entry.callback = Callback_140D124D0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
} // namespace src_u0

// --- Merged from sw2_move_type_large.cpp ---
namespace src_u1 {
// Server CBaseEntity helper: set movement.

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
} // namespace src_u1

// --- Merged from sw2_player_job_large.cpp ---
namespace src_u2 {
// Server schedule player job.


namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x24];
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

struct Player
{
    struct Methods
    {
        void* pad[0x2e8 / 8];
        bool (*IsPlayer)(Player*);
    }* methods;
    byte pad[0xcfc - 8];
    bool active;
    byte gap[0x6300 - 0xcfd];
    int state;
};
struct Slots { byte pad[0x3c040]; Player* items[1]; };
struct Globals { byte pad[0x34]; int maxClients; byte gap[0x78 - 0x38]; Slots* slots; };
struct Server
{
    struct Methods
    {
        void* pad[0x3d0 / 8];
        bool (*Busy)(Server*);
    }* methods;
};
extern "C" Server* server_14D4EC388;
extern "C" Globals* globals_14D4EC368;
extern "C" ConVar* enabled_1423A42F8;
extern "C" ConVar* async_1423A3A18;
extern "C" bool pending_14D4EBF18;
extern "C" u32 handle_14D4EBF10;
struct Job
{
    void* context;
    void (*callback)(void*);
    byte queue, flags;
    u16 reserved;
    u32 count, start, end;
    u64 state;
    void* next;
    byte pad[16];
};
extern "C" Job g_Jobs_167EE3E00[];
extern "C" byte g_Queue_14D40B3FC;
extern "C" unsigned AllocateJob_14045CDF0();
extern "C" void QueueJob_14045A9D0(byte, unsigned);
extern "C" void SignalQueue_14045A700(byte, int);
extern "C" void RunJob_140D08F60(void*);
}

// @decomp va=0x140d08f70 symbol=SchedulePlayerJob_140D08F70 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SchedulePlayerJob_140D08F70()
{
    if (!enabled_1423A42F8->value || !async_1423A3A18->value)
        return;
    static ConVarRef singleCore("sv_single_core_dedi");
    if (!singleCore.variable->value && !server_14D4EC388->methods->Busy(server_14D4EC388))
    {
        for (int i = 1; i <= globals_14D4EC368->maxClients; ++i)
        {
            if (i <= 0 || i > globals_14D4EC368->maxClients || short(i) == -1)
                continue;
            Player* __restrict player = globals_14D4EC368->slots->items[short(i)];
            if (player && player->state != 2 && player->methods->IsPlayer(player))
                player->active = false;
        }
        pending_14D4EBF18 = true;
        byte queue = g_Queue_14D40B3FC;
        unsigned index = AllocateJob_14045CDF0();
        Job& job = g_Jobs_167EE3E00[index];
        job.context = nullptr;
        job.callback = RunJob_140D08F60;
        job.queue = queue;
        job.flags = 0;
        job.reserved = 0;
        job.count = 1;
        job.start = 0;
        job.end = 0;
        job.next = nullptr;
        unsigned serial = unsigned(job.state >> 32);
        _ReadWriteBarrier();
        QueueJob_14045A9D0(queue, index);
        SignalQueue_14045A700(queue, 1);
        handle_14D4EBF10 = (serial & 0xfffff000) | index | 0x3000;
    }
}
} // namespace src_u2

// --- Merged from sw2_refresh_entity_large.cpp ---
namespace src_u3 {
// Server refresh entity collision.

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
} // namespace src_u3

// --- Merged from sw2_set_usable_large.cpp ---
namespace src_u4 {
// Server set usable value.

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
extern "C" void Error_1408DDB70(const char*, ...);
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
}

// @decomp va=0x140d07b60 symbol=SetUsableValue_140D07B60 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetUsableValue_140D07B60(Entity* self, unsigned bits)
{
    if (bits <= 0x200000)
    {
        if (self->mask == bits)
            return;
        if (self->index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->changes->flags[self->index], 0x200);
        self->mask = bits;
        Refresh(&self->collision);
    }
    else
        Error_1408DDB70("SetUsableValue argument %d invalid\n", bits);
}
} // namespace src_u4

// --- Merged from sw2_shake_datamap_large.cpp ---
namespace src_u5 {
// Server EnvShake datamap field registration.

namespace EntityFields_140D44050
{
struct Map;
using Input = void (*)();
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    Input input;
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 tag;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

struct PhysicsSaveOps
{
    void* vtable;
    int index;
};
extern "C" PhysicsSaveOps g_PhysicsOps_142392EB0[3];
extern "C" bool g_PhysicsOpsReady_16A31D900;

static FORCEINLINE void* SaveOps()
{
    if (!g_PhysicsOpsReady_16A31D900)
    {
        g_PhysicsOpsReady_16A31D900 = true;
        for (int i = 0; i < 3; ++i)
            g_PhysicsOps_142392EB0[i].index = i;
    }
    _ReadWriteBarrier();
    return &g_PhysicsOps_142392EB0[2];
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_141727F10;
extern "C" Map g_Map_141728310;
extern "C" void Input_140D450C0();
extern "C" void Input_140D450F0();
extern "C" void Input_140D45100();
extern "C" void Input_140D45130();
extern "C" void CleanupMap_141285290();

struct Registration
{
    Registration() { atexit(CleanupMap_141285290); }
};
}
using namespace EntityFields_140D44050;

// @decomp va=0x140d44050 symbol=GetEnvShakeDataMap status=cleaned name=GetEnvShakeDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetEnvShakeDataMap(void* entity)
{
    static Registration registration;
    g_Map_141727F10.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_Amplitude", 0xb10, 1, 6, "amplitude", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_Frequency", 0xb14, 1, 6, "frequency", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_Duration", 0xb18, 1, 6, "duration", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_Radius", 0xb1c, 1, 6, "radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_stopTime", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_nextShake", 0xb24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_currentAmp", 0xb28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_maxForce", 0xb2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pShakeController", 0xb38, 1, 2, nullptr, SaveOps(), nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_shakeCallback", 0xb40, 1, 2, nullptr, nullptr, nullptr, &g_Map_141728310, 24, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputStartShake", 0, 1, 8, "StartShake", nullptr, Input_140D450C0 },
        { 0, "InputStopShake", 0, 1, 8, "StopShake", nullptr, Input_140D450F0 },
        { 1, "InputAmplitude", 0, 1, 8, "Amplitude", nullptr, Input_140D45100 },
        { 1, "InputFrequency", 0, 1, 8, "Frequency", nullptr, Input_140D45130 },
    };
    g_Map_141727F10.count = 14;
    g_Map_141727F10.fields = fields + 1;
    return &g_Map_141727F10;
}
} // namespace src_u5

// --- Merged from sw2_track_pather_datamap_large.cpp ---
namespace src_u6 {
// Server AI_TrackPather datamap field registration.

namespace EntityFields_140CAC490
{
struct Map;
using Input = void (*)();
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    Input input;
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 tag;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

static FORCEINLINE void* SaveOps(void* ops)
{
    _ReadWriteBarrier();
    return ops;
}
extern "C" Map g_Map_14172AF80;
extern "C" Map g_Map_1417270B0;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140CB1D60();
extern "C" void Input_140D2A114();
extern "C" void Input_140CB04A0();
extern "C" void Input_140CB04B0();
extern "C" void Input_140CB0480();
extern "C" void Input_140CB0490();
extern "C" void Input_140CB2280();
extern "C" void Input_140CB2290();
extern "C" void Input_140CB04D0();
extern "C" void Input_140CB0510();
extern "C" void Input_140CB04C0();
extern "C" void CleanupMap_141280A80();

struct Registration
{
    Registration() { atexit(CleanupMap_141280A80); }
};
}
using namespace EntityFields_140CAC490;

// @decomp va=0x140cac490 symbol=GetAI_TrackPatherDataMap status=cleaned name=GetAI_TrackPatherDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetAI_TrackPatherDataMap(void* entity)
{
    static Registration registration;
    g_Map_1417270B0.parent = &g_Map_14172AF80;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vecDesiredPosition", 0x6650, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecGoalOrientation", 0x665c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_pCurrentPathTarget", 0x6668, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_pDestPathTarget", 0x666c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_pLastPathTarget", 0x6670, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_pTargetNearestPath", 0x6674, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_strCurrentPathName", 0x6678, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_strDestPathName", 0x6680, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_strLastPathName", 0x6688, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_strTargetNearestPathName", 0x6690, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vecLastGoalCheckPosition", 0x6698, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flEnemyPathUpdateTime", 0x66a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bForcedMove", 0x66a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bPatrolling", 0x66a9, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bPatrolBreakable", 0x66aa, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bLeading", 0x66ab, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flTargetDistanceThreshold", 0x66ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flAvoidDistance", 0x66b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flTargetTolerance", 0x66b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vecSegmentStartPoint", 0x66b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vecSegmentStartSplinePoint", 0x66c4, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bMovingForward", 0x66d0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bChooseFarthestPoint", 0x66d1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flFarthestPathDist", 0x66d4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flPathMaxSpeed", 0x66d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flTargetDistFromPath", 0x66dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flLeadDistance", 0x66e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecTargetPathDir", 0x66e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vecTargetPathPoint", 0x66f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nPauseState", 0x66fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnArrived", 0x6700, 1, 22, "OnArrived", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_pathDestSpeed", 0x6728, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_defaultDesiredSpeed", 0x672c, 1, 6, "desiredSpeed", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "InputSetTrack", 0, 1, 8, "SetTrack", nullptr, Input_140CB1D60 },
        { 2, "InputFlyToPathTrack", 0, 1, 8, "FlyToSpecificTrackViaPath", nullptr, Input_140D2A114 },
        { 0, "InputStartPatrol", 0, 1, 8, "StartPatrol", nullptr, Input_140CB04A0 },
        { 0, "InputStopPatrol", 0, 1, 8, "StopPatrol", nullptr, Input_140CB04B0 },
        { 0, "InputStartBreakableMovement", 0, 1, 8, "StartBreakableMovement", nullptr, Input_140CB0480 },
        { 0, "InputStopBreakableMovement", 0, 1, 8, "StopBreakableMovement", nullptr, Input_140CB0490 },
        { 0, "InputChooseFarthestPathPoint", 0, 1, 8, "ChooseFarthestPathPoint", nullptr, Input_140CB2280 },
        { 0, "InputChooseNearestPathPoint", 0, 1, 8, "ChooseNearestPathPoint", nullptr, Input_140CB2290 },
        { 5, "InputStartLeading", 0, 1, 8, "InputStartLeading", nullptr, Input_140CB04D0 },
        { 0, "InputStopLeading", 0, 1, 8, "InputStopLeading", nullptr, Input_140CB0510 },
        { 0, "InputStartPatrolBreakable", 0, 1, 8, "StartPatrolBreakable", nullptr, Input_140CB04C0 },
        { 2, "InputFlyToPathTrack", 0, 1, 8, "FlyToPathTrack", nullptr, Input_140D2A114 },
    };
    g_Map_1417270B0.count = 45;
    g_Map_1417270B0.fields = fields + 1;
    return &g_Map_1417270B0;
}
} // namespace src_u6

// --- Merged from sw2_usable_groups_large.cpp ---
namespace src_u7 {
// Server CBaseEntity helper: set usable by group.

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
} // namespace src_u7

// --- Merged from sw3_cfuncmovelinear_datamap_large.cpp ---
namespace src_u8 {
// Server CFuncMoveLinear datamap field registration.

namespace CFuncMoveLinearDataMap
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

struct Map;
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    void (*input)();
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 flatGroup;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

static FORCEINLINE void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141728090;
extern "C" Map g_Map_14172AEC0;
extern "C" byte g_Ops_14238CE08[];
extern "C" void Input_140D53230();
extern "C" void Input_140D535D0();
extern "C" void Input_140D536B0();
extern "C" void Input_140D53790();
extern "C" void Input_140D53930();

// @decomp va=0x140d52ca0 symbol=GetFuncMoveLinearDataMap status=cleaned name=GetFuncMoveLinearDataMap subsys=server_and_world
extern "C" Map* GetFuncMoveLinearDataMap(char* storage)
{
    static Names names = { "CFuncMoveLinear", 15, nullptr, 0, 0, 0 };
    g_Map_141728090.parent = &g_Map_14172AEC0;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecMoveDir", 0xb90, 1, 6, "movedir", nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 19, "m_soundStart", 0xba0, 1, 6, "StartSound", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 19, "m_soundStop", 0xba8, 1, 6, "StopSound", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 19, "m_currentSound", 0xbb0, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flBlockDamage", 0xbb8, 1, 6, "BlockDamage", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flStartPosition", 0xbbc, 1, 6, "StartPosition", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flMoveDistance", 0xbc0, 1, 6, "MoveDistance", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputOpen", 0x0, 1, 8, "Open", nullptr, Input_140D535D0, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputClose", 0x0, 1, 8, "Close", nullptr, Input_140D536B0, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "InputSetPosition", 0x0, 1, 8, "SetPosition", nullptr, Input_140D53790, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "InputSetSpeed", 0x0, 1, 8, "SetSpeed", nullptr, Input_140D53930, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnFullyOpen", 0xbc8, 1, 22, "OnFullyOpen", SaveOps(g_Ops_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnFullyClosed", 0xbf0, 1, 22, "OnFullyClosed", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "StopMoveSound"), 0x0, 1, 32, nullptr, nullptr, Input_140D53230 },
    };
    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_141728090.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_141728090.fields = &fields[1];
    }
    else
    {
        g_Map_141728090.count = 1;
        g_Map_141728090.fields = fields;
    }
    return &g_Map_141728090;
}
}
} // namespace src_u8

// --- Merged from sw3_cgib_datamap_large.cpp ---
namespace src_u9 {
// Server CGib datamap field registration.

namespace CGibDataMap
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

struct Map;
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    void (*input)();
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 flatGroup;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

extern "C" Map g_Map_141727E50;
extern "C" Map g_Map_141728800;
extern "C" void Input_140D631C0();
extern "C" void Input_140D633F0();
extern "C" void Input_140D634C0();

// @decomp va=0x140d62da0 symbol=GetGibDataMap status=cleaned name=GetGibDataMap subsys=server_and_world
extern "C" Map* GetGibDataMap(char* storage)
{
    static Names names = { "CGib", 4, nullptr, 0, 0, 0 };
    g_Map_141728800.parent = &g_Map_141727E50;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_cBloodDecals", 0x11f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_material", 0x11f4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lifeTime", 0x11f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bForceRemove", 0x11fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hSprite", 0x1200, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "BounceGibTouch"), 0x0, 1, 32, nullptr, nullptr, Input_140D634C0 },
        { 0, names.Get(storage, "WaitTillLand"), 0x0, 1, 32, nullptr, nullptr, Input_140D631C0 },
        { 0, names.Get(storage, "DieThink"), 0x0, 1, 32, nullptr, nullptr, Input_140D633F0 },
    };
    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_141728800.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_141728800.fields = &fields[1];
    }
    else
    {
        g_Map_141728800.count = 1;
        g_Map_141728800.fields = fields;
    }
    return &g_Map_141728800;
}
}
} // namespace src_u9

// --- Merged from sw3_citem_datamap_large.cpp ---
namespace src_u10 {
// Server CItem datamap field registration.

namespace CItemDataMap
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

struct Map;
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    void (*input)();
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 flatGroup;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

static FORCEINLINE void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141727E50;
extern "C" Map g_Map_141728CF0;
extern "C" byte g_Ops_14238CE08[];
extern "C" void Input_1404A81A4();
extern "C" void Input_140D666F0();
extern "C" void Input_140D66B00();

// @decomp va=0x140d65d30 symbol=GetItemDataMap status=cleaned name=GetItemDataMap subsys=server_and_world
extern "C" Map* GetItemDataMap(char* storage)
{
    static Names names = { "CItem", 5, nullptr, 0, 0, 0 };
    g_Map_141728CF0.parent = &g_Map_141727E50;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bActivateWhenAtRest", 0x11f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPlayerTouch", 0x11f8, 1, 22, "OnPlayerTouch", SaveOps(g_Ops_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnCacheInteraction", 0x1220, 1, 22, "OnCacheInteraction", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vOriginalSpawnOrigin", 0x1248, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vOriginalSpawnAngles", 0x1254, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "ItemTouch"), 0x0, 1, 32, nullptr, nullptr, Input_140D66B00 },
        { 0, names.Get(storage, "Materialize"), 0x0, 1, 32, nullptr, nullptr, Input_1404A81A4 },
        { 0, names.Get(storage, "ComeToRest"), 0x0, 1, 32, nullptr, nullptr, Input_140D666F0 },
    };
    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_141728CF0.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_141728CF0.fields = &fields[1];
    }
    else
    {
        g_Map_141728CF0.count = 1;
        g_Map_141728CF0.fields = fields;
    }
    return &g_Map_141728CF0;
}
}
} // namespace src_u10

// --- Merged from sw3_cphysbox_datamap_large.cpp ---
namespace src_u11 {
// Server CPhysBox datamap field registration.

namespace CPhysBoxDataMap
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

struct Map;
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    void (*input)();
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 flatGroup;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

static FORCEINLINE void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141728250;
extern "C" Map g_Map_14172A310;
extern "C" byte g_Ops_14238CE08[];
extern "C" void Input_1404AE3C4();
extern "C" void Input_140D8B9B0();
extern "C" void Input_140D8B9D0();
extern "C" void Input_140D8B9F0();
extern "C" void Input_140D8BA80();
extern "C" void Input_140D8BAB0();
extern "C" void Input_140D8BB50();
extern "C" void Input_140D8BB70();
extern "C" void Input_140D8BBC0();

// @decomp va=0x140d8a7e0 symbol=GetPhysBoxDataMap status=cleaned name=GetPhysBoxDataMap subsys=server_and_world
extern "C" Map* GetPhysBoxDataMap(char* storage)
{
    static Names names = { "CPhysBox", 8, nullptr, 0, 0, 0 };
    g_Map_14172A310.parent = &g_Map_141728250;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_damageType", 0xc10, 1, 6, "Damagetype", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_massScale", 0xc14, 1, 6, "massScale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszOverrideScript", 0xc18, 1, 6, "overridescript", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_damageToEnableMotion", 0xc20, 1, 6, "damagetoenablemotion", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flForceToEnableMotion", 0xc24, 1, 6, "forcetoenablemotion", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_angPreferredCarryAngles", 0xc28, 1, 6, "preferredcarryangles", nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bNotSolidToWorld", 0xc34, 1, 6, "notsolid", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iExploitableByPlayer", 0xc38, 1, 6, "ExploitableByPlayer", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_targetUseInputFlags", 0xc3c, 1, 6, "UseInputFlags", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnDamaged", 0xc40, 1, 22, "OnDamaged", SaveOps(g_Ops_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnAwakened", 0xc68, 1, 22, "OnAwakened", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnMotionEnabled", 0xc90, 1, 22, "OnMotionEnabled", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPhysGunPunt", 0xcb8, 1, 22, "OnPhysGunPunt", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPhysGunOnlyPickup", 0xce0, 1, 22, "OnPhysGunOnlyPickup", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputWake", 0x0, 1, 8, "Wake", nullptr, Input_140D8B9B0 },
        { 0, "InputSleep", 0x0, 1, 8, "Sleep", nullptr, Input_140D8B9D0 },
        { 0, "InputEnableMotion", 0x0, 1, 8, "EnableMotion", nullptr, Input_140D8BAB0 },
        { 0, "InputDisableMotion", 0x0, 1, 8, "DisableMotion", nullptr, Input_140D8BB50 },
        { 0, "InputDisableFloating", 0x0, 1, 8, "DisableFloating", nullptr, Input_140D8BB70 },
        { 0, "InputBecomeDebris", 0x0, 1, 8, "BecomeDebris", nullptr, Input_140D8BBC0 },
        { 0, "InputEnable", 0x0, 1, 8, "Enable", nullptr, Input_140D8B9F0 },
        { 0, "InputDisable", 0x0, 1, 8, "Disable", nullptr, Input_140D8BA80 },
        { 0, names.Get(storage, "BreakTouch"), 0x0, 1, 32, nullptr, nullptr, Input_1404AE3C4 },
    };
    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_14172A310.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_14172A310.fields = &fields[1];
    }
    else
    {
        g_Map_14172A310.count = 1;
        g_Map_14172A310.fields = fields;
    }
    return &g_Map_14172A310;
}
}
} // namespace src_u11
