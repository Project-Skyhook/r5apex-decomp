// Server: stops the active timer and returns elapsed scaled duration.
#include "tier0/platform.h"
#include <intrin.h>
extern "C" byte g_Started_168590DFB;
extern "C" u64 g_Start_165C4D130;
extern "C" double g_Scale_14D40BAC0;
extern "C" void Error_1408DDB70(const char*, ...);

// @decomp va=0x140c5ba00 symbol=StopTimer_140C5BA00 status=cleaned name=StopTimer subsys=server_and_world
extern "C" DECOMP_NOINLINE float StopTimer_140C5BA00(void) {
    if (!g_Started_168590DFB) {
        Error_1408DDB70("Timer not started.");
        return 0.0f;
    }
    u64 now = __rdtsc();
    g_Started_168590DFB = 0;
    u64 diff = now - g_Start_165C4D130;
    g_Start_165C4D130 = diff;
    return (float)((double)diff * g_Scale_14D40BAC0);
}
