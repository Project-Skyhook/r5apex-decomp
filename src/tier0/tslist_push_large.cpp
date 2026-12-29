// TSList test worker push thread entry point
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
extern "C" volatile long g_Active_1641E447C, g_Writers_1641E489C;
extern "C" volatile byte g_Start_14D40BAD5;
extern "C" bool g_Timer_1696CC5B9;
extern "C" __declspec(dllimport) unsigned timeBeginPeriod(unsigned);
extern "C" __declspec(dllimport) void Sleep(unsigned);
}
using namespace TSListTests;

// @decomp va=0x1404672c0 symbol=PushThreadFunc_1404672C0 status=cleaned name=PushThreadFunc subsys=engine_core
extern "C" DECOMP_NOINLINE unsigned PushThreadFunc_1404672C0(void*)
{
    _InterlockedIncrement(&g_Active_1641E447C);
    _InterlockedIncrement(&g_Writers_1641E489C);
    while (!g_Start_14D40BAD5)
    {
        _mm_pause();
        if (!g_Timer_1696CC5B9)
        {
            g_Timer_1696CC5B9 = true;
            timeBeginPeriod(1);
        }
        Sleep(0);
    }
    while (_InterlockedIncrement(&g_Tested_1641E4898) <= g_Count_14171C178)
        g_Ops_14D40BB00->Push(g_Tested_1641E4898);
    _InterlockedDecrement(&g_Writers_1641E489C);
    _InterlockedDecrement(&g_Active_1641E447C);
    return 0;
}
