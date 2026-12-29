// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <emmintrin.h>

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
