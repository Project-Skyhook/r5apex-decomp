// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from an2_idle_schedule.cpp ---
namespace src_u0 {
// Server AI select schedule idle.

namespace
{
struct Path
{
    byte base[0xf8];
    int length;
};
struct Navigator
{
    byte base[0x40];
    Path* path;
};
struct NPC
{
    byte base[0x5988];
    int defaultSchedule;
    byte navState[0x5c28 - 0x598c];
    Navigator* navigator;
};
}
extern "C" int SelectSchedule_ReactToSound_140EDBD10(NPC*);
extern "C" bool ShouldPostponeIdle_140EC36E0(NPC*);

// @decomp va=0x140edbeb0 symbol=SelectSchedule_Idle_140EDBEB0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int SelectSchedule_Idle_140EDBEB0(NPC* self)
{
    const int reaction = SelectSchedule_ReactToSound_140EDBD10(self);
    if (reaction)
        return reaction;
    if (self->navigator->path->length)
        return 2;
    const int schedule = self->defaultSchedule;
    if (schedule)
        return schedule;
    return ShouldPostponeIdle_140EC36E0(self) ? 3 : 1;
}
} // namespace src_u0

// --- Merged from an2_movement_flags.cpp ---
namespace src_u1 {
// Server AI uses configured movement type.

namespace
{
struct NPC
{
    byte base[0x5b40];
    int settings;
};
struct Settings
{
    byte pad[0x10dc];
    unsigned type;
    byte reserved[0x1e10 - 0x10e0];
};
}
extern "C" Settings* g_AI_MovementSettings;

// @decomp va=0x140ec1370 symbol=UsesConfiguredMovementType status=cleaned name=UsesConfiguredMovementType subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool UsesConfiguredMovementType(NPC* self)
{
    return ((1u << g_AI_MovementSettings[self->settings].type) & 0x18001) != 0;
}
} // namespace src_u1

// --- Merged from an2_nav_record.cpp ---
namespace src_u2 {
// Server AI expire navigation record.

namespace
{
struct NavRecord
{
    int id;
    byte pad[0x80];
    float validUntil;
};
struct NavRecordList
{
    byte base[0x1068];
    int count;
    NavRecord** records;
};
struct Navigator
{
    byte pad[0x38];
    NavRecordList* list;
};
struct NPC
{
    byte base[0x5c28];
    Navigator* navigator;
    byte navState[0x5df4 - 0x5c30];
    int record;
};
struct Globals
{
    byte pad[0x10];
    float time;
};
}
extern "C" Globals* g_AI_RecordGlobals;
extern "C" NavRecord g_AI_DefaultNavRecord;

// @decomp va=0x140ec8bc0 symbol=ExpireNavigationRecord status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ExpireNavigationRecord(NPC* self)
{
    const int index = self->record;
    if (index != -1)
    {
        NavRecordList* list = self->navigator->list;
        NavRecord* record;
        if (index >= 0 && index < list->count)
            record = list->records[index];
        else if (list->count == 0)
            record = &g_AI_DefaultNavRecord;
        else
            record = list->records[0];

        record->validUntil = g_AI_RecordGlobals->time;
        self->record = -1;
    }
}
} // namespace src_u2
