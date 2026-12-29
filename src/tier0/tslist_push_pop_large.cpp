// TSList test push/pop stress loop
#include "tier0/platform.h"
#include <intrin.h>

namespace TSListTests
{
struct TestOps
{
    virtual void Push(int) = 0;
    virtual bool Pop(int*) = 0;
};
extern "C" TestOps* g_Ops_14D40BB00;
extern "C" volatile long g_Tested_1641E4898;
extern "C" int g_Count_14171C178;
extern "C" volatile long* g_Results_14D40BAF0;
extern "C" int Random_1411BC6A0();
}
using namespace TSListTests;

// @decomp va=0x140467470 symbol=PushPop_140467470 status=cleaned name=PushPop subsys=engine_core
extern "C" DECOMP_NOINLINE void PushPop_140467470()
{
    for (;;)
    {
        int value;
        if (Random_1411BC6A0() % 2 == 0 &&
            (value = _InterlockedExchangeAdd(&g_Tested_1641E4898, 1)) < g_Count_14171C178)
        {
            g_Ops_14D40BB00->Push(value);
            if (value < g_Count_14171C178)
                _InterlockedIncrement(&g_Results_14D40BAF0[value]);
        }
        else if (g_Ops_14D40BB00->Pop(&value))
        {
            if (value < g_Count_14171C178)
                _InterlockedDecrement(&g_Results_14D40BAF0[value]);
        }
        else if (g_Tested_1641E4898 >= g_Count_14171C178)
            break;
    }
}
