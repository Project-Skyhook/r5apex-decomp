// Server CPhysicsHook frame simulation and timing update.
#include "tier0/platform.h"
#include <windows.h>

namespace
{
struct FrameStats
{
    float duration;
    byte pad[12];
    float count;
    byte reserved[40];
};
struct FrameHistory
{
    byte pad[0x2da36d8];
    FrameStats stats[];
};
struct Globals
{
    byte pad[0x30];
    float frameTime;
};
struct PhysicsHook
{
    byte pad[0x6d];
    bool active;
};
extern "C" Globals* g_Globals_14D4EC368;
extern "C" FrameHistory g_History_16073AE00;
extern "C" CRITICAL_SECTION g_Lock_1634E13A8;
extern "C" unsigned int g_Current_1634DE4C4;
extern "C" double Time_140466C00();
extern "C" int Simulate_140D795A0(float);
}

// @decomp va=0x140d77580 symbol=PhysicsHook_Simulate status=cleaned name=CPhysicsHook::Simulate subsys=server_and_world
extern "C" void PhysicsHook_Simulate(PhysicsHook* hook)
{
    if (g_Globals_14D4EC368->frameTime <= 0.0f)
        return;

    hook->active = true;
    float start = static_cast<float>(Time_140466C00());
    int count = Simulate_140D795A0(g_Globals_14D4EC368->frameTime);
    float elapsed = static_cast<float>(Time_140466C00() - start);

    EnterCriticalSection(&g_Lock_1634E13A8);
    g_History_16073AE00.stats[g_Current_1634DE4C4].duration = elapsed;
    LeaveCriticalSection(&g_Lock_1634E13A8);

    EnterCriticalSection(&g_Lock_1634E13A8);
    g_History_16073AE00.stats[g_Current_1634DE4C4].count = static_cast<float>(count);
    LeaveCriticalSection(&g_Lock_1634E13A8);
}
