// @decomp-ltcg
// @decomp-flags /fp:precise
#include <intrin.h>
namespace MovieScreen
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x10]; float time; char gap[0x64]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector { float x, y, z; };

struct Entity;
struct Entry { Entity* entity; unsigned serial; char gap[36]; };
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

struct Collision
{
    char pad[16];
    Vector mins, maxs;
    int flags;
    unsigned char solid;
};
struct Entity
{
    struct Methods { void* pad[0x98/8]; void (*SetOwner)(Entity*, Entity*);
        void* gap[(0xf8-0xa0)/8];
        void (*Parent)(Entity*, Entity*, int);
        void* gap2[(0x3d8-0x100)/8];
        void (*SetTeam)(Entity*, int);
    };
    Methods* methods;
    unsigned handle;
    char gap[0x40 - 12];
    char network[0x18];
    short index;
    char gap2[0x78 - 0x5a];
    const char* name;
    char gap3[0x230 - 0x80];
    unsigned flags;
    char gap4[0x328 - 0x234];
    Collision collision;
    char gap5[0x450 - 0x358];
    Vector origin, angles;
    char gap6[0x578 - 0x468];
    unsigned key;
    Entity *prev, *next;
    int reserved, team;
    char gap7[0xb10-0x598];
    bool active;
    char gap8[0xb24-0xb11];
    int panel, attachment, unused, screenFlags;
    char gap9[0xd08-0xb34];
    int width, height, state;
    unsigned screen;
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

struct Engine
{
    struct Methods
    {
        void* pad[0xa8/8];
        void (*Failed)(Engine*);
        void* gap[(0x2e8 - 0xb0)/8];
        bool (*Check)(Engine*, const char*, bool);
    };
    Methods* methods;
};
extern Engine* g_Engine_14D4EC388;
struct Networkable { void* methods; Entity* entity; };
struct Factory
{
    struct Methods { void* pad; Networkable* (*Create)(Factory*, const char*); };
    Methods* methods;
};
extern Factory* Factories_140E36520();
extern short g_Index_141725748;
struct NameEntry { const char* name; Entity* head; };
struct Bucket { NameEntry* entries; __int64 capacity, growth; int count; };
struct Listener
{
    struct Methods { void (*Created)(Listener*, Entity*); };
    Methods* methods;
};
extern Listener** g_Listeners_14279F208;
extern int g_Count_14279F220;
extern Bucket* g_Buckets_165C55790;
extern bool Find_140D87200(void*, const NameEntry&, int*, int*);
extern void Grow_14033FAE0(Bucket*, int);
static __declspec(noinline) void Created_140D37B30(void*, Entity* entity)
{
    if (!entity)
        return;
    const char* name = entity->name;
    NameEntry entry = { name && *name ? name : nullptr, nullptr };
    int bucket, index = 0;
    if (!Find_140D87200(nullptr, entry, &bucket, &index))
    {
        Bucket& list = g_Buckets_165C55790[bucket];
        index = list.count;
        Grow_14033FAE0(&list, 1);
        list.entries[index] = entry;
    }
    unsigned key = (unsigned(bucket) << 16) | index;
    NameEntry& slot = g_Buckets_165C55790[key >> 16].entries[key & 65535];
    entity->key = key;
    if (slot.head)
        slot.head->prev = entity;
    entity->next = slot.head;
    slot.head = entity;
    for (int i = g_Count_14279F220 - 1; i >= 0; --i)
        g_Listeners_14279F208[i]->methods->Created(g_Listeners_14279F208[i], entity);
}

extern void Remove_140E37010(void*);
extern void Calc_140D00790(Entity*);
extern void SetOrigin_140D01340(Entity*, const Vector&);
extern void SetAngles_140D018F0(Entity*, const Vector&);
extern void Spawn_140E39180(Entity*);
extern void Bounds_140B73330(Collision*, const Vector&, const Vector&);
extern void SetSolid_140B72690(Collision*, int);
extern void SetMoveType_140CFA4A0(Entity*, int, int);
extern Vector g_Origin_167215060, g_Angles_167215070;
extern void AddFlags_140B59DB0(Entity*, int);
extern void CollisionFlags_140B72A90(Collision*, unsigned);
extern void Transform_140D02400(Entity*, const Vector&, const Vector&);
extern void SetSize_140E3FF50(Entity*, float, float);
inline void AddSolidFlags(Collision* collision)
{
    CollisionFlags_140B72A90(collision, collision->flags | 4);
}
struct StringTable
{
    struct Methods { void* pad[8]; int (*Add)(StringTable*, bool, const char*, int, const void*); };
    Methods* methods;
};
extern StringTable* g_Screens_14D4ECC10;
}
using namespace MovieScreen;

// @decomp va=0x140d6e570 symbol=CreateMovieScreen status=cleaned name=CreateMovieScreen subsys=server_and_world
extern "C" void CreateMovieScreen(Entity* self)
{
    float width = float(self->width);
    float height = float(self->height);
    Factory* factory = Factories_140E36520();
    Networkable* net = factory->methods->Create(factory, "vgui_screen");
    g_Index_141725748 = -1;
    Entity* entity;
    if (net && (entity = net->entity))
    {
        SetOrigin_140D01340(entity, g_Origin_167215060);
        SetAngles_140D018F0(entity, g_Angles_167215070);
        entity->methods->SetOwner(entity, self);
        Created_140D37B30(nullptr, entity);
    }
    else
    {
        g_Engine_14D4EC388->methods->Failed(g_Engine_14D4EC388);
        entity = nullptr;
    }
    Spawn_140E39180(entity);
    entity->Set(entity->panel, g_Screens_14D4ECC10->methods->Add(g_Screens_14D4ECC10, true, "movie_display_screen", -1, nullptr));
    entity->methods->Parent(entity, self, -1);
    SetMoveType_140CFA4A0(entity, 0, 0);
    AddFlags_140B59DB0(entity, 1);
    AddSolidFlags(&entity->collision);
    Transform_140D02400(entity, g_Origin_167215060, g_Angles_167215070);
    entity->methods->SetOwner(entity, self);
    entity->Set(entity->attachment, 0);
    entity->methods->SetTeam(entity, self->team);
    SetSize_140E3FF50(entity, width, height);
    if (self->active != bool(entity->screenFlags & 1))
    {
        if (!self->active)
            entity->Set(entity->screenFlags, entity->screenFlags & ~1);
        else
            entity->Set(entity->screenFlags, entity->screenFlags | 1);
    }
    int flags = entity->screenFlags;
    unsigned char flag = unsigned(flags) >> 1;
    _ReadWriteBarrier();
    if (flag & 1)
    {
        int next = flags & ~2;
        if (flags != next)
        {
            entity->Changed();
            entity->screenFlags = next;
            flags = next;
        }
    }
    int next = flags | 8;
    if (flags != next)
    {
        entity->Changed();
        entity->screenFlags = next;
    }
    _addcarry_u32(0, 0, entity->handle, &self->screen);
    _ReadWriteBarrier();
}

