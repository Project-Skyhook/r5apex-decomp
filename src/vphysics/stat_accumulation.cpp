// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct StatItem
{
    byte data[16];
};

struct StatEntry
{
    u8 pad00[0x0c];
    s16 count;
    u8 pad0e[0x02];
    StatItem items[1];
};

struct StatList
{
    u8 pad00[0x04];
    s32 count;
    StatEntry** items;
};

struct StatAccum
{
    u64 initial;
    double total;
    double sumA;
    double sumB;
};

extern "C" void Stat_AccumItem_140550960(StatAccum* acc, StatEntry* entry, StatItem* item, s32 a, s32 b, s32 c);
}

// @decomp va=0x140551180 symbol=Stat_ComputeAverage status=cleaned name=Stat_ComputeAverage subsys=physics
extern "C" DECOMP_NOINLINE void Stat_ComputeAverage(StatList* list, s32 a, s32 b, s32 c, u64 init, float* outA, float* outTotal, float* outB)
{
    StatAccum acc;
    acc.initial = init;
    acc.total = 0.0;
    acc.sumA = 0.0;
    acc.sumB = 0.0;

    for (s32 i = list->count - 1; i >= 0; --i)
    {
        StatEntry* e = list->items[i];
        s32 j = 0;
        StatItem* item = e->items;
        for (; j < e->count; ++j, ++item)
            Stat_AccumItem_140550960(&acc, e, item, a, b, c);
    }

    if (acc.total < 1e-10f)
    {
        *outTotal = 0.0f;
        *outA = 0.0f;
        *outB = 1.0f;
    }
    else
    {
        *outTotal = (float)acc.total;
        *outA = (float)(acc.sumA / acc.total);
        *outB = (float)(acc.sumB / acc.total);
    }
}
