// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <float.h>
#include "vscript/script_numeric.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <string.h>
#include <math.h>

// --- Merged from an1_network_state_large.cpp ---
namespace src_u0 {
// Server AI set AI network flag, save script anim state, set activity sequence, and related helpers.

namespace
{
struct ChangeList
{
    byte pad[0x40];
    short flags[1];
};
struct Globals
{
    byte pad[0x10];
    float curtime;
    byte pad2[0x78 - 0x14];
    ChangeList* changes;
};
extern "C" Globals* gpGlobals_14D4EC368;

struct NPC
{
    struct Methods
    {
        void* slots[449];
        void (*Update)(NPC*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0x234 - 0x5a];
    int flags;
    byte pad3[0x3a4 - 0x238];
    int collisionGroup;
    byte pad4[0xcf6 - 0x3a8];
    bool looping;
    byte pad5[0xfe0 - 0xcf7];
    int sequence;
    float cycle;
    byte pad6[0xff4 - 0xfe8];
    float playbackRate;
    bool frozen;
    byte pad7[0x15bc - 0xff9];
    float endTime;
    byte pad8[0x5bfc - 0x15c0];
    int capabilities;
    byte pad9[0x5cb4 - 0x5c00];
    int savedCollisionGroup, savedFlags;
    byte pad10[0x5d38 - 0x5cbc];
    float deadline;
    byte pad11[0x5d4c - 0x5d3c];
    bool active;
    byte pad12[0x648c - 0x5d4d];
    float freezeTime, savedCycle, savedPlaybackRate;
    byte pad13[0x64a8 - 0x6498];
    unsigned networkFlags;

    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[index], 0x200);
    }
    template <class T> __forceinline void Set(T& field, T value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
};
extern "C" void InvalidatePhysics_140B5DFD0(NPC*, int);
extern "C" void InvalidateBoneCache_140CCCCA0(NPC*);
extern "C" void SetSequence_140B4E7C0(NPC*, int);
extern "C" void ResetSequenceInfo_140B4E700(NPC*);
extern "C" void ResetSequence_140B488B0(NPC*, int);
extern "C" void Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140e813c0 symbol=SetAINetworkFlag_140E813C0 status=cleaned name=SetAINetworkFlag subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetAINetworkFlag_140E813C0(NPC* npc, unsigned mask, bool enabled)
{
    if (enabled)
        npc->Set(npc->networkFlags, npc->networkFlags | mask);
    else
        npc->Set(npc->networkFlags, npc->networkFlags & ~mask);
}

// @decomp va=0x140eb9370 symbol=SaveScriptAnimState_140EB9370 status=cleaned name=SaveScriptAnimState subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SaveScriptAnimState_140EB9370(NPC* npc)
{
    npc->savedCollisionGroup = npc->collisionGroup;
    npc->savedFlags = npc->flags;
    npc->Set(npc->networkFlags, npc->networkFlags | 0x100u);
}

// @decomp va=0x140e975d0 symbol=SetActivitySequence_140E975D0 status=cleaned name=SetActivitySequence subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetActivitySequence_140E975D0(NPC* npc, int sequence)
{
    if (sequence > -1)
    {
        if ((npc->sequence != sequence || !npc->looping) && npc->cycle != 0)
        {
            npc->cycle = 0;
            InvalidatePhysics_140B5DFD0(npc, 8);
            InvalidateBoneCache_140CCCCA0(npc);
        }
        SetSequence_140B4E7C0(npc, sequence);
        npc->Set(npc->playbackRate, 1.0f);
        InvalidateBoneCache_140CCCCA0(npc);
        ResetSequenceInfo_140B4E700(npc);
    }
    else
        ResetSequence_140B488B0(npc, 0);
}

// @decomp va=0x140e99940 symbol=ExtendDeadline_140E99940 status=cleaned name=ExtendDeadline subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ExtendDeadline_140E99940(NPC* npc, float duration)
{
    Globals* clock = gpGlobals_14D4EC368;
    float next = clock->curtime + duration;
    if (next > npc->deadline)
        npc->deadline = next;
    if (npc->active && npc->deadline > clock->curtime)
    {
        npc->methods->Update(npc);
        npc->Set(npc->endTime, npc->deadline);
    }
}
} // namespace src_u0

// --- Merged from an1_network_vector_large.cpp ---
namespace src_u1 {
// Server AI set network vector.

namespace
{
struct Vector { float x, y, z; };
struct Settings
{
    byte pad[0x1a62];
    bool overrideValue;
    Vector value;
    byte pad2[0x1e10 - 0x1a70];
};
extern "C" Settings* g_Settings_165E4B850;
struct NPC
{
    struct Methods
    {
        void* slots[269];
        void (*NetworkStateChanged)(NPC*, float*);
    }* methods;
    byte pad[0x56c - 8];
    Vector value;
    byte pad2[0x5b40 - 0x578];
    int settings;
};
static FORCEINLINE void Set(Vector* value, float& field, float next)
{
    if (field != next)
    {
        NPC* npc = reinterpret_cast<NPC*>(reinterpret_cast<byte*>(value) - 0x56c);
        npc->methods->NetworkStateChanged(npc, &field);
        field = next;
    }
}
static FORCEINLINE void Assign(Vector* value, const Vector& next)
{
    Set(value, value->x, next.x);
    Set(value, value->y, next.y);
    Set(value, value->z, next.z);
}
}

// @decomp va=0x140e9b750 symbol=SetNetworkVector_140E9B750 status=cleaned name=SetNetworkVector subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetNetworkVector_140E9B750(NPC* npc, const Vector& next, bool force)
{
    const Settings& settings = g_Settings_165E4B850[npc->settings];
    if (!force && settings.overrideValue)
        Assign(&npc->value, settings.value);
    else
        Assign(&npc->value, next);
}
} // namespace src_u1

// --- Merged from an1_on_shot_large.cpp ---
namespace src_u2 {
// Server AI on shot.

namespace
{
struct ChangeList
{
    byte pad[0x40];
    short flags[65536];
};
struct Globals
{
    byte pad[0x10];
    float curtime;
    byte pad2[0x78 - 0x14];
    ChangeList* changes;
};
extern "C" Globals* gpGlobals_14D4EC368;

struct Entity;
struct Memory
{
    byte pad[0x34];
    float suppressionTime;
    byte pad2[0x44 - 0x38];
    float firstShot;
    byte pad3[0x64 - 0x48];
    bool seen;
};
struct Node
{
    void* links;
    void* key;
    Memory* value;
};
struct Enemies
{
    byte pad[0x18];
    void* compare;
    Node* nodes;
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
        void* pad[449 - 128];
        void (*Update)(NPC*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0x15bc - 0x5a];
    float endTime;
    byte pad3[0x5a34 - 0x15c0];
    unsigned conditions;
    byte pad4[0x5cd0 - 0x5a38];
    Enemies* enemies;
    byte pad5[0x5d08 - 0x5cd8];
    float lastAttackTime;
    byte pad6[0x5d28 - 0x5d0c];
    byte regulator[16];
    float nextShot;
    byte pad7[0x5d4c - 0x5d3c];
    bool resting;
    byte pad8[0x5d60 - 0x5d4d];
    bool burst;
    byte pad9[0x6470 - 0x5d61];
    float lastSuppressionTime;
};
extern "C" byte Find_140F35900(void*, Entity**);
extern "C" void UpdateShot_140E995D0(NPC*, Entity*);
extern "C" void OnShot_140CB73D0(void*);

FORCEINLINE Memory* Lookup(Enemies* enemies, Entity* enemy)
{
    Entity* key = enemy == reinterpret_cast<Entity*>(1) ? nullptr : enemy;
    byte index = Find_140F35900(&enemies->compare, &key);
    if (index == 0xff)
    {
        Entity* fallback = nullptr;
        index = Find_140F35900(&enemies->compare, &fallback);
    }
    return index == 0xff ? nullptr : enemies->nodes[index].value;
}
}

// @decomp va=0x140e997a0 symbol=OnShot_140E997A0 status=cleaned name=OnShot subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void OnShot_140E997A0(NPC* npc)
{
    npc->lastAttackTime = gpGlobals_14D4EC368->curtime;
    Entity* enemy = npc->methods->GetEnemy(npc);
    if (enemy)
    {
        if (Memory* memory = Lookup(npc->enemies, enemy))
        {
            Globals* globals = gpGlobals_14D4EC368;
            if (static_cast<byte>(npc->conditions >> 14) & 1)
            {
                memory->suppressionTime = globals->curtime;
                npc->lastSuppressionTime = globals->curtime;
            }
            if (!memory->firstShot)
                memory->firstShot = globals->curtime;
            if (!memory->seen && (static_cast<byte>(npc->conditions >> 6) & 1))
                memory->seen = true;
        }
    }
    if (!npc->burst)
        UpdateShot_140E995D0(npc, enemy);
    OnShot_140CB73D0(npc->regulator);
    if (npc->resting && npc->nextShot > gpGlobals_14D4EC368->curtime)
        npc->methods->Update(npc);
    float next = npc->nextShot;
    if (npc->endTime != next)
    {
        if (npc->index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[npc->index], 0x200);
        npc->endTime = next;
    }
}
} // namespace src_u2

// --- Merged from an1_parent_check_large.cpp ---
namespace src_u3 {
// Server AI check unreachable.

namespace
{
struct Entity;
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];
struct Handle
{
    unsigned value;

    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entities_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == (value >> 16) ? entry.entity : nullptr;
    }
};
struct Entity
{
    byte pad[0x310];
    Handle parent;
};
extern "C" bool IsUnreachable_140E9A340(Entity*, Entity*);

}

// @decomp va=0x140e9a2e0 symbol=CheckUnreachable_140E9A2E0 status=cleaned name=CheckUnreachable subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckUnreachable_140E9A2E0(Entity* npc, Entity* target)
{
    if (IsUnreachable_140E9A340(npc, target))
        return true;
    if (target && target->parent.Get())
        return true;
    return false;
}
} // namespace src_u3

// --- Merged from an1_play_anim_large.cpp ---
namespace src_u4 {
// Server AI on play animation.

namespace
{
struct ChangeList
{
    byte pad[0x40];
    short flags[65536];
};
struct Globals
{
    byte pad[0x10];
    float curtime;
    byte pad2[0x78 - 0x14];
    ChangeList* changes;
};
extern "C" Globals* gpGlobals_14D4EC368;

struct Entity;
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];

struct Handle
{
    unsigned handle;

    Entity* Get() const
    {
        if (handle == ~0u)
            return nullptr;
        Entry& entry = g_Entities_14241F1A8[handle & 65535];
        if (entry.serial != (handle >> 16))
            return nullptr;
        return entry.entity;
    }

    Entity* Traverse() const
    {
        if (handle == ~0u)
            return nullptr;
        Entry& entry = g_Entities_14241F1A8[handle & 65535];
        Entity* entity = entry.serial == (handle >> 16) ? entry.entity : nullptr;
        _ReadWriteBarrier();
        return entity;
    }
};
struct Inventory
{
    byte pad[0x44];
    Handle active;
};
struct Entity
{
    struct Methods
    {
        void* slots[223];
        void (*FlagsChanged)(Entity*, unsigned*);
        void* pad[331 - 224];
        Inventory* (*GetInventory)(Entity*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0xd8 - 0x5a];
    unsigned effects;
    byte pad3[0x234 - 0xdc];
    unsigned flags;
    byte pad4[0x310 - 0x238];
    Handle parent;
    byte pad5[0x3a4 - 0x314];
    int collisionGroup;
    byte pad6[0xdc0 - 0x3a8];
    bool animating;
    byte pad7[0x121c - 0xdc1];
    int activity;
    byte pad8[0x5a84 - 0x1220];
    int idealState;
    byte pad9[0x5cb1 - 0x5a88];
    bool animParentedOnPlay;

    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[index], 0x200);
    }
};
}

// @decomp va=0x140eb9860 symbol=OnPlayAnimation_140EB9860 status=cleaned name=OnPlayAnimation subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void OnPlayAnimation_140EB9860(Entity* npc)
{
    if (npc->animating)
    {
        if (npc->idealState != 6 && npc->idealState != 7)
            npc->idealState = 6;
        if (npc->collisionGroup != 18 && npc->collisionGroup != 19)
        {
            npc->Changed();
            npc->collisionGroup = 18;
        }
        unsigned flags = npc->flags | 0x400;
        if (npc->flags != flags)
        {
            npc->methods->FlagsChanged(npc, &npc->flags);
            npc->flags = flags;
        }
    }
    Entity* weapon = npc->methods->GetInventory(npc)->active.Get();
    if (weapon && weapon->activity != 468)
    {
        weapon->Changed();
        weapon->activity = 468;
    }
    Entity* root = npc->parent.Get();
    if (root)
    {
        for (Entity* parent = root->parent.Traverse(); parent; parent = root->parent.Traverse())
            root = parent;
        if (static_cast<byte>(root->effects >> 7) & 1)
            npc->animParentedOnPlay = true;
    }
}
} // namespace src_u4

// --- Merged from an1_push_force_large.cpp ---
namespace src_u5 {
// Server AI check push force.

namespace
{
struct Vector { float x, y, z; };
struct Object
{
    struct Methods
    {
        void* slots[26];
        float (*GetMass)(Object*);
    }* methods;
};
struct Settings
{
    byte pad[0xa06];
    bool allowPush;
    byte pad2[0x1e10 - 0xa07];
};
struct Navigator
{
    byte pad[24];
    int type;
};
struct Schedule
{
    int id;
};
struct NPC
{
    struct Methods
    {
        void* slots[85];
        bool (*IsMoving)(NPC*);
    }* methods;
    byte pad[0x3b8 - 8];
    Object* physics;
    byte pad2[0x5980 - 0x3c0];
    Schedule* schedule;
    byte pad3[0x5b40 - 0x5988];
    int settings;
    byte pad4[0x5bfc - 0x5b44];
    unsigned flags;
    byte pad5[0x5c28 - 0x5c00];
    Navigator* navigator;
    byte pad6[0x5d80 - 0x5c30];
    bool moving;
};
struct ConVar
{
    byte pad[0x68];
    float value;
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" ConVar* g_Force_1423A2088;
extern "C" int SelectSequence_140CC53A0(NPC*, int);
extern "C" bool HasSequenceFlag_140B4C790(NPC*, int, int);
}

// @decomp va=0x140e86110 symbol=CheckPushForce_140E86110 status=cleaned name=CheckPushForce subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckPushForce_140E86110(NPC* npc, const Vector* force)
{
    if (g_Settings_165E4B850[npc->settings].allowPush && npc->methods->IsMoving(npc)
        && npc->navigator->type == 5)
        return true;
    if (npc->flags & 0x400)
        return true;
    if (npc->schedule && npc->schedule->id == 65 && npc->moving)
        return true;
    float mass = npc->physics ? npc->physics->methods->GetMass(npc->physics) : 1.0f;
    float limit = mass * g_Force_1423A2088->value;
    if (force->x * force->x + force->y * force->y + force->z * force->z > limit * limit)
        return true;
    int sequence = SelectSequence_140CC53A0(npc, 147);
    if (sequence == -1 || !HasSequenceFlag_140B4C790(npc, sequence, 64))
        return true;
    return false;
}
} // namespace src_u5

// --- Merged from an1_react_damage_large.cpp ---
namespace src_u6 {
// Server AI respond to damage.

namespace
{
struct Vector { float x, y, z; };
struct NPC;
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Motor
{
    void* methods;
    NPC* owner;
    byte pad[0x9c - 16];
    float idealYaw;
};
struct Memory
{
    byte pad[0x2c];
    float lastSeen;
};
struct Node
{
    void* links;
    NPC* key;
    Memory* value;
};
struct Enemies
{
    byte pad[0x18];
    void* compare;
    Node* nodes;
};
struct NPC
{
    struct Methods
    {
        void* pad[127];
        NPC* (*GetEnemy)(NPC*);
        void* pad2[168 - 128];
        Vector* (*WorldSpaceCenter)(NPC*, Vector*);
        void* pad3[433 - 169];
        float (*CalcIdealYaw)(NPC*, const Vector*);
    }* methods;
    byte pad[0x164c - 8];
    Vector attackDir;
    byte pad2[0x5a34 - 0x1658];
    unsigned conditions;
    byte pad3[0x5c48 - 0x5a38];
    Motor* motor;
    byte pad4[0x5cd0 - 0x5c50];
    Enemies* enemies;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" byte Find_140F35900(void*, NPC**);
extern "C" Vector* GetEnemyLKP_140EA46A0(NPC*);
extern "C" Vector* LastKnownPosition_140F03070(Enemies*, NPC*);

__forceinline Memory* FindUnknown(Enemies* enemies, bool retry)
{
    NPC* key = nullptr;
    byte index = Find_140F35900(&enemies->compare, &key);
    if (retry && index == 255)
    {
        key = nullptr;
        index = Find_140F35900(&enemies->compare, &key);
    }
    return index != 255 ? enemies->nodes[index].value : nullptr;
}

__forceinline float LastSeen(Enemies* enemies)
{
    Memory* memory = FindUnknown(enemies, true);
    return memory ? memory->lastSeen : -FLT_MAX;
}
}

// @decomp va=0x140e93330 symbol=RespondToDamage_140E93330 status=cleaned name=RespondToDamage subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool RespondToDamage_140E93330(NPC* npc)
{
    if ((static_cast<byte>(npc->conditions >> 15) & 1) || (static_cast<byte>(npc->conditions >> 16) & 1) ||
        (!npc->methods->GetEnemy(npc) && gpGlobals_14D4EC368->curtime - LastSeen(npc->enemies) < 3.0f))
    {
        Vector target;
        if (npc->methods->GetEnemy(npc))
        {
            const Vector& pos = *GetEnemyLKP_140EA46A0(npc);
            target.x = pos.x;
            target.y = pos.y;
            target.z = pos.z;
        }
        else if (FindUnknown(npc->enemies, false))
        {
            const Vector& pos = *LastKnownPosition_140F03070(npc->enemies, reinterpret_cast<NPC*>(1));
            target.x = pos.x;
            target.y = pos.y;
            target.z = pos.z;
        }
        else if (npc->attackDir.x * npc->attackDir.x + npc->attackDir.y * npc->attackDir.y > 0.0f)
        {
            Vector center;
            const Vector& pos = *npc->methods->WorldSpaceCenter(npc, &center);
            target.x = pos.x - npc->attackDir.x * 128.0f;
            target.y = pos.y - npc->attackDir.y * 128.0f;
            target.z = pos.z - npc->attackDir.z * 128.0f;
        }
        else
            return true;
        Motor* motor = npc->motor;
        motor->idealYaw = motor->owner->methods->CalcIdealYaw(motor->owner, &target);
        return true;
    }
    return false;
}
} // namespace src_u6

// --- Merged from an1_script_settings_large.cpp ---
namespace src_u7 {
// Server AI get squad centroid, set script attack sequence, set script death activity, and related helpers.

namespace
{
struct Vector { float x, y, z; };
struct Squad;
struct NPC
{
    byte pad[0x5b24];
    int attackSequence, deathActivity;
    byte pad2[0x5b40 - 0x5b2c];
    int settings;
    byte pad3[0x5dd0 - 0x5b44];
    Squad* squad;
};
struct Settings
{
    byte pad[0x1950];
    float radius;
    byte pad2[0x1e10 - 0x1954];
};
struct Assault
{
    byte pad[0x60];
    Vector direction;
    byte pad2[0xa4 - 0x6c];
    float radius, tolerance;
    byte pad3[4];
    bool useDirection;
};
struct Activity { int id, flags; };

extern "C" Settings* g_Settings_165E4B850;
extern "C" Activity* g_Activities_1657892E8;
extern "C" byte g_ActivityMap_1657895E0[];
extern "C" Vector g_Zero_167215060;
extern "C" Vector* Centroid_140CA4600(Squad*);
extern "C" int LookupSequence_140B48740(NPC*, const char*);
extern "C" int LookupActivity_140C95E10(void*, const char*);
extern "C" __declspec(noalias) bool GetAssault_140D10580(NPC*, Assault**);
extern "C" const char* DebugName_140B61E30(NPC*);
extern "C" __declspec(noalias) void Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140ebf2e0 symbol=GetSquadCentroid_140EBF2E0 status=cleaned name=GetSquadCentroid subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* GetSquadCentroid_140EBF2E0(NPC* npc, Vector* __restrict out)
{
    if (npc->squad)
    {
        *out = *Centroid_140CA4600(npc->squad);
        return out;
    }
    Error_1408DDB70("GetSquadCentroid: npc %s is not in a squad", DebugName_140B61E30(npc));
    *out = g_Zero_167215060;
    return out;
}

// @decomp va=0x140ec00a0 symbol=SetScriptAttackSequence_140EC00A0 status=cleaned name=SetScriptAttackSequence subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetScriptAttackSequence_140EC00A0(NPC* npc, const char* name)
{
    if (!name)
    {
        Error_1408DDB70("Bad sequence name");
        return;
    }
    int id = LookupSequence_140B48740(npc, name);
    if (id == -1)
        Error_1408DDB70("invalid sequence %s", name);
    else
        npc->attackSequence = id;
}

// @decomp va=0x140ec0110 symbol=SetScriptDeathActivity_140EC0110 status=cleaned name=SetScriptDeathActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetScriptDeathActivity_140EC0110(NPC* npc, const char* name)
{
    int index = LookupActivity_140C95E10(g_ActivityMap_1657895E0, name);
    Activity* act = index < 0 ? nullptr : &g_Activities_1657892E8[index];
    if (!act || act->id == -1)
        Error_1408DDB70("Activity '%s' does not exist", name);
    else
        npc->deathActivity = act->id;
}

// @decomp va=0x140ebe1a0 symbol=SetAssaultRadius_140EBE1A0 status=cleaned name=SetAssaultRadius subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetAssaultRadius_140EBE1A0(NPC* npc, float radius)
{
    __declspec(align(16)) Assault* assault;
    if (!GetAssault_140D10580(npc, &assault))
    {
        Error_1408DDB70("AI %s does not support assault behavior\n", DebugName_140B61E30(npc));
        return;
    }
    float minimum = g_Settings_165E4B850[npc->settings].radius;
    assault->radius = minimum > radius ? minimum : radius;
    if (assault->tolerance > assault->radius)
        assault->tolerance = assault->radius;
}

// @decomp va=0x140ebe230 symbol=SetAssaultTolerance_140EBE230 status=cleaned name=SetAssaultTolerance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetAssaultTolerance_140EBE230(NPC* npc, float tolerance)
{
    __declspec(align(16)) Assault* assault;
    if (!GetAssault_140D10580(npc, &assault))
    {
        Error_1408DDB70("AI %s does not support assault behavior\n", DebugName_140B61E30(npc));
        return;
    }
    assault->tolerance = 16.0f > tolerance ? 16.0f : tolerance;
}

// @decomp va=0x140ebe3c0 symbol=SetAssaultDirection_140EBE3C0 status=cleaned name=SetAssaultDirection subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetAssaultDirection_140EBE3C0(NPC* npc, const Vector& dir, bool enabled)
{
    Assault* assault;
    if (!GetAssault_140D10580(npc, &assault))
    {
        Error_1408DDB70("AI %s does not support assault behavior\n", DebugName_140B61E30(npc));
        return;
    }
    assault->direction.x = dir.x;
    assault->direction.y = dir.y;
    assault->direction.z = dir.z;
    assault->useDirection = enabled;
}
} // namespace src_u7

// --- Merged from an1_shot_rest_large.cpp ---
namespace src_u8 {
// Server AI limit shot rest.

namespace
{
struct Weapon
{
    byte pad[0x2290];
    float maxDelay;
};
struct Entry
{
    Weapon* entity;
    unsigned serial;
    byte pad[36];
};
struct Inventory
{
    byte pad[0x44];
    unsigned activeWeapon;
};
struct NPC
{
    struct Methods
    {
        void* pad[127];
        void* (*GetEnemy)(NPC*);
        void* pad2[331 - 128];
        Inventory* (*GetInventory)(NPC*);
    }* methods;
    byte pad[0x5d38 - 8];
    float nextShot;
    byte pad2[0x5d4c - 0x5d3c];
    bool resting;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Entry g_Entities_14241F1A8[];
__forceinline Weapon* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    unsigned index = static_cast<unsigned short>(handle);
    Entry& entry = g_Entities_14241F1A8[index];
    unsigned serial = handle >> 16;
    if (entry.serial != serial)
        return nullptr;
    return entry.entity;
}
}

// @decomp va=0x140e99c40 symbol=LimitShotRest_140E99C40 status=cleaned name=LimitShotRest subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void LimitShotRest_140E99C40(NPC* npc)
{
    if (npc->resting && npc->nextShot > gpGlobals_14D4EC368->curtime)
    {
        Weapon* weapon = Resolve(npc->methods->GetInventory(npc)->activeWeapon);
        if (weapon && weapon->maxDelay > 0)
        {
            float limit = gpGlobals_14D4EC368->curtime + weapon->maxDelay;
            if (npc->nextShot > limit)
                npc->nextShot = limit;
        }
    }
}
} // namespace src_u8

// --- Merged from an1_squad_large.cpp ---
namespace src_u9 {
// Server AI init sleep, weapon direction, set squad, and related helpers.

namespace
{
struct Vector
{
    float x, y, z;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Weapon
{
    byte pad[0x2216];
    bool useAttachment;
};
struct Input
{
    byte pad[16];
    const char* name;
    byte pad2[12];
    int type;
};
struct NPC
{
    struct Methods
    {
        void* slots[85];
        bool (*IsMoving)(NPC*);
        void* pad[386 - 86];
        void (*Init)(NPC*);
    }* methods;
    byte pad[0xdc0 - 8];
    bool animating;
    byte pad2[0x59c8 - 0xdc1];
    float lastRealThinkTime;
    byte pad3[0x5aa4 - 0x59cc];
    int sleepState, sleepFlags;
    byte pad4[0x5ad0 - 0x5aac];
    unsigned short modifiers[36];
    long long modifierCount;
    byte pad5[0x5bf8 - 0x5b20];
    unsigned capabilities;
    byte pad6[0x5dd0 - 0x5bfc];
    void* squad;
    const char* squadName;
    byte pad7[0x5e64 - 0x5de0];
    Vector lastAutoMoveDelta;
    byte pad8[0x63ff - 0x5e70];
    bool allowPushDuringAnim;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void SetThink_140B5E900(NPC*, void*);
extern "C" void Sleep_140E8FB80(NPC*);
extern "C" int Attachment_140FF8B50(Weapon*);
extern "C" void AttachmentMatrix_140CC8140(Weapon*, int, float (*)[4]);
extern "C" void LeaveSquad_140CA3DE0(void*, NPC*);
extern "C" void* JoinSquad_140E85C60(NPC*, NPC*, const char*);
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" int LookupSequence_140B48740(NPC*, const char*);
extern "C" int AddLayer_140CCE1B0(NPC*, int, bool, int);
extern "C" void UpdateLayer_140B439C0(NPC*, int);
}

// @decomp va=0x140e99ce0 symbol=InitSleep_140E99CE0 status=cleaned name=InitSleep subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void InitSleep_140E99CE0(NPC* npc)
{
    npc->methods->Init(npc);
    SetThink_140B5E900(npc, nullptr);
    if (npc->sleepState == 4)
    {
        npc->sleepFlags |= 1;
        npc->sleepState = 0;
    }
    if (npc->sleepState == 5)
    {
        npc->sleepFlags |= 2;
        npc->sleepState = 0;
    }
    if (npc->sleepState > 0)
        Sleep_140E8FB80(npc);
    npc->lastRealThinkTime = gpGlobals_14D4EC368->curtime;
}

// @decomp va=0x140ea1f60 symbol=WeaponDirection_140EA1F60 status=cleaned name=WeaponDirection subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool WeaponDirection_140EA1F60(Weapon* weapon, Vector* out)
{
    if (!weapon)
        return false;
    if (!weapon->useAttachment)
        return false;
    int index = Attachment_140FF8B50(weapon);
    if (index < 0)
        return false;
    float matrix[3][4];
    AttachmentMatrix_140CC8140(weapon, index, matrix);
    out->x = matrix[0][0];
    out->y = matrix[1][0];
    out->z = matrix[2][0];
    return true;
}

// @decomp va=0x140eb90b0 symbol=SetSquad_140EB90B0 status=cleaned name=SetSquad subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetSquad_140EB90B0(NPC* npc, const Input* input)
{
    if (!(npc->capabilities & 0x40000))
        return;
    npc->squadName = input->type == 2 ? input->name : nullptr;
    if (!npc->squadName)
    {
        if (npc->squad)
        {
            LeaveSquad_140CA3DE0(npc->squad, npc);
            npc->squad = nullptr;
        }
    }
    else
        npc->squad = JoinSquad_140E85C60(npc, npc, npc->squadName);
}

// @decomp va=0x140eb9a30 symbol=AddSequenceLayer_140EB9A30 status=cleaned name=AddSequenceLayer subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AddSequenceLayer_140EB9A30(NPC* npc, const char* name, bool loop)
{
    int seq = LookupSequence_140B48740(npc, name);
    if (seq == -1)
    {
        ScriptError_1408DDB70("Invalid sequence: %s", name);
        return;
    }
    int layer = AddLayer_140CCE1B0(npc, seq, loop, 0);
    if (layer != -1)
        UpdateLayer_140B439C0(npc, layer);
}

// @decomp va=0x140ebb090 symbol=CanPush_140EBB090 status=cleaned name=CanPush subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanPush_140EBB090(NPC* npc)
{
    if (npc->allowPushDuringAnim && npc->animating)
        return true;
    const Vector& v = npc->lastAutoMoveDelta;
    return !npc->methods->IsMoving(npc) && v.x * v.x + v.y * v.y + v.z * v.z <= 0.0f;
}
} // namespace src_u9

// --- Merged from an1_squad_position_large.cpp ---
namespace src_u10 {
// Server AI script get squad position.

using namespace ScriptNumeric;
namespace
{
struct Vector { float x, y, z; };
struct Squad
{
    byte pad[0xd0];
    Vector position;
};
struct NPC
{
    byte pad[0x5dd0];
    Squad* squad;
};
extern "C" Vector g_Invalid_141F06DE0;
extern "C" void PushVector_141061D30(VM*, const Vector*);
}
extern Value g_sqNullValue_142348B20;

static FORCEINLINE void PushNull(VM* vm)
{
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (g_sqNullValue_142348B20.type & 0x08000000)
        ++g_sqNullValue_142348B20.object->refs;
    ReplaceSlot(slot, g_sqNullValue_142348B20);
}

// @decomp va=0x140ebfc40 symbol=Script_GetSquadPosition_140EBFC40 status=cleaned name=Script_GetSquadPosition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int Script_GetSquadPosition_140EBFC40(NPC* npc, VM* vm)
{
    if (!npc->squad)
    {
        PushNull(vm);
        return 1;
    }
    const Vector& pos = npc->squad->position;
    if (g_Invalid_141F06DE0.x == pos.x && g_Invalid_141F06DE0.y == pos.y && g_Invalid_141F06DE0.z == pos.z)
    {
        PushNull(vm);
        return 1;
    }
    PushVector_141061D30(vm, &pos);
    return 1;
}
} // namespace src_u10

// --- Merged from an1_touch_large.cpp ---
namespace src_u11 {
// Server AI NPC touch.

namespace
{
struct Vector { float x, y, z; };
struct Globals
{
    byte pad[0x3c];
    int mode;
};
struct Entity
{
    struct Methods
    {
        void* slots[93];
        bool (*IsPlayer)(Entity*);
        bool (*IsNPC)(Entity*);
        void* pad[428 - 95];
        bool (*IsEnemy)(Entity*, Entity*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags, stateFlags;
    byte pad2[0x450 - 0x238];
    Vector origin;
};
struct Player : Entity
{
    byte pad[0x5f08 - sizeof(Entity)];
    byte* data;
    byte pad2[0x60dc - 0x5f10];
    unsigned buttons;
};
struct NPC : Entity
{
    byte pad[0x5b4 - sizeof(Entity)];
    unsigned aiFlags;
    byte pad2[0x5a38 - 0x5b8];
    unsigned conditions;
    byte pad3[0x5a6c - 0x5a3c];
    int state;
    byte pad4[0x5cd8 - 0x5a70];
    unsigned memory;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" unsigned g_ModeOffset_1423880E0;
extern "C" float g_MinLength_163FEA524;
extern "C" void BaseTouch_140CF8940(NPC*, Entity*);
extern "C" void CalcAbsolutePosition_140D00790(Entity*);
extern "C" void UpdateEnemyMemory_140E94180(NPC*, Entity*, Vector*, int, Entity*);
extern "C" const Vector* GetVelocity_140B38820(Player*);
extern "C" const Vector* GetPosition_140B38600(Entity*);
extern "C" void MoveAway_140EBB540(NPC*, Player*, Vector);
}

// @decomp va=0x140ebb7b0 symbol=NPCTouch_140EBB7B0 status=cleaned name=NPCTouch subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void NPCTouch_140EBB7B0(NPC* npc, Entity* other)
{
    BaseTouch_140CF8940(npc, other);
    if (!other->methods->IsPlayer(other))
        return;
    if (npc->methods->IsEnemy(npc, other))
    {
        if (static_cast<byte>(other->flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(other);
        UpdateEnemyMemory_140E94180(npc, other, &other->origin, 3, other);
        return;
    }
    if (npc->memory & 1)
        return;
    Player* player = other->methods->IsPlayer(other) ? static_cast<Player*>(other) : nullptr;
    if ((static_cast<byte>(npc->aiFlags >> 14) & 1) || npc->state > 3 || (player->stateFlags & 0x8000))
        return;
    if (npc->methods->IsNPC(npc))
    {
        int mode = *reinterpret_cast<int*>(player->data + g_ModeOffset_1423880E0);
        if (mode != 1 && mode != 3 && gpGlobals_14D4EC368->mode == 3)
            return;
    }
    if (!(player->buttons & 0x618))
    {
        const Vector& v = *GetVelocity_140B38820(player);
        if (!(v.x * v.x + v.y * v.y > 2500.0f))
            return;
    }
    npc->conditions |= 0x10000000;
    const Vector& from = *GetPosition_140B38600(player);
    const Vector& to = *GetPosition_140B38600(npc);
    float x = to.x - from.x;
    float y = to.y - from.y;
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + 0.0f)));
    float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
    Vector direction = {scale * x, scale * y, scale * 0.0f};
    MoveAway_140EBB540(npc, player, direction);
}
} // namespace src_u11

// --- Merged from an1_unreachable_large.cpp ---
namespace src_u12 {
// Server AI remember unreachable.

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
struct Entity
{
    void* methods;
    unsigned handle;
    byte pad[0x230 - 12];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;

    __forceinline const Vector& GetAbsOrigin();
};
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
struct Globals
{
    byte pad[16];
    float curtime;
};
extern "C" void CalculateAbsPosition_140D00790(Entity*);
extern "C" Entry g_Entities_14241F1A8[];
extern "C" Globals* gpGlobals_14D4EC368;

__forceinline const Vector& Entity::GetAbsOrigin()
{
    if (static_cast<byte>(flags >> 11) & 1)
        CalculateAbsPosition_140D00790(this);
    return origin;
}

struct Unreachable
{
    unsigned handle;
    float expires;
    Vector pos;

    __forceinline Entity* Get() const
    {
        unsigned h = handle;
        if (h != ~0u)
        {
            unsigned index = static_cast<unsigned short>(h);
            unsigned serial = h >> 16;
            if (g_Entities_14241F1A8[index].serial == serial)
                return g_Entities_14241F1A8[index].entity;
        }
        return nullptr;
    }
};
struct List
{
    Unreachable* data;
    long long capacity, growSize;
    int count;

    __forceinline void Remove(int i)
    {
        if (count > 0)
        {
            if (i != count - 1)
                data[i] = data[count - 1];
            --count;
        }
    }
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
    }* methods;
    byte pad[0x5bec - 8];
    int enemiesSerial;
    byte pad2[0x5c08 - 0x5bf0];
    List unreachable;
};
extern "C" void Grow_140F3E810(List*, int);

__forceinline void Update(NPC* npc, int i, Entity* enemy, float duration)
{
    npc->unreachable.data[i].expires = gpGlobals_14D4EC368->curtime + duration;
    const Vector& pos = enemy->GetAbsOrigin();
    npc->unreachable.data[i].pos.Assign(pos);
}
}

// @decomp va=0x140e9a170 symbol=RememberUnreachable_140E9A170 status=cleaned name=RememberUnreachable subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RememberUnreachable_140E9A170(NPC* npc, Entity* enemy, float duration)
{
    if (enemy == npc->methods->GetEnemy(npc))
        npc->enemiesSerial = -1;
    for (int i = npc->unreachable.count - 1; i >= 0; --i)
    {
        if (enemy == npc->unreachable.data[i].Get())
        {
            Update(npc, i, enemy, duration);
            return;
        }
    }
    List& list = npc->unreachable;
    int index = list.count;
    Grow_140F3E810(&list, 1);
    list.data[index].handle = ~0u;
    unsigned& handle = list.data[index].handle;
    handle = enemy ? enemy->handle : ~0u;
    list.data[index].expires = gpGlobals_14D4EC368->curtime + duration;
    const Vector& pos = enemy->GetAbsOrigin();
    list.data[index].pos.Assign(pos);
}
} // namespace src_u12

// --- Merged from an1_update_enemy_large.cpp ---
namespace src_u13 {
// Server AI update enemy memory.

namespace
{
struct Vector
{
    float x, y, z;
    __forceinline void Copy(const Vector& src) { x = src.x; y = src.y; z = src.z; }
};
struct Entity
{
    struct Methods
    {
        void* slots[142];
        int (*GetTargetType)(Entity*);
    }* methods;
};
struct EnemyInfo
{
    byte pad[0x28];
    float lastSeen;
    byte pad2[0x60 - 0x2c];
    float duration;
    bool alerted;
};
struct Node { byte pad[16]; EnemyInfo* info; };
struct Map { void* root; Node* nodes; };
extern "C" byte Find_140F35900(Map*, Entity**);
struct Enemies
{
    byte pad[24];
    Map map;

    __forceinline EnemyInfo* Find(Entity* enemy, bool fallback = false)
    {
        Entity* key = enemy;
        if (key == reinterpret_cast<Entity*>(1))
            key = nullptr;
        Map* lookup = &map;
        byte index = Find_140F35900(lookup, &key);
        if (fallback && index == 255)
        {
            key = nullptr;
            index = Find_140F35900(lookup, &key);
        }
        return index == 255 ? nullptr : map.nodes[index].info;
    }
};
struct Senses { byte pad[0x538]; byte lock[40]; };
struct NPC
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
    byte pad3[0x5a6c - 0x45c];
    int state;
    byte pad4[0x5a88 - 0x5a70];
    int desiredState;
    int unused;
    int pendingState;
    byte pad5[0x5b40 - 0x5a94];
    int settings;
    Senses* senses;
    byte pad6[0x5bc8 - 0x5b50];
    float alertTime;
    bool alertPending;
    byte pad7[0x5bfc - 0x5bcd];
    int memory;
    byte pad8[0x5cd0 - 0x5c00];
    Enemies* enemies;
    byte pad9[0x5d0c - 0x5cd8];
    float lastAlert;
    byte pad10[0x5dd0 - 0x5d10];
    void* squad;
    byte pad11[0x5eb4 - 0x5dd8];
    float alertDist, alertDistAlt, unusedDist, combatDist;
};
struct Settings
{
    byte pad[0x7b0];
    float duration;
    byte pad2[0x1922 - 0x7b4];
    bool alert;
    float alertDist, alertDistAlt;
    byte pad3[0x1e10 - 0x192c];
};
struct ConVar { byte pad[0x68]; float value; };
struct Globals { byte pad[16]; float curtime; };
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" ConVar* g_AlertDelay_1427C2268;
extern "C" void AlertSquad_140E93FC0(NPC*, Entity*, Vector*, bool);
extern "C" void GetAlertRange_140E9A690(NPC*, Entity*, EnemyInfo*, float*);
extern "C" bool Remember_140F02880(Enemies*, Entity*, Vector*, float, int, bool);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
}

// @decomp va=0x140e94180 symbol=UpdateEnemyMemory_140E94180 status=cleaned name=UpdateEnemyMemory subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool UpdateEnemyMemory_140E94180(NPC* npc, Entity* enemy, Vector* pos, int reason, void* informer)
{
    EnterCriticalSection(npc->senses->lock);
    bool firsthand = !informer || informer == npc;
    if (static_cast<byte>(npc->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(npc);
    float x = pos->x - npc->origin.x;
    float y = pos->y - npc->origin.y;
    float z = pos->z - npc->origin.z;
    float distance = y*y + x*x + z*z;

    if (g_Settings_165E4B850[npc->settings].alert)
        npc->lastAlert = gpGlobals_14D4EC368->curtime;
    else if (enemy)
    {
        EnemyInfo* info = npc->enemies->Find(enemy);
        float range = FLT_MAX;
        GetAlertRange_140E9A690(npc, enemy, info, &range);
        if (distance < range*range)
            npc->lastAlert = gpGlobals_14D4EC368->curtime;
    }
    if (reason == 6 && enemy)
    {
        Enemies* list = npc->enemies;
        EnemyInfo* info = list->Find(enemy, true);
        float lastSeen = info ? info->lastSeen : -FLT_MAX;
        if (lastSeen > gpGlobals_14D4EC368->curtime - 5.0f)
        {
            LeaveCriticalSection(npc->senses->lock);
            return false;
        }
    }

    bool added = Remember_140F02880(npc->enemies, enemy, pos, 0, reason, firsthand);
    if (!firsthand)
    {
        if (enemy && added && npc->state == 1)
        {
            npc->pendingState = 0;
            npc->desiredState = 1;
        }
    }
    else if (enemy && npc->squad && !(npc->memory & 0x2000))
    {
        float range;
        if (!enemy->methods->GetTargetType(enemy))
            range = npc->alertDist >= 0.0f ? npc->alertDist : g_Settings_165E4B850[npc->settings].alertDist;
        else
            range = npc->alertDistAlt >= 0.0f ? npc->alertDistAlt : g_Settings_165E4B850[npc->settings].alertDistAlt;
        if (npc->combatDist > 0 && npc->state == 3)
            range = npc->combatDist;
        if (distance < range*range)
        {
            if (!npc->alertPending)
            {
                float delay = g_AlertDelay_1427C2268->value;
                Globals* globals = gpGlobals_14D4EC368;
                npc->alertPending = true;
                npc->alertTime = delay + globals->curtime;
            }
            else if (gpGlobals_14D4EC368->curtime - npc->alertTime > -0.001)
                AlertSquad_140E93FC0(npc, enemy, pos, reason == 0);
        }
    }
    if (enemy && added)
    {
        EnemyInfo* info = npc->enemies->Find(enemy);
        if (info)
        {
            info->duration = g_Settings_165E4B850[npc->settings].duration;
            info->alerted = false;
        }
    }
    LeaveCriticalSection(npc->senses->lock);
    return added;
}
} // namespace src_u13

// --- Merged from an1_weapon_condition_large.cpp ---
namespace src_u14 {
// Server AI check weapon condition.

namespace
{
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Settings
{
    byte pad[0x1b18];
    float moveSpeed;
    byte pad2[0x1e10 - 0x1b1c];
};
struct WeaponData
{
    byte pad[0x328];
    int targetType;
    int reserved;
    int condition;
    int reserved2;
    float distance;
};
struct Weapon
{
    byte pad[0x1580];
    int activity;
    byte pad2[0x15a8 - 0x1584];
    WeaponData* data;
    byte pad3[0x23e0 - 0x15b0];
    int mode;
    byte pad4[0x29fc - 0x23e4];
    float lastDistance;
};
struct Path
{
    byte pad[0xf8];
    int goalType;
};
struct Navigator
{
    byte pad[0x40];
    Path* path;
};
struct NPC
{
    struct Methods
    {
        void* pad[127];
        NPC* (*GetEnemy)(NPC*);
        void* pad2[142 - 128];
        int (*GetTargetType)(NPC*);
    }* methods;
    byte pad[0x5a34 - 8];
    unsigned conditions[2];
    byte pad2[0x5a74 - 0x5a3c];
    int lastSchedSelectorState;
    byte pad3[0x5b40 - 0x5a78];
    int settings;
    byte pad4[0x5ba0 - 0x5b44];
    float distToEnemyLKP;
    byte pad5[0x5c28 - 0x5ba4];
    Navigator* nav;
    byte pad6[0x64a0 - 0x5c30];
    float aiMovementSpeed;
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" int WeaponMode_140FBB8D0(Weapon*, NPC*);
extern "C" const int* CurrentTask_140ED65C0(NPC*);
extern "C" float LastEnemyTime_140EA47B0(NPC*);
extern "C" bool HasActivity_140B58FA0(NPC*, int);
}

// @decomp va=0x140e9bb90 symbol=CheckWeaponCondition_140E9BB90 status=cleaned name=CheckWeaponCondition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int CheckWeaponCondition_140E9BB90(NPC* npc, Weapon* weapon)
{
    WeaponData* data = weapon->data;
    if (data->targetType != 2)
    {
        NPC* enemy = npc->methods->GetEnemy(npc);
        if (enemy && enemy->methods->GetTargetType(enemy) != data->targetType)
            return 0;
    }
    switch (data->condition)
    {
    case 1:
    {
        NPC* enemy = npc->methods->GetEnemy(npc);
        if (enemy && WeaponMode_140FBB8D0(weapon, enemy) == weapon->mode)
            return 1;
        return 0;
    }
    case 3:
    {
        if (static_cast<byte>(npc->conditions[1] >> 21) & 1)
            return 1;
        if (npc->nav->path->goalType && npc->aiMovementSpeed > g_Settings_165E4B850[npc->settings].moveSpeed * 0.75f)
            return 1;
        const int* task = CurrentTask_140ED65C0(npc);
        if (task && (*task == 118 || *task == 120))
            return 1;
        return 0;
    }
    case 4:
        if (npc->lastSchedSelectorState != 5)
            return 0;
        if (gpGlobals_14D4EC368->curtime - LastEnemyTime_140EA47B0(npc) < 0.5f)
            return 1;
        break;
    case 5:
        if (npc->lastSchedSelectorState == 5 && (static_cast<byte>(npc->conditions[0] >> 6) & 1))
            return 1;
        return npc->distToEnemyLKP < 500.0f;
    case 7:
        if (!HasActivity_140B58FA0(npc, weapon->activity))
            return 0;
        break;
    case 9:
    {
        float threshold = weapon->data->distance;
        if ((weapon->lastDistance < threshold && npc->distToEnemyLKP > threshold) ||
            (weapon->lastDistance > threshold && npc->distToEnemyLKP < threshold))
        {
            weapon->lastDistance = npc->distToEnemyLKP;
            return 1;
        }
        return 0;
    }
    }
    return 2;
}
} // namespace src_u14

// --- Merged from an1_weapon_los_large.cpp ---
namespace src_u15 {
// Server AI weapon LOS condition.

namespace
{
static __forceinline __m128 FastSinCos(float x)
{
    const float kHalfPi = 1.5707963705062866f;
    __m128 vx = _mm_set1_ps(x);
    vx = _mm_add_ps(vx, _mm_set_ss(kHalfPi));

    __m128 v2oPi = _mm_set1_ps(0.6366197466850281f);
    __m128i j = _mm_cvtps_epi32(_mm_mul_ps(v2oPi, vx));
    __m128 fj = _mm_cvtepi32_ps(j);

    __m128i one = _mm_set1_epi32(1);
    __m128i two = _mm_set1_epi32(2);
    __m128i odd = _mm_cmpeq_epi32(_mm_and_si128(j, one), _mm_setzero_si128());
    __m128i sign = _mm_slli_epi32(_mm_and_si128(j, two), 30);

    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(1.57080078125f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-4.453584551811218e-06f), fj));
    vx = _mm_sub_ps(vx, _mm_mul_ps(_mm_set1_ps(-8.705515197604541e-10f), fj));

    __m128 x2 = _mm_mul_ps(vx, vx);
    __m128 c = _mm_set1_ps(2.468598904670216e-05f);
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.0013888815883547068f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(0.0416666604578495f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(-0.5f));
    c = _mm_add_ps(_mm_mul_ps(c, x2), _mm_set1_ps(1.0f));

    __m128 s = _mm_set1_ps(-0.0001958646171260625f);
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(0.008332686498761177f));
    s = _mm_add_ps(_mm_mul_ps(s, x2), _mm_set1_ps(-0.16666662693023682f));
    s = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(x2, vx)), vx);

    __m128 fmask = _mm_castsi128_ps(odd);
    __m128 res = _mm_or_ps(_mm_andnot_ps(fmask, c), _mm_and_ps(s, fmask));
    return _mm_xor_ps(res, _mm_castsi128_ps(sign));
}

struct Vector { float x, y, z; };
struct Surface { void* name; int props, flags; };
struct Trace
{
    byte pad[0x30];
    float fraction;
    byte pad2[12];
    Surface surface;
    int contents;
    byte pad3[0x180 - 0x54];
};
struct Weapon
{
    byte pad[0x2eb * 12];
    Vector spread[8];
};
struct NPC
{
    struct Methods
    {
        void* slots[94];
        bool (*IsTitan)(NPC*);
        void* pad[127 - 95];
        NPC* (*GetEnemy)(NPC*);
        void* pad2[466 - 128];
        bool (*PlayerInSpread)(NPC*, Vector*, Vector*, float, float, bool);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
    byte pad3[0x594 - 0x45c];
    int team;
    byte pad4[0x1674 - 0x598];
    int proficiency;
    byte pad5[0x5a38 - 0x1678];
    unsigned conditions;
    byte pad6[0x5bf8 - 0x5a3c];
    unsigned capabilities;
    byte pad7[0x5dd0 - 0x5bfc];
    void* squad;
};
extern "C" Surface g_DefaultSurface_14131BA60;
extern "C" NPC** g_NPCs_1657894A8;
extern "C" int g_Count_1657894C0;
extern "C" Weapon* GetActiveWeapon_140B54880(NPC*);
extern "C" bool WeaponLOS_140FFF370(Weapon*, Vector*, Vector*, bool, bool, Trace*, Vector*);
extern "C" float GetSpreadScale_140EA2B60(NPC*);
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" bool EntityInSpread_140E87730(NPC*, NPC*, Vector*, Vector*, Vector*, float, float);
extern "C" bool SquadInSpread_140EDD390(NPC*, Vector*, Vector*, float, float);
}

// @decomp va=0x140e93a70 symbol=WeaponLOSCondition_140E93A70 status=cleaned name=WeaponLOSCondition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool WeaponLOSCondition_140E93A70(NPC* npc, Vector* start, Vector* target, bool trace, bool setConditions, Trace* result)
{
    memset(result, 0, sizeof(*result));
    result->surface = g_DefaultSurface_14131BA60;
    result->fraction = 1.0f;
    result->contents = 0;
    Vector shoot = *start;
    Weapon* weapon = GetActiveWeapon_140B54880(npc);
    bool clear = weapon ? WeaponLOS_140FFF370(weapon, start, target, trace, setConditions, result, &shoot) : false;
    if (npc->capabilities & 0x180000)
    {
        float cone = 0.9063078165f;
        if (weapon)
        {
            float base = weapon->spread[npc->proficiency].x;
            float spread = GetSpreadScale_140EA2B60(npc) * base;
            if (spread > 15.0f)
                cone = _mm_cvtss_f32(FastSinCos((spread * 0.5f) * 0.017453292519943295f));
            else
                cone = 0.9659258127f;
        }
        if ((npc->capabilities & 0x80000) && npc->methods->PlayerInSpread(npc, &shoot, target, cone, 96, true))
        {
            if (setConditions)
                npc->conditions |= 0x4000;
            clear = false;
        }
        else if (clear && (npc->capabilities & 0x100000))
        {
            bool blocked = false;
            if (npc->methods->IsTitan(npc))
            {
                int count = g_Count_1657894C0;
                NPC** list = count > 0 ? g_NPCs_1657894A8 : nullptr;
                int team = npc->team;
                for (int i = 0; i < count; ++i)
                {
                    NPC* other = list[i];
                    if (team != other->team || other == npc || !other->methods->IsTitan(other))
                        continue;
                    if (static_cast<byte>(other->flags >> 11) & 1)
                        CalcAbsolutePosition_140D00790(other);
                    if (EntityInSpread_140E87730(npc, other, &shoot, target, &other->origin, cone, 36))
                    {
                        blocked = true;
                        break;
                    }
                }
            }
            else if (npc->squad && npc->methods->GetEnemy(npc) && npc->squad &&
                     SquadInSpread_140EDD390(npc, &shoot, target, cone, 36))
                blocked = true;
            if (blocked)
            {
                npc->conditions |= 0x2000;
                clear = false;
            }
        }
    }
    return clear;
}
} // namespace src_u15

// --- Merged from an2_alternate_equipment.cpp ---
namespace src_u16 {
// Server AI select alternate equipment schedule.

namespace
{
struct Entity;
struct EntityInfo
{
    Entity* entity;
    unsigned serial;
    byte pad[0x24];
};
struct Profile
{
    byte pad[0x264];
    int state;
};
struct Entity
{
    struct Methods
    {
        void* slots[142];
        int (*GetRangeMode)(Entity*);
    }* methods;
    byte base[0x15a8 - 8];
    Profile* profile;
    byte rangeState[0x2280 - 0x15b0];
    float minRange, maxRange, alternateMinRange, alternateMaxRange;
    byte state[0x2750 - 0x2290];
    unsigned status;
};
struct TargetMemory
{
    byte pad[0x44];
    unsigned handle;
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
        void* more[203];
        TargetMemory* (*GetTargetMemory)(NPC*);
    }* methods;
    byte base[0x1688 - 8];
    byte equipment[8];
    byte state[0x5ba0 - 0x1690];
    float distance;
};
}
extern "C" EntityInfo g_AI_RangeSlots[];
extern "C" bool UseSecondaryEquipment_140BF2720();
extern "C" Entity* GetEquipment_140B52DB0(void*, int);

static FORCEINLINE Entity* ResolveEnemyRangeTarget(unsigned handle)
{
    if (handle != 0xffffffffu)
    {
        const unsigned index = static_cast<unsigned short>(handle);
        const unsigned serial = handle >> 16;
        const EntityInfo* entry = &g_AI_RangeSlots[index];
        if (entry->serial == serial)
            return entry->entity;
    }
    return nullptr;
}

static FORCEINLINE bool IsInRange(Entity* item, bool alternate, float distance)
{
    float minRange = item->minRange;
    float maxRange = item->maxRange;
    if (alternate)
    {
        minRange = item->alternateMinRange;
        maxRange = item->alternateMaxRange;
    }
    return distance > minRange && maxRange > distance;
}

// @decomp va=0x140ed9390 symbol=SelectAlternateEquipmentSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectAlternateEquipmentSchedule(NPC* self)
{
    Entity* enemy = self->methods->GetEnemy(self);
    if (!enemy)
        return 0;

    Entity* target = ResolveEnemyRangeTarget(self->methods->GetTargetMemory(self)->handle);
    if (target)
    {
        const bool alternate = enemy->methods->GetRangeMode(enemy) == 1;
        if (!IsInRange(target, alternate, self->distance) && target->status - 1 > 4 && target->profile->state != 2)
        {
            Entity* item = GetEquipment_140B52DB0(self->equipment, UseSecondaryEquipment_140BF2720() ? 4 : 2);
            if (item && IsInRange(item, alternate, self->distance))
                return 67;
        }
    }
    return 0;
}
} // namespace src_u16

// --- Merged from an2_behavior_events.cpp ---
namespace src_u17 {
// Server AI can follow without enemy, select path deadline schedule, and update behavior interrupts.

namespace
{
struct Entity;
struct Behavior
{
    struct Methods
    {
        void* slots[20];
        void (*Update)(Behavior*);
    }* methods;
};
struct Navigator
{
    byte base[0x18];
    unsigned mode;
};
struct NavQuery
{
    byte base[0x30];
    void* query;
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
    }* methods;
    byte base[0x5a08 - 8];
    Behavior* behavior;
    byte pad[0x5a40 - 0x5a10];
    unsigned interrupts;
    byte navState[0x5c28 - 0x5a44];
    Navigator* navigator;
    byte queryState[8];
    NavQuery* navigationQuery;
    byte timeState[0x5d38 - 0x5c40];
    float interruptUntil;
    byte misc[0x5fdc - 0x5d3c];
    float deadline;
};
struct FollowBehavior
{
    void* methods;
    NPC* owner;
    byte base[0x70 - 0x10];
    float followDistance;
};
struct Globals
{
    byte pad[16];
    float time;
};
struct ConVar
{
    byte base[0x6c];
    int enabled;
};
}
extern "C" Globals* g_AI_ScheduleGlobals;
extern "C" ConVar* g_AI_FollowEnabled;

// @decomp va=0x140ee3cd0 symbol=CanFollowWithoutEnemy status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CanFollowWithoutEnemy(FollowBehavior* self)
{
    if (g_AI_FollowEnabled->enabled && !self->owner->methods->GetEnemy(self->owner) && self->followDistance != 0)
        return true;
    return false;
}

// @decomp va=0x140eda7a0 symbol=SelectPathDeadlineSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectPathDeadlineSchedule(NPC* self)
{
    if (self->navigationQuery->query && ((1u << self->navigator->mode) & 0xe1))
        return self->deadline > g_AI_ScheduleGlobals->time ? 0 : 111;
    return 0;
}

// @decomp va=0x140ef3560 symbol=UpdateBehaviorInterrupts status=cleaned name=UpdateBehaviorInterrupts subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateBehaviorInterrupts(NPC* self)
{
    if (self->behavior)
        self->behavior->methods->Update(self->behavior);
    if (self->interruptUntil > g_AI_ScheduleGlobals->time)
    {
        self->interrupts &= ~0x100000u;
        _ReadWriteBarrier();
        self->interrupts &= ~0x200000u;
    }
}
} // namespace src_u17

// --- Merged from an2_check_schedule_state.cpp ---
namespace src_u18 {
// Server AI check schedule state.

struct AN2NavigationProfile
{
    byte beforeRanges[0x1974];
    float primaryRange;
    float alternativeRange;
    float verticalRange;
    byte beforeThresholds[0x19c4 - 0x1980];
    float reserveFraction;
    float phaseLimit;
    float budgetFraction;
    float heightLimit;
    float phaseFraction;
    float movementFraction;
    float heightDifference;
    byte afterThresholds[0x1e10 - 0x19e0];
};

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[0x470 / 8];
        int (*GetRangeMode)(Entity*);
    }* methods;
};
struct Position
{
    float x, y, z;
};
struct ScheduleTarget;
struct NPC
{
    struct Methods
    {
        void* slots[0x3f8 / 8];
        Entity* (*GetEnemy)(NPC*);
        void* beforeState[(0xcd8 - 0x400) / 8];
        unsigned (*CheckTargetState)(NPC*, ScheduleTarget*);
        void* beforePosition[(0xd50 - 0xce0) / 8];
        const Position* (*GetChasePosition)(NPC*);
    }* methods;
    byte base[0x5a34 - 8];
    unsigned conditions;
    byte conditionState[0x5b40 - 0x5a38];
    int navigationIndex;
    byte rangeState[0x5b9c - 0x5b44];
    float distanceOffset;
    float distance;
    byte flagsState[0x5bfc - 0x5ba4];
    unsigned flags;
};
}

extern "C" AN2NavigationProfile* g_aiProfiles;
extern "C" bool Interruptible_140ED66E0(NPC*);
extern "C" ScheduleTarget* GetScheduleTarget_140EA46A0(NPC*);
extern "C" bool HasMatchingScheduleTarget_140EDB3F0(NPC*, ScheduleTarget*, unsigned);
extern "C" const Position* GetPosition_140B38600(NPC*);

// @decomp va=0x140edb540 symbol=CheckScheduleState_140EDB540 status=cleaned name=CheckScheduleState subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckScheduleState_140EDB540(NPC* self)
{
    if ((self->flags & 0xc00) || !Interruptible_140ED66E0(self))
        return false;

    const auto* limits = &g_aiProfiles[self->navigationIndex];
    Entity* enemy = self->methods->GetEnemy(self);
    if (enemy)
    {
        ScheduleTarget* target = GetScheduleTarget_140EA46A0(self);
        const unsigned state = self->methods->CheckTargetState(self, target);
        if (!state || !HasMatchingScheduleTarget_140EDB3F0(self, target, state))
            return true;

        float range = enemy->methods->GetRangeMode(enemy) == 1 ? limits->alternativeRange : limits->primaryRange;
        if (range > 0.0f && (static_cast<byte>(self->conditions >> 13) & 1))
        {
            range += self->distanceOffset;
            if (range > self->distance)
                return true;

            if (limits->verticalRange > 0.0f)
            {
                const Position chase = *self->methods->GetChasePosition(self);
                const Position* position = GetPosition_140B38600(self);
                const float x = chase.x - position->x;
                const float y = chase.y - position->y;
                const float z = chase.z - position->z;
                if (range * range > y * y + x * x && z > 0.0f && limits->verticalRange > z)
                    return true;
            }
        }
    }
    return false;
}
} // namespace src_u18

// --- Merged from an2_combat_goal.cpp ---
namespace src_u19 {
// Server AI select combat goal schedule.

namespace
{
struct Vector
{
    float x, y, z;
};
struct Entity
{
    struct Methods
    {
        void* slots[168];
        const Vector* (*GetOrigin)(Entity*, Vector*);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
        void* originSlots[40];
        const Vector* (*GetOrigin)(NPC*, Vector*);
        void* goalSlots[257];
        const Vector& (*GetGoal)(NPC*);
    }* methods;
    byte base[0x5a34 - 8];
    unsigned conditions[2];
    byte pad[0x5cd8 - 0x5a3c];
    unsigned flags;
    byte scheduleState[0x5df0 - 0x5cdc];
    int scheduleHandle;
    byte taskState[0x6a88 - 0x5df4];
    int taskMode;
};
}
extern "C" bool CheckEnemyGoal_140CB5D20(NPC*, const Vector&);
extern "C" bool OccupySquadSlotRange(NPC*, int, int);
extern "C" int SelectPrimaryCombatSchedule_140EF38E0(NPC*);

// @decomp va=0x140ef3e40 symbol=SelectCombatGoalSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectCombatGoalSchedule(NPC* self)
{
    if ((static_cast<byte>(self->conditions[0] >> 10) & 1) ||
        (static_cast<byte>(self->conditions[1] >> 15) & 1))
    {
        if (self->methods->GetEnemy(self) &&
            CheckEnemyGoal_140CB5D20(self, self->methods->GetGoal(self)))
            return 13;
        if (self->taskMode == 3)
            return SelectPrimaryCombatSchedule_140EF38E0(self);
        if (OccupySquadSlotRange(self, 1, 3))
            return SelectPrimaryCombatSchedule_140EF38E0(self);
        if (self->scheduleHandle == -1 || (static_cast<byte>(self->conditions[1] >> 10) & 1))
        {
            Entity* enemy = self->methods->GetEnemy(self);
            Vector origin[2];
            const Vector* first = self->methods->GetOrigin(self, &origin[0]);
            const Vector* second = enemy->methods->GetOrigin(enemy, &origin[1]);
            const float x = second->x - first->x;
            const float y = second->y - first->y;
            const float z = second->z - first->z;
            if (y * y + x * x + z * z > 9000000.0f)
                return 40;

            if (static_cast<byte>(self->conditions[0] >> 10) & 1)
            {
                self->flags |= 2;
                return 15;
            }
        }
    }
    return 0;
}
} // namespace src_u19

// --- Merged from an2_contact_goal.cpp ---
namespace src_u20 {
// Server AI in range.

namespace
{
struct Vector
{
    float x, y, z;
};
struct Entity
{
    byte base[0x220];
    float contactUntil;
};
struct RangeSettings
{
    byte base[0x1c30];
    float goalRadius;
    byte rangeState[0x224c - 0x1c34];
    float minimumRange;
    float maximumRange;
};
struct Memory;
struct NPC
{
    byte base[0x5ba0];
    float distance;
    byte contactState[0x5cd0 - 0x5ba4];
    Memory* memory;
    byte settingsState[0x5ed8 - 0x5cd8];
    RangeSettings* range;
    byte pad[8];
    Vector goal;
    float waitUntil;
    byte navState[0x63f3 - 0x5ef8];
    bool allowGoal;
};
struct Globals
{
    byte pad[16];
    float time;
};
struct ConVar
{
    byte base[0x6c];
    int enabled;
};
}
extern "C" ConVar* g_AI_ContactGoalEnabled;
extern "C" Globals* g_AI_ContactGoalGlobals;
extern "C" bool AI_GetContactTime_140F031B0(Memory*, Entity*, float*);
extern "C" const Vector& GetGoalOrigin_140EA46A0(NPC*);
extern "C" bool BuildContactGoal_140EF4750(const Vector*, const Vector&, float, Vector*, float*);

// @decomp va=0x140ec8c30 symbol=InRange_140EC8C30 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool InRange_140EC8C30(NPC* self, Entity* target, const Vector* goal, float delay, bool force)
{
    if (g_AI_ContactGoalEnabled->enabled && self->allowGoal && self->range)
    {
        const float distance = self->distance;
        if (self->range->minimumRange > distance || distance > self->range->maximumRange)
            return false;

        const float now = g_AI_ContactGoalGlobals->time;
        if (!(now > target->contactUntil) || self->waitUntil > now)
            return false;

        float contactTime;
        if ((AI_GetContactTime_140F031B0(self->memory, target, &contactTime) || force) &&
            !(delay > g_AI_ContactGoalGlobals->time - contactTime))
        {
            const Vector& source = GetGoalOrigin_140EA46A0(self);
            Vector origin;
            const __m128d xy = _mm_load_sd(reinterpret_cast<const double*>(&source.x));
            memcpy(&origin.z, &source.z, sizeof(float));
            const RangeSettings* range = self->range;
            _mm_store_sd(reinterpret_cast<double*>(&origin.x), xy);
            Vector bounds;
            const bool result = BuildContactGoal_140EF4750(goal, origin, range->goalRadius, &bounds, &contactTime);
            if (result)
            {
                self->goal.x = goal->x;
                self->goal.y = goal->y;
                self->goal.z = goal->z;
            }
            return result;
        }
    }
    return false;
}
} // namespace src_u20

// --- Merged from an2_enemy_condition.cpp ---
namespace src_u21 {
// Server AI set enemy from script entity, select enemy condition schedule, and select schedule strafe dodge.

namespace
{
struct Entity
{
    byte base[0x230];
    unsigned flags;
    byte pad[0x450 - 0x234];
    float origin[3];
};
struct NPC
{
    byte base[0x5a34];
    unsigned reactionConditions;
    unsigned conditions;
    byte state[0x5b40 - 0x5a3c];
    int settings;
    byte pad[0x5bf8 - 0x5b44];
    byte flags;
    byte reactionState[0x5cd8 - 0x5bf9];
    byte reactionFlags;
    byte damageState[0x5cf0 - 0x5cd9];
    int damageReset;
};
struct Settings
{
    byte pad[0x1990];
    float range;
    byte reserved[0x1e10 - 0x1994];
};
}
extern "C" Settings* g_AI_EnemySettings;
extern "C" void CalcAbsolutePosition_140D00790(Entity*);
extern "C" void SetEnemyTarget_140E94180(NPC*, Entity*, const float*, int, void*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" bool CheckEnemySchedule_140E91650(NPC*);

// @decomp va=0x140ec0e90 symbol=SetEnemyFromScriptEntity status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetEnemyFromScriptEntity(NPC* self, Entity* entity)
{
    if (!entity)
    {
        Error_1408DDB70("SetEnemy: argument is not a valid entity");
        return;
    }

    if (static_cast<byte>(entity->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(entity);
    SetEnemyTarget_140E94180(self, entity, entity->origin, 7, nullptr);
}

// @decomp va=0x140ed8c90 symbol=SelectEnemyConditionSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectEnemyConditionSchedule(NPC* self)
{
    if (CheckEnemySchedule_140E91650(self) && (static_cast<byte>(self->conditions >> 1) & 1))
    {
        if (g_AI_EnemySettings[self->settings].range > 0.0f && (self->flags & 4))
            return 85;
        return 84;
    }
    return 0;
}


// @decomp va=0x140ed8c00 symbol=SelectSchedule_StrafeDodge_140ED8C00 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_StrafeDodge_140ED8C00(NPC* self)
{
    const bool canDodge = (static_cast<byte>(self->reactionConditions >> 18) & 1) && CheckEnemySchedule_140E91650(self);
    if (!(static_cast<byte>(self->conditions >> 22) & 1) && !canDodge)
        return 0;

    const bool waiting = (self->reactionFlags & 2) != 0;
    self->damageReset = 0;
    if (waiting)
        return 0;
    return (self->flags & 4) && g_AI_EnemySettings[self->settings].range > 0.0f ? 85 : 84;
}
} // namespace src_u21

// --- Merged from an2_follow_schedule_selection.cpp ---
namespace src_u22 {
// Server AI CAI_FollowBehavior helpers: select schedule break enemy LOS if outside engage dist, select follow failure schedule, and select schedule take cover from unreachable enemy.

namespace
{
struct NPC
{
    struct Methods
    {
        void* slots[127];
        void* (*GetEnemy)(NPC*);
        void* more[312];
        bool (*CheckEnemy)(NPC*, void*);
    }* methods;
    byte base[0x59a0 - 8];
    int schedule;
    byte scheduleState[0x5a34 - 0x59a4];
    unsigned conditions;
    byte pad[0x5ba0 - 0x5a38];
    float range;
};
struct FollowBehavior
{
    byte base[0x38];
    bool active;
    byte targetState[0x50 - 0x39];
    unsigned target;
    byte pad[0x9c - 0x54];
    bool pending;
};
struct EntityInfo
{
    void* entity;
    unsigned serial;
    byte pad[0x24];
};
}
extern "C" float GetEngagementLimit_140ED5FF0(NPC*);
extern "C" void MarkTargetUnreachable_140EE2A90(FollowBehavior*, bool);
extern "C" EntityInfo g_AI_FollowScheduleSlots[];

static FORCEINLINE bool HasFollowTarget(unsigned handle)
{
    if (handle == 0xffffffffu)
        return false;
    const unsigned index = static_cast<unsigned short>(handle);
    const unsigned serial = handle >> 16;
    const EntityInfo* entry = &g_AI_FollowScheduleSlots[index];
    return entry->serial == serial && entry->entity;
}

// @decomp va=0x140ed96a0 symbol=SelectSchedule_BreakEnemyLosIfOutsideEngageDist_140ED96A0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_BreakEnemyLosIfOutsideEngageDist_140ED96A0(NPC* self)
{
    if (!self->methods->GetEnemy(self))
        return 0;
    if (GetEngagementLimit_140ED5FF0(self) > self->range)
        return 0;
    return !(static_cast<byte>(self->conditions >> 13) & 1) ? 14 : 29;
}

// @decomp va=0x140ee3980 symbol=SelectFollowFailureSchedule status=cleaned name=CAI_FollowBehavior::vfunc_30 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectFollowFailureSchedule(FollowBehavior* self, int schedule, int task)
{
    if (schedule == 40 && task == 12)
        return schedule + 84;
    if (static_cast<unsigned>(task) - 142 <= 1 && HasFollowTarget(self->target) && !self->pending)
        MarkTargetUnreachable_140EE2A90(self, true);
    self->active = false;
    return 0;
}


// @decomp va=0x140ed9610 symbol=SelectSchedule_TakeCoverFromUnreachableEnemy_140ED9610 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_TakeCoverFromUnreachableEnemy_140ED9610(NPC* self)
{
    void* enemy = self->methods->GetEnemy(self);
    if (!enemy)
        return 0;
    if (!self->methods->CheckEnemy(self, enemy))
        return 0;
    return self->schedule != 29 ? 29 : 0;
}
} // namespace src_u22

// --- Merged from an2_goal_route.cpp ---
namespace src_u23 {
// Server AI select goal route schedule.

namespace
{
struct Vector
{
    float x, y, z;
};
struct NPC
{
    struct Methods
    {
        void* slots[411];
        int (*FindRoute)(NPC*, const Vector&);
        void* more[14];
        const Vector& (*GetGoal)(NPC*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte positionState[0x450 - 0x234];
    Vector position;
    byte scheduleState[0x5a34 - 0x45c];
    unsigned conditions;
    byte settingsState[0x5b40 - 0x5a38];
    int settings;
    byte rangeState[0x5ba0 - 0x5b44];
    float distance;
};
struct Settings
{
    byte pad[0xbc4];
    float minDistance;
    byte reserved[0x1e10 - 0xbc8];
};
}

extern "C" Settings* g_Settings_165E4B850;
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" bool SetRoute_140EDB3F0(NPC*, const Vector&, int);
extern "C" bool CheckRoute_140EDD150(NPC*, int, int);

// @decomp va=0x140eda810 symbol=SelectGoalRouteSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectGoalRouteSchedule(NPC* self)
{
    if (!(static_cast<byte>(self->conditions >> 6) & 1) || self->distance > 5000.0f)
        return 0;

    const Vector goal = self->methods->GetGoal(self);
    if (static_cast<byte>(self->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(self);
    if (float(fabs(double(goal.z - self->position.z))) > 64.0f)
        return 0;

    const float minDistance = g_Settings_165E4B850[self->settings].minDistance;
    if (minDistance * 2.0f >= self->distance)
        return 0;
    const int route = self->methods->FindRoute(self, goal);
    if (!route || !SetRoute_140EDB3F0(self, goal, route))
        return 0;
    return CheckRoute_140EDD150(self, 1, 1) ? 24 : 0;
}
} // namespace src_u23
