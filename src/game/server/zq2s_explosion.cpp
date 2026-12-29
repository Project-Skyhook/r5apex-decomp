// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

#include <cstring>

namespace
{
struct Vector { float x, y, z; };
// Explode takes a void input. The staged argument carries the scalar payload
// until the by-value copy initializes its handle and field type.
struct Variant
{
    union { int value; Vector vector; void* data; };

    unsigned handle;
    union { int type; int pendingValue; };

    Variant() : value(0) {}
    Variant(const Variant& src)
    {
        memcpy(&vector, &src.vector, sizeof(vector));
        value = src.pendingValue;
        handle = 0xffffffff;
        type = 0;
    }
};
struct Entity
{
    struct Methods
    {
        void* pad[0x98 / 8];
        void (*SetOwner)(Entity*, Entity*);
        void* gap[(0x108 - 0xa0) / 8];
        bool (*AcceptInput)(Entity*, const char*, Entity*, Entity*, Variant, int);
    }* methods;
    unsigned handle;
    byte pad[0x58 - 12];
    short index;
    byte gap[0xdd - 0x5a];
    byte mode;
    byte gap2[0x5b4 - 0xde];
    int spawnFlags;
    byte gap3[0xb28 - 0x5b8];
    const char* sprite;
    int reserved;
    unsigned ignored, other;
    int damageType[2];
    int effect;
    byte gap4[8];
    int count;
    byte gap5[0x1c];
    Vector direction;
    float scale, multiplier;
};
struct Flags { byte pad[0x40]; short entries[0x10000]; };
struct Globals { byte pad[0x78]; Flags* flags; };
struct Effects
{
    struct Methods
    {
        void* pad[8];
        int (*Lookup)(Effects*, bool, const char*, int, void*);
    }* methods;
};
extern "C" Globals* globals_14D4EC368;
extern "C" Effects* effects_14D4EC398;
extern "C" byte pool_1657893A8[];
extern "C" Entity* CreateEntityAt_140CF9780(const char*, const Vector&, const Vector&, Entity*);
extern "C" void Prepare_140E39180(Entity*);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" const char* Intern_14047BDA0(void*, const char*);
extern "C" bool KeyValue_140B5B2E0(Entity*, const char*, const char*);
extern "C" void Spawn_140D47300(Entity*);

static FORCEINLINE void SetKey(Entity* entity, const char* key, const char* text)
{
    if (!Compare_140466D30(key, "fireballsprite"))
    {
        const char* value = *text ? Intern_14047BDA0(pool_1657893A8, text) : nullptr;
        entity->sprite = value && *value ? value : nullptr;
    }
    else if (!Compare_140466D30(key, "impact_effect_table"))
    {
        if (*text)
            entity->effect = effects_14D4EC398->methods->Lookup(effects_14D4EC398, true, text, -1, nullptr);
    }
    else if (Compare_140466D30(key, "mins") && Compare_140466D30(key, "maxs"))
        KeyValue_140B5B2E0(entity, key, text);
}

static FORCEINLINE void Changed(Entity* entity)
{
    if (entity->index != -1)
    {
        _InterlockedOr16(&globals_14D4EC368->flags->entries[entity->index], 0x200);
        _ReadWriteBarrier();
    }
}
}

// @decomp va=0x140d48600 symbol=CreateExplosion_140D48600 status=cleaned name=sub_140d48600 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CreateExplosion_140D48600(const Vector& origin, const Vector& angles,
    Entity* owner, int magnitude, float innerRadius, float radius, int flags, const Vector& direction,
    float force, Entity* ignored, const u64* damageType, void* = nullptr)
{
    Entity* entity = CreateEntityAt_140CF9780("env_explosion", origin, angles, owner);
    Prepare_140E39180(entity);
    int combined = entity->spawnFlags | flags;
    if (entity->spawnFlags != combined)
    {
        Changed(entity);
        entity->spawnFlags = combined;
    }
    char text[128];
    Format_14047CBE0(text, sizeof(text), "%3d", magnitude);
    SetKey(entity, "iMagnitude", text);
    if (innerRadius != 0)
    {
        Format_14047CBE0(text, sizeof(text), "%f", innerRadius);
        SetKey(entity, "iInnerRadius", text);
    }
    if (radius != 0)
    {
        Format_14047CBE0(text, sizeof(text), "%f", radius);
        SetKey(entity, "iRadiusOverride", text);
    }
    if (force != 0)
    {
        Format_14047CBE0(text, sizeof(text), "%.3f", force);
        SetKey(entity, "DamageForce", text);
    }

    Variant input;
    int parameter = 0;
    input.value = parameter;
    if (entity->mode != 5)
    {
        if (entity->index != -1)
        {
            _InterlockedOr16(&globals_14D4EC368->flags->entries[entity->index], 0x200);
            parameter = static_cast<volatile Variant&>(input).value;
        }
        entity->mode = 5;
    }
    entity->methods->SetOwner(entity, owner);
    Spawn_140D47300(entity);
    if (ignored)
        entity->ignored = ignored->handle;
    else
        entity->ignored = 0xffffffff;
    entity->other = 0xffffffff;
    memcpy(entity->damageType, damageType, sizeof(entity->damageType));
    entity->count = 0;
    memcpy(&entity->direction.x, &direction.x, sizeof(float));
    memcpy(&entity->direction.y, &direction.y, sizeof(float));
    memcpy(&entity->direction.z, &direction.z, sizeof(float));
    entity->scale = 1.0f;
    entity->multiplier = 1.0f;
    input.pendingValue = parameter;
    entity->methods->AcceptInput(entity, "Explode", nullptr, nullptr, input, 0);
}
