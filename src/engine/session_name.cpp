#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct SessionData
{
    u64 fields[6];
};
struct Mutex;
extern "C" int g_State_14B3776F8;
extern "C" char g_Name_1662C9A00[256];
extern "C" Mutex g_Mutex_15FA44C20;
extern "C" SessionData g_Data_14B377708;
extern "C" volatile char g_Changed_15FA44B51;
extern "C" int Lock_141159080(Mutex*);
extern "C" int Unlock_1411590E0(Mutex*);
extern "C" void ThrowError_141158BA8(int);
extern "C" void Notify_1401EFB80();
}

// @decomp va=0x1401f0a40 symbol=SetSessionName_1401F0A40 status=cleaned name=SetSessionName subsys=engine_core
extern "C" DECOMP_NOINLINE void SetSessionName_1401F0A40(int state, const char* name)
{
    g_State_14B3776F8 = state;
    if (name)
    {
        char* dest = g_Name_1662C9A00;
        const char* begin = name;
        while (*name && size_t(name - begin) + 1 < sizeof(g_Name_1662C9A00))
        {
            _ReadBarrier();
            *dest++ = *name++;
            dest = reinterpret_cast<char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(dest))));
        }
        *dest = 0;
    }

    int error = Lock_141159080(&g_Mutex_15FA44C20);
    if (error)
        ThrowError_141158BA8(error);
    g_Data_14B377708 = SessionData{};
    error = Unlock_1411590E0(&g_Mutex_15FA44C20);
    if (error)
        ThrowError_141158BA8(error);

    _InterlockedExchange8(&g_Changed_15FA44B51, 1);
    Notify_1401EFB80();
}
