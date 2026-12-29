// Source Engine: Thread-safe reset of the 128-entry engine record pool under critical section.

#include "tier0/platform.h"
#include <windows.h>

struct EngineRecord
{
    byte pad[160];
    int index, count, next;
    int first, last;
};
static_assert(sizeof(EngineRecord) == 180, "Record stride");

extern "C" CRITICAL_SECTION g_RecordLock_160692708;
extern "C" int g_RecordGeneration_160692748;
extern "C" bool g_RecordActive_160692744;
extern "C" int g_RecordHead_16069273C;
extern "C" bool g_RecordsReady_160692738;
extern "C" EngineRecord g_Records_16068CCC0[128];

// @decomp va=0x140246800 symbol=ResetRecords_140246800 status=cleaned name=ResetRecords_140246800 subsys=engine_core
extern "C" DECOMP_NOINLINE void ResetRecords_140246800()
{
    EnterCriticalSection(&g_RecordLock_160692708);
    ++g_RecordGeneration_160692748;
    g_RecordActive_160692744 = false;
    g_RecordHead_16069273C = -1;
    for (unsigned i = 0; i < 128; ++i)
    {
        g_Records_16068CCC0[i].next = -1;
        g_Records_16068CCC0[i].index = -1;
        g_Records_16068CCC0[i].count = 0;
        g_Records_16068CCC0[i].first = 0;
        g_Records_16068CCC0[i].last = 0;
    }
    g_RecordsReady_160692738 = true;
    LeaveCriticalSection(&g_RecordLock_160692708);
}
