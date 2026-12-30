#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Waypoint
{
    u8  reserved[0x24];
    s32 mode;
};

struct NavPath
{
    u8        reserved[0x10];
    Waypoint* head;
};

struct NavMotor
{
    struct Methods
    {
        void* pad[6];
        void(__fastcall* StopA)(NavMotor*);
        void* reserve[2];
        void(__fastcall* StopB)(NavMotor*);
    }* methods;
};

struct WaypointNav
{
    struct Methods
    {
        void* reserved[5];
        void(__fastcall* OnMoveComplete)(WaypointNav*, bool, float);
    }* methods;
    u8        pad[0x18 - 8];
    s32       mode;
    NavMotor* motor;
    u8        tail[0x40 - 0x28];
    NavPath*  path;
    u8        reserved[0xf3 - 0x48];
    bool      retryPending;
};
extern "C" void SetNavMode_140F11590(WaypointNav*, s32);
}

// @decomp va=0x140f15040 symbol=CompleteWaypoint_140F15040 status=cleaned name=CompleteWaypoint subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CompleteWaypoint_140F15040(WaypointNav* __restrict navigator)
{
    Waypoint* waypointInput = navigator->path->head;
    u64 waypointBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(waypointInput)));
    Waypoint* waypoint = reinterpret_cast<Waypoint*>(waypointBits);
    s32 waypointMode = -1;
    if (waypoint)
        waypointMode = waypoint->mode;
    s32 mode = navigator->mode;
    navigator->retryPending = false;
    if (waypointMode == 0)
    {
        if (mode != 0)
        {
            switch (mode)
            {
            case 3:
                navigator->motor->methods->StopA(navigator->motor);
                break;
            case 1:
                navigator->motor->methods->StopB(navigator->motor);
                break;
            }
            SetNavMode_140F11590(navigator, 0);
        }
    }
    else if (waypointMode == 2 && mode != waypointMode)
    {
        return false;
    }

    navigator->methods->OnMoveComplete(navigator, false, -1.0f);
    return true;
}
