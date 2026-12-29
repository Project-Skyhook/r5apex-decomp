// Source Engine engine: PollInstallProgress implementation.
#include "tier0/platform.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <timeapi.h>
#include <xmmintrin.h>

namespace
{
struct Progress
{
    byte reserved[24];
    int state;
    float fraction;
    u64 size;
    u64 reserved2;
};
extern "C"
{
    extern float g_InstallProgress_14B383420;
    extern bool g_TimerActive_1696CC5B9;
    int IsInstalling_1410A31A0(unsigned, byte*, int);
    void SetRate_1410A3B30(float, int);
    int GetChunks_1410A32F0(unsigned, void**, int, void**);
    int ReadProgress_1410A3700(void*, Progress*, unsigned, unsigned, void*, u64*);
    void Release_1410A2BE0(void*);
}
}

// @decomp va=0x1402952f0 symbol=PollInstallProgress status=cleaned name=PollInstallProgress subsys=engine_core
extern "C" DECOMP_NOINLINE int PollInstallProgress(void*)
{
    const int timeout = 15000;
    byte installing = 0;
    int result = IsInstalling_1410A31A0(0, &installing, timeout);
    float rate = 1.0f;
    if (result != 0)
    {
        g_InstallProgress_14B383420 = rate;
        return 0;
    }
    if (!installing)
    {
        g_InstallProgress_14B383420 = 1.0f;
        return 0;
    }

    SetRate_1410A3B30(rate, timeout);
    for (;;)
    {
        void* handle;
        void* chunks;
        Progress progress[2];
        u64 count;
        if (!GetChunks_1410A32F0(0, &chunks, timeout, &handle) &&
            !ReadProgress_1410A3700(handle, progress, sizeof(progress), 0, chunks, &count))
        {
            if (progress[1].state == 6)
            {
                g_InstallProgress_14B383420 = 1.0f;
                return 0;
            }

            float fraction = (progress[0].size * progress[0].fraction +
                              progress[1].size * progress[1].fraction) /
                             (progress[0].size + progress[1].size);
            g_InstallProgress_14B383420 = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(fraction), _mm_set_ss(0.99f)));
            Release_1410A2BE0(handle);
        }

        if (!g_TimerActive_1696CC5B9)
        {
            g_TimerActive_1696CC5B9 = true;
            timeBeginPeriod(1);
        }
        Sleep(1000);
    }
}
