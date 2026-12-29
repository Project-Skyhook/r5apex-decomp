#include <intrin.h>
#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string.h>

namespace
{
struct VoiceSetting
{
    byte pad[0x6c];
    int enabled;
};
extern "C"
{
    int ReadCapture_1402A4F30(void*, byte*, int);
    extern bool g_VoiceBlocked_16705BA59;
    extern VoiceSetting* g_VoiceSetting_141746298;
    extern int g_ClientState_14180A128;
    extern CRITICAL_SECTION g_VoiceLock_16069FC88;
    extern volatile size_t g_Written_14B3836C0;
    extern volatile size_t g_Read_14B3836C8;
    extern byte g_Samples_14B3836D0[32768];
}

FORCEINLINE size_t Available()
{
    return 32768 - size_t(static_cast<unsigned short>(g_Written_14B3836C0 - g_Read_14B3836C8));
}
}

// @decomp va=0x1402a4b00 symbol=QueueCapturedVoice status=cleaned name=QueueCapturedVoice subsys=engine_core
extern "C" DECOMP_NOINLINE void QueueCapturedVoice(void* capture)
{
    if (!capture)
        return;

    byte input[44102];
    int samples = ReadCapture_1402A4F30(capture, input, sizeof(input));
    if (g_VoiceBlocked_16705BA59 || !g_VoiceSetting_141746298->enabled || g_ClientState_14180A128 != 8)
        return;

    size_t bytes = samples * sizeof(short);
    EnterCriticalSection(&g_VoiceLock_16069FC88);
    size_t available = Available();
    if (bytes > available)
    {
        size_t used = g_Written_14B3836C0 - g_Read_14B3836C8;
        g_Read_14B3836C8 = (g_Read_14B3836C8 + used) & 65535;
        (void)g_Read_14B3836C8;
    }

    // The counters wrap at twice the ring size to distinguish full from empty.
    size_t remaining = Available();
    union { size_t start; s64 offset; };
    start = g_Written_14B3836C0;
    size_t total = bytes <= remaining ? bytes : remaining;
    start &= 32767;
    union { size_t first; s64 length; };
    size_t second;
    union { size_t end; s64 limit; };
    end = total + start;
    byte* wrap = nullptr;
    if (end > 32768)
    {
        first = 32768 - _mm_cvtsi128_si64(_mm_cvtsi64_si128(start));
        second = total - first;
    }
    else
    {
        first = total;
        second = 0;
    }
    if (end > 32768)
        wrap = g_Samples_14B3836D0;
    memcpy(g_Samples_14B3836D0 + start, input, first);
    if (second)
        memcpy(wrap, input + first, second);
    g_Written_14B3836C0 = (g_Written_14B3836C0 + total) & 65535;
    (void)g_Written_14B3836C0;
    LeaveCriticalSection(&g_VoiceLock_16069FC88);
}

