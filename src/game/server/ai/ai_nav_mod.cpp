// Consolidated Source Engine decompilation unit.
#include "game/shared/utl_vector_restore.h"
#include <intrin.h>
#include "tier0/platform.h"
#include "decomp_types.h"
#include <utility>
#include <string.h>
#include <stddef.h>

// --- Merged from sc2_utl_vector_restore_ai.cpp ---
namespace src_m0 {
// Server AI CUtlVectorDataOps restore deserialization handler for AISquadEnemyInfo_t.

namespace AISquadEnemyRestore
{
using namespace VectorDataOps;

extern "C" void GrowVector_1401EE690(DynamicVector*, int);
extern "C" Map DataMap_141727C20;

static FORCEINLINE void RestoreWithSubZero(DynamicVector** info, Restore* restore)
{
    DynamicVector* v = *info;
    Field field;
    InitField<10, &DataMap_141727C20>(field);
    Map map = {&field, 1, "uv", 8, 8, false, nullptr, 0, nullptr};

    int count = restore->ReadInt();
    v->size = 0;
    if (count)
    {
        GrowAtHead<8, GrowVector_1401EE690>(v, count);
        if (count > 0)
        {
            for (unsigned i = 0; i < static_cast<unsigned>(count); ++i)
            {
                u8* elem = v->Base() + static_cast<intptr_t>(i) * 8;
                *reinterpret_cast<int*>(elem) = -1;
                struct Sub { int a; };
                Sub* sub = reinterpret_cast<Sub*>(elem + 4);
                if (sub)
                    *sub = Sub{};
            }
        }
    }

    field.bytes = 0;
    for (int i = 0; i < count; ++i)
        restore->ReadAll(v->Base() + static_cast<intptr_t>(i) * 8, &map);
}
}

// @decomp va=0x140d26490 symbol=RestoreVector_140D26490 status=cleaned name=CUtlVectorDataOps::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RestoreVector_140D26490(void*, VectorDataOps::DynamicVector** info, VectorDataOps::Restore* restore)
{
    AISquadEnemyRestore::RestoreWithSubZero(info, restore);
}
} // namespace src_m0

// --- Merged from zq2p_ai_node.cpp ---
namespace src_m1 {
// Navigation balanced tree node allocation helper.

namespace
{
using Index = unsigned char;
struct Node
{
    Index left, right, parent, tag;
    unsigned char payload[20];
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return it.index < (Index)capacity; }
    Iterator Next(const Iterator& it) const
    {
        unsigned next = Index(it.index + 1);
        return Valid(next) ? Iterator(next) : Iterator(0xff);
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(0xff); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 2;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= 0xff)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    list.capacity = capacity;
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = list.capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = list.capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x140f3f6e0 symbol=NewTreeNode_140F3F6E0 status=cleaned name=NewTreeNode subsys=ai_and_nav
extern "C" Index NewTreeNode_140F3F6E0(Tree* tree)
{
    Index index;
    if (tree->firstFree == 0xff)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }

    tree->elements = tree->memory;
    return index;
}
} // namespace src_m1

// --- Merged from zq2p_restore_contacts.cpp ---
namespace src_m2 {
namespace EnemyContacts
{
static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

static FORCEINLINE u32 Index(u32 value)
{
    u32 result;
    _addcarry_u32(0, value, 0, &result);
    return result;
}

struct Entity;
struct Contact;
struct Entry
{
    Entity* key;
    Contact* value;
};
struct Node
{
    byte left, right, parent, color;
    Entry item;
};
struct Tree
{
    bool (*less)(const Entry&, const Entry&);
    Node* nodes;
    byte capacity;
    byte pad[15];
    byte root, count, free, last;
};
extern "C" Node* TreeLinks_140F3F8A0(Tree*, byte);
extern "C" byte NewTreeNode_140F3F6E0(Tree*);
extern "C" void Tree_InsertRebalance_140F41890(Tree*, byte);
}
using namespace EnemyContacts;

namespace
{
using namespace EnemyContacts;
struct EntityEntry { Entity* entity; unsigned serial; byte pad[36]; };
struct Field { Tree* tree; };
struct Restore
{
    struct Methods
    {
        void* slots[2];
        void (*RestoreObject)(Restore*, Contact*, void*);
        void* tail[(0x70 - 0x18) / 8];
        int (*ReadCount)(Restore*);
    }* methods;
};
struct Allocator
{
    virtual void Unknown() = 0;
    virtual void* Allocate(size_t size) = 0;
};
extern "C" EntityEntry g_entities_14241F1A8[];
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" Contact* CAI_HintCriteria_Ctor_B12(void*);
extern "C" void DeleteSized_14117FCF0(Contact*, size_t);
extern "C" byte g_enemyContactMap_14172BD60;

FORCEINLINE Entity* Resolve(const EntityEntry& entry, unsigned serial, u64 empty)
{
    unsigned left;
    unsigned right;
    left = entry.serial;
    right = _mm_cvtsi128_si32(_mm_cvtsi32_si128(Index(serial)));
    return left != right ? (Entity*)empty : entry.entity;
}

FORCEINLINE void InsertContact(Tree* self, Entity* entity, Contact* contact)
{
    Entry key = {entity, contact};
    byte parent = 0xff;
    byte i = self->root;
    bool left = false;
    while (i != 0xff)
    {
        parent = i;
        const bool less = self->less(key, self->nodes[i].item);
        Node* links = TreeLinks_140F3F8A0(self, i);
        if (less)
        {
            i = links->left;
            left = true;
        }
        else
        {
            i = links->right;
            left = false;
        }
    }
    i = NewTreeNode_140F3F6E0(self);
    auto& node = self->nodes[i];
    node.parent = parent;
    node.left = node.right = 0xff;
    node.color = 0;
    if (parent != 0xff)
    {
        Node* nodes = self->nodes;
        if (left)
            nodes[parent].left = i;
        else
            nodes[parent].right = i;
    }
    else
        self->root = i;
    Tree_InsertRebalance_140F41890(self, i);
    ++self->count;
    auto& result = self->nodes[i].item;
    result.key = key.key;
    result.value = key.value;
}
}

// @decomp va=0x140f01e10 symbol=RestoreEnemyContacts_140F01E10 status=cleaned name=RestoreEnemyContacts::vfunc_1 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RestoreEnemyContacts_140F01E10(void*, Field* field, Restore* reader)
{
    Tree* tree = field->tree;
    int count = reader->methods->ReadCount(reader);
    if (!count) return;
    u64 empty = ByteOffset(0);
    do
    {
        --count;
        Allocator* allocator = g_allocator_14D40B538;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            g_allocator_14D40B538 = allocator;
        }
        void* memory = allocator->Allocate(0x6c);
        Contact* contact = memory ? CAI_HintCriteria_Ctor_B12(memory) : (Contact*)empty;
        reader->methods->RestoreObject(reader, contact, &g_enemyContactMap_14172BD60);

        const unsigned handle = *reinterpret_cast<const unsigned*>(contact);
        if (handle != ~0u)
        {
            const EntityEntry& entry = g_entities_14241F1A8[static_cast<u16>(handle)];
            const unsigned serial = handle >> 16;
            if (entry.serial == serial && entry.entity)
            {
                union { Entity* resolved; u64 pointer; };
                resolved = Resolve(entry, serial, empty);
                InsertContact(tree, resolved, contact);
                continue;
            }
        }
        DeleteSized_14117FCF0(contact, 0x6c);
    } while (count);
}
} // namespace src_m2

// --- Merged from zqan_condnames.cpp ---
namespace src_m3 {
namespace
{
struct Writer;
struct WriterMethods
{
    void* reserved[22];
    void (*Write)(Writer*, const char*);
};
struct Writer
{
    WriterMethods* methods;
    void Write(const char* value) { methods->Write(this, value); }
};
extern "C" const char* g_ConditionNames_165DB0F08[];
}

// @decomp va=0x140eb6c60 symbol=WriteConditionNames_140EB6C60 status=cleaned name=WriteConditionNames subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void WriteConditionNames_140EB6C60(void*, Writer* writer, const u32* bits)
{
    for (int i = 0; i < 78; ++i)
    {
        if (bits[i >> 5] & (1u << (i & 31)))
            writer->Write(i == -1 ? "<<null>>" : g_ConditionNames_165DB0F08[i]);
    }
    writer->Write("");
}
} // namespace src_m3

// --- Merged from zqan_give_weapon.cpp ---
namespace src_m4 {
// Server AI: gives a weapon to an NPC by name.

struct Weapon;

extern "C" Weapon* Give_140CD9740(u8*, void*, u8, const char*, bool, bool, bool, unsigned);
extern "C" void OnGiveWeapon_140E93830(u8*, Weapon*);

// @decomp va=0x140e937e0 symbol=AI_GiveWeaponByName_E937E0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_GiveWeaponByName_E937E0(u8* self, const char* name)
{
    Weapon* weapon = Give_140CD9740(self, self + 0x1688, 0xFE, !name ? "" : name, false, false, true, 0);
    OnGiveWeapon_140E93830(self, weapon);
}
} // namespace src_m4

// --- Merged from zqan_goal_point.cpp ---
namespace src_m5 {
namespace
{
struct Vector { float x, y, z; };
struct Node;
extern "C" Node g_defaultNode_1427C0300;
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;

    FORCEINLINE Node* At(int index)
    {
        if (index >= 0 && index < count)
            return nodes[index];
        if (!count) return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct Entity { byte pad[0x15f4]; int hull; };
struct Navigator
{
    void* methods;
    Entity* owner;
    byte pad[8];
    int mode;
    byte gap[0x38 - 0x1c];
    Network* network;
};
struct Query { void* methods; Entity* owner; };
struct Context { byte pad[0x30]; void* target; };
struct NPC
{
    struct Methods
    {
        void* reserved[0xe48/8];
        float (*GetLimit)(NPC*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad234[0x450 - 0x234];
    Vector origin;
    byte pad45c[0x5c28 - 0x45c];
    Navigator* navigator;
    void* reserved;
    Context* context;
    byte gap[0x5e08 - 0x5c40];
    Query* query;
};
struct Goal { byte pad[8]; float range; };
extern "C" Vector* GoalPosition_140E06830(Goal*);
extern "C" bool SearchFallback_140CA88B0(Query*, Vector*, float, Vector*);
extern "C" int SearchPoint_140CA9370(Query*, Vector*, Vector*, float, float, Vector*);
extern "C" int SearchNode_140CA8950(Query*, Vector*, Vector*, Vector*, float, float);
extern "C" void CalcAbsPosition_140D00790(NPC*);
extern "C" void GetNodePosition_140F29860(Node*, Vector*, int);
}

// @decomp va=0x140ec88f0 symbol=FindGoalPoint_140EC88F0 status=cleaned name=FindGoalPoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool FindGoalPoint_140EC88F0(NPC* self, Goal* goal, Vector* result, int* node)
{
    float range = goal->range < 120.f ? goal->range : 120.f;
    if (self->context->target && ((1u << self->navigator->mode) & 0xe1))
    {
        if (u8(self->flags >> 11) & 1)
            CalcAbsPosition_140D00790(self);
        Query* query = self->query;
        bool found = SearchPoint_140CA9370(query, &self->origin, GoalPosition_140E06830(goal), range, self->methods->GetLimit(self), result) != 0;
        *node = -1;
        return found;
    }
    if (u8(self->flags >> 11) & 1)
        CalcAbsPosition_140D00790(self);
    Query* query = self->query;
    int index = SearchNode_140CA8950(query, &self->origin, GoalPosition_140E06830(goal), GoalPosition_140E06830(goal), range, self->methods->GetLimit(self));
    *node = index;
    if (index != -1)
    {
        Navigator* nav = self->navigator;
        int hull = nav->owner->hull;
        Vector position;
        GetNodePosition_140F29860(nav->network->At(index), &position, hull);
        result->x = position.x;
        result->y = position.y;
        result->z = position.z;
        return true;
    }
    float radius = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(range), _mm_set_ss(60.f)));
    query = self->query;
    return SearchFallback_140CA88B0(query, GoalPosition_140E06830(goal), radius, result);
}
} // namespace src_m5

// --- Merged from zqan_grapple.cpp ---
namespace src_m6 {
namespace
{
struct NPC;
struct Entry { NPC* entity; unsigned serial; byte pad[36]; };
extern "C" Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    NPC* get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& e = g_Entries_14241F1A8[u16(value)];
        return e.serial == (value >> 16) ? e.entity : nullptr;
    }
    NPC* resolve() const
    {
        if (unsigned(_mm_cvtsi128_si32(_mm_cvtsi32_si128(value))) == ~0u)
            return nullptr;
        Entry& e = g_Entries_14241F1A8[u16(value)];
        NPC* entity = e.serial == (value >> 16) ? e.entity : nullptr;
        _ReadWriteBarrier();
        return entity;
    }
    bool hasEntity() const
    {
        if (value == ~0u)
            return false;
        Entry& e = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return e.serial == (value >> 16) && e.entity;
    }
};
struct NPC
{
    struct Methods
    {
        void* prefix[0x380 / 8];
        bool (*IsGrapple)(NPC*);
    }* methods;
    byte beforeFlags[0x230 - 8];
    unsigned entityFlags;
    byte beforeChild[0x314 - 0x234];
    Handle child, sibling;
    byte beforeOwner[0x3a0 - 0x31c];
    Handle owner;
    byte beforeGround[0x3c4 - 0x3a4];
    Handle ground;
    byte beforeState[0x499 - 0x3c8];
    byte lifeState;
    byte reserved[0x5978 - 0x49a];
    void* previous;
    void* current;
    void* pending;
    u64 taskTime;
    u64 taskState;
    byte pad[16];
    int task;
    u16 status;
    byte active, completed, failed, interrupted, paused;
    byte beforeIdeal[0x5a84 - 0x59bb];
    int idealState;
    byte beforeConditions[0x5bfc - 0x5a88];
    int flags;
    byte beforeBlocked[0x63fe - 0x5c00];
    bool autoMovementBlocked;
    byte beforeGrappled[0x65fd - 0x63ff];
    bool grappled, grappleEndFloating;
    byte unused;
    int grappleRestoreMoveType;
};
extern "C" void SetMoveType_140CFA4A0(NPC*, int, int);
extern "C" bool CheckGrapple_140F9EC30(NPC*, NPC*, bool);
extern "C" bool Interruptible_140ED66E0(NPC*);

static FORCEINLINE void ClearSchedule(NPC* npc)
{
    npc->taskState = 0;
    npc->active = 0;
    npc->completed = 0;
    npc->failed = 0;
    npc->interrupted = 1;
    _ReadWriteBarrier();
    npc->previous = npc->current;
    npc->taskTime = 0;
    npc->current = nullptr;
    npc->task = 0;
    npc->status = 0;
    npc->paused = 0;
    npc->autoMovementBlocked = false;
}
}


// @decomp va=0x140ec15e0 symbol=UpdateGrapple_140EC15E0 status=cleaned name=UpdateGrapple subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateGrapple_140EC15E0(NPC* npc)
{
    if (!npc->grappled)
        return;
    for (NPC* child = npc->child.resolve(); child; child = child->sibling.resolve())
    {
        if (child->methods->IsGrapple(child) && CheckGrapple_140F9EC30(npc, child->owner.get(), false))
            return;
    }
    npc->grappled = false;
    npc->grappleEndFloating = npc->grappleRestoreMoveType == 3 && !npc->ground.hasEntity();
    if (npc->idealState == 4)
    {
        npc->idealState = 3;
        if (!(npc->flags & 0xc00) && Interruptible_140ED66E0(npc))
            ClearSchedule(npc);
    }
    if (!npc->lifeState && !(npc->entityFlags & 1))
        SetMoveType_140CFA4A0(npc, npc->grappleRestoreMoveType, 0);
    else
        SetMoveType_140CFA4A0(npc, 0, 0);
}
} // namespace src_m6

// --- Merged from zqan_hull_flags.cpp ---
namespace src_m7 {
namespace
{
template<class T>
static FORCEINLINE T* ReadPointer(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

struct Node
{
    byte pad[0x2c];
    unsigned flags;
    int hullFlags[5];
};
extern "C" Node g_defaultNode_1427C0300;
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;

    FORCEINLINE Node* At(int index) const
    {
        if (index >= 0 && index < count)
            return nodes[index];
        if (count == 0)
            return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct Builder
{
    byte pad[0x28];
    Network* network;
};
struct Collision
{
    byte pad[0x28];
    unsigned flags;
};
struct Vector { float x, y, z; };
struct TestHull;
struct Navigator
{
    void* methods;
    TestHull* actor;
    byte pad[0x38 - 0x10];
    Network* network;
};
struct TestHull
{
    struct Methods
    {
        void* reserved;
        void (*Destroy)(TestHull*, int);
        void* pad[0x430/8 - 2];
        void (*OnRemove)(TestHull*);
    }* methods;
    byte pad[0x40 - 8];
    byte handle[0x230 - 0x40];
    unsigned flags;
    byte pad234[0x328 - 0x234];
    Collision collision;
    byte pad354[0x15f4 - 0x354];
    int hull;
    byte tail[0x5c28 - 0x15f8];
    Navigator* navigator;
    byte last[0x6650 - 0x5c30];
    bool active;
};
extern "C" TestHull* GetTestHull_140EFEDE0();
extern "C" Network* g_Network_14D4ECF30;
extern "C" int g_Hull_14D4ECF3C;
extern "C" TestHull* g_TestHull_14D4ECF88;
extern "C" int g_Deferred_14D4ECC74;
extern "C" Vector g_Zero_167215060;
extern "C" void AI_UpdateHull_140E97B00(TestHull*, bool);
extern "C" void SetCollisionFlags_140B72A90(Collision*, unsigned);
extern "C" void SetBounds_140B73330(Collision*, const Vector*, const Vector*);
extern "C" void QueueRemove_140E37010(void*);

static FORCEINLINE bool Allowed(Navigator* navigator, int index)
{
    Network* network = navigator->network;
    if (!network)
        return false;
    Node* node = network->At(index);
    int hull = navigator->actor->hull;
    return hull >= 5 || node->hullFlags[hull] != 2;
}
}

// @decomp va=0x140f21710 symbol=UpdateHullNodeFlags_140F21710 status=cleaned name=UpdateHullNodeFlags subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateHullNodeFlags_140F21710(Builder* self)
{
    TestHull* test = GetTestHull_140EFEDE0();
    test->navigator->network = g_Network_14D4ECF30;
    test->hull = g_Hull_14D4ECF3C;
    AI_UpdateHull_140E97B00(test, false);
    for (int i = 0; i < ReadPointer(self->network)->count; ++i)
    {
        bool allowed = Allowed(test->navigator, i);
        Network* network = self->network;
        if (allowed)
            network->At(i)->flags &= ~0x40000000u;
        else
            network->At(i)->flags |= 0x40000000u;
    }
    TestHull* active = g_TestHull_14D4ECF88;
    if (active)
    {
        active->active = false;
        Collision* collision = &active->collision;
        SetCollisionFlags_140B72A90(collision, collision->flags | 4);
        SetBounds_140B73330(&g_TestHull_14D4ECF88->collision, &g_Zero_167215060, &g_Zero_167215060);
        TestHull* hull = g_TestHull_14D4ECF88;
        if (hull && !(ReadPointer(hull)->flags & 1))
        {
            if (g_Deferred_14D4ECC74)
                QueueRemove_140E37010(hull->handle);
            else
            {
                hull->flags |= 1;
                hull->methods->OnRemove(hull);
                hull->methods->Destroy(hull, 1);
            }
        }
        g_TestHull_14D4ECF88 = nullptr;
    }
}
} // namespace src_m7

// --- Merged from zqan_navigation_links.cpp ---
namespace src_m8 {
namespace
{
struct Link
{
    int index;
    int value;
    Link* next;
    Link* previous;
};
struct LinkList
{
    float distance;
    int start;
    int end;
    void* cache;
    Link* first;
};
struct Path { byte pad[0x18]; LinkList links; };
struct Waypoint
{
    byte pad[0x10];
    int node;
    byte pad14[0x28 - 0x14];
    Waypoint* next;
};
struct Node
{
    byte pad[0x80];
    int index;
};
extern "C" Node g_defaultNode_1427C0300;
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;
    FORCEINLINE Node* At(int index) const
    {
        if (index >= 0 && index < count)
            return nodes[index];
        if (!count)
            return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct NPC { byte pad[0x594]; int team; };
struct Navigator
{
    void* methods;
    NPC* actor;
    byte pad[0x38 - 0x10];
    Network* network;
    Path* path;
};
struct Vector { float x, y, z; };
struct Region
{
    byte pad[8];
    Vector position;
    byte pad14[0x58 - 0x14];
    int teamValues[1];
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        Link* (*Allocate)(Allocator*, size_t);
    }* methods;
};
extern "C" Region** g_Regions_165DAD7F0;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void FreeLink_14117FCF0(Link*, size_t);
extern "C" void ResetNavigationLinks_140F2A220(LinkList*, Link*, float, int, int);
}

// @decomp va=0x140f179c0 symbol=BuildNavigationLinks_140F179C0 status=cleaned name=BuildNavigationLinks subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void BuildNavigationLinks_140F179C0(Navigator* self, Waypoint* waypoint, unsigned flags)
{
    LinkList* list = &self->path->links;
    if (!list)
        return;
    Network* network = self->network;
    int team = 0;
    if (flags & 0x10000)
        team = self->actor->team;
    Vector* previous = nullptr;
    Link* head = nullptr;
    Link* tail = nullptr;
    float distance = 0;
    int index = -1;
    for (; waypoint; waypoint = waypoint->next)
    {
        if (waypoint->node == -1)
            continue;
        Node* node = network->At(waypoint->node);
        if (node->index == index)
            continue;
        index = node->index;
        Allocator* mem = g_Allocator_14D40B538;
        if (!mem)
            g_Allocator_14D40B538 = mem = GetAllocator_140462930();
        Link* link = mem->methods->Allocate(mem, sizeof(Link));
        link->index = node->index;
        Region* region = g_Regions_165DAD7F0[node->index];
        link->value = region->teamValues[team];
        link->next = nullptr;
        if (tail)
        {
            tail->next = link;
            link->previous = tail;
            float x = region->position.x - previous->x;
            float y = region->position.y - previous->y;
            float z = region->position.z - previous->z;
            distance += _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
        }
        else
        {
            head = link;
            link->previous = nullptr;
        }
        tail = link;
        previous = &region->position;
    }
    while (list->first)
    {
        Link* link = list->first;
        list->first = link->next;
        FreeLink_14117FCF0(link, sizeof(Link));
    }
    list->cache = nullptr;
    if (head && tail)
        ResetNavigationLinks_140F2A220(list, head, distance, head->index, tail->index);
}
} // namespace src_m8

// --- Merged from zqan_notify.cpp ---
namespace src_m9 {
namespace
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Node
{
    byte pad[0x84];
    float releaseTime;
};
extern "C" Node g_defaultNode_1427C0300;
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;

    FORCEINLINE Node* At(int index)
    {
        if (index >= 0 && index < count)
            return nodes[index];
        if (!count)
            return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct Navigator { byte pad[0x38]; Network* network; };
struct NPC;
struct Behavior
{
    struct Methods
    {
        void* slots[0x98/8];
        void (*OnDeath)(Behavior*, NPC*);
    }* methods;
};
struct NPC
{
    byte pad[0x230];
    unsigned flags;
    byte pad234[0x4f0 - 0x234];
    Output onDeath;
    byte padAfter[0x5a08 - 0x4f0 - sizeof(Output)];
    Behavior* current;
    Behavior** behaviors;
    byte pad5A18[0x10];
    int count;
    byte pad5a2c[0x5c28 - 0x5a2c];
    Navigator* navigator;
    byte pad5c30[0x5dd0 - 0x5c30];
    void* squad;
    byte pad5dd8[0x5df4 - 0x5dd8];
    int node;
    byte pad5df8[5];
    bool handled;
};
struct Globals { byte pad[0x10]; float time; };
extern "C" Globals* globals_14D4EC368;
extern "C" void Fire_140D0D140(Output*, Variant, NPC*, NPC*, float);
extern "C" void Stop_140EDD280(NPC*);
extern "C" void AI_ReleaseSlot_140EC8D90(NPC*, float);
extern "C" void LeaveSquad_140CA3DE0(void*, NPC*, bool);
}

// @decomp va=0x140eddec0 symbol=NotifyDeath_140EDDEC0 status=cleaned name=NotifyDeath subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void NotifyDeath_140EDDEC0(NPC* self, NPC* attacker)
{
    if (self->current)
        self->current = nullptr;
    for (int i = 0; i < self->count; ++i)
    {
        Behavior* behavior = self->behaviors[i];
        behavior->methods->OnDeath(behavior, attacker);
    }
    if (self->handled)
        return;
    self->handled = true;
    int index = self->node;
    if (index != -1)
    {
        self->navigator->network->At(index)->releaseTime = globals_14D4EC368->time;
        self->node = -1;
    }
    if (!(u8(self->flags >> 3) & 1))
    {
        Variant value;
        Fire_140D0D140(&self->onDeath, value, attacker, self, 0.0f);
    }
    Stop_140EDD280(self);
    if (self->squad)
    {
        AI_ReleaseSlot_140EC8D90(self, 0.0f);
        LeaveSquad_140CA3DE0(self->squad, self, true);
        self->squad = nullptr;
    }
}
} // namespace src_m9

// --- Merged from zqan_relative_transform.cpp ---
namespace src_m10 {
// Server AI: computes an NPC transform relative to its ground entity.

namespace
{
struct Vector
{
    float x, y, z;
    __forceinline void Assign(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};
struct NPC
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x45c - 0x234];
    Vector angles;
    byte pad3[0x5a50 - 0x468];
    unsigned movingGround;
    Vector localPosition, localAngles;
};
struct Platform
{
    byte pad[0x1470];
    float transform[3][4];
};
struct Entry
{
    Platform* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];
extern "C" void CalculateAbsPosition_140D00790(NPC*);
extern "C" void UpdateTransform_140C1BFC0(Platform*);
extern "C" Vector* WorldToLocal_140C1C150(Vector*, Platform*, const Vector*);
extern "C" void TransformAngles_14042B350(Vector*, const Vector*, const float (*)[4]);

__forceinline Platform* Ground(unsigned handle)
{
    if (handle != ~0u)
    {
        Entry& entry = g_Entities_14241F1A8[u16(handle)];
        return entry.serial == (handle >> 16) ? entry.entity : nullptr;
    }
    return nullptr;
}
}

// @decomp va=0x140e8ffc0 symbol=GroundRelativeTransform_140E8FFC0 status=cleaned name=GroundRelativeTransform subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void GroundRelativeTransform_140E8FFC0(NPC* npc, const Vector& pos, const Vector& angles,
    Vector& localPos, Vector& localAngles)
{
    Platform* ground = Ground(npc->movingGround);
    if (ground)
    {
        struct { Vector rot; float pad; Vector temp; } local;
        localPos.Assign(*WorldToLocal_140C1C150(&local.temp, ground, &pos));
        local.rot.Assign(angles);
        UpdateTransform_140C1BFC0(ground);
        TransformAngles_14042B350(&local.temp, &local.rot, ground->transform);
        localAngles.Assign(local.temp);
    }
    else
    {
        localPos.Assign(pos);
        localAngles.Assign(angles);
    }
}
} // namespace src_m10

// --- Merged from zqan_route.cpp ---
namespace src_m11 {
namespace
{
struct Vector { float x, y, z; };
struct Node { byte pad[0x80]; int region; };
extern "C" Node g_defaultNode_1427C0300;
struct Network
{
    byte pad[0x1068];
    int count;
    Node** nodes;
    FORCEINLINE Node* At(int index)
    {
        if (index >= 0 && index < count)
            return nodes[index];
        if (count == 0)
            return &g_defaultNode_1427C0300;
        return nodes[0];
    }
};
struct Links { float distance; int start; int end; };
struct Navigator { byte pad[0x48]; Links links; };
struct Entity;
struct Pathfinder
{
    void* methods;
    Entity* owner;
    byte pad[0x18];
    Network* network;
    byte pad30[0x128 - 0x30];
    byte context[0x20];
    byte settings[0x20];
};
struct Entity
{
    byte pad[0x230];
    unsigned flags;
    byte pad234[0x450 - 0x234];
    Vector origin;
    byte pad45c[0x5c28 - 0x45c];
    Navigator* navigator;
    void* reserved;
    Pathfinder* pathfinder;
};
extern "C" Network* g_Network_14D4ECF30;
extern "C" void CalcAbsPosition_140D00790(Entity*);
extern "C" const Vector* GetPosition_140B38600(Entity*);
extern "C" int FindNode_140F1B700(Network*, Entity*, const Vector*, bool, void*);
extern "C" bool BuildRoute_140F2AD80(int, int, void*, void*, Links*, void*, int);
static FORCEINLINE const Vector* Position(Entity* entity)
{
    if (u8(entity->flags >> 11) & 1)
        CalcAbsPosition_140D00790(entity);
    return &entity->origin;
}
static FORCEINLINE float Distance(const Vector* a, const Vector* b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
}
}

// @decomp va=0x140f2a2a0 symbol=EstimateRouteLength_140F2A2A0 status=cleaned name=EstimateRouteLength subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float EstimateRouteLength_140F2A2A0(Entity* self, const Vector* goal)
{
    Pathfinder* finder = self->pathfinder;
    int source = FindNode_140F1B700(finder->network, finder->owner, Position(finder->owner), true, nullptr);
    if (source == -1)
        return Distance(goal, Position(self));
    int target = FindNode_140F1B700(finder->network, finder->owner, goal, true, nullptr);
    if (target == -1)
    {
        const Vector* pos = Position(self);
        float y = goal->y;
        float x = goal->x;
        float z = goal->z;
        z -= pos->z;
        x -= pos->x;
        y -= pos->y;
        return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
    }
    int start = g_Network_14D4ECF30->At(source)->region;
    int end = g_Network_14D4ECF30->At(target)->region;
    Links* links = &self->navigator->links;
    if (links->start == start && links->end == end)
        return links->distance;
    if (start != -1 && end != -1 &&
        BuildRoute_140F2AD80(start, end, finder->context, finder->settings, links, nullptr, 0))
        return links->distance;
    return Distance(goal, GetPosition_140B38600(self));
}
} // namespace src_m11

// --- Merged from zqan_schedule.cpp ---
namespace src_m12 {
// Server AI: selects a target-dependent schedule for an NPC.

namespace
{
struct Entry
{
    void* entity;
    unsigned serial;
    u8 pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];

struct Actor
{
    struct Methods
    {
        void* pad[331];
        u8* (*GetTargetInfo)(Actor*);
    };
    Methods* methods;
    u8 prefix[0x5A08 - 8];
    void* primaryBehavior;
    u8 gap[0x5A34 - 0x5A10];
    u32 conditions;
};
}

// @decomp va=0x140ed9770 symbol=AI_SelectTargetSchedule_ED9770 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int AI_SelectTargetSchedule_ED9770(Actor* self)
{
    if (self->primaryBehavior)
        return 0;
    if (u8(self->conditions >> 20) & 1)
        return 0;
    if (u8(self->conditions >> 22) & 1)
        return 0;
    auto* info = self->methods->GetTargetInfo(self);
    const u32 handle = *reinterpret_cast<u32*>(info + 0x44);
    if (handle == ~0u)
        return 0;
    const Entry& entry = g_Entities_14241F1A8[u16(handle)];
    if (entry.serial != (handle >> 16) || !entry.entity)
        return 0;
    return 36;
}
} // namespace src_m12

// --- Merged from zqan_setnavgoal.cpp ---
namespace src_m13 {
namespace
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };

struct Task { int id; float argument; };
struct Schedule { byte prefix[0x14]; int count; Task tasks[1]; };
struct Physics
{
    struct Methods
    {
        void* prefix[9];
        void (*Enable)(Physics*, bool);
        void* beforeWake[13];
        void (*Wake)(Physics*);
    }* methods;
};
struct Actor
{
    struct Methods
    {
        void* prefix[0xd88 / 8];
        float (*GoalYaw)(Actor*, void*);
    }* methods;
    byte beforePhysics[0x3b8 - 8];
    Physics* physics;
    byte beforeSchedule[0x5980 - 0x3c0];
    Schedule* schedule;
    byte beforeTask[8];
    int current;
    byte beforeArrival[0x5e02 - 0x5994];
    byte disableArrivalOnce;
    byte beforeOutput[0x6260 - 0x5e03];
    Output onFailedToPath;
    byte beforeInitialized[0x63e8 - 0x6288];
    Physics* initialized;
    byte beforeTether[0x6580 - 0x63f0];
    bool tethered;
};
struct Motor { void* methods; Actor* owner; byte gap[0x9c-16]; float yaw; };
struct Navigator
{
    struct Methods
    {
        void* prefix[5];
        void (*SetArrival)(Navigator*, bool, float);
    }* methods;
    Actor* owner;
    byte beforeMoving[12];
    bool moving;
    byte gap[3];
    Motor* motor;
    byte beforePath[0x40-0x28];
    void* path;
    byte beforePhysics[0xf0-0x48];
    bool restorePhysics;
};
struct Goal { byte prefix[0x20]; float arrival; unsigned flags; };
extern "C" void AI_ResetNavigation_140F11410(Navigator*);
extern "C" void Clear_140F19760(Navigator*);
extern "C" bool BuildPath_140F0DEF0(Navigator*, Goal*, unsigned);
extern "C" void Fire_140D0D140(Output*, Variant, Actor*, Actor*, float);
extern "C" void* GoalPosition_140C968F0(void*, int);
extern "C" void SetPhysics_140B5D5E0(Actor*, Physics*);

static FORCEINLINE bool IsMovementTask(Actor* actor)
{
    Schedule* schedule = actor->schedule;
    if (!schedule || actor->current < 0 || actor->current >= schedule->count)
        return false;
    Task* task = &schedule->tasks[actor->current];
    if (!task)
        return false;
    switch (task->id)
    {
        case 98: case 106: case 107: case 109: case 142:
            return true;
        default:
            return false;
    }
}
}

// @decomp va=0x140f0e280 symbol=SetNavigationGoal_140F0E280 status=cleaned name=SetNavigationGoal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool SetNavigationGoal_140F0E280(Navigator* nav, Goal* goal, unsigned flags)
{
    Actor* actor = nav->owner;
    AI_ResetNavigation_140F11410(nav);
    nav->moving = true;
    if (nav->owner->disableArrivalOnce == 2)
        nav->owner->disableArrivalOnce = 0;
    if (flags & 1)
        Clear_140F19760(nav);
    if (IsMovementTask(nav->owner))
        flags |= 8;
    bool success = actor->tethered ? false : BuildPath_140F0DEF0(nav, goal, flags);
    if (!success)
    {
        Variant value;
        Fire_140D0D140(&actor->onFailedToPath, value, actor, actor, 0.0f);
        if (flags & 4)
            Clear_140F19760(nav);
    }
    else
    {
        if (goal->flags & 1)
        {
            Motor* motor = nav->motor;
            void* target = GoalPosition_140C968F0(nav->path, 0);
            motor->yaw = motor->owner->methods->GoalYaw(motor->owner, target);
        }
        nav->methods->SetArrival(nav, true, goal->arrival);
        if (nav->restorePhysics && !actor->physics && actor->initialized)
        {
            SetPhysics_140B5D5E0(actor, actor->initialized);
            actor->initialized->methods->Wake(actor->initialized);
            actor->initialized->methods->Enable(actor->initialized, true);
        }
    }
    if (actor->disableArrivalOnce == 1)
        actor->disableArrivalOnce = 2;
    return success;
}
} // namespace src_m13

// --- Merged from zqan_sort_scores.cpp ---
namespace src_m14 {
// Server AI navigation: sorts candidate navigation scores.

namespace
{
struct Score
{
    void* item;
    float value;
    unsigned reserved;
};
struct Vector
{
    Score* data;
    byte pad[0x10];
    int size;
};

FORCEINLINE int CompareScores(const Score* lhs, const Score* rhs)
{
    return lhs->value - rhs->value >= 0.0f ? -1 : 1;
}
extern "C" int CompareNavigationScores_140EFE870(const void*, const void*);
extern "C" void SortRecords_1411BBEE0(void*, size_t, size_t, int (*)(const void*, const void*));
}

// @decomp va=0x140f36610 symbol=SortNavigationScores_140F36610 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SortNavigationScores_140F36610(Vector* vector)
{
    int size = vector->size;
    if (size <= 1)
        return;

    if (vector->data)
    {
        SortRecords_1411BBEE0(vector->data, size, sizeof(Score), CompareNavigationScores_140EFE870);
        return;
    }

    for (int end = size - 1; end >= 0; --end)
    {
        for (int i = 1; i <= end; ++i)
        {
            Score* data = vector->data;
            if (CompareScores(data + i, data + i - 1) < 0)
            {
                std::swap(data[i - 1], data[i]);
            }
        }
    }
}
} // namespace src_m14

// --- Merged from zqnt_actorreset.cpp ---
namespace src_m15 {
namespace
{
struct Studio
{
    void* reserved;
    void* header;
};
struct NPC
{
    byte pad[0xde];
    short modelIndex;
    byte pad2[0xfd8 - 0xe0];
    Studio* studio;
    byte pad3[0x1794 - 0xfe0];
    int attachment[2];
    byte pad4[0x5a34 - 0x179c];
    unsigned flags;
    byte pad5[0x66a8 - 0x5a38];
    float goals[9];
    byte pad6[0x66e8 - 0x66cc];
    volatile int lookCount;
    byte pad7[0x6708 - 0x66ec];
    volatile int randomCount;
    byte pad8[0x6770 - 0x670c];
    volatile int headYaw, headPitch, headRoll;
};
struct ModelInfo
{
    struct Methods
    {
        void* reserved;
        void* (*GetModel)(ModelInfo*, int);
    }* methods;
};
extern "C" ModelInfo* g_Models_14D4EC360;
extern "C" void LockStudio_140B4F170(NPC*);
extern "C" void SetPose_140CC6BD0(NPC*, Studio*, int, float);
extern "C" void Reset_140CC7490(NPC*, void*, void*, void*, bool, bool, bool, bool);
static FORCEINLINE void ResetPose(NPC* npc, int index)
{
    int model = npc->modelIndex;
    if (!npc->studio && g_Models_14D4EC360->methods->GetModel(g_Models_14D4EC360, model))
        LockStudio_140B4F170(npc);
    Studio* studio = npc->studio;
    SetPose_140CC6BD0(npc, studio && studio->header ? studio : nullptr, index, 0.0f);
}
}

// @decomp va=0x140e82f10 symbol=Actor_Reset_140E82F10 status=cleaned name=Actor_Reset subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void Actor_Reset_140E82F10(NPC* npc, void* origin, void* angles, void* velocity,
    bool a, bool b, bool c, bool d)
{
    npc->lookCount = 0;
    npc->randomCount = 0;
    _ReadWriteBarrier();
    ResetPose(npc, npc->headYaw);
    ResetPose(npc, npc->headPitch);
    ResetPose(npc, npc->headRoll);
    for (int i = 0; i < 6; ++i)
        npc->goals[i] = 0.f;
    npc->goals[6] = 0.f;
    npc->goals[7] = 0.f;
    npc->goals[8] = 0.f;
    Reset_140CC7490(npc, origin, angles, velocity, a, b, c, d);
    npc->attachment[0] = npc->attachment[1] = -1;
    npc->flags |= 2;
}
} // namespace src_m15

// --- Merged from zqnt_components.cpp ---
namespace src_m16 {
namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
struct NPC;
struct Vector
{
    float x, y, z;
    FORCEINLINE void Set(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};
extern "C" Vector g_Invalid_141F06DE0;
extern "C" void* g_Network_14D4ECF30;
extern "C" void* EnemyMethods_1415979A0[];
extern "C" bool Less_1402194D0(const void*, const void*);

struct Enemies
{
    void** methods;
    NPC* owner;
    int flags;
    bool (*less)(const void*, const void*);
    void* memory;
    size_t capacity, grow;
    unsigned state;
    void* nodes;
    float timeout;
    Vector position, lastPosition;
    int serial;
};
static_assert(sizeof(Enemies) == 104, "Enemy memory layout");

static FORCEINLINE Enemies* CreateEnemies(NPC* npc)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Enemies* e = static_cast<Enemies*>(g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, sizeof(Enemies)));
    Clear_14119FFD0(e, 0, sizeof(Enemies));
    if (e)
    {
        unsigned zero = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0));
        reinterpret_cast<Enemies*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(e))))->owner = npc;
        e->methods = EnemyMethods_1415979A0;
        e->less = nullptr;
        e->memory = nullptr;
        e->capacity = 0;
        e->grow = 0;
        e->state = 0xffff00ff;
        static_cast<volatile Enemies*>(e)->nodes = reinterpret_cast<void*>(u64(zero));
        _WriteBarrier();
        e->timeout = 3;
        e->position.Set(g_Invalid_141F06DE0);
        e->lastPosition.Set(g_Invalid_141F06DE0);
        e->serial = 0;
        e->flags = 0;
        _ReadWriteBarrier();
        if (!e->less)
        {
            _ReadWriteBarrier();
            e->less = Less_1402194D0;
        }
        return e;
    }
    return nullptr;
}

struct Component
{
    struct Methods
    {
        void* slots[2];
        void (*SetOwner)(Component*, NPC*);
        void (*Init)(Component*, void*);
    }* methods;
    NPC* owner;
    void* interfaceTable;
    void* link;
    byte pad[0xf8 - 0x20];
    void* motorProbe;
    byte tail[16];
    void* navigatorProbe;
};

static FORCEINLINE void* ComponentLink(Component* other)
{
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(other), &address);
    Component* peer = reinterpret_cast<Component*>(address);
    return peer ? &peer->interfaceTable : nullptr;
}
struct Pathfinder
{
    byte reserved[0x18];
    int state;
    byte pad[12];
    void* network;
    byte pad2[0x11c - 0x30];
    int start, end;
    byte pad3[0x168 - 0x124];
    void* first;
    void* last;
    int count;
};
struct Tactical
{
    void** methods;
    NPC* owner;
    int hint, node;
    size_t reserved;
    void* network;
    Pathfinder* pathfinder;
    bool searching;
    int flags;
    Vector origin, goal;
};
struct NPC
{
    struct Methods
    {
        void* reserved[388];
        void* (*CreateSenses)(NPC*);
        void* (*CreateMoveProbe)(NPC*);
        Component* (*CreateMotor)(NPC*);
        Component* (*CreateLocalNavigator)(NPC*);
        Component* (*CreateNavigator)(NPC*);
        Pathfinder* (*CreatePathfinder)(NPC*);
        Tactical* (*CreateTactical)(NPC*);
        void* pad[22];
        bool (*CreateBehaviors)(NPC*);
    }* methods;
    byte pad[0x5b48 - 8];
    void* senses;
    byte pad2[0x5c28 - 0x5b50];
    Component* navigator;
    Component* local;
    Pathfinder* pathfinder;
    void* moveProbe;
    Component* motor;
    byte pad3[0x5cd0 - 0x5c50];
    Enemies* enemies;
    byte pad4[0x5e08 - 0x5cd8];
    Tactical* tactical;
    byte pad5[16];
    Component overlay;
};
}

// @decomp va=0x140eb88f0 symbol=CreateComponents_140EB88F0 status=cleaned name=CreateComponents subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CreateComponents_140EB88F0(NPC* npc)
{
    if (!g_Network_14D4ECF30)
        return false;
    npc->enemies = CreateEnemies(npc);
    if (!npc->enemies)
        return false;
    npc->senses = npc->methods->CreateSenses(npc);
    if (!npc->senses)
        return false;
    npc->motor = npc->methods->CreateMotor(npc);
    if (!npc->motor)
        return false;
    npc->local = npc->methods->CreateLocalNavigator(npc);
    if (!npc->local)
        return false;
    npc->moveProbe = npc->methods->CreateMoveProbe(npc);
    if (!npc->moveProbe)
        return false;
    npc->navigator = npc->methods->CreateNavigator(npc);
    if (!npc->navigator)
        return false;
    npc->pathfinder = npc->methods->CreatePathfinder(npc);
    if (!npc->pathfinder)
        return false;
    npc->tactical = npc->methods->CreateTactical(npc);
    if (!npc->tactical)
        return false;
    npc->overlay.methods->SetOwner(&npc->overlay, npc);
    Component* motor = npc->motor;
    motor->link = ComponentLink(npc->local);
    _ReadWriteBarrier();
    motor->motorProbe = motor->owner->moveProbe;
    Component* local = npc->local;
    local->link = ComponentLink(npc->navigator);
    _ReadWriteBarrier();
    local->navigatorProbe = local->owner->moveProbe;
    npc->navigator->methods->Init(npc->navigator, g_Network_14D4ECF30);

    void* network = g_Network_14D4ECF30;
    Pathfinder* path = npc->pathfinder;
    path->network = network;
    path->state = 0;
    path->count = 0;
    path->last = path->first = nullptr;
    path->start = path->end = 0;

    Tactical* tac = npc->tactical;
    tac->network = network;
    tac->pathfinder = tac->owner->pathfinder;
    tac->searching = false;
    tac->flags = 0;
    tac->origin.Set(g_Invalid_141F06DE0);
    tac->goal.Set(g_Invalid_141F06DE0);
    tac->hint = tac->node = -1;
    return npc->methods->CreateBehaviors(npc);
}
} // namespace src_m16

// --- Merged from zqnt_enemychange.cpp ---
namespace src_m17 {
namespace
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        memcpy(&position, &rhs.position, sizeof(position));
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct NPC;
struct Weapon
{
    byte pad[0x276c];
    int type;
};
struct Entry
{
    Weapon* weapon;
    unsigned serial;
    byte pad[36];
};
struct AimTarget
{
    struct Methods
    {
        void* slots[280];
        bool (*IsValid)(AimTarget*, NPC*, Weapon*, int);
    }* methods;
};
struct Entity
{
    struct Methods
    {
        void* slots[49];
        AimTarget* (*GetTarget)(Entity*);
    }* methods;
    unsigned handle;
};
struct NPC
{
    byte pad[0x5cd8];
    unsigned memory;
    byte pad2[0x5d14 - 0x5cdc];
    float nextMelee, nextAlt;
    int meleeCombo;
    byte pad3[0x5e20 - 0x5d20];
    byte moveAndShoot[0x5ef8 - 0x5e20];
    float twitchAllowed, lockTime;
    byte pad4[4];
    unsigned smartWeapon;
    byte pad5[0x5f4c - 0x5f08];
    float timers[2];
    byte pad6[0x6008 - 0x5f54];
    Output foundEnemy;
    byte pad7[0x60f8 - 0x6030];
    Output lostEnemy;
    byte pad8[0x6170 - 0x6120];
    Output lostPlayer;
    byte pad9[0x63f5 - 0x6198];
    bool validSmartTarget;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Random
{
    struct Methods
    {
        void* slots[2];
        float (*RandomFloat)(Random*, float, float);
    }* methods;
};
struct ConVar
{
    byte pad[0x68];
    float value;
};
extern "C" Random g_Random_14241D000;
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" ConVar* g_TwitchDelay_1427C3C98;
extern "C" Entry g_Entities_14241F1A8[];
extern "C" void Fire_140D0D140(Output*, Variant, Entity*, NPC*, float);
extern "C" void SetOutput_140F35AD0(Output*, unsigned*, NPC*, NPC*);
extern "C" void ResetLock_141018470(Weapon*, bool, bool);
extern "C" void ClearTarget_141045910(Weapon*, Entity*);
extern "C" void EndMoveAndShoot_140F0C730(void*);

FORCEINLINE Weapon* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    Entry& entry = g_Entities_14241F1A8[u16(handle)];
    if (entry.serial != (handle >> 16))
        return nullptr;
    return entry.weapon;
}

FORCEINLINE void FireEmpty(Output* output, Entity* activator, NPC* caller)
{
    Variant value;
    Fire_140D0D140(output, value, activator, caller, 0.0f);
}
}

// @decomp va=0x140ea4490 symbol=OnEnemyChanged_140EA4490 status=cleaned name=OnEnemyChanged subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void OnEnemyChanged_140EA4490(NPC* npc, Entity* oldEnemy, Entity* enemy)
{
    unsigned player;
    _addcarry_u32(0, 0, npc->memory & 0x10000, &player);
    if (npc->memory & 0x18000)
    {
        if (player)
            FireEmpty(&npc->lostPlayer, oldEnemy, npc);
        FireEmpty(&npc->lostEnemy, oldEnemy, npc);
        npc->memory &= ~0x18000u;
    }
    npc->validSmartTarget = false;
    if (enemy)
    {
        float delay = g_Random_14241D000.methods->RandomFloat(&g_Random_14241D000, 0, g_TwitchDelay_1427C3C98->value);
        npc->twitchAllowed = delay + gpGlobals_14D4EC368->curtime;
        unsigned handle = enemy->handle;
        SetOutput_140F35AD0(&npc->foundEnemy, &handle, npc, npc);
        npc->meleeCombo = 0;
        npc->nextAlt = 0;
        npc->nextMelee = 0;
        _ReadWriteBarrier();
        if (Weapon* weapon = Resolve(npc->smartWeapon))
        {
            npc->memory &= ~0x100u;
            npc->lockTime = 0;
            ResetLock_141018470(weapon, true, true);
            ClearTarget_141045910(weapon, oldEnemy);
            if (AimTarget* target = enemy->methods->GetTarget(enemy))
                npc->validSmartTarget = target->methods->IsValid(target, npc, weapon, weapon->type);
        }
    }
    npc->timers[0] = npc->timers[1] = 0;
    EndMoveAndShoot_140F0C730(npc->moveAndShoot);
}
} // namespace src_m17

// --- Merged from zqnt_maintain.cpp ---
namespace src_m18 {
namespace
{
enum { Transition = 6, DoNotDisturb = 441, SpecificSequence = 442 };

struct NPC
{
    struct Methods
    {
        void* reserved[422];
        void (*SetActivity)(NPC*, int);
    }* methods;
    byte pad0[0x499 - 8];
    byte lifeState;
    byte pad1[0xcf4 - 0x49a];
    bool finished;
    byte pad2[0xd04 - 0xcf5];
    int activity;
    byte pad3[0xdc0 - 0xd08];
    bool locked;
    byte pad4[0xfe0 - 0xdc1];
    int sequence;
    byte pad5[0x5a6c - 0xfe4];
    int state;
    byte pad6[0x5ab0 - 0x5a70];
    int ideal, idealSequence, translated, weapon;
    bool keepSequence;
};
extern "C" void* Model_140B38A40(NPC*);
extern "C" int Activity_140CCB100(NPC*, int);
extern "C" int FindTransition_140B41910(void*, int, int, int*);
extern "C" void Select_140E96BC0(NPC*, int, int*, int*, int*);
extern "C" void Set_140E96D60(NPC*, int, int, int, int);

static FORCEINLINE void Select(NPC* npc, int act, int* sequence, int* translated, int* weapon)
{
    if (act == SpecificSequence)
    {
        *weapon = act;
        *translated = act;
        *sequence = npc->idealSequence;
    }
    else
        Select_140E96BC0(npc, act, sequence, translated, weapon);
}

static FORCEINLINE int TransitionSequence(NPC* npc, int current, int goal, int* direction)
{
    void* model = Model_140B38A40(npc);
    if (!model)
        return goal;
    int result = FindTransition_140B41910(model, current, goal, direction);
    if (*direction != 1)
        return -1;
    return result;
}

static FORCEINLINE void StartTransition(NPC* npc, int next)
{
    int sequence, weapon, translated;
    int currentWeapon = Transition, currentTranslated = currentWeapon;
    weapon = currentWeapon;
    translated = currentWeapon;
    int act = Activity_140CCB100(npc, next);
    if (act == -1)
        goto done;
    if (act == SpecificSequence)
    {
        currentWeapon = act;
        currentTranslated = act;
    }
    else
    {
        Select_140E96BC0(npc, act, &sequence, &translated, &weapon);
        currentWeapon = weapon;
        currentTranslated = translated;
    }
done:
    Set_140E96D60(npc, Transition, next, currentTranslated, currentWeapon);
}
}

// @decomp va=0x140e97210 symbol=MaintainActivity_140E97210 status=cleaned name=MaintainActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void MaintainActivity_140E97210(NPC* npc)
{
    if (npc->lifeState == 2 || (npc->state == 6 && npc->activity != Transition))
        return;
    if (npc->ideal == DoNotDisturb || !Model_140B38A40(npc) || npc->locked)
        return;
    if (npc->activity == npc->ideal && npc->sequence == npc->idealSequence)
        return;

    if (npc->activity == Transition)
    {
        if (!npc->finished)
            return;
    }
    else
    {
        int ideal = npc->ideal;
        bool select = !npc->keepSequence || ideal != Activity_140CCB100(npc, npc->idealSequence);
        npc->keepSequence = false;
        if (select)
            Select(npc, ideal, &npc->idealSequence, &npc->translated, &npc->weapon);
    }
    int next;
    {
        int direction = 1;
        next = TransitionSequence(npc, npc->sequence, npc->idealSequence, &direction);
    }
    if (next != -1)
    {
        if (next != npc->idealSequence)
        {
            StartTransition(npc, next);
        }
        else
            Set_140E96D60(npc, npc->ideal, npc->idealSequence, npc->translated, npc->weapon);
    }
    else
        npc->methods->SetActivity(npc, npc->ideal);
}
} // namespace src_m18

// --- Merged from zqnt_restorebehaviors.cpp ---
namespace src_m19 {
namespace
{
struct Map { byte pad[16]; const char* name; };
struct Behavior { void** methods; };
struct NPC { void** methods; byte pad[0x5a08 - 8]; Behavior* current; };
struct Restore { void** methods; };
using Count = int (*)(NPC*);
using List = Behavior** (*)(NPC*);
using Begin = void (*)(Restore*, char*);
using Open = void (*)(Restore*);
using Close = void (*)(Restore*);
using ReadShort = void (*)(Restore*, short*, int, int);
using ReadBool = void (*)(Restore*, bool*, int, int);
using ReadString = void (*)(Restore*, char*, int, int);
using GetMap = Map* (*)(Behavior*);
using ReadBehavior = void (*)(Behavior*, Restore*);
extern "C" int RestoreBase_140EB68F0(NPC*, Restore*);
extern "C" int CompareName_1411C3A50(const char*, const char*);

static FORCEINLINE const char* ClassName(Behavior* behavior)
{
    return reinterpret_cast<GetMap>(behavior->methods[0])(behavior)->name;
}

static FORCEINLINE int RestoreList(Restore* save, Behavior** list, int count)
{
    char block[32];
    int active = -1;
    reinterpret_cast<Begin>(save->methods[6])(save, block);
    if (CompareName_1411C3A50(block, "AI_Behaviors") == 0)
    {
        short version;
        reinterpret_cast<ReadShort>(save->methods[12])(save, &version, 1, 0);
        if (version == 2)
        {
            short entries;
            reinterpret_cast<ReadShort>(save->methods[12])(save, &entries, 1, 0);
            for (int i = 0; i < entries; ++i)
            {
                reinterpret_cast<Open>(save->methods[5])(save);
                char name[256];
                reinterpret_cast<ReadString>(save->methods[20])(save, name, 256, 0);
                bool current;
                reinterpret_cast<ReadBool>(save->methods[16])(save, &current, 1, 0);
                for (int j = 0; j < count; ++j)
                {
                    if (strcmp(ClassName(list[j]), name) == 0)
                    {
                        if (current)
                            active = j;
                        reinterpret_cast<ReadBehavior>(list[j]->methods[27])(list[j], save);
                    }
                }
                reinterpret_cast<Close>(save->methods[8])(save);
            }
        }
    }
    reinterpret_cast<Close>(save->methods[8])(save);
    return active;
}
}

// @decomp va=0x140ede960 symbol=AI_RestoreBehaviors_140EDE960 status=cleaned name=AI_RestoreBehaviors subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int AI_RestoreBehaviors_140EDE960(NPC* self, Restore* save)
{
    int result = RestoreBase_140EB68F0(self, save);
    if (result)
    {
        int count = reinterpret_cast<Count>(self->methods[416])(self);
        Behavior** list = reinterpret_cast<List>(self->methods[415])(self);
        int active = RestoreList(save, list, count);
        if (active != -1)
            self->current = reinterpret_cast<List>(self->methods[415])(self)[active];
        else
            reinterpret_cast<NPC*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))))->current = nullptr;
    }
    return result;
}
} // namespace src_m19

// --- Merged from zqnt_sortmembers.cpp ---
namespace src_m20 {
namespace
{
struct Vector { float x, y, z; };
struct Behavior;
struct Target
{
    byte pad[0x554];
    Vector position;
    byte gap[0xb68 - 0x560];
    unsigned owner;
};
struct NPC
{
    void** methods;
    byte pad[0x554 - 8];
    Vector position;
    byte gap[0x5e88 - 0x560];
    Target* target;
};
struct Entry { NPC* entity; unsigned serial; byte pad[36]; };
struct Member { unsigned handle; byte pad[0x38 - 4]; Member* next; };
struct Group { byte pad[0x68]; Member* first; };
struct Item { Member* member; float distanceSqr; };
struct Array { Item* data; size_t capacity; ptrdiff_t grow; int count; };
using List = Behavior** (*)(NPC*);
using Count = int (*)(NPC*);
extern "C" Entry g_Entities_14241F1A8[];
extern "C" char behaviorType_142897D80[];
extern "C" char followType_14289DB98[];
extern "C" Behavior* DynamicCast_14119FA5C(Behavior*, int, void*, void*, int);
extern "C" bool InPosition_140EE7F80(Behavior*, Vector*);
extern "C" void UtlVec16_AddToTail_140481800(Array*);

static FORCEINLINE NPC* Resolve(unsigned handle)
{
    if (handle != ~0u)
    {
        Entry& entry = g_Entities_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

static FORCEINLINE NPC* ResolveOwner(unsigned handle)
{
    if (handle != ~0u)
    {
        u64 index = _mm_cvtsi128_si64(_mm_cvtsi64_si128(u16(handle)));
        Entry& entry = g_Entities_14241F1A8[index];
        unsigned serial;
        _addcarry_u32(0, 0, handle >> 16, &serial);
        if (entry.serial == serial)
            return entry.entity;
    }
    return nullptr;
}

static FORCEINLINE Behavior* Follow(NPC* npc)
{
    Behavior** list = reinterpret_cast<List>(npc->methods[415])(npc);
    for (int i = 0; i < reinterpret_cast<Count>(npc->methods[416])(npc); ++i)
    {
        Behavior* behavior = DynamicCast_14119FA5C(list[i], 0, behaviorType_142897D80, followType_14289DB98, 0);
        if (behavior)
            return behavior;
    }
    return nullptr;
}

static FORCEINLINE void Insert(Array* out, const Item& item)
{
    if (out->count > 0)
    {
        for (int j = 0; j < out->count; ++j)
        {
            if (item.distanceSqr > out->data[j].distanceSqr)
            {
                UtlVec16_AddToTail_140481800(out);
                ptrdiff_t move = out->count - j - 1;
                if (move > 0)
                    memmove(out->data + (j + 1), out->data + j, move * sizeof(Item));
                out->data[j] = item;
                return;
            }
        }
    }
    int tail = out->count;
    UtlVec16_AddToTail_140481800(out);
    out->data[tail] = item;
}
}

// @decomp va=0x140ee8fb0 symbol=SortFollowers_140EE8FB0 status=cleaned name=SortFollowers subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SortFollowers_140EE8FB0(Group* group, const Vector* origin, Array* out)
{
    for (Member* member = group->first; member; member = member->next)
    {
        NPC* npc = Resolve(member->handle);
        Behavior* behavior = Follow(npc);
        if (behavior && npc->target && ResolveOwner(npc->target->owner) == npc &&
            InPosition_140EE7F80(behavior, &npc->target->position))
            continue;
        Item item;
        item.member = member;
        const Vector& pos = Resolve(member->handle)->position;
        float x = pos.x - origin->x;
        float y = pos.y - origin->y;
        float z = pos.z - origin->z;
        item.distanceSqr = x*x + y*y + z*z;
        Insert(out, item);
    }
}
} // namespace src_m20

// --- Merged from zqnt_testhull.cpp ---
namespace src_m21 {
namespace
{
struct Collision
{
    byte pad[0x28];
    unsigned flags;
};
struct TestHull
{
    struct Methods
    {
        void* pad[0x6f8 / sizeof(void*)];
        void (*OnFlagsChanged)(TestHull*, unsigned*);
        void* reserved[(0x7b8 - 0x700) / sizeof(void*)];
        void (*OnHealthChanged)(TestHull*, int*);
    }* methods;
    byte pad[0x234 - 8];
    unsigned flags;
    byte padFlags[0x328 - 0x238];
    Collision collision;
    byte tail[0x48c - 0x354];
    int health;
    byte reserved[0x15f4 - 0x490];
    int hull;
    byte pad2[0x5bf8 - 0x15f8];
    unsigned aiFlags;
    byte pad3[0x6650 - 0x5bfc];
    bool active;
};
struct Cvar
{
    byte pad[0x58];
    const char* value;
};
struct FactoryEntry
{
    void* factory;
    void* data;
};
struct FactoryDictionary
{
    virtual void Unknown() = 0;
    virtual FactoryEntry* Find(const char*) = 0;
};
extern "C" FactoryDictionary* GetFactoryDictionary_140E36520();
extern "C" void PrepareFactoryEntry_140D37B30(unsigned, void*);
extern "C" TestHull* CastFactoryEntity_14119FA5C(void*, int, void*, void*, int);
extern "C" byte g_fromType_142895798;
extern "C" byte g_toType_14289DE30;
extern "C" s16 g_testHullIndex_141725748;
extern "C" TestHull* g_testHull_14D4ECF88;
extern "C" unsigned g_testHullFlags_1427BD388;
extern "C" Cvar* g_testHullCvar_1427BD398;
extern "C" void PrecacheHull_140EB6500(TestHull*);
extern "C" void PrecacheHullModel_140CFDCC0(const char*);
extern "C" void SetHullModel_140B61AB0(TestHull*, const char*);
extern "C" void SetHullSize_140E97B00(TestHull*, int);
extern "C" void SetSolidType_140B72690(Collision*, int);
extern "C" void SetCollisionFlags_140B72A90(Collision*, unsigned);
extern "C" void SetMoveType_140CFA4A0(TestHull*, int, int);
extern "C" void SetHullEffects_140B59DB0(TestHull*, int);
}

// @decomp va=0x140efede0 symbol=ActivateTestHull_140EFEDE0 status=cleaned name=ActivateTestHull subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ActivateTestHull_140EFEDE0()
{
    TestHull* hull = g_testHull_14D4ECF88;
    if (!hull)
    {
        FactoryEntry* entry = GetFactoryDictionary_140E36520()->Find("aitesthull");
        const unsigned invalidIndex = _mm_cvtsi128_si32(_mm_cvtsi32_si128(~0u));
        g_testHullIndex_141725748 = static_cast<s16>(invalidIndex);
        void* data;
        if (!entry)
            data = nullptr;
        else
        {
            data = entry->data;
            PrepareFactoryEntry_140D37B30(invalidIndex, data);
        }
        hull = CastFactoryEntity_14119FA5C(data, 0, &g_fromType_142895798, &g_toType_14289DE30, 0);
        g_testHull_14D4ECF88 = hull;
        PrecacheHull_140EB6500(hull);
        const char* model = "FCVAR_NEVER_AS_STRING";
        if (g_testHullFlags_1427BD388 & 0x1000)
            PrecacheHullModel_140CFDCC0(model);
        else
        {
            const char* value = g_testHullCvar_1427BD398->value;
            PrecacheHullModel_140CFDCC0(value ? value : "");
        }

        if (!(g_testHullFlags_1427BD388 & 0x1000))
        {
            const char* value = g_testHullCvar_1427BD398->value;
            model = value ? value : "";
        }
        SetHullModel_140B61AB0(hull, model);
        hull->hull = 0;
        SetHullSize_140E97B00(hull, 0);
        SetSolidType_140B72690(&hull->collision, 11);
        SetCollisionFlags_140B72A90(&hull->collision, hull->collision.flags | 4);
        SetMoveType_140CFA4A0(hull, 3, 0);
        if (hull->health != 50)
        {
            hull->methods->OnHealthChanged(hull, &hull->health);
            hull->health = 50;
        }
        hull->active = false;
        SetHullEffects_140B59DB0(hull, 32);
        hull = g_testHull_14D4ECF88;
        unsigned* field = &hull->flags;
        const unsigned flags = *field | 0x2000;
        if (*field != flags)
        {
            TestHull* changed = reinterpret_cast<TestHull*>(reinterpret_cast<byte*>(field) - offsetof(TestHull, flags));
            changed->methods->OnFlagsChanged(changed, field);
            hull = g_testHull_14D4ECF88;
            *field = flags;
        }
        hull->aiFlags |= 0x60;
    }
    Collision* collision = &hull->collision;
    SetCollisionFlags_140B72A90(collision, collision->flags & ~4u);
    g_testHull_14D4ECF88->active = true;
}
} // namespace src_m21
