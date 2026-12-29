// Replace the player blocker and copy the player collision bounds.
// @decomp-ltcg
// @decomp-flags /fp:precise
#include <intrin.h>
namespace PlayerBlocker
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x10]; float time; char gap[0x64]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector { float x, y, z; };

struct Player;
struct Entry { Player* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    __forceinline Player* Get() const
    {
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(value)) == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

inline bool Dirty(unsigned flags)
{
    unsigned char bits = flags >> 11;
    return bits & 1;
}
struct Collision
{
    char pad[16];
    Vector mins, maxs;
    int flags;
    unsigned char solid;
};
struct Player
{
    struct Methods { void* pad[0x98 / 8]; void (*SetOwner)(Player*, Player*); };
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
    Player *prev, *next;
    char gap7[0x65f0 - 0x590];
    int state;
    char gap8[0x6924 - 0x65f4];
    Handle blocker;
    bool enabled, active;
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
        void* pad[0xa8 / 8];
        void (*Failed)(Engine*);
        void* gap[(0x2e8 - 0xb0) / 8];
        bool (*Check)(Engine*, const char*, bool);
    };
    Methods* methods;
};
extern Engine* g_Engine_14D4EC388;
struct Networkable { void* methods; Player* entity; };
struct Factory
{
    struct Methods { void* pad; Networkable* (*Create)(Factory*, const char*); };
    Methods* methods;
};
extern Factory* Factories_140E36520();
extern short g_Index_141725748;
struct NameEntry { const char* name; Player* head; };
struct Bucket { NameEntry* entries; __int64 capacity, growth; int count; };
struct Listener
{
    struct Methods { void (*Created)(Listener*, Player*); };
    Methods* methods;
};
extern Listener** g_Listeners_14279F208;
extern int g_Count_14279F220;
extern Bucket* g_Buckets_165C55790;
extern bool Find_140D87200(void*, const NameEntry&, int*, int*);
extern void Grow_14033FAE0(Bucket*, int);
static __declspec(noinline) void Created_140D37B30(void*, Player* entity)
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
extern void Calc_140D00790(Player*);
extern void SetOrigin_140D01340(Player*, const Vector&);
extern void SetAngles_140D018F0(Player*, const Vector&);
extern void Spawn_140E39180(Player*);
extern void Bounds_140B73330(Collision*, const Vector&, const Vector&);
extern "C" void SetCollisionType_140B72690(Collision*, int);
extern "C" void SetMovement_140CFA4A0(Player*, int, int);
}
using namespace PlayerBlocker;

// @decomp va=0x140ddc860 symbol=CreatePlayerBlocker status=cleaned name=CreatePlayerBlocker subsys=server_and_world
extern "C" void CreatePlayerBlocker(Player* self, bool enabled)
{
    if (self->blocker.Get())
        if (Player* old = self->blocker.Get())
            Remove_140E37010(old->network);

    unsigned flags = self->flags;
    if (Dirty(flags))
    {
        Calc_140D00790(self);
        flags = self->flags;
    }
    Vector origin = self->origin;
    if (Dirty(flags))
        Calc_140D00790(self);
    Vector angles = self->angles;
    Vector mins = self->collision.mins;
    Vector maxs = self->collision.maxs;
    int solid = self->collision.solid;

    Factory* factory = Factories_140E36520();
    Networkable* net = factory->methods->Create(factory, "entity_blocker");
    g_Index_141725748 = -1;
    Player* entity;
    if (net && (entity = net->entity))
    {
        SetOrigin_140D01340(entity, origin);
        SetAngles_140D018F0(entity, angles);
        entity->methods->SetOwner(entity, self);
        Created_140D37B30(nullptr, entity);
    }
    else
    {
        g_Engine_14D4EC388->methods->Failed(g_Engine_14D4EC388);
        entity = nullptr;
    }
    Spawn_140E39180(entity);
    if (entity)
    {
        Bounds_140B73330(&entity->collision, mins, maxs);
        SetCollisionType_140B72690(&entity->collision, solid);
    }
    if (g_Engine_14D4EC388->methods->Check(g_Engine_14D4EC388, "hover_tank_revive_fix", true))
        SetMovement_140CFA4A0(entity, 4, 0);

    if (self->blocker.Get() != entity)
    {
        self->Changed();
        if (entity)
            self->blocker.value = entity->handle;
        else
            self->blocker.value = ~0u;
    }
    self->enabled = enabled;
    bool active = self->state == 1 || self->state == 2;
    if (self->active != active)
    {
        self->Changed();
        self->active = active;
    }
}
