// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <emmintrin.h>

// --- Merged from zq2p_try_move_activity.cpp ---
namespace src_m0 {
namespace SelectMoveTurn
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
struct Vector { float x, y, z; };
struct Schedule
{
    int id;
};
struct Path
{
    byte base[0x5c];
    int activity;
    byte stateGap[0xa8 - 0x60];
    int link;
    byte pad[0xc8 - 0xac];
    bool blocked;
    byte state[0xf8 - 0xc9];
    int length;
};
struct Navigator
{
    byte base[8];
    struct NPC* actor;
    byte gap[8];
    unsigned mode;
    byte reset;
    byte pad[0x40 - 0x1d];
    Path* path;
    byte taskState[0x7c - 0x48];
    int deferredTask;
    byte state[0x158 - 0x80];
    unsigned flags;
};
struct NPC
{
    struct Methods
    {
        void* slots[0x3f8 / 8];
        NPC* (*Enemy)(NPC*);
        void* extra[(0xd50 - 0x400) / 8];
        Vector* (*Goal)(NPC*);
    }* methods;
    byte base[0xde - 8];
    short modelIndex;
    byte padE0[0x230 - 0xe0];
    unsigned flags;
    byte pad234[0x460 - 0x234];
    float yaw;
    byte pad464[0xfd8 - 0x464];
    StudioHeader* header;
    byte padFE0[0x5980 - 0xfe0];
    Schedule* schedule;
    byte navState[0x59b7 - 0x5988];
    byte moving;
    byte settingState[0x5b40 - 0x59b8];
    int settings;
    byte rangeState[0x5b90 - 0x5b44];
    unsigned state;
    byte padState[0x5c28 - 0x5b94];
    Navigator* navigator;
    byte taskState[0x18];
    struct Motor* motor;
    byte tail[0x5e02 - 0x5c50];
    byte pathBlocked;
    byte misc[0x63fc - 0x5e03];
    bool allowSchedule40;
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
extern "C" __declspec(dllexport) unsigned KeepMoveTurnLookup(ActivityGroups* table, Activity* query)
{
    return Find_14033F6A0(table, query);
}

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

static DECOMP_NOINLINE bool CanAdvanceNavigationPath_140EC65B0(NPC* self)
{
    Navigator* navigator = self->navigator;
    Path* path = navigator->path;
    const unsigned mode = navigator->mode;
    if (!path->blocked && path->length && mode != 5 && mode != 6 && mode != 7 &&
        !(navigator->flags & 0x100) && !self->pathBlocked && path->link == -1)
    {
        if (self->allowSchedule40 || !self->schedule || self->schedule->id != 40)
            return true;
    }
    return false;
}

extern "C" __declspec(dllexport) bool KeepMovementCheck(NPC* actor)
{
    return CanAdvanceNavigationPath_140EC65B0(actor);
}
struct Motor
{
    struct Methods
    {
        void* slots[12];
        void (*Stop)(Motor*);
    }* methods;
};
extern "C" void UpdatePosition_140D00790(NPC*);
extern "C" const Vector* Entity_AbsOrigin(NPC*);
extern "C" __m128 Atan2Turns_1402FE780(const float*);
extern "C" float Math_AngleDiff(float, float);
extern "C" void ClearPath_140F19760(Navigator*);
extern "C" void AI_ResetNavigation_140F11410(Navigator*);
extern "C" void AI_SetIdealActivity_140E96F40(NPC*, int);
extern "C" const float g_TurnStep_1415BC5F8;
extern "C" byte* g_Settings_165E4B850;
static DECOMP_NOINLINE int CAI_GetTurnMoveActivity_AT_140EC5810(NPC* self)
{
    int act = self->navigator->path->activity;
    if (act != 10)
    {
        if (act == 11 || unsigned(act - 272) <= 1u)
            return 341;
        return self->allowSchedule40 ? 367 : 332;
    }
    return g_Settings_165E4B850[s64(self->settings) * 0x1e10 + 0x1a4c] ? 350 : 341;
}
extern "C" __declspec(dllexport) int KeepMoveActivity(NPC* actor)
{
    return CAI_GetTurnMoveActivity_AT_140EC5810(actor);
}

// @decomp va=0x140ec6d40 symbol=TryMoveActivity_140EC6D40 status=cleaned name=TryMoveActivity subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool TryMoveActivity_140EC6D40(NPC* self)
{
    if (!CanAdvanceNavigationPath_140EC65B0(self))
        return false;
    unsigned state = self->state;
    int activity;
    if (state - 2 <= 2)
    {
        activity = -1;
        switch (_mm_cvtsi128_si32(_mm_cvtsi32_si128(state)))
        {
        case 2: activity = 357; break;
        case 3: activity = 356; break;
        case 4: activity = 355; break;
        }
        if (self->allowSchedule40)
            activity += 3;
    }
    else
    {
        if (byte(self->flags >> 11) & 1)
            UpdatePosition_140D00790(self);
        float yaw = self->yaw;
        float goal = yaw;
        if (self->methods->Enemy(self))
        {
            const Vector* origin = Entity_AbsOrigin(self);
            Vector* end = self->methods->Goal(self);
            float y = end->y - origin->y;
            float x = end->x - origin->x;
            if (y == 0.f && x == 0.f)
                goal = 0.f;
            else
            {
                __m128 xy = _mm_shuffle_ps(_mm_set_ss(y), _mm_set_ss(x), 0);
                goal = _mm_cvtss_f32(Atan2Turns_1402FE780(xy.m128_f32)) * 6.283185482f * 57.29577637f;
                if (goal < 0.f)
                    goal += 360.f;
            }
        }
        float delta = Math_AngleDiff(goal, yaw);
        activity = CAI_GetTurnMoveActivity_AT_140EC5810(self);
        float sign = delta >= 0.f ? 1.f : -1.f;
        activity -= int((sign * 45.f * 0.5f + delta) / g_TurnStep_1415BC5F8);
    }
    if (!self->header && g_ModelInfo_14D4EC360->methods->GetModel(g_ModelInfo_14D4EC360, self->modelIndex))
        LockStudioHeader_140B4F170(self);
    StudioHeader* model = self->header;
    if (!model || !model->studio)
        return false;
    u64 empty;
    if (GetActivitySequenceCount(model, activity, empty) <= 0)
        return false;
    self->motor->methods->Stop(self->motor);
    Navigator* nav = self->navigator;
    ClearPath_140F19760(nav);
    AI_ResetNavigation_140F11410(nav);
    nav->reset = 1;
    if (nav->actor->pathBlocked == 2)
        nav->actor->pathBlocked = 0;
    nav = self->navigator;
    nav->actor->moving = 0;
    nav->deferredTask = 2;
    AI_SetIdealActivity_140E96F40(self, activity);
    return true;
}
}
} // namespace src_m0

// --- Merged from zq2p_weapon_changed.cpp ---
namespace src_m1 {
namespace
{
struct ShortList
{
    unsigned short items[36];
    ptrdiff_t count;

    FORCEINLINE ptrdiff_t Find(const unsigned short& key) const
    {
        for (ptrdiff_t i = 0; i < count; ++i)
        {
            if (items[i] == key)
                return i;
        }
        return -1;
    }

    FORCEINLINE void FastRemove(ptrdiff_t i)
    {
        if (count > 0)
        {
            if (i != count - 1)
                items[i] = items[count - 1];
            --count;
        }
    }

    FORCEINLINE bool Remove(const unsigned short& key)
    {
        ptrdiff_t index = Find(key);
        if (index == -1)
            return false;
        FastRemove(index);
        return true;
    }

    FORCEINLINE void Add(const unsigned short& key)
    {
        ptrdiff_t index = count++;
        items[index] = key;
    }
};
struct Weapon
{
    byte pad[0x19c8];
    unsigned short modifier;
    byte pad2[0x1db0 - 0x19ca];
    float deployDelay;
    byte pad3[0x2280 - 0x1db4];
    float minWeak, maxWeak, minStrong, maxStrong;
    byte pad4[0x2750 - 0x2290];
    int type;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct NPC
{
    struct Methods
    {
        void* slots[449];
        void (*UpdateShotRegulator)(NPC*);
    }* methods;
    byte pad[0x5ad0 - 8];
    ShortList activeActModifiers;
    byte pad2[0x5bf8 - 0x5b20];
    unsigned capabilities;
    byte pad3[0x5d28 - 0x5bfc];
    byte shotRegulator[16];
    float nextShot;
    byte pad4[0x5ea0 - 0x5d3c];
    float minWeak, maxWeak, minStrong, maxStrong;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" unsigned short g_Modifier_142371A6C, g_Modifier_142371A6E, g_Modifier_142371A8E, g_Modifier_142371A88;
extern "C" void ClearGesture_140B52BD0(NPC*);
extern "C" const unsigned short& GetWeaponModifier_14101BDB0(Weapon*);
extern "C" bool RemoveShortListItem_140F36200(ShortList*, const unsigned short&);
extern "C" void Reset_140CB7110(void*, bool, bool);
extern "C" void UpdateAccuracy_140EA2BD0(NPC*);
}

// @decomp va=0x140e99230 symbol=OnActiveWeaponChanged_140E99230 status=cleaned name=OnActiveWeaponChanged subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void OnActiveWeaponChanged_140E99230(NPC* npc, int, Weapon* oldWeapon, Weapon* weapon)
{
    if (oldWeapon != weapon)
        ClearGesture_140B52BD0(npc);
    if (oldWeapon && oldWeapon != weapon)
        RemoveShortListItem_140F36200(&npc->activeActModifiers, GetWeaponModifier_14101BDB0(oldWeapon));

    npc->activeActModifiers.Remove(g_Modifier_142371A6C);
    npc->activeActModifiers.Remove(g_Modifier_142371A6E);
    {
        ShortList& list = npc->activeActModifiers;
        ptrdiff_t count = list.count;
        const ptrdiff_t limit = static_cast<volatile ShortList&>(list).count;
        for (ptrdiff_t i = 0; i < count; ++i)
        {
            if (list.items[i] == g_Modifier_142371A8E)
            {
                if (i != -1 && count > 0)
                {
                    if (i != count - 1)
                    {
                        list.items[i] = list.items[count - 1];
                        count = list.count;
                    }
                    list.count = count - 1;
                }
                break;
            }
            count = limit;
        }
    }
    if (weapon)
    {
        npc->capabilities |= 0x800;
        npc->methods->UpdateShotRegulator(npc);
        float delay = weapon->deployDelay;
        npc->nextShot = gpGlobals_14D4EC368->curtime + delay;
        Reset_140CB7110(npc->shotRegulator, false, true);
        if (weapon->minWeak > 0)
            npc->minWeak = weapon->minWeak;
        if (weapon->maxWeak > 0)
            npc->maxWeak = weapon->maxWeak;
        if (weapon->minStrong > 0)
            npc->minStrong = weapon->minStrong;
        if (weapon->maxStrong > 0)
            npc->maxStrong = weapon->maxStrong;

        if (oldWeapon != weapon)
            npc->activeActModifiers.Add(GetWeaponModifier_14101BDB0(weapon));
        if (weapon->type == 5)
            npc->activeActModifiers.Add(g_Modifier_142371A88);
        else
            npc->activeActModifiers.Remove(g_Modifier_142371A88);
        if (g_Modifier_142371A6C == weapon->modifier)
            npc->activeActModifiers.Add(g_Modifier_142371A6C);
        if (g_Modifier_142371A6E == weapon->modifier)
            npc->activeActModifiers.Add(g_Modifier_142371A6E);
        if (g_Modifier_142371A8E == weapon->modifier)
            npc->activeActModifiers.Add(g_Modifier_142371A8E);
    }
    else
        npc->capabilities &= ~0x800u;
    UpdateAccuracy_140EA2BD0(npc);
}
} // namespace src_m1

// --- Merged from zq2p_weapon_charge.cpp ---
namespace src_m2 {
namespace WeaponCharge
{
static FORCEINLINE u64 ByteOffset(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}


struct Weapon
{
    byte pad[0x1234];
    int state;
    byte pad2[0x153c - 0x1238];
    float start, end;
    byte pad3[0x1551 - 0x1544];
    bool charging;
    byte pad4[0x16b0 - 0x1552];
    void* callback;
    byte pad5[0x1ca4 - 0x16b8];
    float chargeTime;
    byte pad6[0x1ccc - 0x1ca8];
    bool autoFire;
    byte pad7[0x2244 - 0x1ccd];
    float minTime, maxTime;
    byte pad8[0x2298 - 0x224c];
    float delay, interval;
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

    Weapon* GetWeapon() const;
};
struct NPC
{
    struct Methods
    {
        void* pad[218];
        bool (*CanAim)(NPC*, bool);
        void* pad2[331 - 219];
        Inventory* (*GetInventory)(NPC*);
    }* methods;
    byte pad[0xdc0 - 8];
    bool scripted;
    byte pad2[0x5b40 - 0xdc1];
    int settings;
    byte pad3[0x5d38 - 0x5b44];
    float nextShot;
    byte pad4[0x5d48 - 0x5d3c];
    float lastCharge;
};
struct Globals
{
    byte pad[16];
    float curtime;
    byte pad2[0x28 - 20];
    float serverTime;
};
struct Random
{
    struct Methods
    {
        void (*Seed)(Random*, int);
        void* reserved;
        float (*RandomFloat)(Random*, float, float);
    }* methods;
};
struct Settings
{
    byte pad[0x1920];
    bool stop;
    byte pad2[0x1e10 - 0x1921];
};
struct Variant
{
    void* object;
    int reserved;
    int type;
};
extern "C" Entry g_Entities_14241F1A8[];
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Random g_Random_14241D000;
extern "C" Settings* g_Settings_165E4B850;
extern "C" int g_Seed_141725118, g_Channel_14172C9EC;
extern "C" void* g_ScriptVM_14D4EA680;
extern "C" void Pause_140D09B10(NPC*, float, float, float);
extern "C" int Seed_140C40FC0(int, int, int);
extern "C" void* ScriptInstance_140B5EB70(Weapon*);
extern "C" void RunScript_141055BF0(void*, void*, Variant*, int, void*, void*);
extern "C" void SetCharge_141008E50(Weapon*, bool, bool);

__forceinline Weapon* Inventory::GetWeapon() const
{
    if (activeWeapon == ~0u)
        return nullptr;
    Entry& entry = g_Entities_14241F1A8[activeWeapon == ~0u ? 65535 : int(activeWeapon & 65535)];
    return entry.serial == activeWeapon >> 16 ? entry.entity : nullptr;
}

// The lookup keeps the charge window test local to the weapon.
static __forceinline bool InChargeWindow_140FEAB90(Weapon* weapon)
{
    bool started = weapon->start > weapon->end && weapon->start != 0.0f;
    if (!weapon->autoFire)
        return started;
    return weapon->chargeTime > gpGlobals_14D4EC368->serverTime - weapon->start ||
        (!(weapon->chargeTime > 0.0f) && started);
}

static DECOMP_NOINLINE bool IsCharging_141013440(Weapon* weapon)
{
    return weapon->state == 5 || weapon->state == 6 || InChargeWindow_140FEAB90(weapon) || weapon->charging;
}
extern "C" __declspec(dllexport) bool KeepChargeWindow(Weapon* weapon)
{
    return IsCharging_141013440(weapon);
}

// @decomp va=0x140e999d0 symbol=UpdateWeaponCharge_140E999D0 status=cleaned name=UpdateWeaponCharge subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool UpdateWeaponCharge_140E999D0(NPC* npc)
{
    Weapon* weapon = npc->methods->GetInventory(npc)->GetWeapon();
    if (weapon)
    {
        float delay = weapon->delay;
        float interval = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(delay), _mm_load_ss(&weapon->interval)));
        if (delay > 0 && gpGlobals_14D4EC368->curtime > npc->lastCharge + interval)
        {
            npc->lastCharge = gpGlobals_14D4EC368->curtime;
            float next = gpGlobals_14D4EC368->curtime + delay;
            if (next > npc->nextShot)
                npc->nextShot = next;
            if (g_Settings_165E4B850[npc->settings].stop && npc->methods->CanAim(npc, true))
                Pause_140D09B10(npc, 0, 0, 0.3f);
            if (weapon->callback)
            {
                if (g_Seed_141725118 != -1)
                    g_Random_14241D000.methods->Seed(&g_Random_14241D000, Seed_140C40FC0(g_Seed_141725118, g_Channel_14172C9EC, 0));
                Variant arg;
                void* instance = ScriptInstance_140B5EB70(weapon);
                u64 empty = ByteOffset(0);
                arg.type = 0x230000;
                arg.object = instance;
                void* vm = g_ScriptVM_14D4EA680;
                RunScript_141055BF0(vm, const_cast<void* volatile&>(weapon->callback), &arg, int(empty + 1), reinterpret_cast<void*>(empty), reinterpret_cast<void*>(empty));
            }
            return true;
        }
        if (weapon->chargeTime != 0 && weapon->maxTime > 0)
        {
            bool wait = true;
            if (IsCharging_141013440(weapon))
            {
                if (gpGlobals_14D4EC368->curtime > npc->nextShot)
                {
                    wait = false;
                    SetCharge_141008E50(weapon, false, true);
                }
            }
            else
            {
                float time = weapon->minTime;
                if (!npc->scripted)
                    time = g_Random_14241D000.methods->RandomFloat(&g_Random_14241D000, weapon->minTime, weapon->maxTime);
                float next = gpGlobals_14D4EC368->curtime + time;
                if (next > npc->nextShot)
                    npc->nextShot = next;
                SetCharge_141008E50(weapon, true, true);
            }
            return wait;
        }
    }
    return false;
}

}
} // namespace src_m2

// --- Merged from zqan_find_path.cpp ---
namespace src_m3 {
// Server AI navigation: runs pathfinding and records failure callbacks.

namespace
{
struct NPC
{
    byte pad[0x5994];
    int taskStatus;
    byte pad2[0x5cd8 - 0x5998];
    int memory;
    byte pad3[0x5e20 - 0x5cdc];
    byte task[1];
};
struct Navigator
{
    void* methods;
    NPC* owner;
    byte pad[0xcc - 0x10];
    float rebuildMax, rebuildDelay, rebuildFail, rebuildNext;
    byte reserved[0x154 - 0xdc];
    float lastAttempt;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void OnNavFailed_140F11370(Navigator*, int);
extern "C" void OnNavFailed_140F11330(Navigator*);
extern "C" bool DoFindPath_140F19430(Navigator*);
extern "C" void ResetTask_140F0C730(void*);

static FORCEINLINE void TaskComplete(NPC* owner)
{
    ResetTask_140F0C730(owner->task);
    if (owner->taskStatus != 4)
        owner->taskStatus = 3;
}
}

// @decomp va=0x140f172e0 symbol=FindPath_140F172E0 status=cleaned name=FindPath subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool FindPath_140F172E0(Navigator* nav, bool signal)
{
    bool retrying = (nav->owner->memory & 0x20) && nav->rebuildMax != 0;
    if (retrying)
    {
        if (nav->rebuildFail < gpGlobals_14D4EC368->curtime)
        {
            if (signal)
                OnNavFailed_140F11370(nav, 12);
            else
                OnNavFailed_140F11330(nav);
            return false;
        }
        if (nav->rebuildNext > gpGlobals_14D4EC368->curtime)
            return false;
    }
    nav->lastAttempt = gpGlobals_14D4EC368->curtime;
    if (DoFindPath_140F19430(nav))
    {
        nav->owner->memory &= ~0x20;
        if (signal)
            TaskComplete(nav->owner);
        return true;
    }
    if (nav->rebuildMax == 0)
    {
        if (signal)
            OnNavFailed_140F11370(nav, 12);
        else
            OnNavFailed_140F11330(nav);
        return false;
    }
    if (!retrying)
    {
        nav->owner->memory |= 0x20;
        nav->rebuildFail = gpGlobals_14D4EC368->curtime + nav->rebuildMax;
    }
    nav->rebuildNext = gpGlobals_14D4EC368->curtime + nav->rebuildDelay;
    return false;
}
} // namespace src_m3

// --- Merged from zqnt_eye.cpp ---
namespace src_m4 {
namespace
{
struct Vector { float x, y, z; };
struct Settings
{
    byte pad[0x19e0];
    bool customEye;
    byte pad2[0x1a7c - 0x19e1];
    Vector crouchEye;
    byte pad3[0x1e10 - 0x1a88];
};
struct NPC
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x310 - 0x234];
    unsigned parent;
    byte pad3[0x450 - 0x314];
    Vector origin, angles;
    byte pad4[0x56c - 0x468];
    Vector viewOffset;
    byte pad5[0x5b40 - 0x578];
    int settings;
    byte pad6[0x63fd - 0x5b44];
    bool crouching;
    byte pad7[0x6594 - 0x63fe];
    float transform[3][4];
};
struct Entry
{
    NPC* entity;
    unsigned serial;
    byte pad[36];
};
extern "C" Entry g_Entities_14241F1A8[];
extern "C" Settings* g_Settings_165E4B850;
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" Vector* BaseEyePosition_140B59A00(NPC*, Vector*);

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

static __forceinline void SinCosFast(float x, float* pSin, float* pCos)
{
    __m128 sc = FastSinCos(x);
    *pCos = _mm_cvtss_f32(sc);
    *pSin = _mm_cvtss_f32(_mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(sc), 0x55)));
}

DECOMP_NOINLINE void RotateVecZDeg_14042D5B0(const Vector* pIn, float angleDeg, Vector* pOut)
{
    if (pIn == pOut)
    {
        Vector tmp;
        tmp.x = pIn->x;
        tmp.y = pIn->y;
        tmp.z = pIn->z;
        RotateVecZDeg_14042D5B0(&tmp, angleDeg, pOut);
        return;
    }
    float s, c;
    SinCosFast(angleDeg * 0.017453292519943295f, &s, &c);
    pOut->x = c * pIn->x - s * pIn->y;
    pOut->y = c * pIn->y + s * pIn->x;
    pOut->z = pIn->z;
}

__forceinline float Dot(const Vector& v, const float* row)
{
    return v.x*row[0] + v.y*row[1] + v.z*row[2];
}
}

// @decomp va=0x140e9b940 symbol=NpcEyePosition_140E9B940 status=cleaned name=NpcEyePosition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* NpcEyePosition_140E9B940(NPC* npc, Vector* out)
{
    union { Vector rotated; Vector offset; Vector storage[2]; };
    if (npc->crouching)
    {
        float x, y, z;
        if (g_Settings_165E4B850[npc->settings].customEye)
        {
            offset = g_Settings_165E4B850[npc->settings].crouchEye;
            y = offset.y;
            z = offset.z;
            x = static_cast<const volatile Vector&>(offset).x;
        }
        else
        {
            x = 0.0f;
            y = 0.0f;
            z = 35.0f;
        }
        if (static_cast<byte>(npc->flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(npc);
        out->x = x + npc->origin.x;
        out->y = y + npc->origin.y;
        out->z = z + npc->origin.z;
        return out;
    }

    unsigned handle = npc->parent;
    if (handle != ~0u)
    {
        Entry& entry = g_Entities_14241F1A8[u16(handle)];
        if (entry.serial == handle >> 16 && entry.entity)
        {
            BaseEyePosition_140B59A00(npc, out);
            return out;
        }
    }
    if (static_cast<byte>(npc->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(npc);
    RotateVecZDeg_14042D5B0(&npc->viewOffset, _mm_cvtss_f32(_mm_set1_ps(npc->angles.y)), &rotated);
    float x = Dot(rotated, npc->transform[0]);
    float y = Dot(rotated, npc->transform[1]);
    float z = Dot(rotated, npc->transform[2]);
    if (static_cast<byte>(npc->flags >> 11) & 1)
        CalcAbsolutePosition_140D00790(npc);
    out->x = x + npc->origin.x;
    out->y = y + npc->origin.y;
    out->z = z + npc->origin.z;
    return out;
}
} // namespace src_m4
