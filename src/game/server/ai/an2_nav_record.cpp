// Server AI expire navigation record.
#include "tier0/platform.h"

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
