// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from an2_random_navigation_delay.cpp ---
namespace src_u0 {
// Server AI set random navigation delay.

namespace
{
struct NPC
{
    byte base[0x5f3c];
    int delay;
    unsigned setAt;
};
struct FrameState
{
    byte base[0x10];
    unsigned timeBits;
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
extern "C" Random random_14241D000;
extern "C" FrameState* g_AI_AlertGlobals;

// @decomp va=0x140ec07d0 symbol=SetRandomNavigationDelay status=cleaned name=SetRandomNavigationDelay subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetRandomNavigationDelay(NPC* self, bool extraDelay)
{
    const int minimum = 2;
    int delay = random_14241D000.methods->RandomInt(&random_14241D000, minimum, minimum + 1);
    self->delay = delay;
    if (extraDelay)
        self->delay = ++delay;
    self->setAt = g_AI_AlertGlobals->timeBits;
}
} // namespace src_u0

// --- Merged from an2_read_schedule_list.cpp ---
namespace src_u1 {
// Server AI read schedule list.

struct AN2ScheduleDefinition
{
    int name;
    byte state[0xb8 - 4];
};
struct AN2ScheduleNames
{
    void* pool;
    const char* entries[1];
};

namespace
{
struct Schedule
{
    int name;
    byte header[0x14 - 4];
    int taskCount;
    uint64 tasks[1];
};
struct Entry
{
    byte base[8];
    Schedule* schedule;
    int fallback;
    int interrupted;
    uint64 started;
    uint64 completed;
    int64 mode;
    bool reset;
};
struct ScheduleList
{
    byte base[0x18];
    Entry* entries;
    byte state[0x30 - 0x20];
    int size;
};
struct ScheduleRecord
{
    int flags;
    char schedule[128];
    unsigned checksum;
    char fallback[128];
    char interrupted[128];
};
struct Reader
{
    struct Methods
    {
        void* base[2];
        void (*ReadRecord)(Reader*, ScheduleRecord*, const void*);
        void* beforeBegin[2];
        void (*Begin)(Reader*);
        void* beforeEnd[2];
        void (*End)(Reader*);
        void* beforeReadCount[6];
        void (*ReadCount)(Reader*, int*, int, int);
    }* methods;
};
}
extern "C" AN2ScheduleNames g_scheduleNames;
extern "C" AN2ScheduleDefinition g_scheduleDefinitions[];
extern "C" const byte g_scheduleRecordFields[];
extern "C" int FindScheduleName_140C95E10(void*, const char*);
extern "C" void ScheduleTaskChecksum_14046DEE0(unsigned*, const void*, size_t);

static FORCEINLINE AN2ScheduleDefinition* LookupSchedule(const char* name)
{
    const int index = FindScheduleName_140C95E10(g_scheduleNames.pool, name);
    return index == -1 ? nullptr : reinterpret_cast<AN2ScheduleDefinition*>(reinterpret_cast<uintptr_t>(g_scheduleDefinitions) + static_cast<int64>(index) * sizeof(AN2ScheduleDefinition));
}

static FORCEINLINE int ResolveScheduleName(const char* name)
{
    const auto* definition = LookupSchedule(name);
    return definition ? definition->name : 0;
}

// @decomp va=0x140edefb0 symbol=ReadScheduleList status=cleaned name=ReadScheduleList subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ReadScheduleList(ScheduleList* list, Reader* reader)
{
    if (list->size)
    {
        reader->methods->Begin(reader);
        int version;
        reader->methods->ReadCount(reader, &version, 1, 0);
        ScheduleRecord record;
        record.flags = 0;
        record.checksum = 0;
        record.schedule[0] = 0;
        record.fallback[0] = 0;
        record.interrupted[0] = 0;
        for (int i = 0; i < list->size; ++i)
        {
            reader->methods->ReadRecord(reader, &record, g_scheduleRecordFields);
            auto* entries = list->entries;
            if (record.fallback[0])
                entries[i].fallback = ResolveScheduleName(record.fallback);
            if (record.interrupted[0])
                entries[i].interrupted = ResolveScheduleName(record.interrupted);
            const bool missing = !record.schedule[0];
            if (entries[i].mode >= 34)
                entries[i].mode = 1;
            if (!missing)
            {
                auto* schedule = reinterpret_cast<Schedule*>(LookupSchedule(record.schedule));
                entries[i].schedule = schedule;
                if (schedule)
                {
                    unsigned checksum = 0xffffffffu;
                    ScheduleTaskChecksum_14046DEE0(&checksum, schedule->tasks, schedule->taskCount * sizeof(uint64));
                    if (~checksum != record.checksum)
                        entries[i].schedule = nullptr;
                }
            }
            if ((!entries[i].schedule || missing) && i >= 0 && i < list->size)
            {
                auto* current = &list->entries[i];
                current->completed = 0;
                current->reset = true;
                current->started = 0;
                current->fallback = 0;
                current->schedule = nullptr;
            }
        }
        reader->methods->End(reader);
    }
}
} // namespace src_u1

// --- Merged from an2_record_debug.cpp ---
namespace src_u2 {
// Server AI record navigation debug position.

namespace
{
struct Settings
{
    byte base[0x6c];
    int record;
};
struct NavigationDebugSource
{
    byte base[8];
    int identifier;
};
struct Position
{
    float x, y, z;
};
struct NavigationDebugRecord
{
    int identifier;
    Position position;
    int tick;
};
struct FrameState
{
    byte base[0x10];
    int tick;
};
}

extern Settings* g_navigationDebugSettings;
extern int g_navigationDebugCount;
extern NavigationDebugRecord g_navigationDebugRecords[16];
extern FrameState* g_navigationDebugFrame;
extern "C" void GetNavigationDebugPosition_140E9B940(NavigationDebugSource*, Position*);

// @decomp va=0x140ef5cf0 symbol=RecordNavigationDebugPosition status=cleaned name=RecordNavigationDebugPosition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RecordNavigationDebugPosition(void*, NavigationDebugSource* source)
{
    if (g_navigationDebugSettings->record != 0)
    {
        Position position;
        GetNavigationDebugPosition_140E9B940(source, &position);
        const int index = g_navigationDebugCount;
        if (index != 16)
        {
            ++g_navigationDebugCount;
            NavigationDebugRecord& record = g_navigationDebugRecords[index];
            record.identifier = source ? source->identifier : -1;
            _ReadWriteBarrier();
            record.position.x = position.x;
            record.position.y = position.y;
            record.position.z = position.z;
            record.tick = g_navigationDebugFrame->tick;
        }
    }
}
} // namespace src_u2

// --- Merged from an2_reset_navigation_system.cpp ---
namespace src_u3 {
// Server AI CAI_SystemHook helper: reset navigation system.

namespace
{
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct NavigationBuffer
{
    void* data;
    size_t capacity;
    ptrdiff_t grow;
    int count;
    byte pad[12];
};
struct NavigationCache
{
    NavigationBuffer* buffer;
    byte pad[48];
};
struct ScheduleRecord
{
    ScheduleRecord* next;
};
}
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" void DestroyScheduleRecord_140CA3D10(ScheduleRecord*);
extern "C" int g_NavigationCount;
extern "C" bool g_UpdatingNavigation;
extern "C" bool g_BuildingNavigation;
extern "C" void* g_CurrentNavigator;
extern "C" int g_ScheduleCount;
extern "C" bool g_NavCachesLoaded;
extern "C" NavigationCache g_NavCaches[10];
extern "C" ScheduleRecord* g_ScheduleRecords;
static Allocator* g_Allocator;

static FORCEINLINE void ReleaseBuffer(NavigationBuffer* __restrict buffer)
{
    if (buffer->grow >= 0)
    {
        if (buffer->data)
        {
            Allocator* allocator = g_Allocator;
            if (!allocator)
                g_Allocator = allocator = CreateGlobalMemAlloc_140462930();
            allocator->methods->Free(allocator, buffer->data);
            buffer->data = nullptr;
        }
        buffer->capacity = 0;
    }
}

// @decomp va=0x140ef8f40 symbol=ResetNavigationSystem status=cleaned name=CAI_SystemHook::vfunc_7 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ResetNavigationSystem()
{
    const bool loaded = g_NavCachesLoaded;
    g_NavigationCount = 0;
    g_UpdatingNavigation = false;
    g_BuildingNavigation = false;
    g_CurrentNavigator = nullptr;
    g_ScheduleCount = 0;
    if (loaded)
    {
        g_NavCachesLoaded = false;
        for (NavigationCache* current = g_NavCaches; reinterpret_cast<ptrdiff_t>(current) < reinterpret_cast<ptrdiff_t>(g_NavCaches + 10); ++current)
        {
            NavigationCache& cache = *current;
            NavigationBuffer* buffer = cache.buffer;
            buffer->count = 0;
            ReleaseBuffer(buffer);

            buffer = cache.buffer;
            if (buffer)
            {
                buffer->count = 0;
                ReleaseBuffer(buffer);
                ReleaseBuffer(buffer);
                SizedDelete_14117FCF0(buffer, sizeof(NavigationBuffer));
            }

            cache.buffer = nullptr;
            Allocator* allocator = g_Allocator;
            if (!allocator)
                g_Allocator = allocator = CreateGlobalMemAlloc_140462930();
            // The cache allocation pointer precedes the buffer slot.
            void*& data = reinterpret_cast<void**>(&cache)[-1];
            allocator->methods->Free(allocator, data);
            data = nullptr;
        }
    }

    ScheduleRecord* record = g_ScheduleRecords;
    while (record)
    {
        ScheduleRecord* next = record->next;
        DestroyScheduleRecord_140CA3D10(record);
        SizedDelete_14117FCF0(record, 0x188);
        record = next;
    }
    g_ScheduleRecords = nullptr;
}
} // namespace src_u3

// --- Merged from an2_route_forwarding.cpp ---
namespace src_u4 {
// Server AI forward behavior method8 and find and set route.

namespace
{
struct Interface
{
    using Method = u64 (*)(Interface*, u64, u64, u64, u64);
    const Method* methods;
};
struct NPC
{
    struct Methods
    {
        void* slots[411];
        int (*FindRoute)(NPC*, const void*);
    }* methods;
};
}
extern "C" bool SetRoute_140EDB3F0(NPC*, const void*, int);

// @decomp va=0x140edec80 symbol=ForwardBehaviorMethod8 status=cleaned name=ForwardBehaviorMethod8 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u64 ForwardBehaviorMethod8(byte* self, u64 arg1, u64 arg2, u64 arg3, u64 arg4)
{
    auto* implementation = *reinterpret_cast<Interface**>(self + 0x40);
    return implementation->methods[8](implementation, arg1, arg2, arg3, arg4);
}

// @decomp va=0x140edd320 symbol=FindAndSetRoute status=cleaned name=FindAndSetRoute subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool FindAndSetRoute(NPC* self, const void* goal)
{
    const int route = self->methods->FindRoute(self, goal);
    if (!route)
        return false;
    return SetRoute_140EDB3F0(self, goal, route);
}
} // namespace src_u4

// --- Merged from an2_schedule_queries.cpp ---
namespace src_u5 {
// Server AI select schedule for condition10, select target schedule, select schedule after pair, and related helpers.

namespace
{
struct Schedule
{
    int id;
};
struct ScheduleState
{
    byte base[0x5978];
    Schedule* ideal;
    Schedule* current;
    byte state[0x5a34 - 0x5988];
    unsigned conditions[3];
    byte pad[0x5cd8 - 0x5a40];
    unsigned flags;
    byte reserved[0x65f0 - 0x5cdc];
    void* target;
};
}

extern "C" const char* g_AI_ScheduleNames[];

static FORCEINLINE const char* ScheduleName(int id)
{
    if (id == -1)
        return "<<null>>";
    return g_AI_ScheduleNames[id];
}

// @decomp va=0x140ed9240 symbol=SelectScheduleForCondition10 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectScheduleForCondition10(ScheduleState* self)
{
    if (static_cast<byte>(self->conditions[0] >> 10) & 1)
    {
        self->flags |= 2;
        return 15;
    }
    return 0;
}

// @decomp va=0x140ed9680 symbol=SelectTargetSchedule status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectTargetSchedule(ScheduleState* self)
{
    if ((static_cast<byte>(self->conditions[1] >> 21) & 1) && self->target)
        return 33;
    return 0;
}

// @decomp va=0x140eda910 symbol=SelectScheduleAfterPair status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectScheduleAfterPair(ScheduleState* self)
{
    if (self->current && static_cast<unsigned>(self->current->id) - 47 <= 1)
        return 45;
    return 0;
}

// @decomp va=0x140ef8e70 symbol=GetIdealScheduleName status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* GetIdealScheduleName(ScheduleState* self)
{
    if (self->ideal)
        return ScheduleName(self->ideal->id);
    return "SCHED_NONE";
}

// @decomp va=0x140ef8eb0 symbol=GetCurrentScheduleName status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE const char* GetCurrentScheduleName(ScheduleState* self)
{
    if (self->current)
        return ScheduleName(self->current->id);
    return "SCHED_NONE";
}
} // namespace src_u5

// --- Merged from an2_schedules_large.cpp ---
namespace src_u6 {
// Server AI select schedule, select fail schedule, and request schedule.

namespace
{
struct Task
{
    int id;
    float data;
};
struct Schedule
{
    int id;
    unsigned interrupts[4];
    int count;
    Task tasks[20];
};
static_assert(sizeof(Schedule) == 0xb8, "Schedule size");

struct Selection
{
    void* selector;
    int schedule;
};

struct NPC
{
    struct Methods
    {
        void* slots[399];
        int (*SelectFail)(NPC*, int, int, void*);
        int (*Translate)(NPC*, int);
    }* methods;
    byte pad0[0x5978];
    Schedule* current;
    int requested;
    int reserved;
    int task;
    byte pad1[12];
    int failure;
    int pad2;
    void* failureData;
    byte pad3[0x5a6c - 0x59b0];
    int state;
    byte pad4[0x6430 - 0x5a70];
    int selectorIndex;
    byte pad5[0x6458 - 0x6434];
    void* selector;
};

extern "C" Schedule g_Schedules_165C4EF30[];
extern "C" void** g_Selectors_165C54E00;
extern "C" void* g_ScheduleMap_165DB0270;
extern "C" int FindSchedule_140C95E10(void*, const char*);
extern "C" int SelectByState_140EDC5B0(NPC*);
extern "C" void SelectByRule_140EDCD10(NPC*, Selection*, void*);
}

// @decomp va=0x140ec7b10 symbol=SelectSchedule_140EC7B10 status=cleaned name=SelectSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Schedule* SelectSchedule_140EC7B10(NPC* npc)
{
    npc->selector = nullptr;
    int id;
    if (npc->state >= 4 && npc->state <= 7)
        id = SelectByState_140EDC5B0(npc);
    else if (npc->selectorIndex == -1)
        id = 77;
    else
    {
        Selection selection;
        SelectByRule_140EDCD10(npc, &selection, g_Selectors_165C54E00[npc->selectorIndex]);
        npc->selector = selection.selector;
        id = selection.schedule;
    }
    return &g_Schedules_165C4EF30[npc->methods->Translate(npc, id)];
}

// @decomp va=0x140ec7ba0 symbol=SelectFailSchedule_140EC7BA0 status=cleaned name=SelectFailSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Schedule* SelectFailSchedule_140EC7BA0(NPC* npc)
{
    Task* task = nullptr;
    if (npc->current && npc->task >= 0 && npc->task < npc->current->count)
        task = &npc->current->tasks[npc->task];
    int id = npc->methods->SelectFail(npc, npc->failure, task ? task->id : 0, npc->failureData);
    if (!id)
        return nullptr;
    return &g_Schedules_165C4EF30[npc->methods->Translate(npc, id)];
}

// @decomp va=0x140ec11d0 symbol=RequestSchedule_140EC11D0 status=cleaned name=RequestSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RequestSchedule_140EC11D0(NPC* npc, const char* name)
{
    if (!name || !*name)
    {
        npc->requested = 0;
        return;
    }
    int id = FindSchedule_140C95E10(g_ScheduleMap_165DB0270, name);
    if (id != -1)
    {
        Schedule* schedule = &g_Schedules_165C4EF30[id];
        if (schedule)
            npc->requested = schedule->id;
    }
}
} // namespace src_u6

// --- Merged from an2_select_schedule_by_state.cpp ---
namespace src_u7 {
// Server AI select by state.

namespace
{
struct NPC
{
    struct Methods
    {
        void* slots[0x8c8 / 8];
        bool (*CanStartSpecialSchedule)(NPC*, const float*);
        void* beforeDisable[(0xc18 - 0x8d0) / 8];
        void (*DisableBehavior)(NPC*, bool);
    }* methods;
    byte base[0x3c4 - 8];
    unsigned target;
    byte targetState[0x499 - 0x3c8];
    byte state;
    byte motionState[0x5b8 - 0x49a];
    float motion;
    byte behaviorState[0xdc0 - 0x5bc];
    bool specialBehavior;
    byte conditionState[0x5a38 - 0xdc1];
    unsigned conditions;
    byte modeState[0x5a6c - 0x5a3c];
    int mode;
    byte selectionState[0x5ad0 - 0x5a70];
    byte selectionData[0x48];
    int selectionFlags;
    byte shutdownState[0x5dfd - 0x5b1c];
    bool shuttingDown;
    byte goalState[0x65fc - 0x5dfe];
    bool goalReady;
};
struct EntityInfo
{
    void* entity;
    unsigned serial;
    byte pad[0x24];
};
}
extern "C" EntityInfo g_AI_EntityList[];
extern "C" const float g_zero_167215060[3];
extern "C" int SelectSchedule_Idle_140EDBEB0(NPC*);
extern "C" int SelectSchedule_Alert_140EDBF10(NPC*);
extern "C" void ResetMotion_140BCF0E0(NPC*, int);
extern "C" int CBaseAnimating_SelectWeightedSeq(byte*, int, void*, int);
extern "C" bool CheckSequence_140B4C790(NPC*, int, unsigned);
extern "C" void InitializeSpecialSchedule_140CD8070(NPC*, int);

static FORCEINLINE bool HasTarget(unsigned handle)
{
    if (handle == 0xffffffffu)
        return false;
    const unsigned index = static_cast<unsigned short>(handle);
    const unsigned serial = handle >> 16;
    const EntityInfo& entry = g_AI_EntityList[index];
    return entry.serial == serial && entry.entity;
}

// @decomp va=0x140edc5b0 symbol=SelectByState_140EDC5B0 status=cleaned name=SelectByState subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectByState_140EDC5B0(NPC* self)
{
    if (static_cast<byte>(self->conditions >> 26) & 1)
    {
        const int mode = self->mode;
        if (mode != 7)
        {
            if (mode == 6)
            {
                if (!self->specialBehavior)
                    goto resetMotion;
            }
            else if (mode != 4)
            {
                goto resetMotion;
            }
        }
    }

    switch (self->mode)
    {
    case 1:
        return SelectSchedule_Idle_140EDBEB0(self);
    case 2:
        return SelectSchedule_Alert_140EDBF10(self);
    case 4:
        return 112;
    case 5:
        if (HasTarget(self->target))
        {
            self->goalReady = false;
            return 76;
        }
        return 75;
    case 7:
        {
            const int sequence = CBaseAnimating_SelectWeightedSeq(reinterpret_cast<byte*>(self), 147, self->selectionData, self->selectionFlags);
            if ((sequence == -1 || !CheckSequence_140B4C790(self, sequence, 64))
                && self->methods->CanStartSpecialSchedule(self, g_zero_167215060))
            {
                InitializeSpecialSchedule_140CD8070(self, 0);
                if (!self->shuttingDown)
                    self->methods->DisableBehavior(self, false);
                return 62;
            }
            if (self->state == 2)
                return 0;
            if (!self->shuttingDown)
                self->methods->DisableBehavior(self, false);
            return 61;
        }
    case 6:
        return !self->specialBehavior ? 1 : 63;
    default:
        return 77;
    }

resetMotion:
    self->motion = 1.0f;
    ResetMotion_140BCF0E0(self, 0);
    return 75;
}
} // namespace src_u7

// --- Merged from an2_set_navigation_state.cpp ---
namespace src_u8 {
// Server AI set NPC navigation state.

namespace
{
struct NetworkFlags
{
    byte pad[0x40];
    volatile short flags[1];
};
struct NetworkState
{
    byte pad[0x78];
    NetworkFlags* entities;
};
struct NPC
{
    byte base[0x58];
    short entityIndex;
    byte netState[0x5b4 - 0x5a];
    unsigned flags;
    byte pad[0x5a88 - 0x5b8];
    int navigationState;
};
}
extern "C" NetworkState* g_AI_NetworkState;

static FORCEINLINE void SetFlags(NPC* self, unsigned before, unsigned after)
{
    if (before != after)
    {
        if (self->entityIndex != -1)
            _InterlockedOr16(&g_AI_NetworkState->entities->flags[self->entityIndex], 0x200);
        self->flags = after;
    }
}

// @decomp va=0x140ec1230 symbol=SetNPCNavigationState status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SetNPCNavigationState(NPC* self, bool moving)
{
    const unsigned flags = self->flags;
    if (moving)
    {
        SetFlags(self, flags, flags | 0x10);
        self->navigationState = 2;
    }
    else
    {
        SetFlags(self, flags, flags & ~0x10u);
        self->navigationState = 1;
    }
}
} // namespace src_u8

// --- Merged from an2_target_range_large.cpp ---
namespace src_u9 {
// Server AI check target range.

namespace
{
struct Vector
{
    float x, y, z;
};
struct CVar
{
    byte pad[0x68];
    float value;
};
struct Globals
{
    byte pad[0x10];
    float time;
};
struct Target
{
    byte pad[0x220];
    float nextCheck;
    float delay;
};
struct NPC
{
    struct Methods
    {
        void* slots[127];
        Target* (*GetTarget)(NPC*);
    }* methods;
    byte pad[0x5a34 - 8];
    unsigned conditions[3];

    bool Has(int bit) const
    {
        return _mm_cvtsi128_si32(_mm_cvtsi32_si128(conditions[bit >> 5] >> (bit & 31))) & 1;
    }
};
extern "C" CVar* g_Range_1427BF5A8;
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Vector* GetPosition_140E9B940(NPC*, Vector*);
extern "C" bool InRange_140EC8C30(NPC*, Target*, const Vector*, float, bool);
}

// @decomp va=0x140eda220 symbol=CheckTargetRange_140EDA220 status=cleaned name=CheckTargetRange subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int CheckTargetRange_140EDA220(NPC* npc)
{
    Target* target = npc->methods->GetTarget(npc);
    if (!target)
        return 0;
    if (!npc->Has(14) && (!npc->Has(6) || npc->Has(47)))
        return 0;
    float range = g_Range_1427BF5A8->value;
    Vector position;
    if (!InRange_140EC8C30(npc, target, GetPosition_140E9B940(npc, &position), range, false))
        return 0;
    target->nextCheck = gpGlobals_14D4EC368->time + target->delay;
    return 56;
}
} // namespace src_u9

// --- Merged from an2_translate_schedule.cpp ---
namespace src_u10 {
// Server AI translate NPC schedule.

namespace
{
struct NPC
{
    byte base[0xdc0];
    bool allowTransition;
    byte pad[0x5a6c - 0xdc1];
    int state;
    byte scheduleState[0x5bfc - 0x5a70];
    unsigned flags;
    byte targetState[0x5d7c - 0x5c00];
    int target;
};
}

// @decomp va=0x140ef8e10 symbol=TranslateNPCSchedule status=cleaned name=TranslateNPCSchedule subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int TranslateNPCSchedule(NPC* self, int schedule)
{
    switch (schedule)
    {
    case 2:
        switch (self->state)
        {
        case 2:
            return 9;
        case 3:
            return 19;
        }
        break;
    case 47:
        if (self->flags & 0x200)
            return 46;
        break;
    case 63:
        if (self->allowTransition)
            return 64 + (self->target != -1);
        break;
    }
    return schedule;
}
} // namespace src_u10

// --- Merged from an2_write_schedule_list.cpp ---
namespace src_u11 {
// Server AI write schedule list.

struct AN2ScheduleDefinition
{
    int name;
    byte state[0xb8 - 4];
};
struct AN2ScheduleNames
{
    void* pool;
    const char* entries[1];
};

namespace
{
struct Schedule
{
    int name;
    byte header[0x14 - 4];
    int taskCount;
    uint64 tasks[1];
};
struct Entry
{
    byte base[8];
    Schedule* schedule;
    int fallback;
    int interrupted;
    byte state[0x38 - 0x18];
};
struct ScheduleList
{
    byte base[0x18];
    Entry* entries;
    byte state[0x30 - 0x20];
    int size;
};
struct ScheduleRecord
{
    int flags;
    char schedule[128];
    unsigned checksum;
    char fallback[128];
    char interrupted[128];
};
struct Writer
{
    struct Methods
    {
        void* base[4];
        void (*WriteRecord)(Writer*, ScheduleRecord*, const void*);
        void* slot;
        void (*Begin)(Writer*);
        void* beforeEnd;
        void (*End)(Writer*);
        void* beforeWriteCount[3];
        void (*WriteCount)(Writer*, const int*, int);
    }* methods;
};
}

extern "C" AN2ScheduleNames g_scheduleNames;
extern "C" AN2ScheduleDefinition g_scheduleDefinitions[];
extern "C" const byte g_scheduleRecordFields[];
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" void ScheduleTaskChecksum_14046DEE0(unsigned*, const void*, size_t);

static FORCEINLINE const char* GetStoredScheduleName(int index)
{
    return index == -1 ? "<<null>>" : g_scheduleNames.entries[index];
}

static FORCEINLINE void WriteScheduleDefinition(int index, char (&out)[128])
{
    if (static_cast<unsigned>(index) + 1 > 1)
    {
        const auto* definition = reinterpret_cast<const AN2ScheduleDefinition*>(reinterpret_cast<uintptr_t>(g_scheduleDefinitions) + static_cast<int64>(index) * sizeof(AN2ScheduleDefinition));
        if (definition)
        {
            CopyText_1411BD6D0(out, GetStoredScheduleName(definition->name), sizeof(out));
            out[sizeof(out) - 1] = 0;
        }
    }
}

// @decomp va=0x140eded90 symbol=WriteScheduleList status=cleaned name=WriteScheduleList subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void WriteScheduleList(const ScheduleList* list, Writer* writer)
{
    ScheduleRecord record;
    record.flags = 0;
    record.checksum = 0;
    record.schedule[0] = 0;
    record.fallback[0] = 0;
    record.interrupted[0] = 0;
    if (list->size)
    {
        writer->methods->Begin(writer);
        const int version = 1;
        writer->methods->WriteCount(writer, &version, 1);
        for (int i = 0; i < list->size; ++i)
        {
            const Entry* entry = &list->entries[i];
            if (entry->schedule)
            {
                CopyText_1411BD6D0(record.schedule, GetStoredScheduleName(entry->schedule->name), sizeof(record.schedule));
                record.schedule[sizeof(record.schedule) - 1] = 0;
                record.checksum = 0xffffffffu;
                ScheduleTaskChecksum_14046DEE0(&record.checksum, entry->schedule->tasks, entry->schedule->taskCount * sizeof(uint64));
                record.checksum = ~record.checksum;
            }
            else
            {
                record.schedule[0] = 0;
                record.checksum = 0;
            }
            WriteScheduleDefinition(entry->fallback, record.fallback);
            WriteScheduleDefinition(entry->interrupted, record.interrupted);
            writer->methods->WriteRecord(writer, &record, g_scheduleRecordFields);
        }
        writer->methods->End(writer);
    }
}
} // namespace src_u11
