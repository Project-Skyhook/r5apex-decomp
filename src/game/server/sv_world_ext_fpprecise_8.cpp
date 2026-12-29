// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from sw4_trigger_spawns_large.cpp ---
namespace src_u0 {
// Server spawn trigger hurt, spawn trigger location, touch location, and related helpers.

namespace TriggerSpawns
{
struct Physics
{
    struct Methods
    {
        void* reserved[9];
        void (*enable)(Physics*, bool);
    }* methods;
};
struct Collision
{
    byte pad[0x28];
    unsigned flags;
};
struct Entity
{
    struct Methods
    {
        void* reserved[253];
        void (*changed)(Entity*, byte*);
        void* pad[27];
        bool (*passes)(Entity*, Entity*);
        void* gap[5];
        void (*touch)(Entity*, Entity*);
    }* methods;
    byte pad0[0x30];
    void* think;
    byte pad1[0x18];
    short index;
    byte pad2[14];
    const char* model;
    byte pad3[0x328 - 0x70];
    Collision collision;
    byte pad4[0x3b8 - 0x354];
    Physics* physics;
    byte pad5[0x490 - 0x3c0];
    void (*touch)(Entity*, Entity*);
    byte reserved, mode;
    byte pad6[0xb18 - 0x49a];
    float interval;
    byte pad7[0xb90 - 0xb1c];
    bool disabled;
    byte pad8[0xce0 - 0xb91];
    float damage, originalDamage;
};
struct Globals { byte reserved[0x78]; short* flags; };
extern Globals* globals_14D4EC368;
extern const char* defaultModel_165C4EAC8;
extern void SpawnProp_140DF8720(Entity*);
extern void SpawnBase_140CFA810(Entity*);
extern void InitTrigger_140E271F0(Entity*);
extern void SetThink_140B5CEC0(Entity*, float, void*);
extern void SetSolidFlags_140B72A90(Collision*, unsigned);
extern void Update_140B5E900(Entity*, int);
extern void Activate_140CFAA40(Entity*);
extern void Finish_140D649B0(Entity*);
}
using namespace TriggerSpawns;
extern "C" void TouchLocation_140E298C0(Entity*, Entity*);

// @decomp va=0x140e28d00 symbol=SpawnTriggerHurt_140E28D00 status=cleaned name=CTriggerHurt::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnTriggerHurt_140E28D00(Entity* entity)
{
    SpawnBase_140CFA810(entity);
    InitTrigger_140E271F0(entity);
    entity->damage = entity->originalDamage;
    SetThink_140B5CEC0(entity, -1.0f, nullptr);
    entity->think = nullptr;
}

// @decomp va=0x140e29810 symbol=SpawnTriggerLocation_140E29810 status=cleaned name=CTriggerLocationSP::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnTriggerLocation_140E29810(Entity* entity)
{
    SpawnBase_140CFA810(entity);
    InitTrigger_140E271F0(entity);
    entity->touch = TouchLocation_140E298C0;
    if (entity->interval == 0.0f)
        entity->interval = 0.2f;
}

// @decomp va=0x140e298c0 symbol=TouchLocation_140E298C0 status=cleaned name=TouchLocation subsys=server_and_world
extern "C" DECOMP_NOINLINE void TouchLocation_140E298C0(Entity* entity, Entity* other)
{
    if (entity->methods->passes(entity, other))
        entity->methods->touch(entity, other);
}

// @decomp va=0x140e318e0 symbol=ActivateHeavyCylinder_140E318E0 status=cleaned name=CTriggerCylinderHeavy::vfunc_21 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ActivateHeavyCylinder_140E318E0(Entity* entity)
{
    Activate_140CFAA40(entity);
    _InterlockedAnd16(globals_14D4EC368->flags + 32 + entity->index, -49);
    Finish_140D649B0(entity);
}

// @decomp va=0x140e26ee0 symbol=EnableTrigger_140E26EE0 status=cleaned name=EnableTrigger subsys=server_and_world
extern "C" DECOMP_NOINLINE void EnableTrigger_140E26EE0(Entity* entity)
{
    entity->disabled = false;
    if (entity->physics)
        entity->physics->methods->enable(entity->physics, true);
    if (!(byte(entity->collision.flags >> 3) & 1))
    {
        auto collision = &entity->collision;
        SetSolidFlags_140B72A90(collision, collision->flags | 8u);
        Update_140B5E900(entity, 0);
    }
}

// @decomp va=0x140e26f40 symbol=DisableTrigger_140E26F40 status=cleaned name=DisableTrigger subsys=server_and_world
extern "C" DECOMP_NOINLINE void DisableTrigger_140E26F40(Entity* entity)
{
    entity->disabled = true;
    if (entity->physics)
        entity->physics->methods->enable(entity->physics, false);
    if ((byte(entity->collision.flags >> 3) & 1))
    {
        auto collision = &entity->collision;
        SetSolidFlags_140B72A90(collision, collision->flags & ~8u);
        Update_140B5E900(entity, 0);
    }
}
} // namespace src_u0

// --- Merged from sw4_trigger_touches_large.cpp ---
namespace src_u1 {
// Server trigger look start touch, trigger look end touch, trigger proximity start touch, and related helpers.

namespace TriggerTouches
{
struct Body;
struct Controller;
struct Entity;
struct Methods
{
    void* first[0x2e8 / 8];
    bool (*IsPlayer)(Entity*);
    void* entries[(0x8c8 - 0x2f0) / 8];
    bool (*PassesFilter)(Entity*, Entity*);
};
struct BodyMethods
{
    void* entries[0xb8 / 8];
    void (*Wake)(Body*);
};
struct Body { BodyMethods* methods; };
struct ControllerMethods
{
    void* entries[2];
    void (*Attach)(Controller*, Body*, bool);
    void (*Detach)(Controller*, Body*);
};
struct Controller { ControllerMethods* methods; };
struct Entity
{
    Methods* methods;
    unsigned handle;
    char pad[0x2c];
    void (*think)(Entity*);
    char state[0x378];
    Body* body;
    char more[0x790];
    Controller* controller;
    char trigger[0x19c];
    int touching;
    char data[0x24];
    float lookTime;
    float reserved;
    float timeout;
    bool timeoutFired;
    unsigned activator;
};
struct Globals { char pad[16]; float curtime; };
extern Globals* gpGlobals_14D4EC368;
extern void SetNextThink_140B5CEC0(Entity*, float, const char*);
extern void StartTouch_140E27610(Entity*, Entity*);
extern void EndTouch_140E27840(Entity*, Entity*);
extern void LookTimeout_140E29C20(Entity*);
extern void MeasureDistance_140E2FBF0(Entity*);
extern bool PassesFilter_140E31690(Entity*, Entity*);
}
using namespace TriggerTouches;

// @decomp va=0x140e29ba0 symbol=TriggerLookStartTouch_140E29BA0 status=cleaned name=CTriggerLook::vfunc_129 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerLookStartTouch_140E29BA0(Entity* self, Entity* other)
{
    StartTouch_140E27610(self, other);
    if (other->methods->IsPlayer(other) && *static_cast<const volatile float*>(&self->timeout) != 0.0f)
    {
        self->timeoutFired = false;
        self->activator = other->handle;
        self->think = LookTimeout_140E29C20;
        SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->curtime + self->timeout, nullptr);
    }
}

// @decomp va=0x140e29ce0 symbol=TriggerLookEndTouch_140E29CE0 status=cleaned name=CTriggerLook::vfunc_131 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerLookEndTouch_140E29CE0(Entity* self, Entity* other)
{
    EndTouch_140E27840(self, other);
    if (other->methods->IsPlayer(other))
    {
        self->think = nullptr;
        SetNextThink_140B5CEC0(self, -1.0f, nullptr);
        self->lookTime = -1.0f;
    }
}

// @decomp va=0x140e2fb30 symbol=TriggerProximityStartTouch_140E2FB30 status=cleaned name=CTriggerProximity::vfunc_129 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerProximityStartTouch_140E2FB30(Entity* self, Entity* other)
{
    StartTouch_140E27610(self, other);
    if (self->methods->PassesFilter(self, other))
    {
        ++self->touching;
        self->think = MeasureDistance_140E2FBF0;
        SetNextThink_140B5CEC0(self, gpGlobals_14D4EC368->curtime, nullptr);
    }
}

// @decomp va=0x140e2fb90 symbol=TriggerProximityEndTouch_140E2FB90 status=cleaned name=CTriggerProximity::vfunc_131 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerProximityEndTouch_140E2FB90(Entity* self, Entity* other)
{
    EndTouch_140E27840(self, other);
    if (self->methods->PassesFilter(self, other) && --self->touching == 0)
    {
        self->think = nullptr;
        SetNextThink_140B5CEC0(self, -1.0f, nullptr);
    }
}

// @decomp va=0x140e30760 symbol=TriggerWindStartTouch_140E30760 status=cleaned name=CTriggerWind::vfunc_129 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerWindStartTouch_140E30760(Entity* self, Entity* other)
{
    if (!PassesFilter_140E31690(self, other) || other->methods->IsPlayer(other))
        return;
    Body* body = other->body;
    if (body)
    {
        self->controller->methods->Attach(self->controller, body, false);
        body->methods->Wake(body);
    }
}

// @decomp va=0x140e307c0 symbol=TriggerWindEndTouch_140E307C0 status=cleaned name=CTriggerWind::vfunc_131 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerWindEndTouch_140E307C0(Entity* self, Entity* other)
{
    if (!PassesFilter_140E31690(self, other) || other->methods->IsPlayer(other))
        return;
    Body* body = other->body;
    if (body && self->controller)
        self->controller->methods->Detach(self->controller, body);
}
} // namespace src_u1

// --- Merged from sw4_world_keys_large.cpp ---
namespace src_u2 {
// Server CWorld world key value.

namespace WorldKeys
{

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

struct Vector { float x, y, z; };
struct Globals { byte pad[0x78]; byte* changes; };
extern Globals* globals_14D4EC368;
extern bool BaseKeyValue_140B5B2E0(byte*, const char*, const char*);
extern int Scan_1401DBD60(const char*, const char*, ...);
extern byte* cvar_14D40B348;
extern byte empty_141F0A360[];
extern bool warn_1427D7D3F;

static FORCEINLINE void SetBounds(byte* self, Vector& dest, const Vector& value)
{
    if (value.x != dest.x || value.y != dest.y || value.z != dest.z)
    {
        short index = *reinterpret_cast<short*>(self + 0x58);
        if (index != -1)
            _InterlockedOr16(reinterpret_cast<short*>(globals_14D4EC368->changes + 64) + index, 0x200);
        dest.x = value.x;
        dest.y = value.y;
        dest.z = value.z;
    }
}
}
using namespace WorldKeys;

// @decomp va=0x140e55e40 symbol=WorldKeyValue_140E55E40 status=cleaned name=CWorld::vfunc_27 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool WorldKeyValue_140E55E40(byte* self, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "solid"))
    {
    }
    else if (!Compare_140466D30(key, "skyname"))
    {
        using Lookup = byte* (*)(byte*, const char*);
        using Set = void (*)(byte*, const char*);
        byte* var = cvar_14D40B348 ? (*reinterpret_cast<Lookup**>(cvar_14D40B348))[16](cvar_14D40B348, "sv_skyname") : empty_141F0A360;
        byte* setter = var ? var + 64 : nullptr;
        if (!setter)
            setter = empty_141F0A360 + 64;
        if (setter == empty_141F0A360 + 64 && (cvar_14D40B348 || warn_1427D7D3F))
            warn_1427D7D3F = false;
        (*reinterpret_cast<Set**>(setter))[3](setter, value);
    }
    else if (!Compare_140466D30(key, "world_mins"))
    {
        Vector mins;
        Scan_1401DBD60(value, "%f %f %f", &mins.x, &mins.y, &mins.z);
        SetBounds(self, *reinterpret_cast<Vector*>(self + 0xb10), mins);
    }
    else if (!Compare_140466D30(key, "world_maxs"))
    {
        Vector maxs;
        Scan_1401DBD60(value, "%f %f %f", &maxs.x, &maxs.y, &maxs.z);
        SetBounds(self, *reinterpret_cast<Vector*>(self + 0xb1c), maxs);
    }
    else
        return BaseKeyValue_140B5B2E0(self, key, value);
    return true;
}
} // namespace src_u2
