// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>
#include <float.h>
#include <emmintrin.h>
#include <string.h>
#include <xmmintrin.h>
#include <cstring>

// --- Merged from zq2p_actor_aim.cpp ---
namespace src_m0 {
namespace
{
extern "C" float g_MinLength_163FEA524;
extern "C" const float g_One_1415BB7F4;

struct Vector
{
    float x, y, z;

    __forceinline void Copy(const Vector& v) { x = v.x; y = v.y; z = v.z; }
    __forceinline void Normalize()
    {
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x + z*z)));
        __m128 clamped = _mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524));
        float denom = _mm_cvtss_f32(_mm_set_ss(_mm_cvtss_f32(clamped)));
        float one = _mm_cvtss_f32(_mm_load_ss(&g_One_1415BB7F4));
        float inv = _mm_cvtss_f32(_mm_set_ss(one / denom));
        x *= inv;
        y *= inv;
        z *= inv;
    }
};
struct Entity
{
    struct Methods
    {
        void* slots[70];
        bool (*IsNPC)(Entity*);
        void* pad[93 - 71];
        bool (*IsPlayer)(Entity*);
        void* pad2[168 - 94];
        Vector* (*EyePosition)(Entity*, Vector*);
    }* methods;
};
struct Actor
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(Actor*);
        void* pad[307 - 128];
        bool (*InViewCone)(Actor*, Vector*);
        bool (*CanSee)(Actor*, Entity*);
        void* pad2[326 - 309];
        Vector* (*WeaponShootPosition)(Actor*, Vector*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
    byte pad3[0x6658 - 0x45c];
    unsigned lookFlags;
    byte pad4[0x6740 - 0x665c];
    unsigned target, previous;
    Vector lookAt;
    bool hasPosition;
};
struct Entry { Entity* entity; unsigned serial; byte pad[36]; };
struct alignas(16) Ray
{
    byte pad[0x50];
    void* transform;
    byte pad2[0x64 - 0x58];
    int flags;
};
struct Filter
{
    void* methods;
    int type;
    Actor* skip;
    void* callback;
    int flags;
};
struct Trace
{
    byte pad[0x30];
    float fraction;
    byte pad2[0x60 - 0x34];
    Entity* hit;
    byte pad3[0x180 - 0x68];
};
struct EngineTrace
{
    struct Methods
    {
        void* slots[3];
        void (*TraceRay)(EngineTrace*, Ray*, int, Filter*, Trace*);
    }* methods;
};
struct ConVar { byte pad[0x6c]; int enabled; };
extern "C" Entry g_Entities_14241F1A8[];
extern "C" Vector g_Invalid_167215060;
extern "C" EngineTrace* g_EngineTrace_14D4EC380;
extern "C" void* g_Filter_1414F5BE0[];
extern "C" void* g_FilterBase_14132A030[];
extern "C" ConVar* g_Debug_142394A18;
extern "C" void CalcAbsolutePosition_140D00790(Actor*);
extern "C" void AimAt_140E8A240(Actor*, Vector*, bool);
extern "C" void InitLineRay_1401D1EB0(Ray*, Vector*, Vector*);
extern "C" void Particles_ApplyFade_140B37D60(Trace*, Vector*);
extern "C" void BaseAim_140E8A800(Actor*, Vector*, bool);

__forceinline Entity* Resolve(unsigned h)
{
    if (h == ~0u)
        return nullptr;
    int index = static_cast<unsigned short>(h);
    unsigned serial = h >> 16;
    if (g_Entities_14241F1A8[index].serial != serial)
        return nullptr;
    return g_Entities_14241F1A8[index].entity;
}

__forceinline void Clear(Actor* actor)
{
    actor->target = actor->previous = ~0u;
    _ReadWriteBarrier();
    actor->lookFlags &= ~1;
    actor->hasPosition = true;
    _ReadWriteBarrier();
    actor->lookAt.x = g_Invalid_167215060.x;
    _ReadWriteBarrier();
    actor->lookAt.y = g_Invalid_167215060.y;
    _ReadWriteBarrier();
    actor->lookAt.z = g_Invalid_167215060.z;
}
}

// @decomp va=0x140e82ac0 symbol=ActorAimGun_140E82AC0 status=cleaned name=ActorAimGun subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ActorAimGun_140E82AC0(Actor* actor, Vector* fallback, bool immediate)
{
    if (!actor->methods->GetEnemy(actor))
    {
        Entity* target = Resolve(actor->target);
        Vector pos;
        if (target && actor->methods->CanSee(actor, target))
        {
            Vector eye;
            pos.Copy(*target->methods->EyePosition(target, &eye));
        }
        else if (actor->hasPosition && actor->methods->InViewCone(actor, &actor->lookAt))
            pos.Copy(actor->lookAt);
        else
        {
            if (target)
                Clear(actor);
            goto useBase;
        }
        if (static_cast<byte>(actor->flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(actor);
        float dx = pos.x - actor->origin.x;
        float dy = pos.y - actor->origin.y;
        if (dy*dy + dx*dx < 576.0f)
        {
            Clear(actor);
            return;
        }
        {
            Vector dir;
            Vector* start = actor->methods->WeaponShootPosition(actor, &dir);
            pos.x -= start->x;
            pos.y -= start->y;
            pos.z -= start->z;
            pos.Normalize();
            dir.x = pos.x;
            dir.y = pos.y;
            dir.z = pos.z;
            AimAt_140E8A240(actor, &dir, immediate);
        }
        if (target)
        {
            Vector temp, eye;
            Vector* end = target->methods->EyePosition(target, &eye);
            Vector* start = actor->methods->WeaponShootPosition(actor, &temp);
            Trace trace;
            Filter filter;
            filter.type = 0;
            filter.methods = g_Filter_1414F5BE0;
            filter.skip = actor;
            filter.flags = 0;
            filter.callback = nullptr;
            Ray ray;
            ray.transform = nullptr;
            InitLineRay_1401D1EB0(&ray, start, end);
            ray.flags = 0;
            filter.type = 0;
            g_EngineTrace_14D4EC380->methods->TraceRay(g_EngineTrace_14D4EC380, &ray, 0x46404033, &filter, &trace);
            if (g_Debug_142394A18->enabled)
                Particles_ApplyFade_140B37D60(&trace, end);
            filter.methods = g_FilterBase_14132A030;
            if (trace.fraction < 0.5f || (trace.hit && (trace.hit->methods->IsNPC(trace.hit) || trace.hit->methods->IsPlayer(trace.hit))))
                Clear(actor);
        }
        return;
    }
useBase:
    BaseAim_140E8A800(actor, fallback, immediate);
}
} // namespace src_m0

// --- Merged from zq2p_damage_memory.cpp ---
namespace src_m1 {
static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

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
        void* slots[70];
        bool (*IsNPC)(Entity*);
        void* pad[93-71];
        bool (*IsPlayer)(Entity*);
        void* pad2[109-94];
        bool (*IsProjectile)(Entity*);
    }* methods;
    byte pad[0x234 - 8];
    unsigned flags;
};
struct Entry { Entity* entity; unsigned serial; byte pad[36]; };
extern "C" Entry g_Entities_14241F1A8[];

__forceinline Entity* Resolve(unsigned h, Entry* entries)
{
    if (h == ~0u)
        return nullptr;
    int index = static_cast<unsigned short>(h);
    unsigned serial = h >> 16;
    if (entries[index].serial != serial)
        return nullptr;
    return reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(ByteOffset(u64(entries)))))[index].entity;
}

struct DamageInfo
{
    byte pad[0x28];
    unsigned inflictor, attacker;
    byte pad2[8];
    float damage;
};
struct EnemyInfo
{
    byte pad[0x40];
    float lastDamage;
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
        if (enemy == reinterpret_cast<Entity*>(1))
            enemy = nullptr;
        byte index = Find_140F35900(&map, &enemy);
        if (fallback && index == 255)
        {
            enemy = nullptr;
            index = Find_140F35900(&map, &enemy);
        }
        return index == 255 ? nullptr : map.nodes[index].info;
    }
};
struct Senses { byte pad[0x538]; byte lock[40]; };
struct NPC
{
    struct Methods
    {
        void* pad[127];
        Entity* (*GetEnemy)(NPC*);
        void* pad2[162 - 128];
        bool (*Visible)(NPC*, Entity*, int, Entity**);
        void* pad3[308 - 163];
        bool (*InViewCone)(NPC*, Entity*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad2[0x5a34 - 0x234];
    unsigned conditions;
    byte pad3[0x5a6c - 0x5a38];
    int state;
    byte pad4[0x5b40 - 0x5a70];
    int settings;
    Senses* senses;
    byte pad5[0x5cd0 - 0x5b50];
    Enemies* enemies;
    byte pad6[0x5d0c - 0x5cd8];
    float lastAlert;
};
struct Settings { byte pad[0x1922]; bool alert; byte pad2[0x1e10 - 0x1923]; };
struct Globals { byte pad[16]; float curtime; };
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" Vector* WorldSpaceCenter_140B38600(Entity*);
extern "C" __declspec(noalias) Vector* EstimatePosition_140E91540(Vector*, Entity*, Vector*);
extern "C" __declspec(noalias) void UpdateEnemyMemory_140E94180(NPC*, Entity*, Vector*, int, Entity*);
extern "C" __declspec(noalias) void Remember_140F02880(Enemies*, Entity*, Vector*, float, int, bool);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
}

// @decomp va=0x140e945e0 symbol=UpdateEnemyMemoryFromDamage_140E945E0 status=cleaned name=UpdateEnemyMemoryFromDamage subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateEnemyMemoryFromDamage_140E945E0(NPC* npc, DamageInfo* damage)
{
    Entity* attacker = Resolve(damage->attacker, g_Entities_14241F1A8);
    if (!attacker || !(attacker->flags & 0x2040))
        return;
    Enemies* enemies = npc->enemies;
    EnemyInfo* record = enemies->Find(attacker, true);
    if (record)
        record->lastDamage = gpGlobals_14D4EC368->curtime;
    if (npc->methods->InViewCone(npc, attacker) && npc->methods->Visible(npc, attacker, 0x84081, nullptr))
        return;
    Vector pos;
    Entity* inflictor = Resolve(damage->inflictor, reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(g_Entities_14241F1A8)))));
    if (inflictor)
    {
        pos.Copy(*WorldSpaceCenter_140B38600(inflictor));
        if (inflictor->methods->IsProjectile(inflictor))
        {
            Vector estimate;
            pos.Copy(*EstimatePosition_140E91540(&estimate, attacker, &pos));
        }
    }
    else
        pos.Copy(*WorldSpaceCenter_140B38600(attacker));

    int reason = static_cast<float>(fabs(static_cast<double>(damage->damage - 0.0f))) <= 0.001f ? 3 : 2;
    if (npc->methods->GetEnemy(npc) && !npc->enemies->Find(attacker) &&
        !(static_cast<byte>(npc->conditions >> 6) & 1) &&
        (attacker->methods->IsPlayer(attacker) || attacker->methods->IsNPC(attacker)))
    {
        UpdateEnemyMemory_140E94180(npc, npc->methods->GetEnemy(npc), &pos, reason, npc->methods->GetEnemy(npc));
    }
    else if (!npc->enemies->Find(attacker) && npc->state < 2)
    {
        EnterCriticalSection(npc->senses->lock);
        if (static_cast<byte>(npc->flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(npc);
        if (g_Settings_165E4B850[npc->settings].alert)
            npc->lastAlert = gpGlobals_14D4EC368->curtime;
        Remember_140F02880(npc->enemies, nullptr, &pos, 0.0f, reason, true);
        LeaveCriticalSection(npc->senses->lock);
    }
    else
        UpdateEnemyMemory_140E94180(npc, attacker, &pos, reason, nullptr);
}
} // namespace src_m1

// --- Merged from zq2p_follower_slots.cpp ---
namespace src_m2 {
namespace
{
struct Vector { float x, y, z; };
struct NPC
{
    void** methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte middle[0x450 - 0x234];
    Vector origin;
};
struct Entry { NPC* entity; unsigned serial; byte pad[36]; };
struct Member { unsigned handle; byte pad[0x38 - 4]; Member* next; };
struct Group { byte pad[0x68]; Member* first; };

struct Saved { unsigned handle; int slot; };
extern "C" Entry g_Entities_14241F1A8[];
extern "C" void UpdateOrigin_140D00790(NPC*);

static FORCEINLINE bool Taken(const Saved* saved, int count, int slot)
{
    for (int i = 0; i < count; ++i)
        if (saved[i].slot == slot)
            return true;
    return false;
}
}

// @decomp va=0x140eeac20 symbol=PickFollowerSlots_140EEAC20 status=cleaned name=PickFollowerSlots subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void PickFollowerSlots_140EEAC20(Group* group, const Vector* positions, Saved* saved)
{
    int count = 0;
    for (Member* member = group->first; member; member = member->next)
    {
        union { unsigned handle; struct { unsigned index:16; unsigned serial:16; }; };
        _addcarry_u32(0, 0, member->handle, &handle);
        if (handle == ~0u)
            continue;
        Entry& entry0 = g_Entities_14241F1A8[u16(handle)];
        NPC* found = entry0.serial == (handle >> 16) ? entry0.entity : nullptr;
        _ReadWriteBarrier();
        if (!found)
            continue;
        Entry& entry1 = g_Entities_14241F1A8[_mm_cvtsi128_si32(_mm_cvtsi32_si128(u16(handle)))];
        NPC* npc = entry1.serial == (handle >> 16) ? entry1.entity : nullptr;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(npc->flags >> 11)) & 1)
            UpdateOrigin_140D00790(npc);
        Vector origin = npc->origin;
        float best = FLT_MAX;
        int slot = -1;
        for (int i = 0; i < 3; ++i)
        {
            if (Taken(saved, count, i))
                continue;
            float x = positions[i].x - origin.x;
            float y = positions[i].y - origin.y;
            float z = positions[i].z - origin.z;
            float distance = x*x + y*y + z*z;
            if (best > distance)
            {
                best = distance;
                slot = i;
            }
        }
        saved[count].handle = handle;
        saved[count].slot = slot;
        ++count;
    }
    for (ptrdiff_t i = count; i < 3; ++i)
        saved[i].handle = ~0u;
}
} // namespace src_m2

// --- Merged from zq2p_navigation_area.cpp ---
namespace src_m3 {
namespace
{
struct Position
{
    float x, y, z;
};
struct NavigationHull
{
    byte base[0x14];
    float lowerZ;
    Position extent;
    byte tail[0x40 - 0x24];
};
}
extern "C" const NavigationHull g_navigationHulls_1427C2860[];
extern "C" unsigned ClosestPointOnPoly_140F47300(void*, unsigned, const Position*, Position*, bool*, float*);
extern "C" unsigned FindNearestPoly_140F483F0(void*, const Position*, const Position*, void*, unsigned*, Position*);

// @decomp va=0x140ef9380 symbol=FindNavigationArea_140EF9380 status=cleaned name=FindNavigationArea subsys=ai_and_nav
extern "C" DECOMP_NOINLINE unsigned FindNavigationArea_140EF9380(void* mesh, void* query, int navigationIndex, unsigned preferred, const Position* position, Position* result, unsigned* area)
{
    result->x = position->x;
    result->y = position->y;
    result->z = position->z;
    union
    {
        bool overPolygon;
        unsigned nearest;
    } queryResult;
    Position closest;
    if (preferred)
    {
        float horizontal;
        ClosestPointOnPoly_140F47300(mesh, preferred, position, &closest, &queryResult.overPolygon, &horizontal);
        if (horizontal == 0.0f)
        {
            const float difference = float(fabs(double(const_cast<volatile float&>(position->z) - closest.z)));
            const float height = g_navigationHulls_1427C2860[navigationIndex].extent.z - g_navigationHulls_1427C2860[navigationIndex].lowerZ;
            if (height > difference)
            {
                result->z = closest.z;
                *area = preferred;
                return 0x40000000u;
            }
        }
    }

    queryResult.nearest = 0;
    Position extent = g_navigationHulls_1427C2860[navigationIndex].extent;
    extent.z *= 0.5f;
    extent.x += 64.0f;
    extent.y += 64.0f;
    unsigned status = FindNearestPoly_140F483F0(mesh, position, &extent, query, &queryResult.nearest, &closest);
    u32 nearest = _mm_cvtsi128_si32(_mm_cvtsi32_si128(queryResult.nearest));
    if (!nearest)
        status |= 0x80u;

    const float x = const_cast<volatile float&>(closest.x);
    unsigned* outArea = const_cast<unsigned* volatile&>(area);
    const float y = closest.y;
    result->x = x;
    const float z = closest.z;
    result->z = z;
    *outArea = nearest;
    result->y = y;
    return status;
}
} // namespace src_m3

// --- Merged from zq2p_static_obstacle.cpp ---
namespace src_m4 {
namespace
{
struct Vector
{
    float x, y, z;
};
struct Obstacle
{
    int type;
    int handle;
    Vector position;
    float start;
    float expiration;
    float height;
    float radius;
};
static_assert(sizeof(Obstacle) == 0x24, "Obstacle list stride");

struct ObstacleList
{
    Obstacle* elements;
    size_t capacity, grow;
    int count;
};
struct Entity
{
    byte reserved[8];
    int handle;
};
struct Globals
{
    byte reserved[16];
    float curtime;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void AppendVector_140F3E6D0(ObstacleList*, int);
}

extern "C" void* Move_14119E100(void*, const void*, size_t);

// @decomp va=0x140eff600 symbol=AddStaticObstacle_140EFF600 status=cleaned name=AddStaticObstacle subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AddStaticObstacle_140EFF600(ObstacleList* list, const Vector& position,
    float radius, float duration, float height)
{
    for (int i = 0; i < list->count; ++i)
    {
        Obstacle& obstacle = list->elements[i];
        const Vector& v = obstacle.position;
        union { float dx; unsigned xBits; };
        dx = position.x - v.x;
        float dy = position.y - v.y;
        float dz = position.z - v.z;
        if (0.0009765625f > dx * dx + dy * dy + dz * dz)
        {
            float timeLeft = obstacle.expiration - gpGlobals_14D4EC368->curtime;
            duration = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(duration), _mm_set_ss(timeLeft)));
            s64 tail = list->count - i - 1;
            if (tail > 0)
                Move_14119E100(&list->elements[i], &list->elements[i + 1], sizeof(Obstacle) * tail);
            --list->count;
            break;
        }
    }
    int index = list->count;
    AppendVector_140F3E6D0(list, 1);
    Globals* globals = gpGlobals_14D4EC368;
    list->elements[index].handle = -1;
    Obstacle* elements = list->elements;
    auto& item = elements[index];
    item.type = 0;
    item.handle = -1;
    item.position.x = position.x;
    item.position.y = position.y;
    item.position.z = position.z;
    const_cast<volatile float&>(item.radius) = radius;
    item.start = globals->curtime;
    item.expiration = reinterpret_cast<Globals*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(globals))))->curtime + duration;
    item.height = height;
}

// @decomp va=0x140eff920 symbol=AddObstacle_140EFF920 status=cleaned name=AddObstacle subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AddObstacle_140EFF920(ObstacleList* list, int type, Entity* entity,
    const Vector& position, volatile float radius, float duration, float height)
{
    const s64 index = list->count;
    AppendVector_140F3E6D0(list, 1);
    list->elements[index].handle = -1;
    auto& item = list->elements[index];
    item.type = type;
    if (entity)
        item.handle = entity->handle;
    else
        item.handle = -1;

    auto& origin = item.position;
    const float obstacleRadius = radius;
    u32 xBits;
    memcpy(&xBits, &position.x, sizeof(xBits));
    // Capture the X component before sampling the current frame time.
    _ReadBarrier();
    const auto* globals = gpGlobals_14D4EC368;
    memcpy(&origin.x, &xBits, sizeof(xBits));
    origin.y = position.y;
    origin.z = position.z;
    item.radius = obstacleRadius;
    item.start = globals->curtime;
    item.expiration = duration + globals->curtime;
    item.height = height;
}
} // namespace src_m4

// --- Merged from zq2p_translate_combatant_schedule.cpp ---
namespace src_m5 {
namespace
{

struct Combatant;

struct Behavior
{
    struct Methods
    {
        void* slots[0x100 / 8];
        int (*TranslateSchedule)(Behavior*, int);
    }* methods;
};
struct GroupTimer
{
    unsigned id;
    float expires;
};
struct Group
{
    byte base[0x50];
    int members;
    byte memberState[0xc4 - 0x54];
    unsigned target;
    float targetTime;
    byte timerState[0x100 - 0xcc];
    GroupTimer timers[2];
};
struct Schedule
{
    int id;
};
struct Combatant
{
    struct Methods
    {
        void* slots[0x3f8 / 8];
        Combatant* (*GetEnemy)(Combatant*);
        void* beforeChase[(0xdc0 - 0x400) / 8];
        bool (*ShouldRejectChase)(Combatant*, Combatant*);
    }* methods;
    byte base[0x499 - 8];
    bool blocked;
    byte scheduleState[0x5980 - 0x49a];
    Schedule* schedule;
    byte behaviorState[0x5a08 - 0x5988];
    Behavior* behavior;
    byte conditionState[0x5a38 - 0x5a10];
    unsigned conditions;
    byte groupState[0x5dd0 - 0x5a3c];
    Group* group;
    byte modeState[0x5de4 - 0x5dd8];
    int mode;
};
struct EntityInfo
{
    Combatant* entity;
    unsigned serial;
    byte pad[0x24];
};
struct TargetSlots
{
    int count;
    unsigned words[3];
};
struct FrameState
{
    byte base[0x10];
    float time;
};
}
extern "C" EntityInfo g_Entities_14241F1A8[];
extern "C" FrameState* g_Globals_14D4EC368;
extern "C" int TranslateNPCSchedule(Combatant*, int);
extern "C" const TargetSlots* GetGroupTargetFlags_140CA5FE0(Group*, Combatant*);

// @decomp va=0x140ef4220 symbol=TranslateCombatantSchedule status=cleaned name=TranslateCombatantSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int TranslateCombatantSchedule(Combatant* self, int request)
{
    if (request != 73)
    {
        Behavior* behavior = self->behavior;
        if (behavior)
            return behavior->methods->TranslateSchedule(behavior, request);
        return TranslateNPCSchedule(self, request);
    }

    if (self->methods->GetEnemy(self) && !self->methods->GetEnemy(self)->blocked)
    {
        Group* group = self->group;
        if (!group || group->members > 1)
        {
            if (self->mode == 1)
                goto deferSchedule;
            if (group)
            {
                const float time = g_Globals_14D4EC368->time;
                if (time - group->targetTime < 0.5f)
                    goto deferSchedule;
                union { unsigned handle; struct { unsigned keyIndex:16; unsigned serial:16; }; };
                handle = group->target;
                if (handle != ~0u)
                {
                    const EntityInfo& entry = g_Entities_14241F1A8[size_t(keyIndex)];
                    if (entry.serial == serial && entry.entity)
                    {
                        Combatant* target = entry.entity;
                        int64 i = 0;
                        const GroupTimer* timer = group->timers;
                        for (; i < 2; ++i, ++timer)
                        {
                            if (timer->expires > time && timer->id - 1 <= 2)
                                goto deferSchedule;
                        }

                        for (int bit = 1; bit <= 3; ++bit)
                        {
                            const TargetSlots* flags = GetGroupTargetFlags_140CA5FE0(group, target);
                            if (flags->words[static_cast<int64>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(bit))) >> 5] & (1u << (bit & 31)))
                                goto deferSchedule;
                        }
                    }
                }
            }
        }
        if (self->mode != 1)
            return 73;
        if (self->schedule && self->schedule->id == 73 && !(static_cast<byte>(self->conditions >> 3) & 1))
        {
            const Combatant::Methods* methods = self->methods;
            Combatant* target = methods->GetEnemy(self);
            if (!methods->ShouldRejectChase(self, target))
                goto chaseSchedule;
        }
    }
    goto requestedSchedule;
    int selected;
chaseSchedule:
    selected = 20;
    goto finished;
deferSchedule:
    selected = 15;
    goto finished;
requestedSchedule:
    selected = 73;
    goto finished;
finished:
    return selected;
}
} // namespace src_m5

// --- Merged from zq2p_wander_goal.cpp ---
namespace src_m6 {
namespace
{
struct Vector
{
    float x, y, z;
};
struct Search
{
    Vector offset;
    Vector origin;
    float minRadius;
};
struct Goal
{
    int type;
    Vector position;
    s64 handles;
    int activity;
    float tolerance;
    float speed;
    int flags;
    u64 options;
};
struct Navigator
{
    struct Methods
    {
        void* reserved[4];
        bool (*SetGoal)(Navigator*, const Goal&, int);
    }* methods;
    void* owner;
};
struct RandomStream
{
    struct Methods
    {
        void* reserved[2];
        float (*RandomFloat)(RandomStream*, float, float);
    }* methods;
};
extern "C" RandomStream g_random_14241D000;
extern "C" Vector vecInvalid_141F06DE0;
extern "C" const u64 g_goalOptions_141323818;
extern "C" void SinCos_1403184D0(float, float*, float*);
extern "C" bool FindPoint_140EBE4A0(void*, const Search&, Vector&);
}

// @decomp va=0x140f0e5e0 symbol=SetWanderGoal_140F0E5E0 status=cleaned name=SetWanderGoal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool SetWanderGoal_140F0E5E0(Navigator* nav, float minRadius, float maxRadius)
{
    for (int i = 4; i >= 0; --i)
    {
        float radius = g_random_14241D000.methods->RandomFloat(&g_random_14241D000, minRadius, maxRadius);
        Vector direction;
        direction.z = 0;
        float angle = g_random_14241D000.methods->RandomFloat(&g_random_14241D000, 0, 359.99f);
        SinCos_1403184D0(angle * 0.017453292f, &direction.y, &direction.x);
        Search search;
        const float originY = vecInvalid_141F06DE0.y;
        const float y = direction.y;
        const float x = _mm_cvtss_f32(_mm_load_ss(&direction.x));
        const float originX = vecInvalid_141F06DE0.x;
        const float z = direction.z;
        search.origin.x = originX;
        search.offset.x = x * radius;
        search.origin.z = vecInvalid_141F06DE0.z;
        search.origin.y = originY;
        search.offset.z = z * radius;
        search.offset.y = y * radius;
        search.minRadius = minRadius;
        Vector point;
        if (!FindPoint_140EBE4A0(nav->owner, search, point))
            continue;
        Goal goal;
        goal.position.x = point.x;
        goal.position.y = point.y;
        goal.position.z = point.z;
        goal.handles = -1;
        goal.activity = -1;
        goal.speed = -1;
        goal.type = 4;
        goal.tolerance = -1;
        goal.flags = 0;
        goal.options = g_goalOptions_141323818;
        if (nav->methods->SetGoal(nav, goal, 0))
            return true;
    }
    return false;
}
} // namespace src_m6

// --- Merged from zqan_save_path.cpp ---
namespace src_m7 {
namespace
{
struct Vector { float x, y, z; };
struct Waypoint
{
    Vector position;
    float yaw;
    int handle;
    int flags;
    byte type;
    byte reserved[3];
    int index;
    void* link;
    Waypoint* next;
    Waypoint* previous;
};
static_assert(sizeof(Waypoint) == 0x38, "Waypoint size");

struct Pool
{
    int blockSize, capacity, grow, used, peak;
    u16 alignment, blobs;
    u64 reserved;
    void* free;
};
struct Squad
{
    byte pad[0x50];
    int count;
    byte gap[0x170-0x54];
    Waypoint* volatile route;
    int hull;
    int goal;
};
struct NPC
{
    byte pad[0x15f4];
    int hull;
    byte gap[0x5dd0-0x15f8];
    Squad* squad;
};
struct Path
{
    byte pad[16];
    Waypoint* first;
    float length;
    byte gap[0xdc-0x1c];
    byte invalid;
    byte tail[0xf8-0xdd];
    int goal;
};
struct Setting { byte pad[0x68]; float value; int enabled; };
extern "C" Setting* g_Enabled_1427C2D88;
extern "C" Setting* g_Threshold_1423A4498;
extern "C" Pool g_Pool_1423A4420;
extern "C" Vector g_InvalidVector_141F06DE0;
extern "C" void ReleaseRoute_140CBCBB0(Waypoint*);
extern "C" void AddBlob_1404795B0(Pool*);

static FORCEINLINE Waypoint* Allocate()
{
    Pool& pool = g_Pool_1423A4420;
    Waypoint* item;
    if (size_t(pool.blockSize) < sizeof(Waypoint))
        goto failed;
    if (!pool.free)
    {
        if (!pool.grow && pool.blobs > 0)
            goto failed;
        AddBlob_1404795B0(&pool);
        if (!pool.free)
            goto failed;
    }
    ++pool.used;
    if (pool.peak <= pool.used)
        pool.peak = pool.used;
    item = static_cast<Waypoint*>(pool.free);
    pool.free = *reinterpret_cast<void**>(item);
    item->index = -1;
    memset(item, 0, sizeof(*item));
    item->position.x = g_InvalidVector_141F06DE0.x;
    item->position.y = g_InvalidVector_141F06DE0.y;
    item->position.z = g_InvalidVector_141F06DE0.z;
    item->handle = -1;
    item->flags = 0;
    item->type = 0xff;
    return item;
failed:
    return nullptr;
}
}

// @decomp va=0x140edd8f0 symbol=SaveSquadPath_140EDD8F0 status=cleaned name=SaveSquadPath subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SaveSquadPath_140EDD8F0(NPC* self, Path* path)
{
    if (path->invalid || !g_Enabled_1427C2D88->enabled)
        return;
    Squad* squad = self->squad;
    if (!squad || squad->hull != self->hull || squad->count == 1)
        return;
    float* length = &path->length;
    bool valid = length ? *length > g_Threshold_1423A4498->value : false;
    if (!valid)
        return;
    self->squad->goal = path->goal;
    ReleaseRoute_140CBCBB0(squad->route);
    squad->route = nullptr;
    Waypoint* tail = nullptr;
    for (Waypoint* point = path->first; point; point = point->next)
    {
        Waypoint* copy = Allocate();
        *copy = *point;
        copy->next = nullptr;
        copy->previous = tail;
        if (tail)
        {
            if (tail->next)
                tail->next->previous = nullptr;
            copy->previous->next = copy;
        }
        else
            squad->route = copy;
        tail = copy;
    }
}
} // namespace src_m7

// --- Merged from zqnt_actoraction.cpp ---
namespace src_m8 {
namespace
{
struct Actor;
struct ActionChoice
{
    uint64 callback;
    int schedule;
    int flags;
};
struct ActionRow
{
    byte beforeCount[0x18];
    int count;
    byte tail[0x28 - 0x1c];
};
struct ActionTable
{
    byte base[0x10];
    ActionRow rows[8];
};
struct ActionReservations
{
    byte base[0x100];
    struct Slot
    {
        int mode;
        float expires;
    } slots[2];
};
struct Actor
{
    struct Methods
    {
        void* beforeOpponent[0x3f8 / 8];
        Actor* (*Opponent)(Actor*);
    }* methods;
    byte beforeFlags[0x5a38 - 8];
    volatile unsigned flags;
    byte beforePreferred[0x5a6c - 0x5a3c];
    int preferred;
    int unused;
    int active;
    float lastChange;
    byte beforeReservations[0x5dd0 - 0x5a7c];
    ActionReservations* reservations;
    void* reserved;
    int reservedMode;
};
struct GlobalTime
{
    byte base[0x10];
    float current;
};
}

extern "C" GlobalTime* g_actionTime_14D4EC368;
extern "C" ActionChoice* SelectActionFromRow_140EDCF60(Actor*, ActionChoice*, const ActionRow*);
extern "C" bool CanReserveActionMode_140EDD150(Actor*, int, int);
extern "C" void ReleaseActionMode_140EDD280(Actor*);
extern "C" bool PrioritizeActorMovement_140EDC920(Actor*, Actor*);
extern "C" bool CheckMovementAdvantage_140EDCB30(Actor*, Actor*);

// @decomp va=0x140edcd10 symbol=SelectActorAction status=cleaned name=SelectActorAction subsys=ai_and_nav
extern "C" DECOMP_NOINLINE ActionChoice* SelectActorAction(Actor* actor, ActionChoice* result, const ActionTable* table)
{
    ActionChoice temporary;
    *result = *SelectActionFromRow_140EDCF60(actor, &temporary, &table->rows[0]);
    if (result->schedule != 0)
        goto done;

    {
        int mode = actor->preferred;
        if (mode == 3)
        {
            auto* opponent = actor->methods->Opponent(actor);
            const int active = actor->active;
            if (static_cast<unsigned>(active - 4) <= 2 && g_actionTime_14D4EC368->current - actor->lastChange < 3.0f)
            {
                mode = active;
            }
            else if (opponent)
            {
                if (table->rows[6].count > 0)
                {
                    bool reserved = false;
                    const int reservedMode = actor->reservedMode;
                    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(reservedMode)) == 7 && active == 6)
                    {
                        reserved = actor->lastChange + 20.0f > g_actionTime_14D4EC368->current;
                    }
                    else
                    {
                        byte allowed;
                        _addcarry_u8(0, byte(actor->flags >> 1), 0, &allowed);
                        if (!(allowed & 1) || !CanReserveActionMode_140EDD150(actor, 7, 7))
                            goto modeReady;
                        auto* reservations = actor->reservations;
                        if (reservations)
                        {
                            const auto* time = g_actionTime_14D4EC368;
                            int freeSlot = 0;
                            for (; freeSlot < 2; ++freeSlot)
                            {
                                if (time->current > reservations->slots[freeSlot].expires)
                                {
                                    reservations->slots[freeSlot].mode = 7;
                                    reservations->slots[freeSlot].expires = time->current + 20.0f;
                                    break;
                                }
                            }
                        }
                        reserved = true;
                    }
                modeReady:
                    if (reservedMode == 7 && !reserved)
                        ReleaseActionMode_140EDD280(actor);
                    else if (reserved)
                    {
                        mode = 6;
                        goto finishMode;
                    }
                }
                if (table->rows[5].count > 0 && PrioritizeActorMovement_140EDC920(actor, opponent))
                    mode = 5;
                else if (table->rows[4].count > 0 && CheckMovementAdvantage_140EDCB30(actor, opponent))
                    mode = 4;
            finishMode:;
            }
        }
        if (actor->active != mode)
        {
            actor->lastChange = g_actionTime_14D4EC368->current;
            actor->active = mode;
        }
        *result = *SelectActionFromRow_140EDCF60(actor, &temporary, &table->rows[mode]);
        if (result->schedule == 0)
        {
            result->schedule = 77;
            result->callback = 0;
        }
    }
done:
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(result), &address);
    return reinterpret_cast<ActionChoice*>(address);
}
} // namespace src_m8

// --- Merged from zqnt_assault.cpp ---
namespace src_m9 {
namespace
{
struct Vector
{
    float x, y, z;
    Vector& operator=(const Vector& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

struct Navigator
{
    byte pad[24];
    int type;
};
struct Pathfinder
{
    byte pad[0x30];
    void* mesh;
    byte pad2[0x90 - 0x38];
    byte filter[8];
};
struct NPC
{
    byte pad[0x15f4];
    int hull;
    byte pad2[0x5c28 - 0x15f8];
    Navigator* navigator;
    byte pad3[8];
    Pathfinder* path;
    byte pad4[0x6260 - 0x5c40];
    byte onFailure[0x65c4 - 0x6260];
    unsigned mask;
};
struct Platform
{
    byte pad[0x13fb];
    bool disabled;
    byte pad2;
    bool navigable;
};
struct Entity
{
    struct Methods
    {
        void* slots[75];
        Platform* (*AsPlatform)(Entity*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
};
struct Trace
{
    byte pad[0x10];
    Vector end;
    byte pad3[0x30 - 0x1c];
    float fraction;
    byte pad4[5];
    bool startsolid;
    byte pad5[0x60 - 0x3a];
    Entity* hit;
    byte pad2[0x180 - 0x68];
};
struct Assault;
extern "C" bool GetAssault_140D10580(NPC*, Assault**);
extern "C" const char* DebugName_140B61E30(NPC*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TraceGround_140EF9880(int, unsigned, Vector*, float, Vector*, Trace*);
extern "C" Entity* RootParent_140B5E5F0(Entity*);
extern "C" __declspec(restrict) Vector* WorldToLocal_140C1C150(Vector*, Platform*, Vector*);
extern "C" unsigned FindNearestPoly_140F483F0(void**, Vector*, const Vector*, byte*, unsigned*, Vector*);
extern "C" void FireOutput_140D0D600(byte*, NPC*, NPC*, float);
extern "C" void SetAssaultPoint_140EDFF20(Assault*, Vector*, Platform*);

__forceinline Platform* GroundPlatform(Entity* hit)
{
    if (hit && (hit->flags & 0x8000))
    {
        Entity* root = RootParent_140B5E5F0(hit);
        Platform* platform = root->methods->AsPlatform(root);
        if (platform && !platform->disabled && platform->navigable)
            return platform;
    }
    return nullptr;
}
}

// @decomp va=0x140ebd560 symbol=InitAssaultBehavior_140EBD560 status=cleaned name=InitAssaultBehavior subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void InitAssaultBehavior_140EBD560(NPC* npc, const Vector& point, const Vector& extents)
{
    Assault* assault;
    if (!GetAssault_140D10580(npc, &assault))
    {
        Error_1408DDB70("AI %s does not support assault behavior\n", DebugName_140B61E30(npc));
        return;
    }

    Vector pos = point;

    Trace tr;
    TraceGround_140EF9880(npc->hull, npc->mask & ~0x2000000, &pos, -1.5f, nullptr, &tr);
    Platform* platform = GroundPlatform(tr.hit);
    if (npc->path->mesh && ((1u << npc->navigator->type) & 0xe1))
    {
        struct Locations
        {
            Vector nearest;
            float pad;
            Vector temp;
        } locations;
        Vector& nearest = locations.nearest;
        Vector& temp = locations.temp;
        if (platform)
            pos = *WorldToLocal_140C1C150(&temp, platform, &pos);

        unsigned poly = 0;
        unsigned status = FindNearestPoly_140F483F0(&npc->path->mesh, &pos, &extents, npc->path->filter, &poly, &nearest);
        if (!(status & 0x80ffffff) && poly)
        {
            Trace ground;
            temp.x = temp.y = 0;
            temp.z = 1;
            TraceGround_140EF9880(npc->hull, npc->mask & ~0x2000000, &nearest, -1.5f, &temp, &ground);
            Vector result;
            if (!ground.startsolid && ground.fraction != 1.0f)
                result = ground.end;
            else
            {
                result.z = nearest.z;
                result.y = nearest.y;
                result.x = nearest.x;
            }
            pos = result;
        }
        else
            FireOutput_140D0D600(npc->onFailure, npc, npc, 0.0f);
    }
    SetAssaultPoint_140EDFF20(assault, &pos, platform);
}
} // namespace src_m9

// --- Merged from zqnt_avoidmove.cpp ---
namespace src_m10 {
namespace
{
struct Vector { float x, y, z; };
struct NPC
{
    struct Methods
    {
        void* pad[0xb48/8];
        float (*HullWidth)(NPC*);
        float (*HullHeight)(NPC*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
};
struct Random
{
    struct Methods
    {
        void* pad[2];
        float (*RandomFloat)(Random*, float, float);
    }* methods;
};
extern "C" Random g_Random_14241D000;
extern "C" void Rotate_14042D5B0(Vector*, float, Vector*);
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" float g_MinLength_163FEA524;
__forceinline float LengthSquared(const Vector* v, float z)
{
    return v->x * v->x + v->y * v->y + z * z;
}
}

// @decomp va=0x140ebaeb0 symbol=SeparationDirection_140EBAEB0 status=cleaned name=SeparationDirection subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool SeparationDirection_140EBAEB0(NPC* npc, NPC* other, Vector* delta)
{
    if (static_cast<byte>(other->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(other);
    if (static_cast<byte>(npc->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(npc);

    delta->x = npc->origin.x - other->origin.x;
    delta->y = npc->origin.y - other->origin.y;
    delta->z = npc->origin.z - other->origin.z;
    float radius = 0.4f * (other->methods->HullWidth(other) + npc->methods->HullWidth(npc));
    if (LengthSquared(delta, delta->z) > radius * radius)
        return false;
    if (-delta->z > npc->methods->HullHeight(npc) * 0.5f)
        return false;

    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(LengthSquared(delta, 0.0f))));
    float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
    delta->x *= scale;
    delta->y *= scale;
    delta->z = 0.0f * scale;
    if (static_cast<float>(fabs(static_cast<double>(length - 0.0f))) <= 0.001f)
    {
        float yaw = g_Random_14241D000.methods->RandomFloat(&g_Random_14241D000, 0.0f, 360.0f);
        delta->x = 1.0f;
        delta->y = 0.0f;
        delta->z = 0.0f;
        Rotate_14042D5B0(delta, yaw, delta);
    }
    return true;
}
} // namespace src_m10

// --- Merged from zqnt_chase.cpp ---
namespace src_m11 {
namespace
{
struct Behavior
{
    byte base[0x4c];
    int state;
};

struct NPC
{
    struct Methods
    {
        void* base[0x230 / 8];
        bool (*IsPlayer)(NPC*);
        void* beforeTargetType[(0x2e8 - 0x238) / 8];
        bool (*IsCombatTarget)(NPC*);
        bool (*IsMovementRestricted)(NPC*);
        void* beforeEnemy[(0x3f8 - 0x2f8) / 8];
        NPC* (*GetEnemy)(NPC*);
        void* beforeChase[(0xdc0 - 0x400) / 8];
        bool (*ShouldRejectChase)(NPC*, NPC*);
        void* beforeVisibility[(0xe60 - 0xdc8) / 8];
        bool (*CheckTargetState)(NPC*, int);
    }* methods;
    byte base[0x59a0 - 8];
    int schedule;
    byte scheduleState[0x5a08 - 0x59a4];
    Behavior* behavior;
    byte behaviorState[0x5a38 - 0x5a10];
    unsigned conditions;
    byte navigationState[0x5b40 - 0x5a3c];
    int navigationIndex;
    byte chaseState[0x5bf8 - 0x5b44];
    unsigned flags;
};

struct NavigationEntry
{
    byte base[0x1974];
    float chaseMinimum;
    float chaseMaximum;
    byte tail[0x1e10 - 0x197c];
};
}

extern "C" NavigationEntry* g_navigationEntries_165E4B850;
extern "C" bool CheckScheduleState_140EDB540(NPC*);

// @decomp va=0x140edb780 symbol=SelectSchedule_ChaseEnemy_140EDB780 status=cleaned name=SelectSchedule_ChaseEnemy subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_ChaseEnemy_140EDB780(NPC* self)
{
    if (self->behavior && self->behavior->state == 2)
        return 0;

    {
        const NavigationEntry* entry = &g_navigationEntries_165E4B850[self->navigationIndex];
        if (!(entry->chaseMinimum > 0.0f || entry->chaseMaximum > 0.0f))
            goto noChase;

        const unsigned flags = self->flags;
        bool restricted = (flags & 0x6000) && !(flags & 0x1800);
        if (self->schedule == 21)
            return restricted ? 49 : 0;

        NPC* enemy = reinterpret_cast<NPC*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self->methods->GetEnemy(self)))));
        if (!enemy)
            goto noChase;
        if (restricted && !enemy->methods->IsCombatTarget(enemy))
        {
            if (enemy->methods->IsPlayer(enemy))
            {
                if (!enemy->methods->CheckTargetState(enemy, 0))
                    return 0;
            }
            else
            {
                if ((self->flags & 0x1800) && !self->methods->IsMovementRestricted(self))
                    enemy->methods->IsMovementRestricted(enemy);
                return 0;
            }
        }

        if (CheckScheduleState_140EDB540(self) || (static_cast<byte>(self->conditions >> 3) & 1))
            goto noChase;

        const NPC::Methods* methods = self->methods;
        enemy = methods->GetEnemy(self);
        if (methods->ShouldRejectChase(self, enemy))
            goto noChase;

        if ((self->flags & 0x80) != 0)
            return 22;
        return 21;
    }

noChase:
    return 0;
}
} // namespace src_m11

// --- Merged from zqnt_chooseenemy.cpp ---
namespace src_m12 {
namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[72];
        Entity* (*MyNPCPointer)(Entity*);
    }* methods;
    byte pad[0x499 - 8];
    byte lifeState;
    byte pad2[0x167c - 0x49a];
    int state;
};
struct Entry
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];
__forceinline Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    int index = static_cast<unsigned short>(handle);
    unsigned serial = handle >> 16;
    if (g_Entities_14241F1A8[index].serial != serial)
        return nullptr;
    return g_Entities_14241F1A8[index].entity;
}
struct EnemyInfo
{
    byte pad[0x3c];
    float timeValidEnemy;
    byte pad2[0x51 - 0x40];
    bool eluded;
};
struct Node
{
    byte pad[16];
    EnemyInfo* info;
};
struct Map
{
    void* root;
    Node* nodes;
};
extern "C" byte Find_140F35900(Map*, Entity**);
struct Enemies
{
    byte pad[24];
    Map map;
    byte pad2[0x64 - 0x28];
    int serial;

    __forceinline EnemyInfo* Find(Entity* enemy)
    {
        Entity* key = enemy == reinterpret_cast<Entity*>(1) ? nullptr : enemy;
        byte index = Find_140F35900(&map, &key);
        return index != 255 ? map.nodes[index].info : nullptr;
    }
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
        void* other[428 - 128];
        bool (*IsValidEnemy)(NPC*, Entity*);
    }* methods;
    byte pad[0x5980 - 8];
    int* schedule;
    byte pad2[0x5998 - 0x5988];
    float scheduleStart;
    byte pad3[0x5a34 - 0x599c];
    unsigned conditions;
    byte pad4[0x5bd8 - 0x5a38];
    float deathTime;
    bool waiting;
    float delayMin, delayMax;
    float nextCheck;
    int enemySerial;
    byte pad5[0x5cd0 - 0x5bf0];
    Enemies* enemies;
    byte pad6[8];
    unsigned forcedEnemy;
};
struct Globals { byte pad[16]; float curtime; };
struct ConVar { byte pad[0x68]; float value; };
struct Random
{
    struct Methods
    {
        void* slots[2];
        float (*RandomFloat)(Random*, float, float);
    }* methods;
};
extern "C" Random g_Random_14241D000;
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" ConVar* g_CheckInterval_1427C0F78;
extern "C" int IRelationType_140CDB7F0(NPC*, Entity*);
extern "C" void Forget_140F02E80(Enemies*, Entity*);
}

// @decomp va=0x140ea4a90 symbol=ShouldChooseNewEnemy_140EA4A90 status=cleaned name=ShouldChooseNewEnemy subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ShouldChooseNewEnemy_140EA4A90(NPC* npc)
{
    Entity* enemy = reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(npc->methods->GetEnemy(npc)))));
    Entity* forced = Resolve(npc->forcedEnemy);
    if (forced)
    {
        if (npc->enemies->Find(forced))
        {
            if (enemy == forced)
                return false;
            goto choose;
        }
        npc->forcedEnemy = ~0u;
    }

    if (enemy)
    {
        if (npc->schedule && *npc->schedule == 32 && gpGlobals_14D4EC368->curtime - npc->scheduleStart < 3.0f)
            return false;
        if (gpGlobals_14D4EC368->curtime - npc->nextCheck > -0.001)
            goto choose;
        if (npc->enemies->serial != npc->enemySerial)
            goto choose;
        Enemies* enemies = npc->enemies;
        EnemyInfo* current = enemies->Find(npc->methods->GetEnemy(npc));
        if ((current && current->eluded) || IRelationType_140CDB7F0(npc, enemy) != 1 ||
            !npc->methods->IsValidEnemy(npc, enemy))
            goto choose;
        Entity* other = enemy->methods->MyNPCPointer(enemy);
        if ((other && other->state == -1) || (static_cast<byte>(npc->conditions >> 5) & 1))
            goto choose;
        if (enemy->lifeState)
        {
            if (npc->waiting)
            {
                if (gpGlobals_14D4EC368->curtime - npc->deathTime > -0.001)
                {
                    Forget_140F02E80(npc->enemies, enemy);
                    goto choose;
                }
            }
            else
            {
                npc->waiting = true;
                float minimum = npc->delayMin;
                if (npc->delayMax == 0.0f)
                    npc->deathTime = minimum + gpGlobals_14D4EC368->curtime;
                else
                    npc->deathTime = g_Random_14241D000.methods->RandomFloat(&g_Random_14241D000, minimum, npc->delayMax) + gpGlobals_14D4EC368->curtime;
            }
        }
        EnemyInfo* info = npc->enemies->Find(enemy);
        if (info && info->timeValidEnemy < gpGlobals_14D4EC368->curtime)
            return false;
    }
choose:
    npc->nextCheck = g_CheckInterval_1427C0F78->value + gpGlobals_14D4EC368->curtime;
    return true;
}
} // namespace src_m12

// --- Merged from zqnt_circle.cpp ---
namespace src_m13 {
namespace
{
struct Position
{
    float x, y, z;
};
struct Enemy
{
    byte base[0x338];
    Position boundsMin;
    Position boundsMax;
};
struct Behavior
{
    byte base[0x49];
    bool active;
    byte state[0xa4 - 0x4a];
    float radius;
};
struct Schedule
{
    int id;
};
struct NPC
{
    struct Methods
    {
        void* slots[0x3f8 / 8];
        Enemy* (*GetEnemy)(NPC*);
    }* methods;
    byte base[0x5980 - 8];
    Schedule* currentSchedule;
    byte sequenceState[0x59a0 - 0x5988];
    int schedule;
    byte scheduleState[4];
    uint64 currentTask;
    byte navigationState[0x5b40 - 0x59b0];
    int navigationIndex;
    byte distanceState[0x5ba0 - 0x5b44];
    float distance;
    byte flagState[0x5bf8 - 0x5ba4];
    unsigned flags;
    byte strafeState[0x5e42 - 0x5bfc];
    bool clockwise;
    byte pad;
    int count;
    byte animationState[0x6580 - 0x5e48];
    bool animationBlocked;
};
struct NavigationEntry
{
    byte base[0x1980];
    float strafeRadius;
    byte tail[0x1e10 - 0x1984];
};
struct Random
{
    struct Methods
    {
        void* slots[3];
        int (*RandomInt)(Random*, int, int);
    }* methods;
};
}
extern "C" NavigationEntry* g_navigationEntries_165E4B850;
extern "C" Random random_14241D000;
extern "C" void GetStrafeBehavior_140D10580(NPC*, Behavior**);
extern "C" bool TrySetBehaviorEvent_140EDD150(NPC*, int, int);

static FORCEINLINE bool IsCircleStrafeTask(uint64 task)
{
    switch (task)
    {
    case 12:
    case 13:
    case 14:
    case 15:
        return true;
    default:
        return false;
    }
}

// @decomp va=0x140edb110 symbol=SelectSchedule_CircleStrafe_140EDB110 status=cleaned name=SelectSchedule_CircleStrafe subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_CircleStrafe_140EDB110(NPC* self)
{
    int result;
    const float radius = g_navigationEntries_165E4B850[self->navigationIndex].strafeRadius;
    if (radius == 0.0f)
        return 0;

    Enemy* enemy = self->methods->GetEnemy(self);
    if (!enemy)
        return 0;

    const unsigned flags = self->flags;
    const bool restricted = (flags & 0x6000) && !(flags & 0x1800);
    if (self->schedule == 87 && IsCircleStrafeTask(self->currentTask))
    {
        self->count = 0;
        return restricted ? 49 : 0;
    }
    if (self->animationBlocked)
        goto noStrafe;
    if (!self->currentSchedule || self->currentSchedule->id != 87)
        self->count = 0;

    {
        Behavior* behavior;
        GetStrafeBehavior_140D10580(self, &behavior);
        if (behavior && behavior->active && radius > behavior->radius)
            goto noStrafe;

        const float x = enemy->boundsMax.x - enemy->boundsMin.x;
        const float y = enemy->boundsMax.y - enemy->boundsMin.y;
        const float enemyRadius = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y * y + x * x + 0.0f))) * 0.5f;
        if (!((enemyRadius + radius) * 1.25f > self->distance))
            goto noStrafe;

        if (--self->count < 0)
        {
            const int minimum = 3;
            self->count = random_14241D000.methods->RandomInt(&random_14241D000, minimum, minimum + 3);
            const int chance = 0;
            self->clockwise = random_14241D000.methods->RandomInt(&random_14241D000, chance, chance + 1) != 0;
            if (!restricted)
                goto noStrafe;
            const int event = 1;
            const bool handled = TrySetBehaviorEvent_140EDD150(self, event, event);
            if (handled)
            {
                result = 23;
                goto done;
            }
        }
    }
    result = 87;
    goto done;
noStrafe:
    return 0;
done:
    return result;
}
} // namespace src_m13

// --- Merged from zqnt_dodge.cpp ---
namespace src_m14 {
namespace
{
struct Entity;
static FORCEINLINE Entity* Receiver(Entity* e)
{
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(e), 0, &address);
    return reinterpret_cast<Entity*>(address);
}
struct Entity
{
    struct Methods
    {
        void* slots[72];
        Entity* (*GetCombatTarget)(Entity*);
        void* more[69];
        int (*GetRangeMode)(Entity*);
    }* methods;
};
static FORCEINLINE Entity::Methods* MethodsFor(Entity* entity)
{
    return reinterpret_cast<Entity*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(entity))))->methods;
}

struct NPC
{
    struct Methods
    {
        void* slots[127];
        Entity* (*GetEnemy)(NPC*);
    }* methods;
    byte base[0x59a0 - 8];
    int schedule;
    byte scheduleState[0x5a34 - 0x59a4];
    unsigned conditions;
    byte animationState[0x5ad0 - 0x5a38];
    byte modifiers[0x48];
    int modifierCount;
    byte settingsState[0x5b40 - 0x5b1c];
    int settings;
    byte rangeState[0x5ba0 - 0x5b44];
    float distance;
    byte limits[0x5ea4 - 0x5ba4];
    float range;
    byte pad[4];
    float alternateRange;
    byte actionState[0x6580 - 0x5eb0];
    bool suppressAnimation;
    byte damageState[0x65d8 - 0x6581];
    float lastDamageTime;
    int damageCount;
};
struct Settings
{
    byte pad[0x199c];
    float maxRange;
    float minTime;
    int maxDamageCount;
    byte reserved[0x1b0c - 0x19a8];
    float rangeOffset;
    byte tail[0x1e10 - 0x1b10];
};
struct Globals
{
    byte pad[16];
    float time;
};
}
extern "C" Settings* volatile g_AI_DamageSettings_165E4B850;
extern "C" Globals* g_AI_DamageGlobals_14D4EC368;
extern "C" float GetDamageAnimationDelay_140C36D10(NPC*);
extern "C" int SelectSequence_140B4C6F0(NPC*, int, void*, int);
extern "C" float GetSequenceDuration_140CC5A90(NPC*, int, int, float);
extern "C" bool AI_StartAtOrigin_140EBE820(NPC*, int, float, float, int, void*);
extern "C" void CAI_MarkDamageTaken_140E8C700(NPC*);

// @decomp va=0x140ed9040 symbol=SelectSchedule_BackwardDodge_140ED9040 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_BackwardDodge_140ED9040(NPC* self)
{
    const int index = self->settings;
    const Settings* table = g_AI_DamageSettings_165E4B850;
    u64 offset = s64(index) * sizeof(Settings);
    _addcarry_u64(0, offset, 0, &offset);
    u64 base = reinterpret_cast<u64>(table);
    const Settings& settings = *reinterpret_cast<const Settings*>(base + offset);
    if (self->damageCount >= settings.maxDamageCount ||
        settings.minTime > g_AI_DamageGlobals_14D4EC368->time - self->lastDamageTime ||
        self->suppressAnimation || GetDamageAnimationDelay_140C36D10(self) > 0.0f)
        return 0;

    Entity* enemy = self->methods->GetEnemy(self);
    if (!enemy)
        return 0;
    Entity* target = MethodsFor(enemy)->GetCombatTarget(Receiver(enemy));
    if (!target)
        return 0;

    const float range = MethodsFor(target)->GetRangeMode(Receiver(target)) == 1 ? self->alternateRange : self->range;
    const float maximum = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(settings.maxRange),
                                                  _mm_set_ss(range - settings.rangeOffset)));
    if (self->distance > maximum && !(static_cast<byte>(self->conditions >> 18) & 1))
        return 0;

    const int sequence = SelectSequence_140B4C6F0(self, 243, self->modifiers, self->modifierCount);
    if (sequence != -1)
    {
        const float duration = GetSequenceDuration_140CC5A90(self, sequence, 6, 1.0f);
        if (AI_StartAtOrigin_140EBE820(self, sequence, 0.0f, duration, 9, nullptr))
        {
            CAI_MarkDamageTaken_140E8C700(self);
            return 81;
        }
        if (self->schedule != 84)
            return 84;
    }
    return 0;
}
} // namespace src_m14

// --- Merged from zqnt_eyeoffset.cpp ---
namespace src_m15 {
namespace
{
struct Vector
{
    float x, y, z;
    bool operator==(const Vector& b) const
    {
        return x == b.x && y == b.y && z == b.z;
    }
    void Set(const Vector& v) { x = v.x; y = v.y; z = v.z; }
    void Set(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};
struct Header
{
    byte pad[0x54];
    Vector eye;
};
struct Studio
{
    void* reserved;
    Header* header;
};
struct ModelInfo
{
    struct Methods
    {
        void* reserved;
        void* (*GetModel)(ModelInfo*, int);
        void* pad[8];
        void (*GetModelBounds)(ModelInfo*, void*, Vector*, Vector*);
    }* methods;
};
struct Settings
{
    byte pad[0x19e0];
    bool customOffset;
    byte pad2[0x1a70 - 0x19e1];
    Vector eye;
    byte pad3[0x1e10 - 0x1a7c];
};
struct NPC
{
    struct Methods
    {
        void* pad[61];
        int (*Classify)(NPC*);
    }* methods;
    byte pad[0xde - 8];
    short model;
    byte pad2[0xfd8 - 0xe0];
    Studio* studio;
    byte pad3[0x5b40 - 0xfe0];
    int settings;
    byte pad4[0x5c6c - 0x5b44];
    Vector eye;
};
extern "C" ModelInfo* g_Models_14D4EC360;
extern "C" Settings* g_Settings_165E4B850;
extern "C" Vector g_Zero_167215060;
extern "C" void LockStudio_140B4F170(NPC*);
extern "C" Studio* GetStudio_140B38A40(NPC*);
extern "C" void SetEyeOffset_140E9B750(NPC*, const Vector*, bool);
}

// @decomp va=0x140e9b520 symbol=InitEyeOffset_140E9B520 status=cleaned name=InitEyeOffset subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void InitEyeOffset_140E9B520(NPC* npc)
{
    int index = npc->model;
    if (!npc->studio && g_Models_14D4EC360->methods->GetModel(g_Models_14D4EC360, index))
        LockStudio_140B4F170(npc);
    if (npc->studio && npc->studio->header)
    {
        u64 address;
        _addcarry_u64(0, reinterpret_cast<u64>(g_Settings_165E4B850), 0, &address);
        u64 offset;
        _addcarry_u64(0, sizeof(Settings) * npc->settings, 0, &offset);
        _addcarry_u64(0, offset, 0, &offset);
        Settings& info = *reinterpret_cast<Settings*>(offset + address);
        if (info.customOffset)
        {
            npc->eye.x = info.eye.x;
            npc->eye.y = info.eye.y;
            npc->eye.z = info.eye.z;
        }
        if (g_Zero_167215060 == npc->eye)
        {
            if (Studio* studio = GetStudio_140B38A40(npc))
            {
                Vector eye = studio->header->eye;
                npc->eye.Set(eye.x, eye.y, eye.z);
            }
        }
        if (g_Zero_167215060 == npc->eye)
        {
            npc->methods->Classify(npc);
            Vector mins, maxs;
            void* model = g_Models_14D4EC360->methods->GetModel(g_Models_14D4EC360, npc->model);
            g_Models_14D4EC360->methods->GetModelBounds(g_Models_14D4EC360, model, &mins, &maxs);
            float x = (static_cast<const volatile Vector&>(maxs).x + mins.x) * 0.5f;
            float y = (maxs.y + mins.y) * 0.5f;
            _ReadWriteBarrier();
            npc->eye.x = x;
            npc->eye.y = y;
            npc->eye.z = (maxs.z - mins.z) * 0.75f + mins.z;
        }
    }
    else
        npc->eye.Set(g_Zero_167215060);
    SetEyeOffset_140E9B750(npc, &npc->eye, false);
}
} // namespace src_m15

// --- Merged from zqnt_followgoal.cpp ---
namespace src_m16 {
namespace
{
struct Vector
{
    float x, y, z;
    void Set(const Vector& v) { x = v.x; y = v.y; z = v.z; }
};
extern "C" Vector g_InvalidPosition_1427BE6C0;
extern "C" u64 g_DefaultOptions_141323818;
extern "C" float g_GoalTolerance_1415BC550;
struct Goal
{
    int type;
    Vector position;
    int activity, moveType, task;
    float tolerance, distance;
    int flags;
    u64 options;
};
struct Target
{
    byte pad[0x554];
    Vector position;
    byte pad2[0xb28-0x560];
    int activity;
};
struct Path
{
    byte pad[0x9c];
    int start, end;
    byte pad2[0xc];
    float tolerance;
};
struct Navigator
{
    struct Methods
    {
        void* pad[4];
        bool (*SetGoal)(Navigator*, Goal*, int);
    }* methods;
    byte pad[0x38];
    Path* path;
};
struct Actor
{
    byte pad[0x5980];
    int* schedule;
    byte pad2[12];
    int status;
    byte pad3[8];
    int failedSchedule;
    u64 failure;
    byte pad4[0x5c28 - 0x59b0];
    Navigator* nav;
    byte pad5[0x5cd8 - 0x5c30];
    unsigned flags;
    byte pad6[0x5e20 - 0x5cdc];
    byte route[0x38];
    Vector destination;
    byte pad7[0x5e88 - 0x5e64];
    Target* target;
};
struct Follow
{
    void* methods;
    Actor* actor;
    byte pad[0x48];
    Vector destination;
    byte pad2[0x128 - 0x64];
    int mode;
};
extern "C" bool CanReachTarget_140EE7F80(Follow*, Vector*, Target*);
extern "C" void StopFollowing_140EE2A90(Follow*, bool);
extern "C" void ClearRoute_140F0C730(void*);
extern "C" void UpdateDestination_140EE28F0(Follow*);
extern "C" bool NavigateTo_140F0F550(Navigator*, Vector*);

static FORCEINLINE void Fail(Follow* self)
{
    StopFollowing_140EE2A90(self, true);
    Actor* actor = self->actor;
    ClearRoute_140F0C730(actor->route);
    int id = actor->schedule ? *actor->schedule : 0;
    actor->flags &= ~0x2000u;
    actor->failedSchedule = id;
    actor->failure = 12;
    actor->status = 4;
}
}

// @decomp va=0x140ee7bf0 symbol=SetFollowGoal_140EE7BF0 status=cleaned name=SetFollowGoal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool SetFollowGoal_140EE7BF0(Follow* self)
{
    Target* target = self->actor->target;
    if (target && CanReachTarget_140EE7F80(self, &target->position, target))
    {
        Actor* actor = self->actor;
        actor->destination.Set(target->position);
        Goal goal;
        goal.position.Set(g_InvalidPosition_1427BE6C0);
        goal.activity = -1;
        goal.moveType = -1;
        goal.task = -1;
        goal.tolerance = goal.distance = -1.0f;
        goal.type = 6;
        goal.flags = 0;
        goal.options = g_DefaultOptions_141323818;
        goal.position.Set(actor->destination);
        goal.tolerance = g_GoalTolerance_1415BC550;
        goal.activity = target->activity;
        goal.moveType = 20;
        goal.flags = 4;
        Navigator* nav = self->actor->nav;
        if (nav->methods->SetGoal(nav, &goal, 24))
            return true;
        Fail(self);
        return false;
    }
    Path* path = self->actor->nav->path;
    path->start = path->end = -1;
    if (self->mode == 1)
        UpdateDestination_140EE28F0(self);
    Navigator* nav = self->actor->nav;
    float tolerance = nav->path->tolerance;
    if (!NavigateTo_140F0F550(nav, &self->destination))
    {
        Fail(self);
        return false;
    }
    if (tolerance >= 0.0f)
        self->actor->nav->path->tolerance = tolerance;
    return true;
}
} // namespace src_m16

// --- Merged from zqnt_groupcond.cpp ---
namespace src_m17 {
namespace
{
struct Behavior
{
    struct Methods
    {
        void* slots[0xa8 / 8];
        void (*UpdateConditions)(Behavior*);
    }* methods;
};
struct Group;
struct TargetSlots
{
    int count;
    unsigned words[3];
};
struct Position
{
    float x, y, z;
};
struct Schedule
{
    int id;
};
struct NPC
{
    struct Methods
    {
        void* slots[0x3f8 / 8];
        NPC* (*GetEnemy)(NPC*);
    }* methods;
    byte base[0x5980 - 8];
    Schedule* schedule;
    byte scheduleState[0x5998 - 0x5988];
    float scheduleTime;
    byte behaviorState[0x5a08 - 0x599c];
    Behavior* behavior;
    byte conditionState[0x5a34 - 0x5a10];
    unsigned conditions;
    byte modeState[0x5a6c - 0x5a38];
    int mode;
    byte groupState[0x5dd0 - 0x5a70];
    Group* group;
    byte combatantState[0x6a88 - 0x5dd8];
    int combatMode;
};
struct FrameState
{
    byte base[0x10];
    float time;
};
}

extern "C" FrameState* g_combatantFrame_14D4EC368;
extern "C" void UpdateDefaultConditions_140E90C00(NPC*);
extern "C" const TargetSlots* GetGroupTargetFlags_140CA5FE0(Group*, NPC*);
extern "C" bool TrySetBehaviorEvent_140EDD150(NPC*, int, int);
extern "C" const Position* GetPosition_140B38600(NPC*);

static FORCEINLINE void TrySetGroupCondition(NPC* self)
{
    const int event = 1;
    if (TrySetBehaviorEvent_140EDD150(self, event, event + 2))
        self->conditions |= 1u << 28;
}

// @decomp va=0x140ef3130 symbol=UpdateCombatantConditions status=cleaned name=UpdateCombatantConditions subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateCombatantConditions(NPC* self)
{
    if (self->behavior)
        self->behavior->methods->UpdateConditions(self->behavior);
    else
        UpdateDefaultConditions_140E90C00(self);

    const unsigned conditions = self->conditions & ~(1u << 28);
    self->conditions = conditions;
    _ReadWriteBarrier();
    if (self->mode != 3)
        return;

    if ((static_cast<byte>(conditions >> 20) & 1) && self->combatMode == 3 && self->schedule && self->schedule->id == 20)
    {
        if (self->group)
        {
            NPC* enemy = self->methods->GetEnemy(self);
            Group* group = self->group;
            if (enemy)
            {
                for (int bit = 1; bit <= 3; ++bit)
                {
                    const TargetSlots* slots = GetGroupTargetFlags_140CA5FE0(group, enemy);
                    if (!(slots->words[static_cast<int64>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(bit))) >> 5] & (1u << (bit & 31))))
                        goto setGroupCondition;
                }
                if (!(g_combatantFrame_14D4EC368->time - self->scheduleTime > 2.0f))
                    goto checkSchedule;
            }
        }
setGroupCondition:
        TrySetGroupCondition(self);
    }
checkSchedule:
    if (self->schedule && self->schedule->id == 15)
        TrySetGroupCondition(self);

    if (self->combatMode == 2 && self->methods->GetEnemy(self) && !(static_cast<byte>(self->conditions >> 10) & 1))
    {
        const Position* enemy = GetPosition_140B38600(self->methods->GetEnemy(self));
        const Position* position = GetPosition_140B38600(self);
        const float x = position->x - enemy->x;
        const float y = position->y - enemy->y;
        const float z = position->z - enemy->z;
        if (129600.0f > y * y + x * x + z * z)
            self->combatMode = 0;
    }
}
} // namespace src_m17

// --- Merged from zqnt_muzzle.cpp ---
namespace src_m18 {
namespace
{
struct Vector { float x, y, z; };
struct Matrix { float m[3][4]; };
struct Shot { int burst, muzzle; };
struct WeaponData
{
    byte pad[0x264];
    int type;
};
struct Weapon
{
    byte pad[0x15a8];
    WeaponData* data;
    byte pad2[0x22a0 - 0x15b0];
    float limit;
    byte pad3[0x22cc - 0x22a4];
    float offset;
    byte pad4[0x2944 - 0x22d0];
    int attachment;
};
struct NPCSettings
{
    byte pad[0x1a2c];
    int count;
    int muzzles[8];
    byte pad2[0x1e10 - 0x1a50];
};
struct NPC
{
    struct Methods
    {
        void* pad[0x920/8];
        bool (*GetAttachment)(NPC*, int, Matrix*);
        void* pad2[(0xa30 - 0x928)/8];
        void (*ShootPosition)(NPC*, Vector*);
    }* methods;
    byte pad[0x5b40 - 8];
    int settings;
    byte pad2[0x5d28 - 0x5b44];
    int burst;
    byte pad3[0x5df8 - 0x5d2c];
    int muzzle;
};
extern "C" NPCSettings* g_Settings_165E4B850;
extern "C" void Fire_14101F8B0(Weapon*);
extern "C" void FireAt_14101FDC0(Weapon*, Vector*, Vector*, Shot*);
extern "C" void Aim_140EA36B0(NPC*, void*, Vector*, Weapon*, Vector*);
extern "C" void AngleVectors_14042C150(Vector*, Vector*);
extern "C" void MatrixAngles_14042AAA0(Matrix*, Vector*);
extern "C" void ClampAim_140E9E960(Vector*, Vector*, Vector*, float);
}

// @decomp va=0x140e9eb70 symbol=FireNPCWeapon_140E9EB70 status=cleaned name=FireNPCWeapon subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void FireNPCWeapon_140E9EB70(NPC* npc, void* target, Weapon* weapon)
{
    NPCSettings& settings = g_Settings_165E4B850[npc->settings];
    float limit = weapon->limit;
    if (weapon->data->type == 4)
    {
        Fire_14101F8B0(weapon);
        return;
    }
    if (settings.count == 1)
    {
        Vector direction, position;
        npc->methods->ShootPosition(npc, &position);
        Aim_140EA36B0(npc, target, &position, weapon, &direction);
        if (limit > -1.0f)
        {
            Matrix mat;
            npc->methods->GetAttachment(npc, settings.muzzles[npc->muzzle], &mat);
            Vector forward = {mat.m[0][0], mat.m[1][0], mat.m[2][0]};
            ClampAim_140E9E960(&direction, &position, &forward, limit);
        }
        FireAt_14101FDC0(weapon, &position, &direction, nullptr);
    }
    else
    {
        Vector direction;
        npc->muzzle = (npc->muzzle + 1) % settings.count;
        Matrix mat;
        npc->methods->GetAttachment(npc, settings.muzzles[npc->muzzle], &mat);
        Vector position = {mat.m[0][3], mat.m[1][3], mat.m[2][3]};
        if (weapon->offset == 0.0f)
            Aim_140EA36B0(npc, target, &position, weapon, &direction);
        else
        {
            Vector angles;
            MatrixAngles_14042AAA0(&mat, &angles);
            AngleVectors_14042C150(reinterpret_cast<Vector*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&angles)))), &direction);
        }
        if (limit > -1.0f)
        {
            Vector forward = {mat.m[0][0], mat.m[1][0], mat.m[2][0]};
            ClampAim_140E9E960(&direction, &position, &forward, limit);
        }
        Shot shot = {npc->burst, npc->muzzle};
        weapon->attachment = settings.muzzles[npc->muzzle];
        FireAt_14101FDC0(weapon, &position, &direction, &shot);
    }
}
} // namespace src_m18

// --- Merged from zqnt_navprobe.cpp ---
namespace src_m19 {
namespace
{
struct Point { float x, y, z; };
struct Limits
{
    byte pad[8];
    float height;
    float step;
    byte gap[4];
    unsigned mask;
    unsigned options;
    unsigned flags;
};
struct Probe
{
    byte pad[0x10];
    Point hitPosition;
    byte gap[0xc];
    float clearance;
    byte tail[0x34];
    void* hitEntity;
    byte extra[4];
    int flags;
};
struct Actor { void** vtable; byte pad[0x3bc]; unsigned handle; };
struct Navigator { byte pad[8]; Actor* actor; };
struct EntityEntry { void* entity; unsigned serial; byte pad[36]; };
extern "C" EntityEntry g_Entities_14241F1A8[];
extern "C" bool g_DrawProbe_14D4ECF2B;
constexpr float kProbeDuration = 5.0f, kProbeSize = 32.0f, kMinClearance = 0.707f;
constexpr double kStepFactor = 0.5;
extern "C" byte g_BaseEntityType_142895798, g_PhysicsPropType_1428958D0;
extern "C" void DrawProbe_140B76E70(const Point*, float, int, int, int, bool, float);
extern "C" void* ProbeCast_14119FA5C(void*, int, byte*, byte*, int);
extern "C" bool CheckProbePosition_140F0AFB0(Navigator*, const Point*, unsigned);

static FORCEINLINE void* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entities_14241F1A8[u16(handle)];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
}

// @decomp va=0x140f07640 symbol=ValidateNavigationProbe_140F07640 status=cleaned name=ValidateNavigationProbe subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ValidateNavigationProbe_140F07640(Navigator* self, const Limits* limits, const Probe* probe, void** __restrict blocker)
{
    void* hit = probe->hitEntity;
    Actor* actor = self->actor;
    void* related = Resolve(actor->handle);
    using CheckActor = bool (*)(Actor*, void*);
    if (hit != related && !reinterpret_cast<CheckActor>(actor->vtable[0x3e8 / 8])(actor, hit))
    {
        if (g_DrawProbe_14D4ECF2B)
            DrawProbe_140B76E70(&probe->hitPosition, kProbeSize, 255, 0, 0, true, kProbeDuration);
        *blocker = hit;
        return false;
    }
    const bool tooHigh = static_cast<double>(probe->hitPosition.z - limits->height) >
                         static_cast<double>(limits->step) * kStepFactor;
    if (((tooHigh && (probe->flags || ProbeCast_14119FA5C(hit, 0, &g_BaseEntityType_142895798, &g_PhysicsPropType_1428958D0, 0))) ||
         (limits->flags & 0x400)) && kMinClearance > probe->clearance)
    {
        *blocker = hit;
        if (g_DrawProbe_14D4ECF2B)
            DrawProbe_140B76E70(&probe->hitPosition, kProbeSize, 0, 0, 255, true, kProbeDuration);
        return false;
    }
    if ((limits->options & ~2u) &&
        !CheckProbePosition_140F0AFB0(self, &probe->hitPosition, limits->mask & ~(1u << 25)))
    {
        *blocker = hit;
        if (g_DrawProbe_14D4ECF2B)
            DrawProbe_140B76E70(&probe->hitPosition, kProbeSize, 255, 0, 255, true, kProbeDuration);
        return false;
    }
    return true;
}
} // namespace src_m19

// --- Merged from zqnt_npcthink.cpp ---
namespace src_m20 {
namespace
{
struct Globals
{
    byte pad[16];
    float curtime;
    byte pad2[0x40 - 20];
    int tick;
    float interval;
};
struct Engine
{
    struct Methods
    {
        void* slots[63];
        double (*Time)(Engine*);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[395];
        void (*RunAI)(NPC*);
    }* methods;
    byte pad[0x8c - 8];
    int lastThinkTick;
    byte pad2[0x59c7 - 0x90];
    bool usingStandardThinkTime;
    float lastRealThinkTime;
    float lastThinkDuration;
    int tickBlocked;
    byte pad3[0x5bfc - 0x59d4];
    unsigned flags;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Engine* g_Engine_14D4EC388;
extern "C" int g_Tick_142851DF0;
extern "C" double g_StartTime_169583038;
extern "C" int g_Count_14D4ECF80;
extern "C" double g_TimeSpent_14D4ECFA0;
extern "C" void PrepareThink_140E8BCD0(NPC*);
extern "C" void SetNextThink_140B5CEC0(NPC*, float, void*);
extern "C" bool Check_140ED66E0(NPC*);
extern "C" void SetFlag_140E813C0(NPC*, unsigned, bool);
}

// @decomp va=0x140e8c560 symbol=NPCThink_140E8C560 status=cleaned name=NPCThink subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void NPCThink_140E8C560(NPC* npc)
{
    PrepareThink_140E8BCD0(npc);
    Globals* globals = gpGlobals_14D4EC368;
    npc->usingStandardThinkTime = false;
    g_StartTime_169583038 = 0;
    g_Count_14D4ECF80 = 0;
    int tick = globals->tick;
    if (npc->tickBlocked == tick)
        goto blocked;
    if (tick != g_Tick_142851DF0)
    {
        g_TimeSpent_14D4ECFA0 = 0;
        g_Tick_142851DF0 = tick;
    }
    else if (g_TimeSpent_14D4ECFA0 > 0.01 &&
             globals->curtime - npc->lastRealThinkTime <= 0.25f)
    {
        npc->tickBlocked = tick;
blocked:
        SetNextThink_140B5CEC0(npc, globals->curtime, nullptr);
        return;
    }
    g_StartTime_169583038 = g_Engine_14D4EC388->methods->Time(g_Engine_14D4EC388);
    globals = gpGlobals_14D4EC368;
    npc->tickBlocked = -1;
    npc->lastThinkTick = int(npc->lastRealThinkTime / globals->interval + 0.5f);
    npc->methods->RunAI(npc);
    globals = gpGlobals_14D4EC368;
    npc->lastThinkDuration = _mm_cvtss_f32(_mm_set_ss(globals->curtime - npc->lastRealThinkTime));
    const double start = g_StartTime_169583038;
    npc->lastRealThinkTime = globals->curtime;
    if (start != 0)
        g_TimeSpent_14D4ECFA0 += g_Engine_14D4EC388->methods->Time(g_Engine_14D4EC388) - g_StartTime_169583038;
    bool active;
    if (npc->flags & 0xc00)
        active = false;
    else
        active = Check_140ED66E0(npc);
    SetFlag_140E813C0(npc, 0x80, active);
}
} // namespace src_m20

// --- Merged from zqnt_releasefollowers.cpp ---
namespace src_m21 {
namespace
{
struct Vector { float x, y, z; };
struct Behavior
{
    byte pad[0x9c];
    bool active;
    bool pending;
    byte gap[0xcc - 0x9e];
    float nextTime;
    bool delayed;
    byte end[11];
    float lastTime;
};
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
    byte pad[0x230 - 8];
    unsigned flags;
    byte middle[0x450 - 0x234];
    Vector origin;
    byte tail[0x554 - 0x45c];
    Vector position;
    byte gap[0x5e88 - 0x560];
    Target* target;
};
struct Entry { NPC* entity; unsigned serial; byte pad[36]; };
struct Member { unsigned handle; byte pad[0x38 - 4]; Member* next; };
struct Group { byte pad[0x40]; unsigned leader; };
struct Item { Member* member; float distanceSqr; };
struct Array { Item* data; size_t capacity; ptrdiff_t grow; int count; };
using List = Behavior** (*)(NPC*);
using Count = int (*)(NPC*);
extern "C" Entry g_Entities_14241F1A8[];
extern "C" char behaviorType_142897D80[];
extern "C" char followType_14289DB98[];
extern "C" Behavior* DynamicCast_14119FA5C(Behavior*, int, void*, void*, int);
struct Globals { byte pad[16]; float time; };
struct CVar { byte pad[0x68]; float value; };
struct Allocator { void** methods; };
using Free = void (*)(Allocator*, void*);
using Check = bool (*)(NPC*);
extern "C" Globals* g_Globals_14D4EC368;
extern "C" CVar* g_Interval_1427C2768;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void UpdateOrigin_140D00790(NPC*);
extern "C" void ScoreCandidates_140EE8E50(Group*, Vector*, Array*);
extern "C" void ReleaseHint_140EFD7E0(Target*, float);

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
        Entry& entry = g_Entities_14241F1A8[_mm_cvtsi128_si64(_mm_cvtsi64_si128(u16(handle)))];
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

static FORCEINLINE void Release(Item* data)
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    reinterpret_cast<Free>(allocator->methods[5])(allocator, data);
}

static FORCEINLINE void Purge(Item*& data)
{
    if (reinterpret_cast<Item*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(data)))))
    {
        Release(data);
        data = nullptr;
    }
}
}

// @decomp va=0x140ee9f50 symbol=ReleaseFollowers_140EE9F50 status=cleaned name=ReleaseFollowers subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ReleaseFollowers_140EE9F50(void*, Group* group)
{
    unsigned handle;
    _addcarry_u32(0, group->leader, 0, &handle);
    Array items;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&items), _mm_setzero_si128());
    items.grow = 0;
    items.count = 0;
    NPC* leader = ResolveOwner(handle);
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(leader->flags >> 11)) & 1)
        UpdateOrigin_140D00790(leader);
    ScoreCandidates_140EE8E50(group, &leader->origin, &items);

    Item* data = items.data;
    float delay = 0.0f;
    for (int i = items.count - 1; i >= 0; --i)
    {
        NPC* npc = Resolve(data[i].member->handle);
        Target* target = npc->target;
        if (!target)
            continue;
        if (ResolveOwner(target->owner) == npc)
            ReleaseHint_140EFD7E0(target, 0.0f);
        npc->target = nullptr;
        Behavior* behavior = Follow(npc);
        if (!behavior)
            continue;
        if (behavior->active)
        {
            behavior->active = false;
            behavior->delayed = false;
        }
        behavior->pending = false;
        behavior->lastTime = -1.0f;
        if (!reinterpret_cast<Check>(npc->methods[85])(npc))
        {
            Globals* globals = g_Globals_14D4EC368;
            float remaining = behavior->nextTime - globals->time;
            if (delay > (0.0f > remaining ? 0.0f : remaining) || delay == 0.0f)
            {
                behavior->delayed = true;
                behavior->nextTime = delay + static_cast<volatile Globals*>(globals)->time;
            }
            _ReadWriteBarrier();
            delay += g_Interval_1427C2768->value;
        }
    }
    if (items.grow >= 0)
    {
        Purge(data);
        Purge(data);
    }
}
} // namespace src_m21

// --- Merged from zqnt_shotoffset.cpp ---
namespace src_m22 {
namespace
{
struct Weapon
{
    byte pad[0x220c];
    bool persistent;
    byte pad2[0x2217 - 0x220d];
    bool sweep, sweepAlternate;
    byte pad3[0x22d0 - 0x2219];
    float nearScale, farScale;
    float nearAngle, farAngle;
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
struct Enemy
{
    struct Methods
    {
        void* slots[142];
        int (*GetTargetType)(Enemy*);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* pad[331];
        Inventory* (*GetInventory)(NPC*);
    }* methods;
    byte pad[0x5d50 - 8];
    float lateral, vertical, sweep;
    byte pad2[4];
    bool reset;
    byte pad3[0x5e10 - 0x5d61];
    float burstScale;
};
struct Offset { float x, y; };
extern "C" Entry g_Entities_14241F1A8[];
extern "C" float GetBurstScale_140EA2AC0(NPC*, Enemy*);
extern "C" void ShotOffset_140CB6720(Offset*, float);

__forceinline float BurstScale(NPC* npc, Enemy* enemy)
{
    float t = GetBurstScale_140EA2AC0(npc, enemy) + npc->burstScale;
    t = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(t), _mm_set_ss(0.0f)));
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(t), _mm_set_ss(1.0f)));
}
}

// @decomp va=0x140e995d0 symbol=UpdateShotOffset_140E995D0 status=cleaned name=UpdateShotOffset subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateShotOffset_140E995D0(NPC* npc, Enemy* enemy)
{
    Inventory* inventory = npc->methods->GetInventory(npc);
    unsigned handle;
    _addcarry_u32(0, inventory->activeWeapon, 0, &handle);
    if (handle == ~0u)
        return;
    int index = _mm_cvtsi128_si32(_mm_cvtsi32_si128(u16(handle)));
    unsigned serial = handle >> 16;
    if (reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(g_Entities_14241F1A8))))[index].serial != serial)
        return;
    Weapon* weapon = *reinterpret_cast<Weapon**>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(&reinterpret_cast<Entry*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(g_Entities_14241F1A8))))[index].entity))));
    if (!weapon)
        return;

    Offset offset;
    float angle = BurstScale(npc, enemy);
    ShotOffset_140CB6720(&offset, weapon->nearAngle + (weapon->farAngle - weapon->nearAngle) * angle);
    float t = BurstScale(npc, enemy);
    float scale = weapon->nearScale + (weapon->farScale - weapon->nearScale) * t;
    float x = offset.x * scale;
    scale *= offset.y;

    if (enemy && (enemy->methods->GetTargetType(enemy) == 1 ? weapon->sweepAlternate : weapon->sweep))
        npc->sweep = static_cast<float>(fabs(static_cast<double>(scale + scale)));
    else
    {
        if (scale > 0.0f)
            scale *= 0.5f;
        else if (scale < 0.0f)
        {
            scale = 0.0f;
            npc->sweep = 0.0f;
        }
        npc->vertical = scale;
    }
    npc->lateral = x;
    if (!weapon->persistent)
        npc->reset = true;
}
} // namespace src_m22

// --- Merged from zqnt_squaddist.cpp ---
namespace src_m23 {
namespace
{
struct Vector { float x, y, z; };
struct Goal { byte prefix[0xf8]; int type; };
struct Navigator { byte prefix[0x40]; Goal* goal; };
struct Actor;
struct Entry { Actor* actor; unsigned serial; byte pad[36]; };
extern "C" Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Actor* get() const
    {
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(value)) == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[static_cast<unsigned short>(value)];
        return entry.serial == (value >> 16) ? entry.actor : nullptr;
    }
};
struct Squad
{
    byte prefix[0x10];
    Handle members[16];
    s64 count;
};
struct Actor
{
    struct Methods
    {
        void* prefix[0x3f8 / 8];
        Actor* (*Enemy)(Actor*);
        void* beforeGoal[(0xd50-0x400)/8];
        const Vector& (*GoalPosition)(Actor*);
        void* beforeActive[(0xdf8-0xd58)/8];
        bool (*Active)(Actor*);
    }* methods;
    byte prefix[0x230-8];
    unsigned flags;
    byte beforePosition[0x450-0x234];
    Vector position;
    byte beforeNav[0x5c28-0x45c];
    Navigator* nav;
    byte beforeSquad[0x5dd0-0x5c30];
    Squad* squad;
    byte beforeAssignment[0x5de4-0x5dd8];
    int assignment;
};
extern "C" void Update_140D00790(Actor*);
extern "C" float GoalDistance_140F0FAE0(Navigator*, int);

static FORCEINLINE float Distance(const Vector& a, const Vector& b)
{
    float x = a.x-b.x, y = a.y-b.y, z = a.z-b.z;
    return y*y + x*x + z*z;
}
}

static FORCEINLINE Actor* NextMember(Squad* squad, int& index)
{
    s64 old = index;
    index = int(_mm_cvtsi128_si64(_mm_cvtsi64_si128(old))) + 1;
    if (old + 1 >= squad->count)
        return nullptr;
    return (&squad->members[1])[_mm_cvtsi128_si64(_mm_cvtsi64_si128(old))].get();
}

// @decomp va=0x140ef36b0 symbol=CheckSquadDistance_140EF36B0 status=cleaned name=CheckSquadDistance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CheckSquadDistance_140EF36B0(Actor* actor)
{
    Squad* squad = actor->squad;
    Actor* enemy = actor->methods->Enemy(actor);
    const Vector& goal = actor->methods->GoalPosition(actor);
    if (byte(actor->flags >> 11) & 1)
        Update_140D00790(actor);
    float distance = Distance(goal, actor->position);
    float limit;
    if (distance > 250000.f)
        limit = distance;
    else
    {
        _ReadBarrier();
        limit = 250000.f;
    }

    struct { int current, reserved; } index;
    const s64 initial = 0;
    memcpy(&index, &initial, sizeof(index));
    if (squad->count <= initial)
        goto success;
    {
        Actor* member = squad->members[0].get();
        _ReadBarrier();
        for (; member; member = NextMember(squad, index.current))
        {
            if (member == actor || member->methods->Enemy(member) != enemy)
                continue;
            if (member->assignment != 1 && !member->methods->Active(member))
                continue;
            float value;
            if (member->nav->goal->type)
            {
                float range = GoalDistance_140F0FAE0(member->nav, 0);
                value = range*range;
            }
            else
            {
                if (byte(member->flags >> 11) & 1)
                    Update_140D00790(member);
                value = Distance(member->methods->GoalPosition(member), member->position);
            }
            if (value < limit * 4.f)
                return false;
        }
    }
success:
    return true;
}
} // namespace src_m23
