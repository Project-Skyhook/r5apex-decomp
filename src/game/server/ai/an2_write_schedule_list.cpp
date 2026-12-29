// Server AI write schedule list.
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
