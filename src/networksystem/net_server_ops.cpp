// @decomp-flags /fp:precise
// Source Engine networksystem: server pause helpers, listen state flag, angle wrapping, and sphere-box test.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <math.h>
#include <stdarg.h>

#pragma function(memset)

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" __declspec(dllimport) uint32 __stdcall GetCurrentThreadId();

// ============================================================================
// Network Server, SendProp, EH Destructor & Utility Ops (subsys=network)
// ============================================================================

#define VPAD4(n) virtual void vp_##n##_0()=0; virtual void vp_##n##_1()=0; virtual void vp_##n##_2()=0; virtual void vp_##n##_3()=0;
#define VPAD16(n) VPAD4(n##a) VPAD4(n##b) VPAD4(n##c) VPAD4(n##d)

// ============================================================================
// Verified Exact Matches (Preserved — 4 functions, 159B)
// ============================================================================

// 1. 0x14034e030 (37B)
extern "C" bool  Net_CheckPauseCond();
extern "C" uint8 g_bNetPausedFlag;
// @decomp va=0x14034e030 symbol=Net_SetPauseIfReady status=cleaned name=Net_SetPauseIfReady subsys=network
extern "C" DECOMP_NOINLINE void Net_SetPauseIfReady()
{
    bool r = Net_CheckPauseCond();
    uint8 cur = g_bNetPausedFlag;
    if (r)
        cur = 1;
    g_bNetPausedFlag = cur;
}

// 2. 0x14034e060 (34B)
// @decomp va=0x14034e060 symbol=Net_ClearPauseIfReady status=cleaned name=Net_ClearPauseIfReady subsys=network
extern "C" DECOMP_NOINLINE void Net_ClearPauseIfReady()
{
    bool r = Net_CheckPauseCond();
    g_bNetPausedFlag = r ? 0 : g_bNetPausedFlag;
}

// 3. 0x140309090 (35B)
extern "C" int32 g_nHostListenState;
extern "C" uint8 g_bHostListenCond;
extern "C" uint8 g_bHostListenDirty;
// @decomp va=0x140309090 symbol=Host_MarkListenStateDirty status=cleaned name=Host_MarkListenStateDirty subsys=network
extern "C" DECOMP_NOINLINE void Host_MarkListenStateDirty()
{
    int32 s = g_nHostListenState;
    g_bHostListenDirty = 1;
    if (g_bHostListenCond != 0)
        s = 6;
    g_nHostListenState = s;
}

// 4. 0x14034f660 (53B)
// @decomp va=0x14034f660 symbol=SendProp_WrapAngle360 status=cleaned name=SendProp_WrapAngle360 subsys=network
extern "C" DECOMP_NOINLINE float SendProp_WrapAngle360(float ang)
{
    float n = ang / 360.0f;
    return (n - floorf(n)) * 360.0f;
}

// 5. 0x140318c50 (182B) — NetMath_IsSphereIntersectingBox
struct NetVec3_Net { float v[3]; };

// @decomp va=0x140318c50 symbol=NetMath_IsSphereIntersectingBox status=cleaned name=NetMath_IsSphereIntersectingBox subsys=network
extern "C" DECOMP_NOINLINE bool NetMath_IsSphereIntersectingBox(
    const NetVec3_Net* mins, const NetVec3_Net* maxs, const NetVec3_Net* center, float radius)
{
    float distSq = 0.0f;
    for (int32 i = 0; i < 3; ++i)
    {
        float c = center->v[i];
        if (c < mins->v[i])
        {
            float d = c - mins->v[i];
            distSq += d * d;
        }
        else if (c > maxs->v[i])
        {
            float d = maxs->v[i] - c;
            distSq += d * d;
        }
    }
    return distSq < radius * radius;
}
