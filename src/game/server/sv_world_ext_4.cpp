// Consolidated Source Engine decompilation unit.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>

// --- Merged from sw3_ammo_capacity_large.cpp ---
namespace src_u0 {
// Server ammo pool set capacity.
namespace PlayerAmmo
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x5e70 - 0x5a];
    int capacity;
    void Set(int value)
    {
        if (capacity != value)
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            capacity = value;
        }
    }
};
extern void Warning_1408DDB70(const char*, ...);
}
using namespace PlayerAmmo;

// @decomp va=0x140dc58c0 symbol=AmmoPool_SetCapacity status=cleaned name=AmmoPool_SetCapacity subsys=server_and_world
extern "C" void AmmoPool_SetCapacity(Player* self, int capacity)
{
    if (capacity < 0)
    {
        Warning_1408DDB70("AmmoPool_SetCapacity: Cannot set a negative ammo pool capacity.");
        self->Set(0);
        return;
    }
    int bits = 0;
    for (unsigned value = capacity; value; value >>= 1)
        ++bits;
    if (bits > 16)
    {
        Warning_1408DDB70("AmmoPool_SetCapacity: capacity (%d) exceeded PLAYER_AMMO_POOL_CAPACITY_BITS\n", capacity);
        self->Set(65535);
        return;
    }
    self->Set(capacity);
}
} // namespace src_u0

// --- Merged from sw3_bone_follower_large.cpp ---
namespace src_u1 {
// Server CBoneFollower helper: add bone follower shape.
namespace BoneFollower
{
struct Entity;
struct Entry { Entity* entity; unsigned serial; char gap[0x30 - 0xc]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Vector { float x, y, z; };
struct Shape
{
    int type;
    unsigned data, indices, geometry;
    Vector center;
    float radius;
};
struct CollisionData
{
    int vertices, planes, edges, count;
    Shape shapes[1];
};
struct Bone { char pad[0xb4]; int shape; };
struct Studio
{
    char pad[0xa4];
    int boneOffset;
    char gap[0x214 - 0xa8];
    int collisionOffset;
    Bone* Bones() { return reinterpret_cast<Bone*>(reinterpret_cast<char*>(this) + boneOffset); }
};
struct Header { void* methods; Studio* studio; };
struct Entity
{
    char pad[0xde];
    short model;
    char gap[0xfd8 - 0xe0];
    Header* header;
};
struct ModelInfo
{
    struct Methods { void* reserved; void* (*GetModel)(ModelInfo*, int); };
    Methods* methods;
};
struct Follower
{
    char pad[0x10];
    void* user;
    char gap[0x328 - 0x18];
    char collision[0x78];
    Handle owner;
    char gap2[0xb14 - 0x3a4];
    int bone;
};
struct ShapeInfo
{
    char *data, *planes, *geometry, *indices, *vertices, *edges;
    int type, flags;
    Vector center;
    float radius;
};
struct Matrix { float transform[3][4]; };
extern ModelInfo* modelinfo_14D4EC360;
extern void LoadHeader_140B4F170(Entity*);
extern Matrix* GetTransform_140B72D70(void*, Matrix*);
extern void AddShape_1402DCBF0(void*, ShapeInfo*, Matrix*, void*, int);
}
using namespace BoneFollower;

// @decomp va=0x140d7c050 symbol=AddBoneFollowerShape status=cleaned name=CBoneFollower::vfunc_10 subsys=server_and_world
extern "C" void AddBoneFollowerShape(Follower* self, void* output)
{
    Entity* entity = self->owner.Get();
    if (!entity->header && modelinfo_14D4EC360->methods->GetModel(modelinfo_14D4EC360, entity->model))
        LoadHeader_140B4F170(entity);
    Header* header = entity->header;
    if (!header || !header->studio)
        header = nullptr;
    Studio* studio = header->studio;
    if (!studio->collisionOffset)
        return;
    int index = studio->Bones()[self->bone].shape;
    if (index < 0)
        return;
    char* base = reinterpret_cast<char*>(studio) + studio->collisionOffset;
    CollisionData* collision = reinterpret_cast<CollisionData*>(base);
    Shape& shape = collision->shapes[index];
    ShapeInfo info;
    info.data = base + shape.data;
    info.planes = base + collision->planes;
    info.geometry = base + shape.geometry;
    info.indices = base + shape.indices;
    info.vertices = base + collision->vertices;
    info.edges = base + collision->edges;
    info.type = shape.type;
    info.flags = 0;
    info.center = shape.center;
    info.radius = shape.radius;
    Matrix matrix;
    AddShape_1402DCBF0(output, &info, GetTransform_140B72D70(self->collision, &matrix), self->user, 0);
}
} // namespace src_u1

// --- Merged from sw3_breakable_bounce_large.cpp ---
namespace src_u2 {
// Server breakable bounce.
namespace BreakSound
{
struct Vector { float x, y, z; };
struct Entity
{
    char gap[0x58];
    short index;
    char gap2[0x230-0x5a];
    unsigned flags, state;
    char gap3[0x3b8-0x238];
    void* object;
    char gap4[0x3dc-0x3c0];
    Vector velocity;
    char gap5[0x560-0x3e8];
    Vector angles;
    char gap6[0x11f4-0x56c];
    int material;
};
struct Random
{
    struct Methods { void* pad[3]; int (*Int)(Random*, int, int); };
    Methods* methods;
};
struct Edicts { char gap[0x3c040]; void* entries[65536]; };
struct Globals { char gap[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
extern Random g_Random_14241D000;
extern Vector g_Zero_167215070;
extern void Calc_140D00F10(Entity*);
extern __declspec(noalias) void SetVelocity_140D01D90(Entity*, const Vector&);
extern __declspec(noalias) void SetAngles_140D02300(Entity*, const Vector&);
extern __declspec(noalias) void SetAngularVelocity_140D026B0(Entity*, const Vector&);
extern void Prepare_140B38820(Entity*);
extern void EmitSound_14103EAB0(void*, const char*);
}
using namespace BreakSound;

// @decomp va=0x140d634c0 symbol=BreakableBounce status=cleaned name=BreakableBounce subsys=server_and_world
extern "C" void BreakableBounce(Entity* self)
{
    if (self->object)
        return;
    if (self->state & 1)
    {
        unsigned char dirty = self->flags >> 12;
        _ReadWriteBarrier();
        if (dirty & 1)
            Calc_140D00F10(self);
        Vector velocity = {self->velocity.x * 0.9f, self->velocity.y * 0.9f, self->velocity.z * 0.9f};
        SetVelocity_140D01D90(self, velocity);
        velocity = self->angles;
        velocity.x = velocity.z = 0;
        SetAngles_140D02300(self, velocity);
        SetAngularVelocity_140D026B0(self, g_Zero_167215070);
        return;
    }
    if (self->material == 10 || g_Random_14241D000.methods->Int(&g_Random_14241D000, 0, 2))
        return;
    Prepare_140B38820(self);
    const char* name;
    short index = self->index;
    switch (self->material)
    {
    case 1: name = "Breakable.MatWood"; break;
    case 3: name = "Breakable.MatFlesh"; break;
    case 6: name = "Breakable.Computer"; break;
    case 0: case 7: name = "Breakable.MatGlass"; break;
    case 2: case 9: name = "Breakable.MatMetal"; break;
    case 4: case 8: name = "Breakable.MatConcrete"; break;
    default: name = nullptr; break;
    }
    EmitSound_14103EAB0(index == -1 ? nullptr : gpGlobals_14D4EC368->edicts->entries[index], name);
}
} // namespace src_u2

// --- Merged from sw3_brush_large.cpp ---
namespace src_u3 {
// Server CTriggerBrush helpers: brush start touch and brush end touch.
namespace BrushSignals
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
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace BrushSignals;


struct Entry { Entity* entity; unsigned serial; char reserved[36]; };
extern Entry g_Entries_14241F1A8[];
struct BrushSignals::Entity
{
    void** methods;
    char pad[0x310 - 8];
    unsigned parent;
    char gap[0xb10 - 0x314];
    Output start, end, use;
    int filter;
    int dontMessageParent;

    __forceinline Entity* Parent() const
    {
        if (parent == ~0u)
            return nullptr;
        const Entry& entry = g_Entries_14241F1A8[static_cast<unsigned short>(parent)];
        return entry.serial == (parent >> 16) ? entry.entity : nullptr;
    }
};
extern bool PassesFilter_140D6B530(Entity*, Entity*, int);
extern void StartTouch_140CF88F0(Entity*, Entity*);

// @decomp va=0x140d6b360 symbol=BrushStartTouch status=cleaned name=CTriggerBrush::vfunc_129 subsys=server_and_world
extern "C" void BrushStartTouch(Entity* self, Entity* other)
{
    if (PassesFilter_140D6B530(self, other, self->filter) && !(self->filter & 8))
    {
        Variant value;
        Fire_140D0D140(&self->start, value, other, self, 0.0f);
        if (!self->dontMessageParent)
            StartTouch_140CF88F0(self, other);
    }
}

// @decomp va=0x140d6b400 symbol=BrushEndTouch status=cleaned name=CTriggerBrush::vfunc_131 subsys=server_and_world
extern "C" void BrushEndTouch(Entity* self, Entity* other)
{
    if (PassesFilter_140D6B530(self, other, self->filter) && !(self->filter & 8))
    {
        Variant value;
        Fire_140D0D140(&self->end, value, other, self, 0.0f);
        if (!self->dontMessageParent && self->Parent())
        {
            using EndTouch = void (*)(Entity*, Entity*);
            Entity* parent = self->Parent();
            reinterpret_cast<EndTouch>(parent->methods[0x418 / 8])(parent, other);
        }
    }
}
} // namespace src_u3

// --- Merged from sw3_button_large.cpp ---
namespace src_u4 {
// Server fire button change.
namespace OperatorSignals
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
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace OperatorSignals;


struct OperatorSignals::Entity { char pad[0x11dc]; int buttons; };

// @decomp va=0x140d626f0 symbol=FireButtonChange status=cleaned name=FireButtonChange subsys=server_and_world
extern "C" void FireButtonChange(Entity* self, Entity* activator, int changed, int mask,
    Output* released, Output* pressed)
{
    if (changed & mask)
    {
        if (self->buttons & mask)
        {
            Variant value;
            Fire_140D0D140(pressed, value, activator, self, 0.0f);
        }
        else
        {
            Variant value;
            Fire_140D0D140(released, value, activator, self, 0.0f);
        }
    }
}
} // namespace src_u4

// --- Merged from sw3_clear_effects_large.cpp ---
namespace src_u5 {
// Server clear player effects.
namespace ServerEffects
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Collision { char pad[0x28]; unsigned flags; };
struct Player
{
    struct Methods { void* pad[223]; void (*Changed)(Player*, unsigned*); };
    Methods* methods;
    char pad[0x58 - 8];
    short index;
    char gap[0xc8 - 0x5a];
    unsigned effects;
    char gap2[0xd8 - 0xcc];
    unsigned state;
    char gap3[0x234 - 0xdc];
    unsigned flags;
    char gap4[0x328 - 0x238];
    Collision collision;
    char gap5[0x4a8 - 0x354];
    unsigned count;
    void Set(unsigned& field, unsigned value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            field = value;
        }
    }
};
extern void SetSolidFlags_140B72A90(Collision*, unsigned);
extern void Update_140D649B0(Player*);
inline void RemoveSolidFlags(Collision* collision, unsigned flags)
{
    SetSolidFlags_140B72A90(collision, collision->flags & ~flags);
}
}
using namespace ServerEffects;

// @decomp va=0x140dc65e0 symbol=ClearPlayerEffects status=cleaned name=ClearPlayerEffects subsys=server_and_world
extern "C" void ClearPlayerEffects(Player* self)
{
    RemoveSolidFlags(&self->collision, 4);
    if (self->effects & 32)
        self->Set(self->effects, self->effects & ~32u);
    _InterlockedAnd16(&gpGlobals_14D4EC368->edicts->flags[self->index], ~64);
    Update_140D649B0(self);
    if (self->effects & 4)
        self->Set(self->effects, self->effects & ~4u);
    if (self->count)
        self->Set(self->count, self->count - 1);
    unsigned flags = self->flags & ~0x8000u;
    if (self->flags != flags)
    {
        self->methods->Changed(self, &self->flags);
        self->flags = flags;
    }
    self->Set(self->state, self->state & ~0x100u);
}
} // namespace src_u5

// --- Merged from sw3_client_connection_large.cpp ---
namespace src_u6 {
// Server CServerGameClients helper: update client connection.
namespace ClientConnection
{
struct Edicts { char pad[0x40]; short flags[65536]; char gap[0x1c000]; void* entities[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x594 - 0x5a];
    int state;
    char gap2[0x6d24 - 0x598];
    bool pending;
};
struct Engine
{
    struct Methods
    {
        void* pad[62];
        void (*Notify)(Engine*, int);
        void* gap[77];
        void (*Restore)(Engine*, short, int);
    };
    Methods* methods;
};
extern Engine* engine_14D4EC388;
extern char g_BaseEntity_142895798, g_Player_142899260;
extern Player* Cast_14119FA5C(void*, int, void*, void*, int);
extern void Init_140DC0080(Player*);
extern void Update_140E39180(Player*);
extern void Reset_140DC7F40(Player*, int, int, int);
extern void Finish_140BEDD40(Player*);
extern void Notify_140D55D30();
}
using namespace ClientConnection;

// @decomp va=0x140d5ee50 symbol=UpdateClientConnection status=cleaned name=CServerGameClients::vfunc_2 subsys=server_and_world
extern "C" void UpdateClientConnection(void*, short index, bool restore)
{
    void* entity = index == -1 ? nullptr : gpGlobals_14D4EC368->edicts->entities[index];
    Player* player = Cast_14119FA5C(entity, 0, &g_BaseEntity_142895798, &g_Player_142899260, 0);
    if (restore)
        engine_14D4EC388->methods->Restore(engine_14D4EC388, index, player->state);
    else
    {
        Init_140DC0080(player);
        Update_140E39180(player);
        engine_14D4EC388->methods->Notify(engine_14D4EC388, player->index - 1);
        Reset_140DC7F40(player, 0, 0, 0);
        if (player->pending)
            Finish_140BEDD40(player);
        engine_14D4EC388->methods->Notify(engine_14D4EC388, player->index - 1);
    }
    Notify_140D55D30();
}
} // namespace src_u6

// --- Merged from sw3_client_info_large.cpp ---
namespace src_u7 {
// Server CServerGameClients helper: set client info.
namespace GameClients
{
struct Edicts { char pad[0x40]; short flags[65536]; char gap[0x1c000]; void* entities[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x5ee8 - 0x5a];
    unsigned __int64 id;
    bool active;
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
extern char g_BaseEntity_142895798, g_Player_142899260;
extern Player* Cast_14119FA5C(void*, int, void*, void*, int);
}
using namespace GameClients;

// @decomp va=0x140d5fad0 symbol=SetClientInfo status=cleaned name=CServerGameClients::vfunc_12 subsys=server_and_world
extern "C" void SetClientInfo(void*, short index, bool active, unsigned __int64 id)
{
    void* entity = index == -1 ? nullptr : gpGlobals_14D4EC368->edicts->entities[index];
    Player* player = Cast_14119FA5C(entity, 0, &g_BaseEntity_142895798, &g_Player_142899260, 0);
    if (player->id != id)
    {
        player->Changed();
        player->id = id;
    }
    if (player->active != active)
    {
        player->Changed();
        player->active = active;
    }
}
} // namespace src_u7

// --- Merged from sw3_client_labels_large.cpp ---
namespace src_u8 {
// Server CServerGameDLL helper: set client labels.
namespace ClientNames
{
struct Edicts { char pad[0x40]; short flags[65536]; char gap[0x1c000]; void* entities[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
extern void Copy_1411BD6D0(char*, const char*, int);
template<int Offset>
struct Label
{
    char value[8];
    __forceinline void Set(const char* text)
    {
        short index = *reinterpret_cast<short*>(reinterpret_cast<char*>(this) - Offset + 0x58);
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
        Copy_1411BD6D0(value, text, 8);
        value[7] = 0;
    }
};
struct Player
{
    struct Methods { void* pad[93]; bool (*IsPlayer)(Player*); };
    Methods* methods;
    char pad[0x58 - 8];
    short index;
    char gap[0x5e75 - 0x5a];
    Label<0x5e75> primary;
    char gap2[0x38];
    Label<0x5eb5> secondary;
    char gap3[8];
    Label<0x5ec5> label;
    char gap4[0x18];
    unsigned char active;
    char gap5[0x60d8 - 0x5ee6];
    int mode;
    char gap6[0x626c - 0x60dc];
    float time;
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
    __forceinline void SetActive(unsigned char value)
    {
        if (active != value)
        {
            Changed();
            active = value;
        }
    }
};
}
using namespace ClientNames;

// @decomp va=0x140d58ee0 symbol=SetClientLabels status=cleaned name=CServerGameDLL::vfunc_56 subsys=server_and_world
extern "C" void SetClientLabels(void*, short index, int mode, const char* secondary,
    const char* primary, unsigned char active, float time, const char* label)
{
    if (index == 0 || index == -1)
        return;
    Player* entity = static_cast<Player*>(gpGlobals_14D4EC368->edicts->entities[index]);
    if (!entity)
        return;
    Player* player = entity->methods->IsPlayer(entity) ? entity : nullptr;
    player->mode = mode;
    if (mode)
    {
        player->primary.Set(primary);
        player->secondary.Set(secondary);
        player->SetActive(active);
    }
    else
    {
        player->primary.Set("");
        player->secondary.Set("");
        player->SetActive(0);
    }
    player->label.Set(label);
    player->time = time;
}
} // namespace src_u8

// --- Merged from sw3_collect_large.cpp ---
namespace src_u9 {
// Server collect hierarchy.

namespace HierarchyList
{
struct Entity;
struct Entry { Entity* entity; unsigned serial; char reserved[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    FORCEINLINE Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        int index = value == ~0u ? 65535 : int(value & 65535);
        const Entry& entry = g_Entries_14241F1A8[index];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Entity
{
    void** methods;
    Handle handle;
    char pad[0xe8 - 12];
    int local, inherited, total;
    char gap[0x234 - 0xf4];
    unsigned flags;
    char reserved[0x310 - 0x238];
    Handle parent, child, next;
};

struct EntityList
{
    Entity** data;
    s64 capacity;
    s64 growth;
    int size;
};
extern void Grow_1406B65D0(EntityList*, s64);
}
using namespace HierarchyList;

// @decomp va=0x140d657b0 symbol=CollectHierarchy status=cleaned name=CollectHierarchy subsys=server_and_world
extern "C" DECOMP_NOINLINE void CollectHierarchy(Entity* entity, EntityList* list)
{
    if (entity)
    {
        int index = list->size;
        s64 extra = s64(index + 1) - list->capacity;
        if (extra > 0)
            Grow_1406B65D0(list, extra);
        ++list->size;
        list->data[index] = entity;
        CollectHierarchy(entity->child.Get(), list);
        CollectHierarchy(entity->next.Get(), list);
        return;
    }
}
} // namespace src_u9

// --- Merged from sw3_construct_particle_system_large.cpp ---
namespace src_u10 {
// Server construct particle system.
namespace ParticleCreation
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Collision { char pad[0x28]; unsigned flags; };
struct System
{
    void* methods;
    char gap[0x50];
    short index;
    char gap2[0xe8 - 0x5a];
    int group;
    char gap3[0x328 - 0xec];
    Collision collision;
    char gap4[0xae8 - 0x354];
    __int64 realms;
    char gap5[0xb11 - 0xaf0];
    bool pending;
    char gap6[0xb20 - 0xb12];
    unsigned char active, forceAlways;
    int stopType, effect;
    float start;
    unsigned char skybox, killForReplay;
    char gap7[0xb9c - 0xb32];
    int handles[5];
    int attachmentTypes[5];
    char gap8[8];
    int parentType, attachmentIndex;
    template<class T>
    __forceinline void Set(T& field, T value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};

extern void Construct_140CE3770(System*, bool);
extern void* g_ParticleMethods_14151F250[];
extern void SetFlags_140B72A90(Collision*, unsigned);
extern void Init_140B75090(Collision*);
extern void Update_140B74D70(Collision*);
extern void GroupChanged_140D649B0(System*);
extern bool g_DefaultActive_14D4EBF4D;
}
using namespace ParticleCreation;

// @decomp va=0x140d73c40 symbol=ConstructParticleSystem status=cleaned name=ConstructParticleSystem subsys=server_and_world
extern "C" System* ConstructParticleSystem(System* self)
{
    Construct_140CE3770(self, false);
    self->pending = false;
    self->methods = g_ParticleMethods_14151F250;
    self->start = 0;
    for (int i = 0; i < 5; ++i)
        self->handles[i] = -1;
    self->Set(self->forceAlways, (unsigned char)0);
    self->Set(self->stopType, 2);
    for (int i = 0; i < 5; ++i)
    {
        self->Changed();
        self->attachmentTypes[i] = -1;
    }
    self->Set(self->attachmentIndex, 0);
    self->Set(self->killForReplay, (unsigned char)1);
    SetFlags_140B72A90(&self->collision, self->collision.flags | 0x4000);
    Init_140B75090(&self->collision);
    Update_140B74D70(&self->collision);
    if (self->group != 2)
    {
        self->group = 2;
        GroupChanged_140D649B0(self);
    }
    self->Set(self->parentType, -1);
    self->Set(self->effect, -1);
    if (g_DefaultActive_14D4EBF4D)
    {
        self->Set(self->active, (unsigned char)1);
        self->Set(self->parentType, 7);
        self->Set(self->realms, 1LL);
    }
    return self;
}
} // namespace src_u10

// --- Merged from sw3_death_large.cpp ---
namespace src_u11 {
// Server CPlayer player death sound.
namespace DeathSound
{
struct Angles { float pitch, yaw, roll; };
struct Player
{
    char pad[0x38];
    void (*think)();
    char gap[0x560 - 0x40];
    Angles localAngles;
    char extra[0x6264 - 0x56c];
    int flags;
};
struct Globals { char pad[16]; float time; };
extern Globals* gpGlobals_14D4EC368;
extern __declspec(noalias) void InitDamage_140C37840(void*);
extern void Emit_14103EAB0(Player*, const char*);
extern __declspec(noalias) void SetLocalAngles_140D02300(Player*, const Angles&);
extern void DeathThink_140DBC2C0();
extern __declspec(noalias) void SetNextThink_140B5CEC0(Player*, float, const char*);
}
using namespace DeathSound;

// @decomp va=0x140dbb7e0 symbol=PlayerDeathSound status=cleaned name=CPlayer::vfunc_357 subsys=server_and_world
extern "C" void PlayerDeathSound(Player* player)
{
    {
        char damage[128];
        InitDamage_140C37840(damage);
        Emit_14103EAB0(player, !(player->flags & 16) ? "Player.Death" : "Player.FallGib");
        Angles angles = player->localAngles;
        angles.pitch = angles.roll = 0;
        SetLocalAngles_140D02300(player, angles);
    }
    player->think = DeathThink_140DBC2C0;
    SetNextThink_140B5CEC0(player, gpGlobals_14D4EC368->time + 0.1f, nullptr);
}
} // namespace src_u11

// --- Merged from sw3_destroy_simulationowner_large.cpp ---
namespace src_u12 {
// Server destroy simulation owner.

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
struct SimulationOwner
{
    void* methods;
    byte reserved[0x66c8];
    Vector vectors[2];
};
extern "C" void DestroyOutput_140D0D0C0(void*);
extern "C" __declspec(dllimport) void DeleteCriticalSection(void*);
extern "C" void DestroyBase_140EB8230(void*);
}

// @decomp va=0x140d85af0 symbol=DestroySimulationOwner_140D85AF0 status=cleaned name=DestroySimulationOwner subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroySimulationOwner_140D85AF0(SimulationOwner* self)
{
    DestroyOutput_140D0D0C0(reinterpret_cast<byte*>(self) + 0x6718);
    self->vectors[1].Shutdown();
    self->vectors[0].Shutdown();
    DeleteCriticalSection(reinterpret_cast<byte*>(self) + 0x6680);
    DestroyBase_140EB8230(self);
}
} // namespace src_u12

// --- Merged from sw3_destroy_vectorowner_large.cpp ---
namespace src_u13 {
// Server destroy vector owner.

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
struct VectorOwner
{
    void* methods;
    Vector vectors[3];
};
extern "C" byte g_Methods_1414DA7E0[];
extern "C" byte g_Methods_1414D92F8[];
extern "C" void Unregister_140BBF470(void*);
}

// @decomp va=0x140d76fa0 symbol=DestroyVectorOwner_140D76FA0 status=cleaned name=DestroyVectorOwner subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_140D76FA0(VectorOwner* self)
{
    self->vectors[2].Shutdown();
    self->vectors[1].Shutdown();
    self->vectors[0].Shutdown();
    self->methods = g_Methods_1414DA7E0;
    Unregister_140BBF470(self);
    self->methods = g_Methods_1414D92F8;
    Unregister_140BBF470(self);
}
} // namespace src_u13

// --- Merged from sw3_enable_brush_large.cpp ---
namespace src_u14 {
// Server enable brush.
namespace BrushVisibility
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Collision { char pad[0x28]; unsigned flags; };
struct Physics
{
    struct Methods
    {
        void* pad[2];
        bool (*IsMoveable)(Physics*);
        void* gap[6];
        void (*EnableCollisions)(Physics*, bool);
        void* gap2[13];
        void (*Wake)(Physics*);
    };
    Methods* methods;
};
struct Brush
{
    struct Methods { void* pad[223]; void (*Changed)(Brush*, unsigned*); };
    Methods* methods;
    char pad[0x58 - 8];
    short index;
    char gap[0xc8 - 0x5a];
    unsigned effects;
    char gap2[0xd8 - 0xcc];
    unsigned state;
    char gap3[0x234 - 0xdc];
    unsigned flags;
    char gap4[0x328 - 0x238];
    Collision collision;
    char gap5[0x3b8 - 0x354];
    Physics* physics;
    char gap6[0xb10 - 0x3c0];
    int solidity;
    int disabled;
    void Set(unsigned& field, unsigned value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            field = value;
        }
    }
};
extern void SetSolidFlags_140B72A90(Collision*, unsigned);
extern void Update_140D649B0(Brush*);
inline void RemoveSolidFlags(Collision* collision, unsigned flags)
{
    SetSolidFlags_140B72A90(collision, collision->flags & ~flags);
}
}
using namespace BrushVisibility;

// @decomp va=0x140d6ad00 symbol=EnableBrush status=cleaned name=EnableBrush subsys=server_and_world
extern "C" void EnableBrush(Brush* self)
{
    if (static_cast<unsigned char>(~(self->effects >> 5)) & 1)
        return;
    if (self->solidity != 1)
        RemoveSolidFlags(&self->collision, 4);
    if (self->effects & 32)
        self->Set(self->effects, self->effects & ~32u);
    _InterlockedAnd16(&gpGlobals_14D4EC368->edicts->flags[self->index], ~64);
    Update_140D649B0(self);
    Physics* obj = self->physics;
    if (obj)
    {
        obj->methods->EnableCollisions(obj, true);
        if (obj->methods->IsMoveable(obj))
            obj->methods->Wake(obj);
    }
    self->disabled = 0;
}
} // namespace src_u14

// --- Merged from sw3_finish_push_large.cpp ---
namespace src_u15 {
// Server finish push.
namespace PhysicsPush
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern Allocator* g_Allocator_14D40B538;
extern Allocator* GetAllocator_140462930();
extern void Error_140464C60(const char*, ...);
struct Vector { float x, y, z; };
struct Entity
{
    struct Methods
    {
        void* pad[0x230/8];
        bool (*IsNPC)(Entity*);
        void* gap[(0x5b0-0x238)/8];
        void (*Simulate)(Entity*, float);
    };
    Methods* methods;
    char gap[0x234-8];
    unsigned flags;
    char gap2[0x5c68-0x238];
    float time;
};
inline Entity* ToNPC(Entity* entity)
{
    return entity->methods->IsNPC(entity) ? entity : nullptr;
}
struct Pusher { Entity* entity; void* object; __int64 state; };
struct Pushed
{
    Entity* entity;
    Vector origin;
    char gap[12];
    char trace[0x60];
    Entity* hit;
    char gap2[0x1a1-0x88];
    bool blocked;
    char gap3[14];
};
template<typename T>
struct List
{
    T* data;
    __int64 capacity, growth;
    int size;
    void EnsureCapacity(__int64 requested)
    {
        if (capacity < requested)
        {
            if (growth < 0)
                Error_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", requested, capacity);
            capacity = requested;
            if (data)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = GetAllocator_140462930();
                data = static_cast<T*>(g_Allocator_14D40B538->Realloc(data, capacity * sizeof(T)));
            }
            else
            {
                size_t bytes = capacity * sizeof(T);
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = GetAllocator_140462930();
                data = static_cast<T*>(g_Allocator_14D40B538->Alloc(bytes));
            }
        }
    }
};
struct Manager
{
    struct Methods { void* pad[2]; void (*Rotate)(Manager*, Entity*, const Vector&); };
    Methods* methods;
    List<Pusher> pushers;
    List<Pushed> pushed;
    int current;
};
struct Globals { char pad[16]; float time; char gap[28]; float interval; };
extern Globals* gpGlobals_14D4EC368;
extern Manager g_Manager_1423CADC0;
extern List<Pusher> g_History_1423CAE30;
extern void Move_140B5E900(Entity*, const Vector&);
extern void Impact_140BCCF40(Entity*, Entity*, void*);
}
using namespace PhysicsPush;

// @decomp va=0x140d7ee50 symbol=FinishPush status=cleaned name=FinishPush subsys=server_and_world
extern "C" void FinishPush(Manager*, bool rotate, const Vector& angles)
{
    Manager& manager = g_Manager_1423CADC0;
    int old = g_History_1423CAE30.size;
    int count = manager.pushers.size;
    g_History_1423CAE30.EnsureCapacity(old + count);
    g_History_1423CAE30.size += count;
    for (int i = 0; i < count; ++i)
        g_History_1423CAE30.data[__int64(old) + i] = manager.pushers.data[i];
    for (int i = manager.pushed.size - 1; i >= 0; --i)
    {
        Pushed& item = manager.pushed.data[i];
        Entity* entity = item.entity;
        Move_140B5E900(entity, item.origin);
        item.entity->methods->Simulate(item.entity, gpGlobals_14D4EC368->interval);
        Entity* npc = ToNPC(item.entity);
        if (item.blocked && npc)
            npc->time = gpGlobals_14D4EC368->time + 0.5f;
        if (item.hit && !((item.hit->flags | entity->flags) & 0x800000))
            Impact_140BCCF40(entity, item.hit, item.trace);
        if (rotate)
            manager.methods->Rotate(&manager, entity, angles);
    }
}

// @decomp va=0x140d7f0a0 symbol=GetPushBlocker_140D7F0A0 status=cleaned name=GetPushBlocker subsys=server_and_world
extern "C" DECOMP_NOINLINE Entity* GetPushBlocker_140D7F0A0()
{
    Manager& manager = g_Manager_1423CADC0;
    Pushed& item = manager.pushed.data[manager.current];
    if (item.hit)
    {
        unsigned hitFlags = item.hit->flags;
        unsigned flags;
        _addcarry_u32(0, item.entity->flags, 0, &flags);
        if (!(hitFlags & 0x800000) && !(flags & 0x800000))
            Impact_140BCCF40(item.entity, item.hit, item.trace);
    }
    return item.entity;
}
} // namespace src_u15

// --- Merged from sw3_gunship_spawn_large.cpp ---
namespace src_u16 {
// Server CNPC_Gunship helper: spawn gunship.
namespace GunshipSpawn
{
struct Ship
{
    struct Methods
    {
        void* pad[223];
        void (*Changed)(Ship*, unsigned*);
        void* gap[73];
        void (*Init)(Ship*);
        void* gap2[87];
        void (*Precache)(Ship*);
    };
    Methods* methods;
    char pad[0x234 - 8];
    unsigned flags;
    char gap[0x5bf8 - 0x238];
    unsigned capabilities;
    char gap2[0x5c28 - 0x5bfc];
    void* controller;
};
extern void Configure_140F11590(void*, int);
extern void Spawn_140D2C9B0(Ship*);
extern void SetMoveType_140CFA4A0(Ship*, int, int);
extern void SetBounds_140CAD950(Ship*, float, float, float);
}
using namespace GunshipSpawn;

// @decomp va=0x140d70540 symbol=SpawnGunship status=cleaned name=CNPC_Gunship::vfunc_23 subsys=server_and_world
extern "C" void SpawnGunship(Ship* self)
{
    self->capabilities |= 0x200984;
    Configure_140F11590(self->controller, 2);
    unsigned flags = self->flags | 0x400;
    _ReadWriteBarrier();
    if (self->flags != flags)
    {
        self->methods->Changed(self, &self->flags);
        self->flags = flags;
    }
    self->methods->Precache(self);
    Spawn_140D2C9B0(self);
    SetMoveType_140CFA4A0(self, 4, 0);
    SetBounds_140CAD950(self, 128, 128, 800);
    self->methods->Init(self);
}
} // namespace src_u16

// --- Merged from sw3_index_remove_large.cpp ---
namespace src_u17 {
// Server remove server index.

namespace ServerIndices
{
struct List { int* data; char pad[16]; int count; };
extern List g_Indices_165C55A70;
}
using namespace ServerIndices;

// @decomp va=0x140d856f0 symbol=RemoveServerIndex status=cleaned name=RemoveServerIndex subsys=server_and_world
extern "C" void RemoveServerIndex(void*, int index)
{
    List& list = g_Indices_165C55A70;
    long long move = list.count - index - 1;
    if (move > 0)
        memmove(&list.data[index], &list.data[index + 1], move * sizeof(int));
    --list.count;
}
} // namespace src_u17

// --- Merged from sw3_intermission_spawn_large.cpp ---
namespace src_u18 {
// Server CInfoIntermission helper: spawn intermission.
namespace IntermissionSpawn
{
struct Entity { char pad[0x328]; char collision[1]; };
struct Globals { char pad[16]; float time; };
extern Globals* gpGlobals_14D4EC368;
extern const float g_Angles_167215070[3];
extern void Spawn_140CFA810(Entity*);
extern void SetSolid_140B72690(void*, int);
extern void AddEffects_140B59DB0(Entity*, int);
extern void SetLocalAngles_140D02300(Entity*, const float*);
extern void SetNextThink_140B5CEC0(Entity*, float, const char*);
}
using namespace IntermissionSpawn;

// @decomp va=0x140d65b40 symbol=SpawnIntermission status=cleaned name=CInfoIntermission::vfunc_23 subsys=server_and_world
extern "C" void SpawnIntermission(Entity* self)
{
    Spawn_140CFA810(self);
    SetSolid_140B72690(self->collision, 0);
    SetSolid_140B72690(self->collision, 0);
    AddEffects_140B59DB0(self, 0x20);
    SetLocalAngles_140D02300(self, g_Angles_167215070);
    SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->time + 2.0f, nullptr);
}
} // namespace src_u18

// --- Merged from sw3_item_touch_large.cpp ---
namespace src_u19 {
// Server item touch.
namespace PickupSignals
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
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}
using namespace PickupSignals;


struct PickupSignals::Entity
{
    void** methods;
    char pad[0x30];
    void* think;
    char context[0x490 - 0x40];
    void* callback;
    char reserved[0x11f8 - 0x498];
    Output onPickup;
    Output onTouch;
    char extra[0x15b0 - 0x1248];
    bool blocked;
};
extern bool CanPickup_140D66730(Entity*, Entity*);
extern void FireEvent_140D0D600(Output*, Entity*, Entity*, float);
extern void ClearContext_140E37010(void*);

// @decomp va=0x140d66b00 symbol=ItemTouch status=cleaned name=ItemTouch subsys=server_and_world
extern "C" void ItemTouch(Entity* self, Entity* other)
{
    using IsPlayer = bool (*)(Entity*);
    using Pickup = bool (*)(Entity*, Entity*);
    if (reinterpret_cast<IsPlayer>(other->methods[0x2e8 / 8])(other) && CanPickup_140D66730(self, other))
    {
        Variant value;
        Fire_140D0D140(&self->onTouch, value, other, self, 0.0f);
        if (!other->blocked && reinterpret_cast<Pickup>(self->methods[0x988 / 8])(self, other))
        {
            FireEvent_140D0D600(&self->onPickup, other, self, 0.0f);
            self->callback = nullptr;
            self->think = nullptr;
            ClearContext_140E37010(self->context);
        }
    }
}
} // namespace src_u19

// --- Merged from sw3_link_flags_large.cpp ---
namespace src_u20 {
// Server set player link flags.
namespace LinkFlags
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Entity { void* methods; unsigned handle; char gap[0x58 - 0xc]; short index; };
struct Entry { Entity* entity; unsigned serial; char gap[0x30 - 0xc]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x310 - 0x5a];
    Handle target;
    char tail[0x6d44 - 0x314];
    unsigned char enabled, linked;
    void Set(unsigned char& field, unsigned char value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            field = value;
        }
    }
};
extern void Update_140DD4B30(Player*);
}
using namespace LinkFlags;

// @decomp va=0x140dd4800 symbol=SetPlayerLinkFlags status=cleaned name=SetPlayerLinkFlags subsys=server_and_world
extern "C" void SetPlayerLinkFlags(Player* self, int enabled)
{
    self->Set(self->enabled, static_cast<unsigned char>(enabled));
    if (static_cast<unsigned char>(enabled))
    {
        Update_140DD4B30(self);
        if (self->target.Get())
        {
            self->Set(self->linked, true);
            return;
        }
    }
    self->Set(self->linked, false);
}
} // namespace src_u20

// --- Merged from sw3_local_offset_large.cpp ---
namespace src_u21 {
// Server apply local offset.
namespace OffsetPosition
{
struct Vector { float x, y, z; };
struct Entity
{
    char pad[0x230];
    unsigned flags;
    char gap[0x450 - 0x234];
    Vector origin;
};
extern void CalcOrigin_140D00790(Entity*);
extern void Apply_140D80D50(Entity*, const Vector&, void*);
}
using namespace OffsetPosition;

// @decomp va=0x140d80cc0 symbol=ApplyLocalOffset status=cleaned name=ApplyLocalOffset subsys=server_and_world
extern "C" void ApplyLocalOffset(Entity* self, const Vector& delta, void* context)
{
    if (static_cast<unsigned char>(self->flags >> 11) & 1)
        CalcOrigin_140D00790(self);
    const Vector& p = self->origin;
    Vector target = { p.x + delta.x, p.y + delta.y, p.z + delta.z };
    Apply_140D80D50(self, target, context);
}
} // namespace src_u21

// --- Merged from sw3_materialize_large.cpp ---
namespace src_u22 {
// Server CHealthKit helper: materialize health kit.
namespace HealthKit
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Collision { char pad[0x28]; unsigned flags; };
struct Kit
{
    char pad[0x58];
    short index;
    char gap[0xc8 - 0x5a];
    unsigned effects;
    char gap2[0x490 - 0xcc];
    void (*touch)(Kit*, void*);
};
extern bool CreatePhysics_140D66340(Kit*);
extern void EmitSound_14103EAB0(Kit*, const char*);
extern void Update_140D649B0(Kit*);
extern void Touch_140D66B00(Kit*, void*);
}
using namespace HealthKit;

// @decomp va=0x140d66ca0 symbol=MaterializeHealthKit status=cleaned name=CHealthKit::vfunc_304 subsys=server_and_world
extern "C" void MaterializeHealthKit(Kit* self)
{
    CreatePhysics_140D66340(self);
    if (static_cast<unsigned char>(self->effects >> 5) & 1)
    {
        EmitSound_14103EAB0(self, "Item.Materialize");
        if (self->effects & 32)
        {
            unsigned value = self->effects & ~32u;
            if (self->effects != value)
            {
                if (self->index != -1)
                    _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[self->index], 0x200);
                self->effects = value;
            }
        }
        _InterlockedAnd16(&gpGlobals_14D4EC368->edicts->flags[self->index], ~64);
        Update_140D649B0(self);
    }
    self->touch = Touch_140D66B00;
}
} // namespace src_u22

// --- Merged from sw3_melee_large.cpp ---
namespace src_u23 {
// Server CNPC_MeleeOnly helper: melee only spawn.
namespace MeleeOnly
{
struct Actor
{
    void** methods;
    char pad[0x60];
    const char* model;
    char reserved[0x328 - 0x70];
    char collision[0x28];
    int solidFlags;
    char gap[0x5bf8 - 0x354];
    int capabilities;
    char extra[0x5e94 - 0x5bfc];
    int classification;
};
extern void SetModel_140B61AB0(Actor*, const char*);
extern void SetSolid_140B72690(void*, int);
extern void SetFlags_140B72A90(void*, int);
extern void SetMoveType_140CFA4A0(Actor*, int, int);
}
using namespace MeleeOnly;

// @decomp va=0x140d70930 symbol=MeleeOnlySpawn status=cleaned name=CNPC_MeleeOnly::vfunc_23 subsys=server_and_world
extern "C" void MeleeOnlySpawn(Actor* actor)
{
    using Method = void (*)(Actor*);
    reinterpret_cast<Method>(actor->methods[0xc0 / 8])(actor);
    SetModel_140B61AB0(actor, actor->model ? actor->model : "");
    SetSolid_140B72690(actor->collision, 11);
    SetFlags_140B72A90(actor->collision, actor->solidFlags | 0x10);
    SetMoveType_140CFA4A0(actor, 3, 0);
    actor->capabilities |= 0x5e463;
    actor->classification = 103;
    reinterpret_cast<Method>(actor->methods[0xc08 / 8])(actor);
}
} // namespace src_u23
