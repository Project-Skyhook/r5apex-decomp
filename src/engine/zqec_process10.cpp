// Engine core: processes queued work items synchronously or in parallel.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Processor
{
    struct Methods
    {
        void (*Process)(Processor*, int);
        bool (*Next)(Processor*, int*);
        void (*Begin)(Processor*);
    }* methods;
};
extern "C"
{
    extern volatile long g_Index_1641E4898;
    extern volatile long g_Started_1641E489C;
    extern volatile long g_Active_1641E447C;
    extern volatile long g_Ended_1641E49D0;
    extern volatile long g_Pending_1641E4934;
    extern volatile long g_Cursor_1641E4890;
    extern bool g_Complete_14D40BAD5;
    extern int g_Count_14171C178;
    extern int* g_Status_14D40BAF0;
    extern int g_JobCount_14D40BAF8;
    extern int g_Threads_14171C170;
    extern Processor* volatile g_Processor_14D40BB00;
    void Worker_1404671C0();
    void Worker_1404672C0();
    void* Launch_140462E00(void(*)(), int, int);
    void Prepare_140467380();
    void Finish_140467410();
    void Wait_140462F70(void*);
}

FORCEINLINE long Reset(volatile long& value, long initial = 0)
{
    _InterlockedExchange(&value, initial);
    return value;
}

FORCEINLINE void ResetCounters()
{
    Reset(g_Index_1641E4898);
    Reset(g_Started_1641E489C);
    Reset(g_Active_1641E447C);
    Reset(g_Ended_1641E49D0);
    g_Complete_14D40BAD5 = false;
    Reset(g_Cursor_1641E4890, Reset(g_Pending_1641E4934));
    memset(g_Status_14D40BAF0, 0, g_Count_14171C178 * sizeof(int));
}
}

// @decomp va=0x140467d50 symbol=ProcessItems_140467D50 status=cleaned name=ProcessItems subsys=engine_core
extern "C" DECOMP_NOINLINE void ProcessItems_140467D50(bool parallel)
{
    ResetCounters();
    while (_InterlockedExchangeAdd(&g_Index_1641E4898, 1) < g_Count_14171C178)
        g_Processor_14D40BB00->methods->Process(g_Processor_14D40BB00, g_Index_1641E4898);

    void* job = Launch_140462E00(Worker_1404671C0, g_JobCount_14D40BAF8, parallel ? g_Threads_14171C170 : 0);
    Prepare_140467380();
    Finish_140467410();
    Wait_140462F70(job);
}
