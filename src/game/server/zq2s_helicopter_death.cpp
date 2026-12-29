// @decomp-flags /fp:precise
#include <cstring>
#include "tier0/platform.h"
#include <intrin.h>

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
        std::memcpy(&position, &rhs.position, sizeof(position));
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);

struct Damage { byte pad[0x2c]; unsigned attacker; };
struct Vector { float x, y, z; };
struct Entity
{
    struct Methods
    {
        void* pad[0x6f8 / 8];
        void (*Changed)(Entity*, void*);
        void* pad2[(0x7a0 - 0x700) / 8 + 3];
        void (*HealthChanged)(Entity*, int*);
        void* slots[(0x7e8 - 0x7c0) / 8];
        void (*LifeChanged)(Entity*, byte*);
    } *methods;
    unsigned handle;
    byte pad[0x38 - 12];
    void (*think)(Entity*);
    byte gap[0x18];
    short index;
    byte pad2[0x68 - 0x5a];
    const char* model;
    byte gap2[0xdd - 0x70];
    byte renderMode;
    byte gap3[0x230 - 0xde];
    unsigned eflags, flags;
    byte pad3[0x310 - 0x238];
    unsigned parent;
    byte gapParent[0x328 - 0x314];
    byte collision[0x3c4 - 0x328];
    unsigned ground;
    byte pad4[0x3dc - 0x3c8];
    Vector velocity;
    byte pad5[0x488 - 0x3e8];
    int maxHealth;
    int health;
    void* touch;
    byte pad6;
    byte life;
    byte gap6[0x4a4 - 0x49a];
    byte takeDamage;
    byte pad7[3];
    int invulnerable;
    byte pad7b[0x4f0 - 0x4ac];
    Output death;
    byte gap7[0x5b4 - 0x518];
    unsigned spawnFlags;
    float gravity;
};
struct Entry { Entity* entity; unsigned serial; byte pad[36]; };
struct Changes { byte pad[0x40]; volatile short flags[1]; };
struct Globals { byte pad[0x10]; float time; byte gap[0x64]; Changes* changes; };
extern "C" Globals* g_server_14D4EC368;
extern "C" Entry g_Entries_14241F1A8[];
extern "C" void SetNextThink_140B5CEC0(Entity*, float, const char*);
extern "C" void SetMovement_140CFA4A0(Entity*, int, int);
extern "C" void NotifyDeath_140BB4BC0(Entity*, Entity*, const Damage*);
extern "C" void RemoveEffect_140B59DB0(Entity*, int);
extern "C" void DyingThink_140E0FF80(Entity*);
extern "C" void BaseKilled_140CD6CF0(Entity*, const Damage*);
struct Gravity { byte pad[0x68]; float value; };
extern "C" Gravity* g_gravity_14231ED78;

static FORCEINLINE Entity* Resolve(const unsigned& handle)
{
    if (handle != ~0u)
    {
        Entry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535u : handle & 65535u];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}
template<class T>
static FORCEINLINE void Set(Entity* self, T& field, T value)
{
    if (field != value)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_server_14D4EC368->changes->flags[self->index], 0x200);
        field = value;
    }
}
}

// @decomp va=0x140d2f2b0 symbol=HelicopterKilled_140D2F2B0 status=cleaned name=CBaseHelicopter::Event_Killed subsys=server_and_world
extern "C" DECOMP_NOINLINE void HelicopterKilled_140D2F2B0(Entity* __restrict self, const Damage* info)
{
    NotifyDeath_140BB4BC0(self, self, info);
    if (self->life != 2)
    {
        self->methods->LifeChanged(self, &self->life);
        self->life = 2;
    }
    if (!Resolve(self->parent))
        SetMovement_140CFA4A0(self, 5, 0);
    float gravity = g_gravity_14231ED78->value;
    self->gravity = gravity > 0.0f ? 240.0f / gravity : 0.0f;
    self->think = DyingThink_140E0FF80;
    SetNextThink_140B5CEC0(self, g_server_14D4EC368->time + 0.1f, nullptr);
    RemoveEffect_140B59DB0(self, 32);
    if (self->health)
    {
        self->methods->HealthChanged(self, &self->health);
        self->health = 0;
    }
    Set(self, self->takeDamage, byte(0));
    unsigned flags = self->flags & ~0x800;
    if (self->flags != flags)
    {
        self->methods->Changed(self, &self->flags);
        self->flags = flags;
    }

    const u32 handle = info->attacker;
    Entity* attacker;
    if (handle != ~0u)
    {
        u64 slot = u16(handle);
        u64 offset = slot * (sizeof(Entry) / 8);
        auto* entries = reinterpret_cast<u64*>(g_Entries_14241F1A8);
        if (*reinterpret_cast<const u32*>(&entries[offset + 1]) == (handle >> 16))
            attacker = reinterpret_cast<const Entry*>(&entries[offset])->entity;
        else
            attacker = nullptr;
    }
    else
        attacker = nullptr;
    Variant value;
    Fire_140D0D140(&self->death, value, attacker, self, 0.0f);
    BaseKilled_140CD6CF0(self, info);
}
