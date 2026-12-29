// Source Engine engine: Host_ShouldRun implementation.
#include "tier0/platform.h"

namespace
{
struct Setting
{
    struct Methods
    {
        void* reserved[16];
        void (*Set)(Setting*, int);
    }* methods;
    byte reserved[0x64];
    int value;
};
extern "C" Setting* g_FrameControl_14173E938;
extern "C" Setting* g_StepFrame_14173C018;
extern "C" int g_HostFrame_14B37D06C;
extern "C" int g_LastHostFrame_1427D7C8C;
}

// @decomp va=0x140230f50 symbol=HostShouldRun_140230F50 status=cleaned name=Host_ShouldRun subsys=engine_core
extern "C" DECOMP_NOINLINE bool HostShouldRun_140230F50()
{
    if (!g_FrameControl_14173E938->value)
        return true;
    Setting* step = g_StepFrame_14173C018;
    int current = g_HostFrame_14B37D06C;
    if (step->value)
    {
        if (g_LastHostFrame_1427D7C8C == current - 1)
            return true;
        step->methods->Set(step, 0);
    }
    else
        g_LastHostFrame_1427D7C8C = current;
    return false;
}
