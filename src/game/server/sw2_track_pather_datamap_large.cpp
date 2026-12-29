// Server AI_TrackPather datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140CAC490
{
struct Map;
using Input = void (*)();
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    Input input;
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 tag;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

static FORCEINLINE void* SaveOps(void* ops)
{
    _ReadWriteBarrier();
    return ops;
}
extern "C" Map g_Map_14172AF80;
extern "C" Map g_Map_1417270B0;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140CB1D60();
extern "C" void Input_140D2A114();
extern "C" void Input_140CB04A0();
extern "C" void Input_140CB04B0();
extern "C" void Input_140CB0480();
extern "C" void Input_140CB0490();
extern "C" void Input_140CB2280();
extern "C" void Input_140CB2290();
extern "C" void Input_140CB04D0();
extern "C" void Input_140CB0510();
extern "C" void Input_140CB04C0();
extern "C" void CleanupMap_141280A80();

struct Registration
{
    Registration() { atexit(CleanupMap_141280A80); }
};
}
using namespace EntityFields_140CAC490;

// @decomp va=0x140cac490 symbol=GetAI_TrackPatherDataMap status=cleaned name=GetAI_TrackPatherDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetAI_TrackPatherDataMap(void* entity)
{
    static Registration registration;
    g_Map_1417270B0.parent = &g_Map_14172AF80;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vecDesiredPosition", 0x6650, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecGoalOrientation", 0x665c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_pCurrentPathTarget", 0x6668, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_pDestPathTarget", 0x666c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_pLastPathTarget", 0x6670, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_pTargetNearestPath", 0x6674, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_strCurrentPathName", 0x6678, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_strDestPathName", 0x6680, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_strLastPathName", 0x6688, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_strTargetNearestPathName", 0x6690, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vecLastGoalCheckPosition", 0x6698, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flEnemyPathUpdateTime", 0x66a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bForcedMove", 0x66a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bPatrolling", 0x66a9, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bPatrolBreakable", 0x66aa, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bLeading", 0x66ab, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flTargetDistanceThreshold", 0x66ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flAvoidDistance", 0x66b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flTargetTolerance", 0x66b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vecSegmentStartPoint", 0x66b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vecSegmentStartSplinePoint", 0x66c4, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bMovingForward", 0x66d0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bChooseFarthestPoint", 0x66d1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flFarthestPathDist", 0x66d4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flPathMaxSpeed", 0x66d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flTargetDistFromPath", 0x66dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flLeadDistance", 0x66e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecTargetPathDir", 0x66e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vecTargetPathPoint", 0x66f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nPauseState", 0x66fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnArrived", 0x6700, 1, 22, "OnArrived", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_pathDestSpeed", 0x6728, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_defaultDesiredSpeed", 0x672c, 1, 6, "desiredSpeed", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "InputSetTrack", 0, 1, 8, "SetTrack", nullptr, Input_140CB1D60 },
        { 2, "InputFlyToPathTrack", 0, 1, 8, "FlyToSpecificTrackViaPath", nullptr, Input_140D2A114 },
        { 0, "InputStartPatrol", 0, 1, 8, "StartPatrol", nullptr, Input_140CB04A0 },
        { 0, "InputStopPatrol", 0, 1, 8, "StopPatrol", nullptr, Input_140CB04B0 },
        { 0, "InputStartBreakableMovement", 0, 1, 8, "StartBreakableMovement", nullptr, Input_140CB0480 },
        { 0, "InputStopBreakableMovement", 0, 1, 8, "StopBreakableMovement", nullptr, Input_140CB0490 },
        { 0, "InputChooseFarthestPathPoint", 0, 1, 8, "ChooseFarthestPathPoint", nullptr, Input_140CB2280 },
        { 0, "InputChooseNearestPathPoint", 0, 1, 8, "ChooseNearestPathPoint", nullptr, Input_140CB2290 },
        { 5, "InputStartLeading", 0, 1, 8, "InputStartLeading", nullptr, Input_140CB04D0 },
        { 0, "InputStopLeading", 0, 1, 8, "InputStopLeading", nullptr, Input_140CB0510 },
        { 0, "InputStartPatrolBreakable", 0, 1, 8, "StartPatrolBreakable", nullptr, Input_140CB04C0 },
        { 2, "InputFlyToPathTrack", 0, 1, 8, "FlyToPathTrack", nullptr, Input_140D2A114 },
    };
    g_Map_1417270B0.count = 45;
    g_Map_1417270B0.fields = fields + 1;
    return &g_Map_1417270B0;
}
