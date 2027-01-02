#include "tier0/platform.h"
#include <stdarg.h>
#include <string.h>
#include <intrin.h>

#pragma pack(push, 4)
struct Key128_14
{
    u64 lo;
    u64 hi;
};
#pragma pack(pop)

extern s32 g_DbgLogDisabled_14B37C840;
extern u8 g_DbgLogEnabled_14B37CA21;
extern u16 g_DbgLogPort_160697BAC;
extern s32 g_DbgLogActive_160697B98;
extern Key128_14 g_DbgCurKey_14D40E728;
extern Key128_14 g_DbgLastKey_160697B9C;
extern "C" void __fastcall DbgLog_Update_1402345F0();
extern "C" void __fastcall DbgLog_Send_140234840(const char* fmt, va_list ap);

// @decomp va=0x140234980 symbol=DbgLog_Print status=cleaned name=DbgLog_Print subsys=engine_core
extern "C" DECOMP_NOINLINE void DbgLog_Print(const char* fmt, ...)
{
    DbgLog_Update_1402345F0();
    if (!g_DbgLogDisabled_14B37C840 && g_DbgLogEnabled_14B37CA21 && g_DbgLogPort_160697BAC && g_DbgLogActive_160697B98)
    {
        bool changed = memcmp(&g_DbgCurKey_14D40E728, &g_DbgLastKey_160697B9C, sizeof(Key128_14)) != 0;
        _ReadBarrier();
        if (changed)
        {
            va_list ap;
            va_start(ap, fmt);
            DbgLog_Send_140234840(fmt, ap);
            va_end(ap);
        }
    }
}
