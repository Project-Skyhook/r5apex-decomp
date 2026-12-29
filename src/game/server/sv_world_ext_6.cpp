// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include "vscript/script_instance.h"
#include "tier1/utl_tree_clear.h"

// --- Merged from sw4_dictionary_find_large.cpp ---
namespace src_u0 {
// Server CEntityFactoryDictionary helpers: find factory and get canonical factory name.

namespace FactoryLookup
{
struct Entry { const char* name; void* factory; };
struct Node { u16 left, right, parent, color; Entry entry; };
struct Tree
{
    bool (*less)(const Entry&, const Entry&);
    Node* nodes;
    s64 capacity, growth;
    u16 root, count;
    byte pad[12];
};
struct Dictionary
{
    void* methods;
    Tree tree;
    int count;
    Entry registrations[];
};
extern char* Duplicate_1401B3310(const char*);
extern u16 NewNode_1401B5280(Tree*);
extern void Rebalance_140E80650(Tree*, u16);
extern Node* NodeAt_140E7FE60(Tree*, u16);

constexpr u16 invalid = 0xffff;

static FORCEINLINE u16 Find(Tree* tree, const char* name)
{
    if (!name)
        return invalid;
    Entry key;
    key.name = name;
    u16 i = tree->root;
    while (i != invalid)
    {
        if (tree->less(key, tree->nodes[i].entry))
            i = NodeAt_140E7FE60(tree, i)->left;
        else if (tree->less(tree->nodes[i].entry, key))
            i = NodeAt_140E7FE60(tree, i)->right;
        else
            break;
    }
    return i;
}
}
using namespace FactoryLookup;

// @decomp va=0x140e36870 symbol=FindFactory_140E36870 status=cleaned name=CEntityFactoryDictionary::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* FindFactory_140E36870(Dictionary* self, const char* name)
{
    u16 i = Find(&self->tree, name);
    return i == invalid ? nullptr : self->tree.nodes[i].entry.factory;
}

// @decomp va=0x140e36ae0 symbol=GetCanonicalFactoryName_140E36AE0 status=cleaned name=CEntityFactoryDictionary::vfunc_4 subsys=server_and_world
extern "C" DECOMP_NOINLINE const char* GetCanonicalFactoryName_140E36AE0(Dictionary* self, const char* name)
{
    u16 i;
    if (name)
        i = Find(&self->tree, name);
    else
        i = invalid;
    return self->tree.nodes[i].entry.name;
}
} // namespace src_u0

// --- Merged from sw4_dictionary_insert_large.cpp ---
namespace src_u1 {
// Server CEntityFactoryDictionary helper: install factory.

namespace FactoryLookup
{
struct Entry { const char* name; void* factory; };
struct Node { u16 left, right, parent, color; Entry entry; };
struct Tree
{
    bool (*less)(const Entry&, const Entry&);
    Node* nodes;
    s64 capacity, growth;
    u16 root, count;
    byte pad[12];
};
struct Dictionary
{
    void* methods;
    Tree tree;
    int count;
    Entry registrations[];
};
extern char* Duplicate_1401B3310(const char*);
extern u16 NewNode_1401B5280(Tree*);
extern void Rebalance_140E80650(Tree*, u16);
extern Node* NodeAt_140E7FE60(Tree*, u16);

constexpr u16 invalid = 0xffff;

static FORCEINLINE u16 Find(Tree* tree, const char* name)
{
    if (!name)
        return invalid;
    Entry key;
    key.name = name;
    u16 i = tree->root;
    while (i != invalid)
    {
        if (tree->less(key, tree->nodes[i].entry))
            i = NodeAt_140E7FE60(tree, i)->left;
        else if (tree->less(tree->nodes[i].entry, key))
            i = NodeAt_140E7FE60(tree, i)->right;
        else
            break;
    }
    return i;
}
}
using namespace FactoryLookup;

// @decomp va=0x140e36950 symbol=InstallFactory_140E36950 status=cleaned name=CEntityFactoryDictionary::vfunc_0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void InstallFactory_140E36950(Dictionary* self, void* factory, const char* name, void* extra)
{
    Entry key = { Duplicate_1401B3310(name), factory };
    Tree& tree = self->tree;
    bool left = false;
    u16 parent = invalid;
    u16 i = tree.root;
    while (i != invalid)
    {
        parent = i;
        if (tree.less(key, tree.nodes[i].entry))
        {
            i = NodeAt_140E7FE60(&tree, i)->left;
            left = true;
        }
        else
        {
            i = NodeAt_140E7FE60(&tree, i)->right;
            left = false;
        }
    }

    i = NewNode_1401B5280(&tree);
    Node& node = tree.nodes[i];
    node.parent = parent;
    node.left = node.right = invalid;
    node.color = 0;
    if (parent != invalid)
    {
        if (left)
            tree.nodes[parent].left = i;
        else
            tree.nodes[parent].right = i;
    }
    else
        tree.root = i;
    Rebalance_140E80650(&tree, i);
    ++tree.count;
    Entry& entry = tree.nodes[i].entry;
    entry.name = key.name;
    entry.factory = key.factory;
    self->registrations[self->count].name = name;
    self->registrations[self->count].factory = extra;
    ++self->count;
}
} // namespace src_u1

// --- Merged from sw4_dictionary_walk_large.cpp ---
namespace src_u2 {
// Server walk factories if present and walk factories.

namespace EntityDictionary
{
struct Entry { const char* name; void* factory; };
struct Node { u16 left, right, parent, color; Entry entry; };
struct Tree
{
    bool (*less)(const Entry&, const Entry&);
    Node* nodes;
    s64 capacity, growth;
    u16 root;
};
struct Dictionary { void* methods; Tree tree; };
extern Dictionary* GetDictionary_140E36520();
extern Node* NodeAt_140E7FE60(Tree*, u16);

constexpr u16 invalid = 0xffff;

static FORCEINLINE u16 First(Tree* tree, u16 i)
{
    while (NodeAt_140E7FE60(tree, i)->left != invalid)
        i = NodeAt_140E7FE60(tree, i)->left;
    return i;
}

static FORCEINLINE u16 Next(Tree* tree, u16 i)
{
    if (NodeAt_140E7FE60(tree, i)->right != invalid)
        return First(tree, NodeAt_140E7FE60(tree, i)->right);
    u16 parent = NodeAt_140E7FE60(tree, i)->parent;
    while (NodeAt_140E7FE60(tree, NodeAt_140E7FE60(tree, i)->parent)->right == i)
    {
        i = parent;
        if (i == invalid)
            break;
        parent = NodeAt_140E7FE60(tree, i)->parent;
    }
    return parent;
}

static FORCEINLINE void Walk(Tree* tree)
{
    for (int i = First(tree, tree->root); i != invalid; i = Next(tree, i))
    {
    }
}
}
using namespace EntityDictionary;

// @decomp va=0x140e365f0 symbol=WalkFactoriesIfPresent_140E365F0 status=cleaned name=WalkFactoriesIfPresent subsys=server_and_world
extern "C" DECOMP_NOINLINE void WalkFactoriesIfPresent_140E365F0()
{
    Dictionary* dictionary = GetDictionary_140E36520();
    if (dictionary)
        Walk(&dictionary->tree);
}

// @decomp va=0x140e36730 symbol=WalkFactories_140E36730 status=cleaned name=WalkFactories subsys=server_and_world
extern "C" DECOMP_NOINLINE void WalkFactories_140E36730()
{
    Walk(&GetDictionary_140E36520()->tree);
}
} // namespace src_u2

// --- Merged from sw4_entity_access_large.cpp ---
namespace src_u3 {
// Server auto crouch filter, get player flag, destroy by class, and related helpers.

namespace ServerEntityAccess
{
struct Player
{
    struct Methods
    {
        void* reserved[93];
        bool (*isPlayer)(Player*);
    }* methods;
    byte pad[0x5ee5 - 8];
    bool flag;
};
struct Factory
{
    struct Methods
    {
        void* create;
        void (*destroy)(Factory*, void*);
    }* methods;
};
struct Dictionary
{
    struct Methods
    {
        void* reserved[3];
        Factory* (*find)(Dictionary*, const char*);
    }* methods;
};
struct Mask { u64 bits[2]; };
struct Server
{
    struct Methods
    {
        void* reserved[120];
        Mask* (*clients)(Server*);
    }* methods;
};
extern Server* server_14D4EC388;
struct TeamRoster
{
    Player** data;
    u64 capacity, growth;
    int count;
};
extern void Grow_1401EE690(TeamRoster*, int);
struct Page
{
    void* methods;
    int handle;
    byte pad[0xb10 - 12];
    int index;
};
struct World
{
    byte pad[0xb80];
    int pages[64];
    int count;
};
extern World* world_14D4ECEF8;
extern void InitPage_140CF9FD0(Page*);
struct Callback
{
    struct Vector { float x, y, z; };
    byte pad[32];
    void (*call)(byte*, const Vector&, const Vector&, const Vector&);
    int adjustment;
    byte* object;
    Vector a, b, c;
};
}
using namespace ServerEntityAccess;

// @decomp va=0x140e31800 symbol=AutoCrouchFilter_140E31800 status=cleaned name=CTriggerAutoCrouch::vfunc_281 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool AutoCrouchFilter_140E31800(void*, Player* other)
{
    if (other && other->methods->isPlayer(other))
        return true;
    return false;
}

// @decomp va=0x140e48340 symbol=GetPlayerFlag_140E48340 status=cleaned name=GetPlayerFlag subsys=server_and_world
extern "C" DECOMP_NOINLINE bool GetPlayerFlag_140E48340(Player* player)
{
    if (!player || !player->methods->isPlayer(player))
        return false;
    return player->flag;
}

// @decomp va=0x140e36c60 symbol=DestroyByClass_140E36C60 status=cleaned name=CEntityFactoryDictionary::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyByClass_140E36C60(Dictionary* dict, const char* name, void* entity)
{
    Factory* factory = dict->methods->find(dict, name);
    if (factory)
        factory->methods->destroy(factory, entity);
}

// @decomp va=0x140e7da30 symbol=InvokeMember_140E7DA30 status=cleaned name=CMemberFunctor3::vfunc_3 subsys=server_and_world
extern "C" DECOMP_NOINLINE void InvokeMember_140E7DA30(Callback* fn)
{
    fn->call(fn->object + fn->adjustment, fn->a, fn->b, fn->c);
}

// @decomp va=0x140e0afb0 symbol=GetSoundRecipients_140E0AFB0 status=cleaned name=CImportantOnEntSound::vfunc_22 subsys=server_and_world
extern "C" DECOMP_NOINLINE void GetSoundRecipients_140E0AFB0(byte* entity, Mask* out)
{
    Mask recipients = *reinterpret_cast<Mask*>(entity + 0xb20);
    auto server = server_14D4EC388;
    *out = recipients;
    Mask* clients = server->methods->clients(server);
    out->bits[0] &= clients->bits[0];
    out->bits[1] &= clients->bits[1];
}

// @decomp va=0x140e13880 symbol=AddTeamPlayer_140E13880 status=cleaned name=CTeam::vfunc_279 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddTeamPlayer_140E13880(byte* team, Player* player)
{
    auto roster = reinterpret_cast<TeamRoster*>(team + 0xb10);
    int index = roster->count;
    Grow_1401EE690(roster, 1);
    roster->data[index] = player;
}

// @decomp va=0x140e55df0 symbol=RegisterLinkPage_140E55DF0 status=cleaned name=CEntityLinkPage::vfunc_40 subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterLinkPage_140E55DF0(Page* page)
{
    InitPage_140CF9FD0(page);
    auto world = world_14D4ECEF8;
    world->pages[page->index] = page->handle;
    int count = page->index + 1;
    world->count = count > world->count ? count : world->count;
}
} // namespace src_u3

// --- Merged from sw4_entity_actions_large.cpp ---
namespace src_u4 {
// Server is locked by master and send proxy team player.

namespace EntityActions
{
struct Entity;
struct Methods
{
    void* reserved[0x7b8 / 8];
    void (*Changed)(Entity*, int*);
};
struct Entity
{
    Methods* methods;
    char pad[0x50];
    short index;
    char extra[0x432];
    int health;
};
struct Toggle
{
    char pad[0xb60];
    unsigned activator;
    char more[0x24];
    const char* master;
};
struct Team { char pad[0xb30]; Entity** players; };
struct Slot { Entity* entity; unsigned serial; char pad[36]; };
extern Slot slots_14241F1A8[];
extern bool IsMasterTriggered_140E38EB0(const char*, Entity*);
}
using namespace EntityActions;

// @decomp va=0x140e10970 symbol=IsLockedByMaster_140E10970 status=cleaned name=IsLockedByMaster subsys=server_and_world
extern "C" DECOMP_NOINLINE bool IsLockedByMaster_140E10970(Toggle* self)
{
    if (self->master)
    {
        _ReadWriteBarrier();
        unsigned handle = self->activator;
        Entity* activator;
        if (handle != ~0u && slots_14241F1A8[u16(handle)].serial == handle >> 16)
            activator = slots_14241F1A8[u16(handle)].entity;
        else
            activator = nullptr;
        if (!IsMasterTriggered_140E38EB0(self->master, activator))
            return true;
    }
    return false;
}

// @decomp va=0x140e12050 symbol=SendProxyTeamPlayer_140E12050 status=cleaned name=SendProxyTeamPlayer subsys=server_and_world
extern "C" DECOMP_NOINLINE void SendProxyTeamPlayer_140E12050(void*, void*, Team* team, int* result, int i)
{
    short index = team->players[i]->index;
    *result = index != -1 ? index : 0;
}
} // namespace src_u4

// --- Merged from sw4_entity_inputs_large.cpp ---
namespace src_u5 {
// Server forward input.

namespace ServerInputs
{
struct Input
{
    void* activator;
    void* caller;
};
struct Entity
{
    struct Methods
    {
        void* pad[129];
        void (*first)(Entity*, void*);
        void* reserved;
        void (*second)(Entity*, void*);
    }* methods;
};
}
using namespace ServerInputs;

// @decomp va=0x140e27530 symbol=ForwardInput_140E27530 status=cleaned name=ForwardInput subsys=server_and_world
extern "C" DECOMP_NOINLINE void ForwardInput_140E27530(Entity* entity, const Input* input)
{
    entity->methods->first(entity, input->caller);
}

// @decomp va=0x140e27540 symbol=ForwardInput_140E27540 status=cleaned name=ForwardInput subsys=server_and_world
extern "C" DECOMP_NOINLINE void ForwardInput_140E27540(Entity* entity, const Input* input)
{
    entity->methods->second(entity, input->caller);
}
} // namespace src_u5

// --- Merged from sw4_entity_methods_large.cpp ---
namespace src_u6 {
// Server sv demo consistency check ent, set custom smart ammo target, try clear parent, and related helpers.

namespace EntitySearch
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void PushEntity_140B38440(VM*, void*);
extern void SetCustomTarget_140E461A0(void*, bool);
extern void ClearParent_140CFC360(void*);
extern void* FindClass_140D37170(float, void*, const char*);
extern void* FindSphere_140D37400(float, void*, const void*, float);
}
using namespace EntitySearch;


// @decomp va=0x140e62890 symbol=SvDemo_ConsistencyCheckEnt_140E62890 status=cleaned name=SvDemo_ConsistencyCheckEnt subsys=server_and_world
extern "C" DECOMP_NOINLINE int SvDemo_ConsistencyCheckEnt_140E62890(VM* vm)
{
    Value arg = vm->args[1];
    CastType(vm, &arg, &g_entityClass_1423A29D0);
    return Finish(vm, 0);
}

// @decomp va=0x140e63360 symbol=SetCustomSmartAmmoTarget_140E63360 status=cleaned name=SetCustomSmartAmmoTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE int SetCustomSmartAmmoTarget_140E63360(VM* vm)
{
    int enabled = vm->args[2].integer;
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    SetCustomTarget_140E461A0(entity, enabled != 0);
    return Finish(vm, 0);
}

// @decomp va=0x140e637e0 symbol=TryClearParent_140E637E0 status=cleaned name=TryClearParent subsys=server_and_world
extern "C" DECOMP_NOINLINE int TryClearParent_140E637E0(VM* vm)
{
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    if (entity)
        ClearParent_140CFC360(entity);
    return Finish(vm, 0);
}

// @decomp va=0x140e64bf0 symbol=Entities_FindByClassname_140E64BF0 status=cleaned name=Entities_FindByClassname subsys=server_and_world
extern "C" DECOMP_NOINLINE int Entities_FindByClassname_140E64BF0(VM* vm)
{
    const char* label = vm->args[2].stringObject;
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    PushEntity_140B38440(vm, FindClass_140D37170(arg.tagLane, entity, label + 0x40));
    return Finish(vm, 1);
}

// @decomp va=0x140e64ad0 symbol=Entities_FindInSphere_140E64AD0 status=cleaned name=Entities_FindInSphere subsys=server_and_world
extern "C" DECOMP_NOINLINE int Entities_FindInSphere_140E64AD0(VM* vm)
{
    Value* args = vm->args;
    float radius = args[3].type == 0x5000004 ? args[3].number : float(args[3].integer);
    const void* center = reinterpret_cast<const u8*>(&args[2]) + 4;
    Value arg = vm->args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    PushEntity_140B38440(vm, FindSphere_140D37400(arg.tagLane, entity, center, radius));
    return Finish(vm, 1);
}
} // namespace src_u6

// --- Merged from sw4_find_within_class_large.cpp ---
namespace src_u7 {
// Server entities find by classname within.

namespace EntitySearch
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern "C" void PushEntity_140B38440(VM*, void*);
extern void* FindClass_140D377E0(float, void*, const char*, const void*, float);
extern void* FindName_140D375E0(float, void*, const char*, const void*, float);
}
using namespace EntitySearch;

// @decomp va=0x140e646a0 symbol=Entities_FindByClassnameWithin_140E646A0 status=cleaned name=Entities_FindByClassnameWithin subsys=server_and_world
extern "C" DECOMP_NOINLINE int Entities_FindByClassnameWithin_140E646A0(VM* vm)
{
    Value* args = vm->args;
    float radius = args[4].type == 0x5000004 ? args[4].number : float(args[4].integer);
    const void* center = reinterpret_cast<const u8*>(&args[3]) + 4;
    const char* label = args[2].stringObject;
    Value arg = args[1];
    void* start = CastType(vm, &arg, &g_entityClass_1423A29D0);
    void* found = FindClass_140D377E0(arg.tagLane, start, label + 0x40, center, radius);
    PushEntity_140B38440(vm, found);
    return Finish(vm, 1);
}
} // namespace src_u7

// --- Merged from sw4_indexed_entities_large.cpp ---
namespace src_u8 {
// Server apply indexed entity.
using namespace ScriptBinding;

extern SQTypeTag g_entityClass_1423A29D0;
extern void Apply_140E476F0(int, void*);
extern void Apply_140E47630(int, void*);

// @decomp va=0x140e640e0 symbol=ApplyIndexedEntity_140E640E0 status=cleaned name=ApplyIndexedEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ApplyIndexedEntity_140E640E0(VM* vm)
{
    Value arg = vm->args[2];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    const Value& index = vm->args[1];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    Apply_140E476F0(value, entity);
    return Finish(vm, 0);
}

// @decomp va=0x140e64160 symbol=ApplyIndexedEntity_140E64160 status=cleaned name=ApplyIndexedEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ApplyIndexedEntity_140E64160(VM* vm)
{
    Value arg = vm->args[2];
    void* entity = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    const Value& index = vm->args[1];
    int value = index.type == 0x05000002 ? index.integer : int(index.number);
    Apply_140E47630(value, entity);
    return Finish(vm, 0);
}
} // namespace src_u8

// --- Merged from sw4_init_trigger_large.cpp ---
namespace src_u9 {
// Server init trigger.

namespace TriggerInit
{
struct Allocator
{
    struct Methods { void* pad[5]; void (*Free)(Allocator*, void*); }* methods;
};
static Allocator* allocator_14D40B538;
extern Allocator* Create_140462930();
struct Collision
{
    byte pad[0x28];
    unsigned flags;
};

struct Trigger
{
    struct Methods { void* pad[89]; void (*Refresh)(Trigger*); }* methods;
    byte pad[0x68 - 8];
    const char* model;
    byte pad1[0xde - 0x70];
    short modelIndex;
    byte pad2[0x310 - 0xe0];
    unsigned parent;
    byte pad3[0x328 - 0x314];
    Collision collision;
    byte pad4[0x5b4 - 0x354];
    unsigned spawnFlags;
    byte pad5[0xb90 - 0x5b8];
    bool disabled;
    byte pad6[0xc88 - 0xb91];
    void* data;
    s64 capacity;
    s64 grow;
    int count;
    byte pad7[5];
    bool skipRefresh;
};

struct ModelInfo
{
    struct Methods
    {
        void* pad;
        void* (*Model)(ModelInfo*, int);
        void* pad1[10];
        int (*Type)(ModelInfo*, void*);
        void* pad2[16];
        void* (*BoundsSource)(ModelInfo*, void*);
    }* methods;
};
struct Slot { void* entity; unsigned serial; byte pad[36]; };
extern Slot slots_14241F1A8[];
struct alignas(16) Vector { float x, y, z; };
struct Bounds { Vector mins, maxs; };
extern ModelInfo* models_14D4EC360;
extern void SetModel_140B61AB0(Trigger*, const char*);
extern void SetSolid_140B72690(Collision*, int);
extern void GetBounds_1402EBCD0(void*, Bounds*);
extern void SetBounds_140B73330(Collision*, Vector*, Vector*);
extern void AddEffects_140B59DB0(Trigger*, int);
extern void SetFlags_140B72A90(Collision*, unsigned);
extern void SetMoveType_140CFA4A0(Trigger*, int, int);
struct Handle
{
    unsigned value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    void* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[index()];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};

static FORCEINLINE void AddFlags(Collision* collision, unsigned flags)
{
    SetFlags_140B72A90(collision, collision->flags | flags);
}

static FORCEINLINE void RemoveFlags(Collision* collision, unsigned flags)
{
    SetFlags_140B72A90(collision, collision->flags & ~flags);
}
}
using namespace TriggerInit;

// @decomp va=0x140e271f0 symbol=InitTrigger_140E271F0 status=cleaned name=InitTrigger subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitTrigger_140E271F0(Trigger* self)
{
    SetModel_140B61AB0(self, self->model ? self->model : "");
    auto model = models_14D4EC360->methods->Model(models_14D4EC360, self->modelIndex);
    if (models_14D4EC360->methods->Type(models_14D4EC360, model) == 1)
    {
        SetSolid_140B72690(&self->collision, 1);
        auto source = models_14D4EC360->methods->BoundsSource(models_14D4EC360, model);
        Bounds bounds;
        GetBounds_1402EBCD0(source, &bounds);
        SetBounds_140B73330(&self->collision, &bounds.mins, &bounds.maxs);
    }
    else
    {
        SetSolid_140B72690(&self->collision, Handle{self->parent}.Get() ? 6 : 1);
    }

    AddEffects_140B59DB0(self, 0x20);
    AddFlags(&self->collision, 4);
    if (self->disabled)
        RemoveFlags(&self->collision, 8);
    else
        AddFlags(&self->collision, 8);
    SetMoveType_140CFA4A0(self, 0, 0);
    self->count = 0;
    _ReadWriteBarrier();
    if (self->grow >= 0)
    {
        if (self->data)
        {
            if (!allocator_14D40B538)
                allocator_14D40B538 = Create_140462930();
            allocator_14D40B538->methods->Free(allocator_14D40B538, self->data);
            self->data = nullptr;
        }
        self->capacity = 0;
    }
    if (static_cast<byte>(self->spawnFlags >> 10) & 1)
        AddFlags(&self->collision, 512);
    if (!self->skipRefresh)
        self->methods->Refresh(self);
}
} // namespace src_u9

// --- Merged from sw4_named_entities_large.cpp ---
namespace src_u10 {
// Server get ent array by name.

namespace NamedEntities
{
using namespace ScriptBinding;
extern byte names_1657893A8[];
extern const char* Intern_14047BD30(void*, const char*);
struct Entry
{
    u8* entity;
    unsigned serial;
    u8 pad[12];
    Entry* next;
    const char* name;
    const char* className;
};

extern "C" Entry g_entities_14241F1A8[65536];
extern "C" Entry* g_first_14271F1A8;
static FORCEINLINE Entry* Next(u8* previous)
{
    if (previous)
    {
        int handle = *reinterpret_cast<int*>(previous + 8);
        return g_entities_14241F1A8[handle == -1 ? 0xffff : handle & 0xffff].next;
    }
    return g_first_14271F1A8;
}

static FORCEINLINE u8* Find(u8* current, const char* name)
{
    if (name && *name)
    {
        for (Entry* entry = Next(current); entry; entry = entry->next)
            if (entry->entity && entry->name && entry->name == name)
                return entry->entity;
    }
    return nullptr;
}

extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE const char* Name(VM* vm, int index)
{
    auto& arg = vm->args[index];
    if (arg.type != 0x08000010)
    {
        Value name{};
        name.tag = 0x1000001;
        TypeName_14109AED0(vm, &arg, &name);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", name.stringObject + 0x40);
        if ((name.type & 0x08000000) && !--name.object->refs)
            name.object->Release();
        return nullptr;
    }
    return arg.stringObject + 0x40;
}
}
using namespace NamedEntities;

// @decomp va=0x140e463e0 symbol=GetEntArrayByName_140E463E0 status=cleaned name=GetEntArrayByName subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetEntArrayByName_140E463E0(VM* vm)
{
    const char* name = Name(vm, 1);
    if (!name || !*name)
    {
        Error_1408DDB70("GetEntArrayByName: Empty or null string given.\n");
        return 0;
    }
    NewArray_141062040(vm, 0);
    auto key = Intern_14047BD30(names_1657893A8, name);
    u8* entity = Find(nullptr, key);
    while (entity)
    {
        if (!(u8(*reinterpret_cast<u32*>(entity + 0xd8) >> 6) & 1))
        {
            Value* instance = GetInstance_140B5EB70(entity);
            if (!instance)
                continue;
            Value value = *instance;
            RefCounted* object = value.object;
            u32 refs = value.type & 0x08000000;
            if (refs)
                ++object->refs;
            const u32 index = vm->top++;
            Value* slot = vm->stack + index;
            if (refs)
                ++object->refs;
            ReplaceSlot(*slot, value);
            if (refs && !--object->refs)
                object->Release();
            Append_1410621F0(vm, -2);
        }
        entity = Find(entity, key);
    }
    return 1;
}
} // namespace src_u10

// --- Merged from sw4_nearby_teams_large.cpp ---
namespace src_u11 {
// Server nearby allies, nearby allyscore, nearby enemies, and related helpers.

namespace NearbyTeams
{
struct Team
{
    float enemies[3], allies[3];
    float enemyScore[3], allyScore[3];
};
struct Area
{
    byte pad[0xb50];
    Team teams[32];
};
extern unsigned teamCount_165C56478;
extern int Range_140E15750(const char*);
extern void Recalculate_140E16EB0(Area*);
extern void Error_1408DDB70(const char*, ...);
}
using namespace NearbyTeams;

// @decomp va=0x140e17540 symbol=NearbyAllies_140E17540 status=cleaned name=NearbyAllies subsys=server_and_world
extern "C" DECOMP_NOINLINE float NearbyAllies_140E17540(Area* area, int team, const char* range)
{
    int index = Range_140E15750(range);
    if (unsigned(team) >= teamCount_165C56478)
    {
        Error_1408DDB70("NumNearbyAllies: team %d is invalid", team);
        return area->teams[0].allies[index];
    }
    Recalculate_140E16EB0(area);
    return reinterpret_cast<Area*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(area) + team * sizeof(Team))))->teams[0].allies[index];
}

// @decomp va=0x140e175c0 symbol=NearbyAllyscore_140E175C0 status=cleaned name=NearbyAllyscore subsys=server_and_world
extern "C" DECOMP_NOINLINE float NearbyAllyscore_140E175C0(Area* area, int team, const char* range)
{
    int index = Range_140E15750(range);
    if (unsigned(team) >= teamCount_165C56478)
    {
        Error_1408DDB70("NumNearbyAllies: team %d is invalid", team);
        return area->teams[0].allyScore[index];
    }
    Recalculate_140E16EB0(area);
    return reinterpret_cast<Area*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(area) + team * sizeof(Team))))->teams[0].allyScore[index];
}

// @decomp va=0x140e17640 symbol=NearbyEnemies_140E17640 status=cleaned name=NearbyEnemies subsys=server_and_world
extern "C" DECOMP_NOINLINE float NearbyEnemies_140E17640(Area* area, int team, const char* range)
{
    int index = Range_140E15750(range);
    if (unsigned(team) >= teamCount_165C56478)
    {
        Error_1408DDB70("NumNearbyAllies: team %d is invalid", team);
        return area->teams[0].enemies[index];
    }
    Recalculate_140E16EB0(area);
    return reinterpret_cast<Area*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(area) + team * sizeof(Team))))->teams[0].enemies[index];
}

// @decomp va=0x140e176c0 symbol=NearbyEnemyscore_140E176C0 status=cleaned name=NearbyEnemyscore subsys=server_and_world
extern "C" DECOMP_NOINLINE float NearbyEnemyscore_140E176C0(Area* area, int team, const char* range)
{
    int index = Range_140E15750(range);
    if (unsigned(team) >= teamCount_165C56478)
    {
        Error_1408DDB70("NumNearbyAllies: team %d is invalid", team);
        return area->teams[0].enemyScore[index];
    }
    Recalculate_140E16EB0(area);
    return reinterpret_cast<Area*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(area) + team * sizeof(Team))))->teams[0].enemyScore[index];
}
} // namespace src_u11

// --- Merged from sw4_player_args_large.cpp ---
namespace src_u12 {
// Server script play first and third person animation, set prediction enabled, and script set kill replay inflictor e handle.

namespace PlayerCallbacks
{
using namespace ScriptBinding;
extern "C" SQTypeTag g_entityClass_1423A29D0;
extern void PlayAnimations_140DDBD40(void*, const char*, const char*);
struct Engine;
struct Methods
{
    void* pad[0x128 / 8];
    void (*SetInflictor)(Engine*, int, int);
    void* rest[(0x218 - 0x130) / 8];
    void (*SetPrediction)(Engine*, int, bool);
};
struct Engine { Methods* methods; };
extern Engine* engine_14D4EC388;
}
using namespace PlayerCallbacks;

// @decomp va=0x140e61280 symbol=ScriptPlayFirstAndThirdPersonAnimation_140E61280 status=cleaned name=ScriptPlayFirstAndThirdPersonAnimation subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptPlayFirstAndThirdPersonAnimation_140E61280(VM* vm)
{
    Value* args = vm->args;
    const char* third = args[3].stringObject + 0x40;
    const char* first = args[2].stringObject + 0x40;
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_1423A29D0);
    PlayAnimations_140DDBD40(entity, first, third);
    return Finish(vm, 0);
}

// @decomp va=0x140e701c0 symbol=SetPredictionEnabled_140E701C0 status=cleaned name=SetPredictionEnabled subsys=server_and_world
extern "C" DECOMP_NOINLINE int SetPredictionEnabled_140E701C0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    bool enabled = vm->args[1].integer != 0;
    short index = *reinterpret_cast<short*>(static_cast<byte*>(receiver) + 0x58);
    engine_14D4EC388->methods->SetPrediction(engine_14D4EC388, index != -1 ? index : 0, enabled);
    return Finish(vm, 0);
}

// @decomp va=0x140e702b0 symbol=Script_SetKillReplayInflictorEHandle_140E702B0 status=cleaned name=Script_SetKillReplayInflictorEHandle subsys=server_and_world
extern "C" DECOMP_NOINLINE int Script_SetKillReplayInflictorEHandle_140E702B0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    const Value& arg = vm->args[1];
    int handle = arg.type == 0x5000002 ? arg.integer : int(arg.number);
    int index = *reinterpret_cast<u16*>(static_cast<byte*>(receiver) + 0x58);
    engine_14D4EC388->methods->SetInflictor(engine_14D4EC388, index, handle);
    return Finish(vm, 0);
}
} // namespace src_u12

// --- Merged from sw4_player_asset_names_large.cpp ---
namespace src_u13 {
// Server get player requested class name, script get player requested class name, and get player general class name.

namespace PlayerAsset
{
using namespace ScriptBinding;
struct Asset { void* info; u8* data; const char* name; };
struct Slot { u64 key, reserved; Asset* asset; u64 pad; };
struct Registry { u8 pad[0x1000]; Slot entries[0x40000]; };
extern Registry g_Registry_16723FB30;
extern u32 offset_1423880E0;
extern const char* names_1694FE790[];
extern "C" void SQ_PushString_141061A50(VM*, const char*, int);
extern "C" void PushString_141061B50(VM*, const char*, int);

static FORCEINLINE Asset* Lookup(u64 key)
{
    u32 index = u32(key) & 0x3ffff;
    while (g_Registry_16723FB30.entries[index].key != key)
    {
        if (!g_Registry_16723FB30.entries[index].key)
            return nullptr;
        index = (index + 1) & 0x3ffff;
    }
    return g_Registry_16723FB30.entries[index].asset;
}
}
using namespace PlayerAsset;

// @decomp va=0x140e75670 symbol=GetPlayerRequestedClassName_140E75670 status=cleaned name=GetPlayerRequestedClassName subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetPlayerRequestedClassName_140E75670(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u64 key = *reinterpret_cast<u64*>(static_cast<u8*>(receiver) + 0x5df8);
    const char* name;
    if (!key)
        name = "";
    else
        name = Lookup(key)->name;
    PushString_141061B50(vm, name, -1);
    return Finish(vm, 1);
}

// @decomp va=0x140e757f0 symbol=ScriptGetPlayerRequestedClassName_140E757F0 status=cleaned name=ScriptGetPlayerRequestedClassName subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptGetPlayerRequestedClassName_140E757F0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u64 key = *reinterpret_cast<u64*>(static_cast<u8*>(receiver) + 0x5df8);
    u8* data = Lookup(key)->data;
    int id = *reinterpret_cast<int*>(data + offset_1423880E0);
    const char* name = names_1694FE790[id];
    PushString_141061B50(vm, name ? name : "", -1);
    return Finish(vm, 1);
}

// @decomp va=0x140e755c0 symbol=GetPlayerGeneralClassName_140E755C0 status=cleaned name=GetPlayerGeneralClassName subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetPlayerGeneralClassName_140E755C0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u32 offset = *static_cast<const volatile u32*>(&offset_1423880E0);
    u8* data = *reinterpret_cast<u8**>(static_cast<u8*>(receiver) + 0x5f08);
    int id = *reinterpret_cast<int*>(data + offset);
    const char* name = names_1694FE790[id];
    SQ_PushString_141061A50(vm, name ? name : "", -1);
    return Finish(vm, 1);
}
} // namespace src_u13

// --- Merged from sw4_player_getters_large.cpp ---
namespace src_u14 {
// Server get down vector, read player vector, read server value, and related helpers.

namespace ScriptView
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
struct VectorValue { unsigned type; float x, y, z; };
extern void Vector_140BF6D60(void*, Vector*, byte*);
extern int Resolve_140C61770(int);
struct Server
{
    struct Methods
    {
        void* slots[142];
        int (*query)(Server*, u16);
        void* reserved[56];
        float (*time)(Server*, int);
    }* methods;
};
extern Server* server_14D4EC388;
extern double Now_140466C00();
static FORCEINLINE int PushVector(VM* vm, const Vector& direction)
{
    VectorValue value;
    value.x = direction.x;
    value.y = direction.y;
    value.z = direction.z;
    value.type = 0x40000;
    return Push(vm, reinterpret_cast<const Value&>(value));
}
}
using namespace ScriptView;

// @decomp va=0x140e6ab20 symbol=GetDownVector_140E6AB20 status=cleaned name=GetDownVector subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetDownVector_140E6AB20(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    VectorValue value;
    value.type = 0x40000;
    value.x = value.y = 0;
    value.z = -1;
    return Push(vm, reinterpret_cast<const Value&>(value));
}

// @decomp va=0x140e6bc30 symbol=ReadPlayerVector_140E6BC30 status=cleaned name=ReadPlayerVector subsys=server_and_world
extern "C" DECOMP_NOINLINE int ReadPlayerVector_140E6BC30(VM* vm)
{
    void* entity;
    if (!SQ_GetReceiver_1410586E0(vm, &entity))
        return -1;
    Vector result;
    Vector_140BF6D60(entity, &result, static_cast<byte*>(entity) + 0x5e60);
    return PushVector(vm, result);
}

// @decomp va=0x140e6fdf0 symbol=ReadServerValue_140E6FDF0 status=cleaned name=ReadServerValue subsys=server_and_world
extern "C" DECOMP_NOINLINE int ReadServerValue_140E6FDF0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto index = *reinterpret_cast<u16*>(static_cast<byte*>(receiver) + 0x58);
    Value value;
    value.tag = 0x5000002;
    std::memset(&value.object, 0, sizeof(value.object));
    value.integer = server_14D4EC388->methods->query(server_14D4EC388, index);
    return Push(vm, value);
}

// @decomp va=0x140e76360 symbol=GetInvalidIndex_140E76360 status=cleaned name=GetInvalidIndex subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetInvalidIndex_140E76360(VM* vm)
{
    return GetInt(vm, [](void*) { return -1; });
}

// @decomp va=0x140e6e180 symbol=ReadElapsedTime_140E6E180 status=cleaned name=ReadElapsedTime subsys=server_and_world
extern "C" DECOMP_NOINLINE int ReadElapsedTime_140E6E180(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    short index = *reinterpret_cast<short*>(static_cast<byte*>(receiver) + 0x58);
    Value value;
    value.tag = 0x5000004;
    std::memset(&value.object, 0, sizeof(value.object));
    value.number = float(Now_140466C00() - server_14D4EC388->methods->time(server_14D4EC388, index - 1));
    return Push(vm, value);
}
} // namespace src_u14

// --- Merged from sw4_player_position_large.cpp ---
namespace src_u15 {
// Server get player position.

namespace ScriptView
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
struct VectorValue { unsigned type; float x, y, z; };
extern bool IsLunging_140BF45D0(void*);
extern void Error_1408DDB70(const char*, ...);
extern Vector fallback_167215060;
extern void GetVehiclePosition_140BF15D0(void*, Vector*);
extern void UpdateTransform_140D00790(void*);

static FORCEINLINE int PushVector(VM* vm, const Vector& direction)
{
    VectorValue value;
    value.x = direction.x;
    value.y = direction.y;
    value.z = direction.z;
    value.type = 0x40000;
    return Push(vm, reinterpret_cast<const Value&>(value));
}
}
using namespace ScriptView;

// @decomp va=0x140e766c0 symbol=GetPlayerPosition_140E766C0 status=cleaned name=GetPlayerPosition subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetPlayerPosition_140E766C0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    auto player = static_cast<byte*>(receiver);
    Vector value;
    if (player[0x308] == 12)
        GetVehiclePosition_140BF15D0(player, &value);
    else
    {
        if (byte(*reinterpret_cast<unsigned*>(player + 0x230) >> 11) & 1)
            UpdateTransform_140D00790(player);
        double xy = *reinterpret_cast<double*>(player + 0x450);
        int z = *reinterpret_cast<int*>(player + 0x458);
        *reinterpret_cast<double*>(&value.x) = xy;
        *reinterpret_cast<int*>(&value.z) = z;
    }
    return PushVector(vm, value);
}
} // namespace src_u15

// --- Merged from sw4_point_destructors_large.cpp ---
namespace src_u16 {
// Server destroy point template and destroy player move constraint.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Vector
{
    void* elements;
    size_t capacity;
    intptr_t grow;
    int count;

    FORCEINLINE void PurgeStorage()
    {
        if (grow < 0)
            return;
        if (elements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, elements);
            elements = nullptr;
        }
        capacity = 0;
    }

    FORCEINLINE void Purge()
    {
        count = 0;
        PurgeStorage();
    }

    FORCEINLINE void Shutdown()
    {
        Purge();
        PurgeStorage();
    }
};
extern "C" void DestroyOutput_140D0D0C0(void*);
extern "C" void DestroyBase_140CE49C0(void*);
extern "C" void Delete_1401B3280(void*, size_t);

static FORCEINLINE void Release(byte* self, unsigned flags, size_t size)
{
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, self);
        }
        else
            Delete_1401B3280(self, size);
    }
}
}

// @decomp va=0x140e609b0 symbol=DestroyPointTemplate_140E609B0 status=cleaned name=CPointTemplate::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyPointTemplate_140E609B0(byte* self, unsigned flags)
{
    DestroyOutput_140D0D0C0(self + 0xbd0);
    reinterpret_cast<Vector*>(self + 0xbb0)->Shutdown();
    reinterpret_cast<Vector*>(self + 0xb90)->Shutdown();
    DestroyBase_140CE49C0(self);
    Release(self, flags, 0xc00);
    return self;
}

// @decomp va=0x140e60b90 symbol=DestroyPlayerMoveConstraint_140E60B90 status=cleaned name=CPointPlayerMoveConstraint::vfunc_1 subsys=server_and_world
extern "C" DECOMP_NOINLINE void* DestroyPlayerMoveConstraint_140E60B90(byte* self, unsigned flags)
{
    DestroyOutput_140D0D0C0(self + 0xb40);
    reinterpret_cast<Vector*>(self + 0xb20)->Shutdown();
    DestroyBase_140CE49C0(self);
    Release(self, flags, 0xb70);
    return self;
}
} // namespace src_u16

// --- Merged from sw4_purge_trees_large.cpp ---
namespace src_u17 {
// Server purge server tree.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
static Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

using namespace UtlTree;
extern RBNode<u16, 12>* Links_140E7E3D0(CUtlRBTree<u16, 12>*, u16);
extern RBNode<u16, 24>* Links_140E7DD00(CUtlRBTree<u16, 24>*, u16);
}
extern UtlTree::CUtlRBTree<u16, 24> tree_1427BCB20;

// @decomp va=0x140e5ba90 symbol=PurgeServerTree_140E5BA90 status=cleaned name=PurgeServerTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void PurgeServerTree_140E5BA90()
{
    auto tree = &tree_1427BCB20;
    RemoveAll<u16, u16, 24, Links_140E7DD00>(tree);
    tree->m_FirstFree = 0xffff;
    const auto grow = *reinterpret_cast<s64*>(reinterpret_cast<byte*>(tree) + 0x18);
    if (grow >= 0)
    {
        if (tree->m_pElements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, tree->m_pElements);
            tree->m_pElements = nullptr;
        }
        *reinterpret_cast<s64*>(&tree->m_nNumAllocated) = 0;
    }
    tree->m_LastAlloc = 0xffff;
}

// @decomp va=0x140e5bc70 symbol=PurgeServerTree_140E5BC70 status=cleaned name=PurgeServerTree subsys=server_and_world
extern "C" DECOMP_NOINLINE void PurgeServerTree_140E5BC70(CUtlRBTree<u16, 12>* tree)
{
    RemoveAll<u16, u16, 12, Links_140E7E3D0>(tree);
    tree->m_FirstFree = 0xffff;
    const auto grow = *reinterpret_cast<s64*>(reinterpret_cast<byte*>(tree) + 0x18);
    if (grow >= 0)
    {
        if (tree->m_pElements)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
            g_pMemAlloc_14D40B538->methods->Free(g_pMemAlloc_14D40B538, tree->m_pElements);
            tree->m_pElements = nullptr;
        }
        *reinterpret_cast<s64*>(&tree->m_nNumAllocated) = 0;
    }
    tree->m_LastAlloc = 0xffff;
}
} // namespace src_u17

// --- Merged from sw4_restore_headers_large.cpp ---
namespace src_u18 {
// Server read template restore header and read v script pre entity restore header.

namespace ServerSaveRestore
{
struct Reader
{
    struct Methods
    {
        void* pad[12];
        void (*readShort)(Reader*, short*, int, int);
    }* methods;
};
extern short templateVersion_14172AA60;
extern short scriptVersion_14172A650;
}
using namespace ServerSaveRestore;

// @decomp va=0x140e1b5b0 symbol=ReadTemplateRestoreHeader_140E1B5B0 status=cleaned name=CTemplate_SaveRestoreBlockHandler::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReadTemplateRestoreHeader_140E1B5B0(byte* handler, Reader* reader)
{
    short version;
    reader->methods->readShort(reader, &version, 1, 0);
    handler[8] = version == templateVersion_14172AA60;
}

// @decomp va=0x140e52260 symbol=ReadVScriptPreEntityRestoreHeader_140E52260 status=cleaned name=CVScriptPreEntitySaveRestoreBlockHandler::vfunc_6 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReadVScriptPreEntityRestoreHeader_140E52260(byte* handler, Reader* reader)
{
    short version;
    reader->methods->readShort(reader, &version, 1, 0);
    handler[12] = version == scriptVersion_14172A650;
}
} // namespace src_u18

// --- Merged from sw4_script_bindings_large.cpp ---
namespace src_u19 {
// Server script entity.
using namespace ScriptBinding;

extern SQTypeTag g_entityClass_1423A29D0;
extern void Apply_140E3DD30(void*, void*, const char*);
extern void Apply_140E3DA80(void*, void*, const char*, bool);
extern void Apply_140DD4720(void*, void*, bool);
extern void Apply_140DD8480(void*, int, int);
extern void Apply_140CFA4A0(void*, int, int);

// @decomp va=0x140e717b0 symbol=ScriptEntity_140E717B0 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E717B0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Apply_140DD8480(receiver, 10, 0);
    return Finish(vm, 0);
}

// @decomp va=0x140e767d0 symbol=ScriptEntity_140E767D0 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E767D0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Apply_140CFA4A0(receiver, 2, 0);
    return Finish(vm, 0);
}

// @decomp va=0x140e74fd0 symbol=ScriptEntity_140E74FD0 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E74FD0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    int flag = vm->args[2].integer;
    void* other = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    Apply_140DD4720(receiver, other, flag != 0);
    return Finish(vm, 0);
}

// @decomp va=0x140e65570 symbol=ScriptEntity_140E65570 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E65570(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    const char* name = vm->args[2].stringObject;
    void* other = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    Apply_140E3DD30(receiver, other, name + 0x40);
    return Finish(vm, 0);
}

// @decomp va=0x140e655f0 symbol=ScriptEntity_140E655F0 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E655F0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    const char* name = vm->args[2].stringObject;
    void* other = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    Apply_140E3DA80(receiver, other, name + 0x40, true);
    return Finish(vm, 0);
}

// @decomp va=0x140e65670 symbol=ScriptEntity_140E65670 status=cleaned name=ScriptEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptEntity_140E65670(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    Value arg = vm->args[1];
    const char* name = vm->args[2].stringObject;
    void* other = CastType(arg.tagLane, &arg, &g_entityClass_1423A29D0);
    Apply_140E3DA80(receiver, other, name + 0x40, false);
    return Finish(vm, 0);
}
} // namespace src_u19

// --- Merged from sw4_script_refs_large.cpp ---
namespace src_u20 {
// Server store script ref.
using namespace ScriptBinding;

struct RefEntry
{
    Value value;
    int count;
};
extern void Release_140B34440(void*, Value*);
extern RefEntry* FindOrAdd_140B34650(void*, Value*, void**, void**, bool);

// @decomp va=0x140e27f30 symbol=StoreScriptRef_140E27F30 status=cleaned name=StoreScriptRef subsys=server_and_world
extern "C" DECOMP_NOINLINE int StoreScriptRef_140E27F30(byte* entity, VM* vm)
{
    Value* slot = reinterpret_cast<Value*>(entity + 0xcb8);
    if (slot->type & 0x08000000)
        Release_140B34440(vm->shared->pad + 0x4050, slot);
    *slot = vm->args[1];
    if (slot->type & 0x08000000)
    {
        void* node;
        void* previous;
        ++FindOrAdd_140B34650(vm->shared->pad + 0x4050, slot, &node, &previous, true)->count;
    }
    return 0;
}

// @decomp va=0x140e27fb0 symbol=StoreScriptRef_140E27FB0 status=cleaned name=StoreScriptRef subsys=server_and_world
extern "C" DECOMP_NOINLINE int StoreScriptRef_140E27FB0(byte* entity, VM* vm)
{
    Value* slot = reinterpret_cast<Value*>(entity + 0xcc8);
    if (slot->type & 0x08000000)
        Release_140B34440(vm->shared->pad + 0x4050, slot);
    *slot = vm->args[1];
    if (slot->type & 0x08000000)
    {
        void* node;
        void* previous;
        ++FindOrAdd_140B34650(vm->shared->pad + 0x4050, slot, &node, &previous, true)->count;
    }
    return 0;
}
} // namespace src_u20

// --- Merged from sw4_script_signature_large.cpp ---
namespace src_u21 {
// Server init script signature.

namespace ScriptSignature
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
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

static FORCEINLINE void Append(Arguments& args, int value)
{
    const int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[index] = value;
}
}

using namespace ScriptSignature;

// @decomp va=0x140e5ecb0 symbol=InitScriptSignature_140E5ECB0 status=cleaned name=InitScriptSignature subsys=server_and_world
extern "C" DECOMP_NOINLINE void InitScriptSignature_140E5ECB0(Entry* entry)
{
    entry->type = 0;
    entry->args.growth = 1;
    Arguments& args = entry->args;
    Reserve_140317430(&args, 13);
    Append(args, 3);
    Append(args, 13);
    Append(args, 13);
    Append(args, 1);
    Append(args, 1);
    Append(args, 1);
    Append(args, 1);
    Append(args, 5);
    Append(args, 3);
    Append(args, 1);
    Append(args, 5);
    Append(args, 5);
    Append(args, 34);
}
} // namespace src_u21

// --- Merged from sw4_soundscape_files_large.cpp ---
namespace src_u22 {
// Server add soundscape file.

namespace SoundscapeFiles
{
struct System
{
    virtual void Slot0();
    virtual void* Alloc(int);
    virtual void Free(void*);
    virtual int Symbol(const char*, bool);
    virtual const char* GetName(int);
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual int GetSymbol(int*, const char*, bool);
};
extern "C" byte g_KeyValues_141F105C0[];

struct Key
{
    unsigned symbol : 24;
    unsigned nameLow : 8;
    void* string;
    void* wideString;
    void* value;
    byte reserved[8];
    union
    {
        int flags;
        struct { byte type, options; u16 nameHigh; };
    };
    Key* peer;
    static FORCEINLINE Key* Next(Key* key) { return key ? key->peer : nullptr; }
    Key* child;
    Key* chain;
    void* data;

    static void* operator new(size_t size) noexcept
    {
        return reinterpret_cast<System*>(g_KeyValues_141F105C0)->Alloc(int(size));
    }

    FORCEINLINE Key(const char* name)
    {
        symbol = 0;
        nameLow = 0;
        flags = 0;
        child = nullptr;
        peer = nullptr;
        chain = nullptr;
        string = nullptr;
        wideString = nullptr;
        value = nullptr;
        int id = -1;
        int exact = reinterpret_cast<System*>(g_KeyValues_141F105C0)->GetSymbol(&id, name, true);
        symbol = id;
        nameLow = exact;
        nameHigh = exact >> 8;
    }
};

struct Soundscapes
{
    byte pad[0x18];
    void* map;
    int count;
};
struct Variable
{
    byte pad[0x48];
    Variable* parent;
    byte reserved[0x1c];
    int value;
};
extern Variable* debug_14D4ECBE8;
extern byte* fileSystem_14D4ECC48;
extern const char* Find_14119E548(const char*, const char*);
extern void Insert_1401B4CB0(void*, const char*, const int&);
extern void Destroy_140473210(Key*);

static FORCEINLINE const char* Name(Key* key)
{
    return reinterpret_cast<System*>(g_KeyValues_141F105C0)->GetName((key->nameHigh << 8) | key->nameLow);
}
}
using namespace SoundscapeFiles;

// @decomp va=0x140e0a040 symbol=AddSoundscapeFile_140E0A040 status=cleaned name=AddSoundscapeFile subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddSoundscapeFile_140E0A040(Soundscapes* self, const char* file)
{
    Key* root = new Key(file);
    using Load = bool (*)(byte*, Key*, int, const char*, const char*);
    if ((*reinterpret_cast<Load**>(fileSystem_14D4ECC48))[65](fileSystem_14D4ECC48, root, 2, file, "GAME"))
    {
        for (Key* key = root; key; key = key->peer)
        {
            if (!key->child)
                continue;
            if (debug_14D4ECBE8->parent->value)
                Find_14119E548(Name(key), "{");
            const char* name = Name(key);
            int index = self->count;
            Insert_1401B4CB0(self->map, name, index);
            ++self->count;
        }
    }
    if (root)
    {
        Destroy_140473210(root);
        reinterpret_cast<System*>(g_KeyValues_141F105C0)->Free(root);
    }
}
} // namespace src_u22

// --- Merged from sw4_soundscape_flush_large.cpp ---
namespace src_u23 {
// Server soundscape flush.

namespace FlushSoundscapes
{
struct Globals
{
    u8 reserved[0x34];
    int maxPlayers;
    int clientCount;
    u8 reserved2[0x3c];
    u8* data;
};
extern "C" Globals* g_globals_14D4EC368;
static FORCEINLINE u8* GetPlayer(Globals* globals, int index)
{
    if (index > 0)
    {
        byte* player = nullptr;
        if (index <= globals->maxPlayers)
        {
            if (short(index) == -1)
                return nullptr;
            player = reinterpret_cast<byte**>(globals->data + 0x3c040)[short(index)];
            if (!player || *reinterpret_cast<int*>(player + 0x6300) == 2)
                return nullptr;
        }
        return player;
    }
    return nullptr;
}

extern int commandClient_14D4ECBF4;
extern byte* engine_14D4EC388;
extern byte system_1427B6EB0[];
extern byte* scripts_1427B6EC8;
extern int count_1427B6ED0;
extern void Clear_1401B4DE0(byte*);
extern bool Reload_140E0A230(byte*);

static FORCEINLINE bool Dedicated()
{
    using Query = bool (*)(byte*);
    return (*reinterpret_cast<Query**>(engine_14D4EC388))[3](engine_14D4EC388);
}

static FORCEINLINE void Flush(byte* player)
{
    using ClientCommand = void (*)(byte*, int, const char*, ...);
    (*reinterpret_cast<ClientCommand**>(engine_14D4EC388))[26](engine_14D4EC388,
        *reinterpret_cast<short*>(player + 0x58), "cl_soundscape_flush\n");
}
}
using namespace FlushSoundscapes;

// @decomp va=0x140e09c80 symbol=SoundscapeFlush_140E09C80 status=cleaned name=SoundscapeFlush subsys=server_and_world
extern "C" DECOMP_NOINLINE void SoundscapeFlush_140E09C80()
{
    byte* player = GetPlayer(g_globals_14D4EC368, commandClient_14D4ECBF4 + 1);
    using IsPlayer = bool (*)(byte*);
    if (!player || !(*reinterpret_cast<IsPlayer**>(player))[93](player))
        player = nullptr;

    if (Dedicated())
    {
        if (player)
            return;
    }
    else if (!player || player != (Dedicated() ? nullptr : GetPlayer(g_globals_14D4EC368, 1)))
        return;

    count_1427B6ED0 = 0;
    Clear_1401B4DE0(scripts_1427B6EC8);
    Reload_140E0A230(system_1427B6EB0);
    if (Dedicated())
    {
        for (int i = 1; i <= g_globals_14D4EC368->maxPlayers; ++i)
        {
            if (byte* client = GetPlayer(g_globals_14D4EC368, i))
                Flush(client);
        }
    }
    else
        Flush(player);
}
} // namespace src_u23
