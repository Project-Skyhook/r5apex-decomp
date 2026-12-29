// Server AI read schedule list.
#include "tier0/platform.h"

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
