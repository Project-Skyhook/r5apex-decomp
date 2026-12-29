// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <emmintrin.h>
#include <cmath>

// --- Merged from zq2p_flinch.cpp ---
namespace src_m0 {
namespace
{
struct ChangeList
{
    byte pad[0x40];
    short flags[65536];
};
struct Globals
{
    byte pad[16];
    float curtime;
    byte pad2[0x78 - 20];
    ChangeList* changes;
};
struct Settings
{
    byte pad[0x18d8];
    float lightDelay, heavyDelay;
    byte pad2[0x19a8 - 0x18e0];
    float blockPeriod;
    int maxBlocks;
    byte pad3[0x1e10 - 0x19b0];
};
struct Entry
{
    void* entity;
    unsigned serial;
    byte pad[36];
};
struct Vector { float x, y, z; };
struct Navigator
{
    byte pad[0x18];
    unsigned mode;
    byte pad2[0x40 - 0x1c];
    struct Path
    {
        byte pad[0xf8];
        int type;
    }* path;
};
struct Layer
{
    int cycle;
    byte pad[44];
};
struct NPC
{
    struct Methods
    {
        void* pad[70];
        bool (*IsNPC)(NPC*);
        void* pad2[218 - 71];
        bool (*Busy)(NPC*, bool);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0x230 - 0x5a];
    unsigned flags;
    byte pad3[0x460 - 0x234];
    float yaw;
    byte pad4[0xd04 - 0x464];
    unsigned activity;
    byte pad5[0xdc0 - 0xd08];
    bool scripted;
    byte pad6[0x1218 - 0xdc1];
    Layer layers[8];
    byte pad7[0x164c - 0x1398];
    Vector attackDir;
    byte pad8[0x5980 - 0x1658];
    int* schedule;
    byte pad9[0x5a34 - 0x5988];
    unsigned conditions;
    byte pad10[0x5a42 - 0x5a38];
    byte ignored;
    byte pad11[0x5a4e - 0x5a43];
    bool interruptible;
    byte pad12[0x5b40 - 0x5a4f];
    int settings;
    byte pad13[0x5bfc - 0x5b44];
    unsigned capabilities;
    byte pad14[0x5c28 - 0x5c00];
    Navigator* navigator;
    byte pad15[0x5cf4 - 0x5c30];
    float lastLightPainTime, lastHeavyPainTime;
    byte pad16[0x5d7c - 0x5cfc];
    unsigned script;
    byte pad17[0x63f6 - 0x5d80];
    bool allowBlockBullets, blockingBullets;
    byte pad18[0x65cc - 0x63f8];
    float blockPeriodStart;
    int blockBulletCount;
};
struct ConVar
{
    byte pad[0x6c];
    int enabled;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;
extern "C" Entry g_Entities_14241F1A8[];
extern "C" ConVar* g_ResetCycle_1423A56B8;
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" void SinCos_1403184D0(float, float*, float*);
extern "C" bool CAI_CanFlyerMove_AT(NPC*);
extern "C" int FindGesture_140CCEBD0(NPC*, int);
extern "C" int AddGesture_140CCE310(NPC*, int, bool, int);
extern "C" void ResetLayer_140B43930(NPC*, int, float);
extern "C" bool IgnorePain_140ECAF40(NPC*);
extern "C" bool AI_TryStartActivity_140ECB460(NPC*);
extern "C" void StartActivityOverlay(NPC*, bool);

DECOMP_NOINLINE bool AI_CanEnterState_140ED66E0(NPC* npc)
{
    if (!npc->interruptible)
        return false;
    Navigator* nav = npc->navigator;
    if (nav->path->type && nav->mode - 5 <= 2)
        return false;
    if (npc->scripted && npc->script != ~0u)
    {
        Entry& entry = g_Entities_14241F1A8[npc->script & 65535];
        if (entry.serial == npc->script >> 16 && entry.entity)
            return false;
    }
    return true;
}

}

static DECOMP_NOINLINE int RestartGesture_140CCEC50(NPC* npc, int activity, float, float, int priority)
{
    int index = FindGesture_140CCEBD0(npc, activity);
    if (index == -1)
        return AddGesture_140CCE310(npc, activity, true, priority);
    if (g_ResetCycle_1423A56B8->enabled)
        npc->methods->IsNPC(npc);
    ResetLayer_140B43930(npc, index, 0.0f);
    if (npc->index != -1)
        _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[npc->index], 0x200);
    npc->layers[index].cycle = 0;
    return index;
}

// @decomp va=0x140e90820 symbol=CheckFlinch_140E90820 status=cleaned name=CheckFlinch subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CheckFlinch_140E90820(NPC* npc)
{
    if ((static_cast<byte>(npc->conditions >> 16) & 1) &&
        gpGlobals_14D4EC368->curtime - npc->lastHeavyPainTime >= g_Settings_165E4B850[npc->settings].heavyDelay)
    {
        if (!(npc->ignored & 1) && gpGlobals_14D4EC368->curtime - npc->lastLightPainTime >= g_Settings_165E4B850[npc->settings].lightDelay)
            StartActivityOverlay(npc, true);
        return;
    }
    if (!(static_cast<byte>(npc->conditions >> 15) & 1) ||
        !(gpGlobals_14D4EC368->curtime - npc->lastLightPainTime >= g_Settings_165E4B850[npc->settings].lightDelay))
        return;
    if ((npc->capabilities & 0xc00) || !AI_CanEnterState_140ED66E0(npc) || (npc->schedule && *npc->schedule == 26))
        goto flinch;
    if (npc->allowBlockBullets && g_Settings_165E4B850[npc->settings].maxBlocks > 0 && !npc->methods->Busy(npc, false))
    {
        Settings& settings = g_Settings_165E4B850[npc->settings];
        if (gpGlobals_14D4EC368->curtime - npc->blockPeriodStart > settings.blockPeriod)
        {
            npc->blockPeriodStart = 0;
            npc->blockBulletCount = 0;
        }
        if (static_cast<byte>(npc->flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(npc);
        Vector forward;
        forward.z = 0;
        SinCos_1403184D0(npc->yaw * 0.01745329238474369f, &forward.y, &forward.x);
        const Vector& dir = npc->attackDir;
        if (!(forward.x * dir.x + forward.y * dir.y + forward.z * dir.z < 0.0f))
        {
            if (npc->blockingBullets)
                return;
            if (npc->blockBulletCount <= settings.maxBlocks && (npc->activity - 1 <= 4 || CAI_CanFlyerMove_AT(npc)))
            {
                RestartGesture_140CCEC50(npc, 213, 0, 0, 10);
                if (!npc->blockBulletCount)
                    npc->blockPeriodStart = gpGlobals_14D4EC368->curtime;
                ++npc->blockBulletCount;
                return;
            }
        }
    }
    if (!IgnorePain_140ECAF40(npc) && !AI_TryStartActivity_140ECB460(npc))
    {
flinch:
        StartActivityOverlay(npc, false);
    }
}

extern "C" __declspec(dllexport) int KeepRestartGesture(NPC* npc, int activity, int priority)
{
    return RestartGesture_140CCEC50(npc, activity, 0, 0, priority);
}
} // namespace src_m0

// --- Merged from zq2p_group_signal.cpp ---
namespace src_m1 {
extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace
{
struct NPC;
struct Group
{
    byte base[0x10];
    unsigned leader;
    byte memberState[0x50 - 0x14];
    union
    {
        int memberCount;
        int64 memberCountWide;
    };
};
struct NPC
{
    struct Methods
    {
        void* slots[0x3f8 / 8];
        NPC* (*GetEnemy)(NPC*);
    }* methods;
    byte base[0x5a34 - 8];
    unsigned conditions;
    byte flagState[0x5bfc - 0x5a38];
    byte flags;
    byte enemyState[0x5cd0 - 0x5bfd];
    void* enemyMemory;
    byte groupState[0x5dd0 - 0x5cd8];
    Group* group;
    byte modeState[0x6a88 - 0x5dd8];
    int combatMode;
};
struct EntityInfo
{
    NPC* entity;
    unsigned serial;
    byte pad[0x24];
};
struct FrameState
{
    byte base[0x10];
    float time;
};
}

extern "C" EntityInfo g_Entities_14241F1A8[];
extern FrameState* gpGlobals_14D4EC368;
extern "C" int SelectNewEnemySignal_140EDB920(NPC*);
extern "C" __declspec(noalias) bool AI_GetContactTime_140F031B0(void*, NPC*, float*);
extern "C" bool TrySetBehaviorEvent_140EDD150(NPC*, int, int);
extern "C" int SelectCombatantCombatSchedule_140EF38E0(NPC*);

static FORCEINLINE NPC* ResolveTarget(unsigned handle)
{
    if (handle != 0xffffffffu)
    {
        const unsigned index = static_cast<unsigned short>(handle);
        const EntityInfo& entry = g_Entities_14241F1A8[index];
        if (entry.serial == handle >> 16)
            return entry.entity;
    }
    return nullptr;
}

static DECOMP_NOINLINE NPC* Server_GetFirstHandleEntity(const Group* group)
{
    return group->memberCountWide > 0 ? ResolveTarget(group->leader) : nullptr;
}

static FORCEINLINE bool TrySetGroupCondition(NPC* self)
{
    const int event = 1;
    return TrySetBehaviorEvent_140EDD150(self, event, event + 2);
}

// @decomp va=0x140ef3b50 symbol=SelectCombatantGroupSignal status=cleaned name=SelectCombatantGroupSignal subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectCombatantGroupSignal(NPC* self)
{
    NPC* enemy = self->methods->GetEnemy(self);
    if (!(static_cast<byte>(self->conditions >> 30) & 1) || !enemy)
        return 0;
    if (!self->group)
        return 0;

    if (const int selected = SelectNewEnemySignal_140EDB920(self))
        return selected;

    float seenTime;
    bool recent = false;
    if (AI_GetContactTime_140F031B0(self->enemyMemory, enemy, &seenTime))
        recent = 3.0f > gpGlobals_14D4EC368->time - seenTime;

    Group* group = self->group;
    if ((group->memberCountWide > 0 ? ResolveTarget(group->leader) : nullptr) != self)
    {
        if (!Server_GetFirstHandleEntity(group) || [&]()
        {
            NPC* first = Server_GetFirstHandleEntity(group);
            return first->methods->GetEnemy(first) == enemy;
        }())
        {
            if (self->combatMode == 3)
            {
                if ((static_cast<byte>(self->conditions >> 20) & 1) && !recent && TrySetGroupCondition(self))
                    return 52;
                return SelectCombatantCombatSchedule_140EF38E0(self);
            }
            if (!recent && TrySetGroupCondition(self))
                return SelectCombatantCombatSchedule_140EF38E0(self);
            if ((self->flags & 0x10) && self->group && self->group->memberCount > 1)
                return 12;
            return 0;
        }
    }
    if ((static_cast<byte>(self->conditions >> 20) & 1) && TrySetGroupCondition(self))
        return 52;
    return 0;
}
} // namespace src_m1

// --- Merged from zq2p_handle_player_push.cpp ---
namespace src_m2 {
namespace
{
extern "C" const double g_PushThreshold_1415BB6A0;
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

extern "C" const float g_MinLength_163FEA524;
struct Vector
{
    float x, y, z;

    float LengthSqr() const { return x*x + y*y + z*z; }
    float Normalize(float minLength)
    {
        float len = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(LengthSqr())));
        float inv = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(len), _mm_set_ss(minLength)));
        x = inv * x;
        y = inv * y;
        z = inv * z;
        return len;
    }
};
struct Player
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x3dc - 0x234];
    Vector velocity;
    byte pad3[0x6d24 - 0x3e8];
    bool sprinting;
};
struct Path { byte pad[0xf8]; int goal; };
struct Navigator
{
    byte pad[0x40];
    Path* path;
    byte pad2[0x7c - 0x48];
    int status;
};
struct Motor { byte pad[0x8c]; Vector push; };
struct NPC
{
    byte pad[0x58];
    short index;
    byte pad2[0xdc0 - 0x5a];
    bool stationary;
    byte pad3[0x5c28 - 0xdc1];
    Navigator* navigator;
    byte pad4[0x5c48 - 0x5c30];
    Motor* motor;
    byte pad5[0x64a8 - 0x5c50];
    unsigned flags;
};
extern "C" void CalcAbsoluteVelocity_140D00F10(Player*);
extern "C" void Wake_140B49C90(NPC*);
}

// @decomp va=0x140ebb540 symbol=HandlePlayerPush_140EBB540 status=cleaned name=HandlePlayerPush subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void HandlePlayerPush_140EBB540(NPC* npc, Player* player, Vector& push)
{
    if (static_cast<byte>(player->flags >> 12) & 1)
        CalcAbsoluteVelocity_140D00F10(player);
    Vector velocity = player->velocity;
    float minLength = g_MinLength_163FEA524;
    velocity.Normalize(minLength);
    if (velocity.x*velocity.x + velocity.y*velocity.y > 0.0f)
    {
        float cross = velocity.x*push.y - velocity.y*push.x;
        if (cross > g_PushThreshold_1415BB6A0)
        {
            push.x = -velocity.y;
            push.y = velocity.x;
        }
        else if (cross < -0.001)
        {
            push.x = velocity.y;
            push.y = -velocity.x;
        }
    }

    float strength = 5.0f;
    if (player->sprinting || (npc->navigator->path->goal && !npc->navigator->status && !npc->stationary))
        strength = 7.5f;
    Motor* motor = npc->motor;
    Vector result = {strength*push.x + motor->push.x, strength*push.y + motor->push.y, strength*push.z + motor->push.z};
    if (result.LengthSqr() > 64.0f)
    {
        result.Normalize(minLength);
        result.x *= 8.0f;
        result.y *= 8.0f;
        result.z *= 8.0f;
    }
    motor->push.x = result.x;
    motor->push.y = result.y;
    motor->push.z = result.z;
    unsigned flags = npc->flags | 8;
    if (npc->flags != flags)
    {
        if (npc->index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[npc->index], 0x200);
        npc->flags = flags;
    }
    Wake_140B49C90(npc);
}
} // namespace src_m2

// --- Merged from zq2p_play_navigation_turn.cpp ---
namespace src_m3 {
namespace PlayTurn
{
static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

struct Activity { int key; int first; int value; int tail; };
struct ActivityGroup { Activity* activities; byte pad[0x10]; int count; byte tail[4]; };
struct ActivityGroups { ActivityGroup* groups; byte pad[0x10]; int count; byte spare[6]; bool useMask; unsigned mask; };
struct ActivityMap { void* header; byte gap[8]; ActivityGroups activityGroups; };
struct StudioHeader
{
    void* vtable;
    void* studio;
    byte base[0x858 - 0x10];
    ActivityMap* mapping;
};
struct NPC;
struct Navigator
{
    byte base[8];
    NPC* owner;
    byte movementState[0x7c - 0x10];
    int movementMode;
    byte animationState[0xec - 0x80];
    bool turnEnabled;
};
struct NPC
{
    byte base[0xde];
    short modelIndex;
    byte modeState[0xd04 - 0xe0];
    unsigned activity;
    byte modelState[0xfd8 - 0xd08];
    StudioHeader* header;
    byte navigationState[0x59b7 - 0xfe0];
    bool pending;
    byte state[0x5a6c - 0x59b8];
    int mode;
    byte settingsState[0x5b40 - 0x5a70];
    int navigationIndex;
    byte navigatorState[0x5c28 - 0x5b44];
    Navigator* navigator;
};
struct NavigationEntry
{
    byte base[0x1a4c];
    bool turnAlternate;
    byte pad;
    bool turnSpecial;
    byte turnState[0x1a60 - 0x1a4f];
    bool allowSmallTurn;
    byte tail[0x1e10 - 0x1a61];
};
struct ModelInfo
{
    struct Methods
    {
        void* slot;
        void* (*GetModel)(ModelInfo*, int);
    }* methods;
};

extern "C" ModelInfo* g_ModelInfo_14D4EC360;
extern "C" NavigationEntry* g_navigationEntries_165E4B850;
extern "C" void LockStudioHeader_140B4F170(NPC*);
extern "C" ActivityMap* GetActivityMapping_14033EC70(StudioHeader*);
// LTCG lookup stub models the registers used by the activity table search.
static DECOMP_NOINLINE unsigned Find_14033F6A0(ActivityGroups* table, Activity* query)
{
    const int activity = query->key;
    const unsigned value = static_cast<unsigned>(query->key);
    const unsigned bucket = table->useMask ? value & table->mask : value % table->count;
    const ActivityGroup& list = table->groups[bucket];
    int n = list.count;
    int pos = 0;
    const Activity* p = list.activities;
    for (; pos < n; ++pos)
        if (p[pos].key == activity)
            break;
    return pos == n ? ~0u : (bucket << 16) | pos;
}
extern "C" __declspec(dllexport) unsigned KeepPlayActivityLookup(ActivityGroups* table, Activity* query)
{
    return Find_14033F6A0(table, query);
}

extern "C" bool PlayActivity_140E96FF0(NPC*, int, int, int, void*);

static FORCEINLINE int GetActivitySequenceCount(StudioHeader* header, int activity, u64& empty)
{
    ActivityMap* mapping = header->mapping;
    if (!mapping)
        header->mapping = mapping = GetActivityMapping_14033EC70(header);
    empty = ByteOffset(0);
    if (mapping->header)
    {
        Activity key = {activity, int(empty), int(empty), int(empty)};
        ActivityGroups& table = mapping->activityGroups;
        const unsigned handle = Find_14033F6A0(&table, &key);
        int bucket = handle >> 16;
        if (bucket < table.count)
        {
            u64 storage = ByteOffset(reinterpret_cast<u64>(table.groups));
            u64 offset = ByteOffset(sizeof(ActivityGroup) * bucket);
            const ActivityGroup& list = *reinterpret_cast<const ActivityGroup*>(storage + _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)));
            if (u16(handle) < list.count)
            {
                const ActivityGroup& current = *reinterpret_cast<const ActivityGroup*>(storage + ByteOffset(offset));
                const Activity& info = current.activities[u16(_mm_cvtsi128_si32(_mm_cvtsi32_si128(handle)))];
                return _mm_cvtsi128_si32(_mm_cvtsi32_si128(info.value));
            }
        }
    }
    return int(empty);
}

// @decomp va=0x140ec5880 symbol=PlayNavigationTurnActivity status=cleaned name=PlayNavigationTurnActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool PlayNavigationTurnActivity(NPC* self, float angle, bool force)
{
    const unsigned activity = self->activity;
    const bool walking = activity - 10 <= 9;
    const bool allowed = force || activity - 20 <= 15;
    if (!self->navigator->turnEnabled && !walking && !allowed)
        goto failed;

    {
        const NavigationEntry* settings = &g_navigationEntries_165E4B850[self->navigationIndex];
        int turnActivity = 385;
        if (walking)
        {
            if (self->mode == 1 && settings->turnAlternate)
                turnActivity = 403;
            else if (settings->turnSpecial)
                turnActivity = 394;
        }
        const float sign = angle >= 0.0f ? 1.0f : -1.0f;
        const int delta = static_cast<int>((sign * 45.0f * 0.5f + angle) / 45.0f);
        const int chosenActivity = turnActivity + delta;
        if (!settings->allowSmallTurn && !(static_cast<unsigned>(delta + 1) & ~2u))
            goto failed;

        if (!self->header && g_ModelInfo_14D4EC360->methods->GetModel(g_ModelInfo_14D4EC360, self->modelIndex))
            LockStudioHeader_140B4F170(self);
        StudioHeader* header = self->header;
        u64 empty;
        if (!header || !header->studio || GetActivitySequenceCount(header, chosenActivity, empty) <= 0)
            goto failed;
        const int mode = 1;
        if (!PlayActivity_140E96FF0(self, chosenActivity, mode + 5, mode, reinterpret_cast<void*>(empty)))
            goto failed;

        Navigator* navigator = self->navigator;
        navigator->owner->pending = false;
        navigator->movementMode = 1;
        return true;
    }
failed:
    return false;
}
}
} // namespace src_m3

// --- Merged from zq2p_queue_navigation_turn.cpp ---
namespace src_m4 {
namespace NavigationTurn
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

struct Activity { int key; int first; int value; byte tail[4]; };
struct ActivityGroup { Activity* activities; byte pad[0x10]; int count; byte tail[4]; };
struct ActivityGroups { ActivityGroup* groups; byte pad[0x10]; int count; byte spare[6]; bool useMask; unsigned mask; };
struct ActivityMap { void* header; byte gap[8]; ActivityGroups activityGroups; };
struct StudioHdr { byte pad[8]; void* header; byte gap[0x848]; ActivityMap* mapping; };
struct Actor;
struct Navigator { byte pad[8]; Actor* actor; byte gap[0x6c]; int pending; };
struct Actor
{
    byte pad[0xde];
    short modelIndex;
    byte gap[0x150];
    unsigned flags;
    byte anglesGap[0x22c];
    float yaw;
    byte studioGap[0xb74];
    StudioHdr* model;
    byte stateGap[0x59b7 - 0xfe0];
    bool routeFlag;
    byte profileGap[0x188];
    int profile;
    byte navGap[0xe4];
    Navigator* navigation;
};
struct Planner { byte pad[8]; Actor* actor; };
struct Profile
{
    byte pad[0x1b10];
    float routeRange;
    byte gap[0x1c];
    float minTurn;
    byte tail[0x2dc];
};
struct Cache
{
    virtual void Reserved() = 0;
    virtual void* Find(int) = 0;
};
extern "C" Profile* g_Profiles_165E4B850;
extern "C" Cache* g_Models_14D4EC360;
extern "C" __m128i g_ActivityKey_1415BC9B0;
extern "C" float g_RouteScale_1415BB960;
extern "C" void UpdatePosition_140D00790(Actor*);
extern "C" float Math_AngleDiff(float, float);
extern "C" void UpdateModel_140B4F170(Actor*);
extern "C" ActivityMap* GetMapping_14033EC70(StudioHdr*);
// LTCG lookup stub models the registers used by the activity table search.
static DECOMP_NOINLINE unsigned Find_14033F6A0(ActivityGroups* table, Activity* query)
{
    const int activity = query->key;
    const unsigned value = static_cast<unsigned>(query->key);
    const unsigned bucket = table->useMask ? value & table->mask : value % table->count;
    const ActivityGroup& list = table->groups[bucket];
    int n = list.count;
    int pos = 0;
    const Activity* p = list.activities;
    for (; pos < n; ++pos)
        if (p[pos].key == activity)
            break;
    return pos == n ? ~0u : (bucket << 16) | pos;
}
extern "C" __declspec(dllexport) unsigned KeepTurnActivityLookup(ActivityGroups* table, Activity* query)
{
    return Find_14033F6A0(table, query);
}

extern "C" float GetNavigationRouteLength_140F0FAE0(Navigator*, int*);
extern "C" bool PlayActivity_140E96FF0(Actor*, int, int, int, void*);

static __forceinline int LookupActivity(ActivityMap* mapping)
{
    if (mapping->header)
    {
        __m128i key;
        _mm_storeu_si128(&key, g_ActivityKey_1415BC9B0);
        ActivityGroups& table = mapping->activityGroups;
        const unsigned handle = Find_14033F6A0(&table, reinterpret_cast<Activity*>(&key));
        int bucket = handle >> 16;
        if (bucket < table.count)
        {
            u64 storage = ByteOffset(reinterpret_cast<u64>(table.groups));
            u64 offset = ByteOffset(sizeof(ActivityGroup) * bucket);
            const ActivityGroup& list = *reinterpret_cast<const ActivityGroup*>(storage + _mm_cvtsi128_si64(_mm_cvtsi64_si128(offset)));
            if (u16(handle) < list.count)
            {
                const ActivityGroup& current = *reinterpret_cast<const ActivityGroup*>(storage + ByteOffset(offset));
                const Activity& info = current.activities[u16(Index(handle))];
                return _mm_cvtsi128_si32(_mm_cvtsi32_si128(info.value));
            }
        }
    }
    return 0;
}

// @decomp va=0x140f0b980 symbol=QueueNavigationTurn_140F0B980 status=cleaned name=QueueNavigationTurn subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool QueueNavigationTurn_140F0B980(Planner* self, float yaw, int state)
{
    Actor* actor = self->actor;
    const Profile& profile = g_Profiles_165E4B850[actor->profile];
    Navigator* navigation = actor->navigation;
    if (navigation->pending)
        return false;
    if (state != 29 && state != 22)
        return false;
    if (static_cast<byte>(actor->flags >> 11) & 1)
        UpdatePosition_140D00790(actor);
    const float angle = Math_AngleDiff(yaw, actor->yaw);
    if (profile.minTurn > static_cast<float>(std::fabs(static_cast<double>(angle))))
        return false;

    if (!actor->model && g_Models_14D4EC360->Find(actor->modelIndex))
        UpdateModel_140B4F170(actor);
    StudioHdr* model = actor->model;
    if (!model || !model->header)
        return false;
    ActivityMap* mapping = model->mapping;
    if (!mapping)
        model->mapping = mapping = GetMapping_14033EC70(model);
    const int activity = LookupActivity(mapping);
    _ReadWriteBarrier();
    if (activity <= 0)
        return false;
    const float length = GetNavigationRouteLength_140F0FAE0(navigation, nullptr);
    const float range = profile.routeRange;
    _ReadWriteBarrier();
    if (_mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(range), _mm_load_ss(&g_RouteScale_1415BB960))) > length)
        return false;
    if (!PlayActivity_140E96FF0(actor, 0x16a, 6, 5, nullptr))
        return false;
    navigation->actor->routeFlag = false;
    navigation->pending = 1;
    return true;
}
}
} // namespace src_m4

// --- Merged from zq2p_select_npc_schedule.cpp ---
namespace src_m5 {
namespace SelectSchedule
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

struct Activity { int key; int first; int value; byte tail[4]; };
struct ActivityGroup { Activity* activities; byte pad[0x10]; int count; byte tail[4]; };
struct ActivityGroups { ActivityGroup* groups; byte pad[0x10]; int count; byte spare[6]; bool useMask; unsigned mask; };
struct ActivityMap { void* header; byte gap[8]; ActivityGroups activityGroups; };
struct StudioHdr { byte pad[8]; void* header; byte gap[0x848]; ActivityMap* mapping; };
struct Actor;
struct Cache
{
    virtual void Reserved() = 0;
    virtual void* Find(int) = 0;
};
extern "C" Cache* g_Models_14D4EC360;
extern "C" __m128i g_ActivityKey_1415BC840;
extern "C" void UpdateModel_140B4F170(Actor*);
extern "C" ActivityMap* GetMapping_14033EC70(StudioHdr*);
// LTCG lookup stub models the registers used by the activity table search.
static DECOMP_NOINLINE unsigned Find_14033F6A0(ActivityGroups* table, Activity* query)
{
    const int activity = query->key;
    const unsigned value = static_cast<unsigned>(query->key);
    const unsigned bucket = table->useMask ? value & table->mask : value % table->count;
    const ActivityGroup& list = table->groups[bucket];
    int n = list.count;
    int pos = 0;
    const Activity* p = list.activities;
    for (; pos < n; ++pos)
        if (p[pos].key == activity)
            break;
    return pos == n ? ~0u : (bucket << 16) | pos;
}
extern "C" __declspec(dllexport) unsigned KeepScheduleActivityLookup(ActivityGroups* table, Activity* query)
{
    return Find_14033F6A0(table, query);
}

static __forceinline int LookupActivity(ActivityMap* mapping, u64 empty)
{
    if (mapping->header)
    {
        __m128i key;
        _mm_storeu_si128(&key, g_ActivityKey_1415BC840);
        ActivityGroups& table = mapping->activityGroups;
        const unsigned handle = Find_14033F6A0(&table, reinterpret_cast<Activity*>(&key));
        int bucket = handle >> 16;
        if (bucket < table.count)
        {
            u64 storage = reinterpret_cast<u64>(table.groups);
            u64 offset = ByteOffset(sizeof(ActivityGroup) * bucket);
            const ActivityGroup& list = *reinterpret_cast<const ActivityGroup*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(storage)) + offset);
            if (u16(handle) < list.count)
            {
                const ActivityGroup& current = *reinterpret_cast<const ActivityGroup*>(ByteOffset(storage) + offset);
                const Activity& info = current.activities[u16(Index(handle))];
                return _mm_cvtsi128_si32(_mm_cvtsi32_si128(info.value));
            }
        }
    }
    return int(empty);
}


template<class T>
static FORCEINLINE T& Field(void* p, size_t offset)
{
    return *reinterpret_cast<T*>(static_cast<byte*>(p) + offset);
}

struct Entry { Actor* actor; unsigned serial; byte pad[36]; };
struct Contact { byte pad[0x2c]; float lastTime; };
struct Node { byte pad[16]; Contact* contact; };
struct Tree { void* compare; Node* nodes; };
struct State { unsigned type; float until; };
struct Group
{
    byte pad[0xc4];
    unsigned target;
    float time;
    byte gap[0x100 - 0xcc];
    State states[2];
};
struct Flags { unsigned reserved; long bits[8]; };
struct Globals { byte pad[0x10]; float time; };
extern "C" Globals* g_Globals_14D4EC368;
extern "C" Entry g_Entities_14241F1A8[];
extern "C" byte AI_FindContact_140F35900(Tree*, Actor**);
extern "C" int SelectSchedule_140EDBD10(Actor*);
extern "C" Flags* GetFlags_140CA5FE0(Group*, Actor*);
extern "C" bool CAI_CanUseBehaviorMove_AT(Actor*);

// @decomp va=0x140edbf10 symbol=SelectNpcSchedule_140EDBF10 status=cleaned name=SelectNpcSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectNpcSchedule_140EDBF10(Actor* self)
{
    u64 empty = ByteOffset(0);
    if (byte(Field<unsigned>(self, 0x5a38) >> 2) & 1)
    {
        if (!Field<StudioHdr*>(self, 0xfd8))
        {
            int id = Field<short>(self, 0xde);
            if (g_Models_14D4EC360->Find(id))
                UpdateModel_140B4F170(self);
        }
        StudioHdr* model = Field<StudioHdr*>(self, 0xfd8);
        if (model && model->header)
        {
            ActivityMap* mapping = model->mapping;
            if (!mapping)
                model->mapping = mapping = GetMapping_14033EC70(model);
            int count = LookupActivity(mapping, empty);
            _ReadWriteBarrier();
            if (count > 0)
                return 25;
        }
    }
    void* contacts = Field<void*>(self, 0x5cd0);
    auto& tree = Field<Tree>(contacts, 0x18);
    Actor* key = reinterpret_cast<Actor*>(empty);
    byte index = AI_FindContact_140F35900(&tree, &key);
    if (index == 255)
    {
        key = reinterpret_cast<Actor*>(empty);
        index = AI_FindContact_140F35900(&tree, &key);
    }
    Contact* contact = index == 255 ? nullptr : Field<Tree>(contacts, 0x18).nodes[index].contact;
    float last = contact ? contact->lastTime : -3.402823466e38f;
    if (3.f > g_Globals_14D4EC368->time - last)
        return 4;
    if ((Field<unsigned>(self, 0x5a34) & 0x18000) && (Field<byte>(self, 0x5bfc) & 4))
        return 30;
    int schedule = SelectSchedule_140EDBD10(self);
    if (schedule)
        return schedule;
    if (byte(Field<unsigned>(self, 0x5a38) >> 30) & 1)
        return 96;
    if ((byte(Field<unsigned>(self, 0x5a3c) >> 2) & 1) && (Field<byte>(self, 0x5bfc) & 2))
    {
        void* state = Field<void*>(self, 0x5a08);
        if (!state || Field<int>(state, 0x4c) != 2)
            return 11;
    }
    if ((byte(Field<unsigned>(self, 0x5a34) >> 9) & 1) && !Field<void*>(self, 0x6448))
    {
        auto* group = Field<Group*>(self, 0x5dd0);
        if (!group)
            return 7;
        float now = g_Globals_14D4EC368->time;
        if (0.5f > now - group->time)
            return 6;
        union { unsigned handle; struct { unsigned keyIndex:16; unsigned serial:16; }; };
        handle = group->target;
        if (handle == ~0u)
            return 7;
        const auto& slot = g_Entities_14241F1A8[size_t(keyIndex)];
        if (slot.serial != serial || !slot.actor)
            return 7;
        Actor* actor = slot.actor;
        State* scan = group->states;
        for (s64 i = empty; i < 2; ++i, ++scan)
            if (scan->until > now && scan->type - 1 <= 2)
                return 6;
        for (int i = 1; i <= 3; ++i)
            if (GetFlags_140CA5FE0(group, actor)->bits[s64(i) >> 5] & (1u << (i & 31)))
                return 6;
        return 7;
    }
    if (CAI_CanUseBehaviorMove_AT(self))
        return 73;
    int fallback = Field<int>(self, 0x5988);
    return fallback ? fallback : 8;
}
}
} // namespace src_m5

// --- Merged from zq2p_sleep_state.cpp ---
namespace src_m6 {
namespace
{
struct Vector { float x, y, z; };
struct Player
{
    byte pad[0x234];
    unsigned flags;
    byte pad2[0x6300 - 0x238];
    int state;
};
struct Entities
{
    byte pad[0x3c040];
    Player* players[32768];
};
struct Globals
{
    byte pad[0x34];
    int playerCount;
    int maxClients;
    byte pad2[0x78 - 0x3c];
    Entities* entities;
};
struct Engine
{
    struct Methods
    {
        void* pad[3];
        bool (*IsMultiplayer)(Engine*);
    }* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[421];
        void (*Wake)(NPC*, bool);
    }* methods;
    byte pad[0x5a34 - 8];
    unsigned conditions;
    byte pad2[0x5a6c - 0x5a38];
    int state;
    byte pad3[0x5a9c - 0x5a70];
    float wakeRadius;
    int reserved;
    int sleepState;
    unsigned sleepFlags;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Engine* g_Engine_14D4EC388;
extern "C" const Vector* Entity_AbsOrigin(void*);
static DECOMP_NOINLINE Player* PlayerByIndex_140E372E0(int index)
{
    Player* player = nullptr;
    if (index > 0 && index <= gpGlobals_14D4EC368->playerCount)
    {
        if (short(index) == -1)
            return nullptr;
        player = gpGlobals_14D4EC368->entities->players[short(index)];
        if (!player || player->state == 2)
            return nullptr;
    }
    return player;
}

extern "C" __declspec(dllexport) Player* KeepPlayerByIndex(int index)
{
    return PlayerByIndex_140E372E0(index);
}
extern "C" bool Visible_140CD4190(Player*, NPC*, unsigned, void*);
extern "C" void Sleep_140E8FB80(NPC*);

__forceinline bool InWakeRadius(NPC* npc, Player* player)
{
    const Vector& from = *Entity_AbsOrigin(npc);
    const Vector& to = *Entity_AbsOrigin(player);
    float x = to.x - from.x;
    float y = to.y - from.y;
    float z = to.z - from.z;
    return x*x + y*y + z*z <= npc->wakeRadius * npc->wakeRadius;
}
}

// @decomp va=0x140e8ba10 symbol=UpdateSleepState_140E8BA10 status=cleaned name=UpdateSleepState subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateSleepState_140E8BA10(NPC* npc, bool inPVS)
{
    if (npc->sleepState > 0)
    {
        bool multiplayer = g_Engine_14D4EC388->methods->IsMultiplayer(g_Engine_14D4EC388);
        Globals* globals = gpGlobals_14D4EC368;
        Player* local;
        if (multiplayer)
            goto unavailable;
        local = nullptr;
        if (globals->playerCount >= 1)
        {
            local = globals->entities->players[1];
            if (!local || local->state == 2)
                goto unavailable;
        }
        if (!_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(local))))
        {
unavailable:
            if (globals->maxClients > 1)
                npc->methods->Wake(npc, true);
            return;
        }
        if (npc->wakeRadius > _mm_cvtsd_f64(_mm_set_pd(0.1f, 0.1)) && !(local->flags & 0x8000))
        {
            if (InWakeRadius(npc, local))
            {
                npc->methods->Wake(npc, true);
                return;
            }
            globals = gpGlobals_14D4EC368;
        }
        if (npc->sleepState == 2)
        {
            if (inPVS)
                npc->methods->Wake(npc, true);
        }
        else if (npc->sleepState == 1)
        {
            if (npc->conditions & 0x18000)
                npc->methods->Wake(npc, true);
            else if (inPVS)
            {
                for (int i = 1; i <= globals->maxClients; ++i)
                {
                    Player* player = PlayerByIndex_140E372E0(i);
                    if (player && !(player->flags & 0x8000))
                    {
                        if (Visible_140CD4190(player, npc, 0x84081, nullptr))
                            npc->methods->Wake(npc, true);
                        globals = gpGlobals_14D4EC368;
                    }
                }
            }
        }
    }
    else if (npc->state != 6)
    {
        if ((npc->sleepFlags & 1) && !(static_cast<byte>(npc->conditions >> 1) & 1))
        {
            npc->sleepState = 2;
            Sleep_140E8FB80(npc);
        }
        _ReadWriteBarrier();
        if ((static_cast<byte>(npc->sleepFlags >> 1) & 1) && (static_cast<byte>(npc->conditions >> 1) & 1))
            npc->sleepFlags = (npc->sleepFlags & ~2u) | 1;
    }
}
} // namespace src_m6

// --- Merged from zq2p_synced_actor_sequence.cpp ---
namespace src_m7 {
// Start a synchronized sequence when both actors have room for the transition.

namespace ActorSequence
{
static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}


struct Vector
{
    float x, y, z;
};

struct Actor;

struct Sequence
{
    byte pad[0x1e0];
    int index;
};

struct TimeState
{
    byte pad[0x10];
    float now;
};

struct RecentSequence
{
    int index;
    float expires;
};

struct Actor
{
    void** methods;
    int handle;
    byte pad[0x5a34 - 0xc];
    unsigned sequenceFlags;
    byte pad2[0x5d70 - 0x5a38];
    Sequence* pendingSequence;
    float pendingYaw;
    int partner;
    byte state, ready;
    byte pad3[6];
    RecentSequence recent[5];
    ptrdiff_t recentCount;
    byte pad4[0x63a0 - 0x5db8];
    byte syncState[1];
};

extern "C" TimeState* g_ServerGlobals_14D4EC368;
extern "C" void BuildSequencePosition_140F85020(Actor*, float, Sequence*, Vector*, Vector*, Vector*);
extern "C" bool CanStartSequence_140EDA930(Vector*, Vector*, void*, Actor*);
extern "C" void PlaySyncedSequence_140EB9EA0(Actor*, void*, Vector*, Vector*, float);
extern "C" void LinkSyncedActors_140D0D600(void*, Actor*, Actor*, float);
extern "C" void SetSchedule_140E8F860(Actor*, int);

static DECOMP_NOINLINE void RefreshSequenceFlags_140E8E130(Actor* actor)
{
    if (actor->sequenceFlags & 0x2c00000)
        actor->sequenceFlags |= 0x4000000;
    else
        actor->sequenceFlags &= ~0x4000000u;
}

extern "C" void AddRecentSequence_140EDADC0(Actor*, Sequence*);

// The partner call preserves the sequence pointer for playback.
static DECOMP_NOINLINE void RememberPartnerSequence_140EDADC0(Actor* actor, Sequence* sequence)
{
    if (actor->recentCount == 5)
    {
        ptrdiff_t oldest = 0;
        float earliest = actor->recent[0].expires;
        for (int i = 1; i < actor->recentCount; ++i)
        {
            const float expires = actor->recent[i].expires;
            if (earliest > expires)
            {
                earliest = expires;
                oldest = i;
            }
        }
        const ptrdiff_t last = actor->recentCount - 1;
        if (oldest != last)
            actor->recent[oldest] = actor->recent[last];
        --actor->recentCount;
    }
    RecentSequence entry;
    entry.index = sequence->index;
    entry.expires = g_ServerGlobals_14D4EC368->now + 10.0f;
    actor->recent[actor->recentCount++] = entry;
}
extern "C" __declspec(dllexport) void KeepRecentSequence(Actor* actor, Sequence* sequence)
{
    RememberPartnerSequence_140EDADC0(actor, sequence);
}

// @decomp va=0x140edae90 symbol=BeginSyncedActorSequence_140EDAE90 status=cleaned name=BeginSyncedActorSequence subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int BeginSyncedActorSequence_140EDAE90(Actor* actor)
{
    using GetPartner = Actor* (*)(Actor*);
    using IsReady = bool (*)(Actor*);
    if (!(static_cast<unsigned char>(actor->sequenceFlags >> 25) & 1))
        return 0;
    Sequence* sequence = actor->pendingSequence;
    if (!sequence)
        return 0;

    AddRecentSequence_140EDADC0(actor, sequence);
    actor->sequenceFlags &= ~0x2000000u;
    RefreshSequenceFlags_140E8E130(actor);
    Actor* raw = reinterpret_cast<GetPartner>(actor->methods[0x3f8 / 8])(actor);
    Actor* partner = reinterpret_cast<Actor*>(ByteOffset(u64(raw)));
    Vector origin, angles, offset;
    if (!partner)
        return 0;
    if (!reinterpret_cast<IsReady>(partner->methods[0x230 / 8])(partner))
        return 0;
    BuildSequencePosition_140F85020(partner, actor->pendingYaw, sequence, &offset, &origin, &angles);
    if (!CanStartSequence_140EDA930(&origin, &angles, sequence, actor))
        return 0;
    void* partnerSequence = reinterpret_cast<byte*>(sequence) + 0xe4;
    if (!CanStartSequence_140EDA930(&origin, &angles, partnerSequence, partner))
        return 0;
    RememberPartnerSequence_140EDADC0(partner, sequence);
    offset.x = angles.x;
    offset.y = angles.y;
    offset.z = angles.z;
    PlaySyncedSequence_140EB9EA0(actor, sequence, &origin, &offset, 0.5f);
    PlaySyncedSequence_140EB9EA0(partner, partnerSequence, &origin, &offset, 0.5f);
    actor->partner = partner->handle;
    partner->partner = actor->handle;
    actor->state = 0;
    actor->ready = 0;
    partner->state = 0;
    partner->ready = 0;
    LinkSyncedActors_140D0D600(actor->syncState, partner, actor, 0.0f);
    LinkSyncedActors_140D0D600(partner->syncState, actor, partner, 0.0f);
    SetSchedule_140E8F860(actor, 6);
    return 0x41;
}

}
} // namespace src_m7
