#include "tier0/platform.h"

namespace
{
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(u32);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(u32, void*);
extern "C" u32 g_LogSlot_1641E48A0;
extern "C" bool g_LogFormatA_14D40B3FB;
extern "C" bool g_LogFormatB_14D40B3F9;
extern "C" float g_LogTimeA_14D40BAD0;
extern "C" float g_LogTimeB_14D40BAFC;
extern "C" double Plat_FloatTime();
extern "C" int V_snprintf_Count(char*, size_t, size_t, const char*, ...);
}

// @decomp va=0x140465a00 symbol=WriteLogTimestamp_140465A00 status=cleaned name=WriteLogTimestamp subsys=engine_core
extern "C" DECOMP_NOINLINE int WriteLogTimestamp_140465A00(char* buffer)
{
    void* state = g_LogSlot_1641E48A0 != ~0u ? TlsGetValue(g_LogSlot_1641E48A0) : nullptr;
    if (static_cast<byte>(reinterpret_cast<size_t>(state)))
    {
        const char* format;
        float time;
        if (g_LogFormatA_14D40B3FB)
        {
            time = g_LogTimeA_14D40BAD0;
            format = "[%.3f] ";
        }
        else if (g_LogFormatB_14D40B3F9)
        {
            time = g_LogTimeB_14D40BAFC;
            format = "[%.3f] ";
        }
        else
        {
            format = "(%.3f) ";
            time = static_cast<float>(Plat_FloatTime());
        }
        int count = V_snprintf_Count(buffer, 4096, size_t(-1), format, static_cast<double>(time));

        const u32 slot = g_LogSlot_1641E48A0;

        volatile size_t cleared = 0;
        *reinterpret_cast<volatile byte*>(&cleared) = 0;
        if (slot != ~0u)
        {
            TlsSetValue(slot, reinterpret_cast<void*>(cleared));
            return count;
        }
        return count;
    }
    return 0;
}
