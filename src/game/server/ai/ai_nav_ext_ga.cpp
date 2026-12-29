// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

// --- Merged from an1_actor_datamap_large.cpp ---
namespace src_u0 {
// Server AI Actor datamap field registration.

namespace EntityFields_140E81930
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

struct ListOps
{
    ListOps() { __readeflags(); }
    virtual void Save();
};
static FORCEINLINE void* GetListOps()
{
    static ListOps ops;
    return &ops;
}
extern "C" Map g_Map_14172AF80;
extern "C" Map g_Map_14172BEE0;
extern "C" byte g_Ops_14238CE08[];
extern "C" void CleanupMap_141290270();

struct Registration
{
    Registration() { atexit(CleanupMap_141290270); }
};
}
using namespace EntityFields_140E81930;

// @decomp va=0x140e81930 symbol=GetActorDataMap status=cleaned name=GetActorDataMap subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Map* GetActorDataMap(void* entity)
{
    static Registration registration;
    g_Map_14172BEE0.parent = &g_Map_14172AF80;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flAccumYawDelta", 0x6650, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flAccumYawScale", 0x6654, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_fLatchedPositions", 0x6658, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_latchedEyeOrigin", 0x665c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_latchedEyeDirection", 0x6668, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_latchedHeadDirection", 0x6674, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_latchedEyeDirMutex", 0x6680, 1, 0, nullptr, nullptr, nullptr, nullptr, 40, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_goalHeadDirection", 0x66a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_goalHeadInfluence", 0x66b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_goalSpineYaw", 0x66b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_goalBodyYaw", 0x66bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_goalHeadCorrection", 0x66c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hLookTarget", 0x66cc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_lookQueue", 0x66d0, 1, 2, nullptr, GetListOps(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_randomLookQueue", 0x66f0, 1, 2, nullptr, GetListOps(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flNextRandomLookTime", 0x6710, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_onNewLookTarget", 0x6718, 1, 22, "OnNewLookTarget", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hAimTarget", 0x6740, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hAimTargetHint", 0x6744, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_viewTarget", 0x6748, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_viewTargetActive", 0x6754, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_attachHeadFocus", 0x6758, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_attachChest", 0x675c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_attachForward", 0x6760, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ParameterBodyYaw", 0x6764, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ParameterSpineYaw", 0x6768, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ParameterNeckTrans", 0x676c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ParameterHeadYaw", 0x6770, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ParameterHeadPitch", 0x6774, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ParameterHeadRoll", 0x6778, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ParameterGestureHeight", 0x677c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ParameterGestureWidth", 0x6780, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172BEE0.count = 32;
    g_Map_14172BEE0.fields = fields + 1;
    return &g_Map_14172BEE0;
}
} // namespace src_u0

// --- Merged from an1_basenpc_datamap_large.cpp ---
namespace src_u1 {
// Server AI CAI_BaseNPC datamap field registration.

namespace BaseNPCData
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
    __readeflags();
    return ops;
}
struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    Names(const char*); // 0x1405A8190
    ~Names();
    const char* Get(const char*); // 0x140B37C60
};


struct UnreachableOps
{
    UnreachableOps() { __readeflags(); }
    virtual void Save();
};
static FORCEINLINE void* GetUnreachableOps()
{
    static UnreachableOps ops;
    return &ops;
}
extern "C" Map g_Map_14172AF80;
extern "C" Map g_Map_141727920;
extern "C" void* PhysicsOps_140BD5DF0(int);
extern "C" byte g_Ops_1422E2478[];
extern "C" byte g_Ops_14238CE08[];
extern "C" byte g_Ops_14238F3F8[];
extern "C" byte g_Ops_1423A37D8[];
extern "C" void Input_140C94D20();
extern "C" void Input_140E8C560();
extern "C" void Input_140E99CE0();
extern "C" void Input_140EB90B0();
extern "C" void Input_140EB9120();
extern "C" void Input_140EB91D0();
extern "C" void Input_140EB9290();
extern "C" void Input_140EB92E0();
extern "C" void Input_140EB9330();
extern "C" void Input_140EBBC20();
extern "C" Map g_Map_141726280;
extern "C" Map g_Map_1417264F0;
extern "C" Map g_Map_141726CA0;
extern "C" Map g_Map_141726CE0;
extern "C" Map g_Map_141726D20;
extern "C" Map g_Map_1417271B0;
extern "C" Map g_Map_1417272E0;
extern "C" Map g_Map_141727A10;
extern "C" Map g_Map_141727BE0;
extern "C" Map g_Map_14172ADC0;
extern "C" Map g_Map_14172B000;
extern "C" Map g_Map_14172B080;
extern "C" Map g_Map_14172B310;
extern "C" Map g_Map_14172B390;
extern "C" Map g_Map_14172B490;
extern "C" Map g_Map_14172B6D0;
extern "C" Map g_Map_14172B710;
extern "C" Map g_Map_14172B860;
extern "C" Map g_Map_14172BAA0;
extern "C" Map g_Map_14172BAE0;
}
using namespace BaseNPCData;

// @decomp va=0x140ea5940 symbol=GetBaseNPCDataMap status=cleaned name=GetBaseNPCDataMap subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Map* GetBaseNPCDataMap(void* entity)
{
    static Names names("CAI_BaseNPC");
    g_Map_14172AF80.parent = &g_Map_141727920;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "CAI_DefMovementSink", 0x5960, 0, 0, nullptr, nullptr, nullptr, nullptr, 8, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "IAI_BehaviorBridge", 0x5968, 0, 0, nullptr, nullptr, nullptr, nullptr, 8, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_threadedPostProcessJob", 0x5970, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bDoPostProcess", 0x5974, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bCustomEnemySearch", 0x5975, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bPlayerSpottable", 0x5976, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bAddedToSpottableList", 0x5977, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pPrevSchedule", 0x5978, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pSchedule", 0x5980, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_defaultScriptScheduleID", 0x5988, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_ScheduleState", 0x5990, 1, 2, nullptr, nullptr, nullptr, &g_Map_141727A10, 48, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_failSchedule", 0x59c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bDoPostRestoreRefindPath", 0x59c4, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bDoScheduleChangeSignal", 0x59c5, 1, 6, "doScheduleChangeSignal", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_spawned", 0x59c6, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bUsingStandardThinkTime", 0x59c7, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flLastRealThinkTime", 0x59c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flLastThinkDuration", 0x59cc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iTickBlocked", 0x59d0, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_dangerousClusterConditionAllowedAtTime", 0x59d4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_poseAim_Pitch", 0x59d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_poseAim_Yaw", 0x59dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_poseMove_Yaw", 0x59e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_poseMove_Lean", 0x59e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_offsetOfCurrentAimFromDesiredAim_Cos", 0x59e8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_haveDesiredAimDir", 0x59ec, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_sequenceHasAimEvent", 0x59ed, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_sequenceHasAimPoseParams", 0x59ee, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_lastAimSequence", 0x59f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_missPlayerLastWindow", 0x59f4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_missPlayerLastOffset", 0x59f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pPrimaryBehavior", 0x5a08, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_Behaviors", 0x5a10, 1, 0, nullptr, nullptr, nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bCalledBehaviorSelectSchedule", 0x5a30, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_Conditions", 0x5a34, 1, 0, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_CustomInterruptConditions", 0x5a40, 1, 0, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bForceConditionsGather", 0x5a4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bConditionsGathered", 0x5a4d, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bInterruptableByScript", 0x5a4e, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_movingGroundEnt", 0x5a50, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_groundRelativePos", 0x5a54, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_groundRelativeAngles", 0x5a60, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_NPCState", 0x5a6c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_NPCPrevState", 0x5a70, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_lastSchedSelectorState", 0x5a74, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flLastSchedSelectChangeTime", 0x5a78, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flLastStateChangeTime", 0x5a7c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_thinkInterval", 0x5a80, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_IdealNPCState", 0x5a84, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_Efficiency", 0x5a88, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_MoveEfficiency", 0x5a8c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flNextDecisionTime", 0x5a90, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 7, "m_searchPathID", 0x5a94, 1, 2, nullptr, nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bDefenseActive", 0x5a96, 1, 6, "defenseActive", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bAlwaysAlert", 0x5a97, 1, 6, "alwaysalert", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_scriptedAnimForceInterrupt", 0x5a98, 1, 6, "scriptedAnimForceInterrupt", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bWakeSquad", 0x5a99, 1, 6, "wakesquad", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flWakeRadius", 0x5a9c, 1, 6, "wakeradius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 17, "m_nWakeTick", 0x5aa0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_SleepState", 0x5aa4, 1, 6, "sleepstate", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_SleepFlags", 0x5aa8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_translatedActivity", 0x5aac, 1, 2, nullptr, SaveOps(g_Ops_1422E2478), nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_IdealActivity", 0x5ab0, 1, 2, nullptr, g_Ops_1422E2478, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nIdealSequence", 0x5ab4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_IdealTranslatedActivity", 0x5ab8, 1, 2, nullptr, g_Ops_1422E2478, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_IdealWeaponActivity", 0x5abc, 1, 2, nullptr, g_Ops_1422E2478, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_idealSequenceAlreadyResolved", 0x5ac0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_seqFinishedInSolid", 0x5ac4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_prevSeqWeight", 0x5ac8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_activeActModifiers", 0x5ad0, 1, 2, nullptr, g_Ops_1423A37D8, nullptr, nullptr, 80, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_scriptIdleSequence", 0x5b20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_scriptAttackSequence", 0x5b24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_scriptDeathActivity", 0x5b28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_requestSpecialRangeAttack", 0x5b2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_specialRangeAttackCount", 0x5b30, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_aiSettings", 0x5b38, 1, 6, "aiClass", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_aiSettingsIndex", 0x5b40, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_subclass", 0x5b44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_pSenses", 0x5b48, 1, 66, nullptr, nullptr, nullptr, &g_Map_1417271B0, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_pLockedBestSound", 0x5b50, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172ADC0, 40, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_aimDir", 0x5b78, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_aimDirValid", 0x5b84, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_weaponBlockedTimer", 0x5b88, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_weaponBlockedTimeOut", 0x5b8c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_moveDirection", 0x5b90, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hEnemy", 0x5b94, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hEnemySecondary", 0x5b98, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_distToEnemyLKP_AdjustForHeightDiff", 0x5b9c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_distToEnemyLKP", 0x5ba0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_distToEnemyLKPCenterToCenter", 0x5ba4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_updateSquadEnemyQueue", 0x5ba8, 1, 0, nullptr, nullptr, nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_notifyEnemyToSquadTimer", 0x5bc8, 1, 2, nullptr, nullptr, nullptr, &g_Map_141726CA0, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_notifyEnemyToTeamTime", 0x5bd4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_GiveUpOnDeadEnemyTimer", 0x5bd8, 1, 2, nullptr, nullptr, nullptr, &g_Map_141726D20, 16, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_chooseEnemySanityTimer", 0x5be8, 1, 2, nullptr, nullptr, nullptr, &g_Map_141726CE0, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_EnemiesSerialNumber", 0x5bec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_UpdateEnemyPosTimer", 0x5bf0, 1, 2, nullptr, nullptr, nullptr, &g_Map_141726CE0, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_ForceUpdateEnemyPos", 0x5bf4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_afCapability", 0x5bf8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_flags", 0x5bfc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_chanceToHitIsEnabled", 0x5c00, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flMoveWaitFinished", 0x5c04, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_UnreachableEnts", 0x5c08, 1, 2, nullptr, GetUnreachableOps(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_pNavigator", 0x5c28, 1, 66, nullptr, nullptr, nullptr, &g_Map_14172B490, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_pLocalNavigator", 0x5c30, 1, 66, nullptr, nullptr, nullptr, &g_Map_14172B000, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_pPathfinder", 0x5c38, 1, 66, nullptr, nullptr, nullptr, &g_Map_14172BAA0, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_pMoveProbe", 0x5c40, 1, 66, nullptr, nullptr, nullptr, &g_Map_14172B710, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_pMotor", 0x5c48, 1, 66, nullptr, nullptr, nullptr, &g_Map_14172B860, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hGoalEnt", 0x5c50, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flTimeLastMovement", 0x5c54, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_longJumpCheckTime", 0x5c58, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_prevGroundNormal", 0x5c5c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_CheckOnGroundTimer", 0x5c68, 1, 2, nullptr, nullptr, nullptr, &g_Map_141726CE0, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vDefaultLocalEyeOffset", 0x5c6c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flNextEyeLookTime", 0x5c78, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flEyeIntegRate", 0x5c7c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vEyeLookTarget", 0x5c80, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vCurEyeTarget", 0x5c8c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flHeadYaw", 0x5c98, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flHeadPitch", 0x5c9c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_animRefAdjustThinkCount", 0x5ca0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_animRefAdjustPerThink", 0x5ca4, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animRefDidAdjust", 0x5cb0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_animParentedOnPlay", 0x5cb1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_scriptAnimSavedCollisionGroup", 0x5cb4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_scriptAnimSavedFlags", 0x5cb8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_scriptAnimStartPolyRef", 0x5cbc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_enemyChangeScriptCallback", 0x5cc0, 1, 2, nullptr, g_Ops_14238F3F8, nullptr, nullptr, 16, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_pEnemies", 0x5cd0, 1, 66, nullptr, nullptr, nullptr, &g_Map_14172B310, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_afMemory", 0x5cd8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hEnemyOccluder", 0x5cdc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hScriptEnemy", 0x5ce0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hNearestVisibleFriendlyPlayer", 0x5ce4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_lastDamageFlags", 0x5ce8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_lastDamageType", 0x5cec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_strafeDodgeDamage", 0x5cf0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastLightPainTime", 0x5cf4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastHeavyPainTime", 0x5cf8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSumDamage", 0x5cfc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flLastDamageTime", 0x5d00, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flLastSawPlayerTime", 0x5d04, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flLastAttackTime", 0x5d08, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flAlertEventTime", 0x5d0c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flNextRangeAttackSecondary", 0x5d10, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flNextMeleeAllowTime", 0x5d14, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flNextMeleeAltAllowTime", 0x5d18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_meleeComboCount", 0x5d1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bIgnoreUnseenEnemies", 0x5d20, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_ShotRegulator", 0x5d28, 1, 2, nullptr, nullptr, nullptr, &g_Map_141727BE0, 72, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_syncedMelee", 0x5d70, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172BAE0, 96, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pSquad", 0x5dd0, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_SquadName", 0x5dd8, 1, 6, "squadname", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iMySquadSlot", 0x5de0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_squadAssignment", 0x5de4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_squadAssignedRange", 0x5de8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_squadAssignedNodeStartUseTime", 0x5dec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_squadAssignedNode", 0x5df0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_lockedNode", 0x5df4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_currentWeaponBarrel", 0x5df8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bAutoSquad", 0x5dfc, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bDidDeathCleanUp", 0x5dfd, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bOptionalSprint", 0x5dfe, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bClearNodeOnScheduleFail", 0x5dff, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bRunningFromEnemy", 0x5e00, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_runFromEnemyRetry", 0x5e01, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_disableArrivalOnce", 0x5e02, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_pTacticalServices", 0x5e08, 1, 66, nullptr, nullptr, nullptr, &g_Map_1417272E0, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_scriptAimingPrecisionAdjustment", 0x5e10, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flWaitFinished", 0x5e14, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flNextFlinchTime", 0x5e18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flNextCheckFaceEnemyTime", 0x5e1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_moveAndShootOverlay", 0x5e20, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172B390, 32, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_forceShootOverlay", 0x5e40, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_weaponTemporarilySwitchedByAnim", 0x5e41, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_strafeDir", 0x5e42, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_strafeCount", 0x5e44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSavePositionTime", 0x5e48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vSavePosition", 0x5e4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vInterruptSavePosition", 0x5e58, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vLastAutoMoveDelta", 0x5e64, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_autoMoveAdjust_originalSpace", 0x5e70, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vLastPatrolDir", 0x5e7c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_pHintNode", 0x5e88, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_pSafeHintNode", 0x5e90, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_safeHintType", 0x5e94, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDistTooFar", 0x5e98, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDistTooClose", 0x5e9c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_minEngagementDistVsWeak", 0x5ea0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_maxEngagementDistVsWeak", 0x5ea4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_minEngagementDistVsStrong", 0x5ea8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_maxEngagementDistVsStrong", 0x5eac, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_dangerousAreaRadius", 0x5eb0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_maxEnemyDistOverride", 0x5eb4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_maxEnemyDistHeavyArmorOverride", 0x5eb8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_minEnemyDist", 0x5ebc, 1, 6, "minEnemyDist", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_disengageEnemyDist", 0x5ec0, 1, 6, "disengageEnemyDist", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_spawnEquipment[0]", 0x5ec8, 1, 6, "additionalequipment", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_spawnEquipment[1]", 0x5ed0, 1, 6, "secondaryWeaponName", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_grenadeWeapon", 0x5ed8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_grenadeWeaponName", 0x5ee0, 1, 6, "grenadeWeaponName", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_lastValidGrenadeThrowOrigin", 0x5ee8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_throwGrenadeAllowedTime", 0x5ef4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_rangeAttackTwitchAllowedTime", 0x5ef8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_smartAmmoLockTime", 0x5efc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_smartAmmoLocks", 0x5f00, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_smartAmmoWeapon", 0x5f04, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_meleeWeapon", 0x5f08, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_reactFriendlyChance", 0x5f0c, 1, 6, "reactFriendlyChance", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_reactBulletChance", 0x5f10, 1, 6, "reactBulletChance", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_reactChance", 0x5f14, 1, 6, "reactChance", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lastReactTime", 0x5f18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_dangerousAreaReactionTime", 0x5f1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_MovementCollisionGroup", 0x5f20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_moveDeflectionSearchRadius", 0x5f24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_moveDeflectionDebounceExpireTime", 0x5f28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "shootingCover", 0x5f30, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172B6D0, 168, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_battleLocation", 0x5fd8, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172B080, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnDamaged", 0x5fe0, 1, 22, "OnDamaged", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnFoundEnemy", 0x6008, 1, 22, "OnFoundEnemy", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnSeeEnemy", 0x6030, 1, 22, "OnSeeEnemy", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnCantSeeEnemy", 0x6058, 1, 22, "OnCantSeeEnemy", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnNoticePotentialEnemy", 0x6080, 1, 22, "OnNoticePotentialEnemy", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnGainEnemyLOS", 0x60a8, 1, 22, "OnGainEnemyLOS", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnLostEnemyLOS", 0x60d0, 1, 22, "OnLostEnemyLOS", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnLostEnemy", 0x60f8, 1, 22, "OnLostEnemy", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnFoundPlayer", 0x6120, 1, 22, "OnFoundPlayer", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnLostPlayerLOS", 0x6148, 1, 22, "OnLostPlayerLOS", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnLostPlayer", 0x6170, 1, 22, "OnLostPlayer", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnHearPlayer", 0x6198, 1, 22, "OnHearPlayer", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnHearCombat", 0x61c0, 1, 22, "OnHearCombat", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnSleep", 0x61e8, 1, 22, "OnSleep", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnWake", 0x6210, 1, 22, "OnWake", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnStateChange", 0x6238, 1, 22, "OnStateChange", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnFailedToPath", 0x6260, 1, 22, "OnFailedToPath", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnEnterGoalRadius", 0x6288, 1, 22, "OnEnterGoalRadius", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnFinishedAssault", 0x62b0, 1, 22, "OnFinishedAssault", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnSawCorpse", 0x62d8, 1, 22, "OnSawCorpse", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnGiveWeapon", 0x6300, 1, 22, "OnGiveWeapon", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnTakeWeapon", 0x6328, 1, 22, "OnTakeWeapon", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnSpecialAttack", 0x6350, 1, 22, "OnSpecialAttack", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnScheduleChange", 0x6378, 1, 22, "OnScheduleChange", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnSyncedMeleeBegin", 0x63a0, 1, 22, "OnSyncedMeleeBegin", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_queuedOutput", 0x63c8, 1, 0, nullptr, nullptr, nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pInitializedPhysicsObject", 0x63e8, 1, 2, nullptr, PhysicsOps_140BD5DF0(1), nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_fIsUsingSmallHull", 0x63f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bHadMovingGround", 0x63f1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bCheckContacts", 0x63f2, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bAllowShoot", 0x63f3, 1, 6, "allowShoot", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bActiveForSmartAmmo", 0x63f4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bEnemyValidSmartAmmoTarget", 0x63f5, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bAllowBlockBullets", 0x63f6, 1, 6, "allowBlockBullets", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_blockingBullets", 0x63f7, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_reactingSurprisedReason", 0x63f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_desireCrouch", 0x63fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_isCrouching", 0x63fd, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bAutoMovementBlocked", 0x63fe, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bAllowPushDuringAnim", 0x63ff, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_desireStandOverrideExpireTime", 0x6400, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_schedSelectorHistory", 0x6408, 1, 0, nullptr, nullptr, nullptr, nullptr, 40, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_behaviorSelectorID", 0x6430, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_failText", 0x6438, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_interruptText", 0x6440, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_failedSchedule", 0x6448, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_interuptSchedule", 0x6450, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_debugSchedSelectorName", 0x6458, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastTaskTextMsgTime", 0x6460, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flAccuracyMultiplier", 0x6464, 1, 6, "AccuracyMultiplier", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flAccuracyMultiplierForEnemy", 0x6468, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_LastMissFastPlayerTime", 0x646c, 1, 6, "lastMissFastPlayerTime", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_LastSuppressionTime", 0x6470, 1, 6, "lastSuppressionTime", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_LastShootAccuracy", 0x6474, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_TotalShots", 0x6478, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_TotalHits", 0x647c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flSoundWaitTime", 0x6480, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nSoundPriority", 0x6484, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastTauntTime", 0x6488, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_freezeTime", 0x648c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_freezeCycle", 0x6490, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_freezePlaybackRate", 0x6494, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_prevShieldHealth", 0x6498, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_healthEvalMultiplier", 0x649c, 1, 6, "healthEvalMultiplier", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_aiMovementSpeed", 0x64a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_aiSprinting", 0x64a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_aiNetworkFlags", 0x64a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_isHologram", 0x64ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_fireteamSlotIndex", 0x64b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_statusEffectsTimedNPCNV", 0x64b8, 3, 2, nullptr, nullptr, nullptr, &g_Map_1417264F0, 24, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_statusEffectsEndlessNPCNV", 0x6500, 6, 2, nullptr, nullptr, nullptr, &g_Map_141726280, 16, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_title", 0x6560, 32, 2, nullptr, nullptr, nullptr, nullptr, 32, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_tethered", 0x6580, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 4, "m_localGravityRotation", 0x6584, 1, 2, nullptr, nullptr, nullptr, nullptr, 16, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 24, "m_localGravityToWorldTransform", 0x6594, 1, 2, nullptr, nullptr, nullptr, nullptr, 48, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nAITraceMask", 0x65c4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flBoostSpeed", 0x65c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_blockPeriodStartTime", 0x65cc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_blockBulletCount", 0x65d0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_dodgePeriodStartTime", 0x65d4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastDodgeTime", 0x65d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_dodgeCount", 0x65dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_dodgeProjectile", 0x65e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_dodgeFromPos", 0x65e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_dangerousArea", 0x65f0, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_dangerousAreaDebounceExpireTime", 0x65f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_fallingState", 0x65fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_grappled", 0x65fd, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_grappleEndFloating", 0x65fe, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_grappleRestoreMoveType", 0x6600, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_threadRandom", 0x6608, 1, 0, nullptr, nullptr, nullptr, nullptr, 64, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputDelete", 0x0, 1, 8, "Delete", nullptr, Input_140C94D20 },
        { 2, "InputSetSquad", 0x0, 1, 8, "SetSquad", nullptr, Input_140EB90B0 },
        { 0, "InputWake", 0x0, 1, 8, "Wake", nullptr, Input_140EB9120 },
        { 2, "InputForgetEntity", 0x0, 1, 8, "ForgetEntity", nullptr, Input_140EB91D0 },
        { 0, "InputBreak", 0x0, 1, 8, "Break", nullptr, Input_140EBBC20 },
        { 2, "InputEnableAimAssist", 0x0, 1, 8, "EnableAimAssist", nullptr, Input_140EB92E0 },
        { 2, "InputDisableAimAssist", 0x0, 1, 8, "DisableAimAssist", nullptr, Input_140EB9290 },
        { 1, "InputSetMoveSpeedScale", 0x0, 1, 8, "SetMoveSpeedScale", nullptr, Input_140EB9330 },
        { 0, names.Get("CallNPCThink"), 0x0, 1, 32, nullptr, nullptr, Input_140E8C560 },
        { 0, names.Get("NPCInitThink"), 0x0, 1, 32, nullptr, nullptr, Input_140E99CE0 },
    };
    g_Map_14172AF80.count = 318;
    g_Map_14172AF80.fields = fields + 1;
    return &g_Map_14172AF80;
}
} // namespace src_u1

// --- Merged from an1_job_large.cpp ---
namespace src_u2 {
// Server AI schedule NPC job.


namespace
{
struct Base
{
    char data[0x40];
};

struct IConVar
{
    void* methods;
};

struct ConVar : Base, IConVar
{
    char data[0x24];
    int value;
};

struct CvarSystem
{
    using Find = ConVar* (*)(CvarSystem*, const char*);
    Find* methods;
};

extern "C" CvarSystem* g_Cvars_14D40B348;
extern "C" ConVar g_EmptyCvar_141F0A360;
extern "C" bool g_WarnMissing_1427D7D3F;

struct ConVarRef
{
    IConVar* object;
    ConVar* variable;

    explicit ConVarRef(const char* name)
    {
        ConVar* found = g_Cvars_14D40B348
            ? g_Cvars_14D40B348->methods[16](g_Cvars_14D40B348, name)
            : &g_EmptyCvar_141F0A360;
        object = found;
        if (!object)
            object = static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
        if (object == static_cast<IConVar*>(&g_EmptyCvar_141F0A360) && (g_Cvars_14D40B348 || g_WarnMissing_1427D7D3F))
            g_WarnMissing_1427D7D3F = false;
    }
};

struct NPC
{
    byte pad[0x5970];
    unsigned job;
    bool pending;
    byte pad2[0x5bf8 - 0x5975];
    unsigned capabilities;
};
struct Job
{
    NPC* context;
    void (*callback)(NPC*);
    byte queue, flags;
    u16 reserved;
    u32 count, start, end;
    u64 state;
    void* next;
    byte pad[16];
};
extern "C" Job g_Jobs_167EE3E00[];
extern "C" byte g_Queue_14D40B3FC;
extern "C" ConVar* g_Async_1427C00C8;
extern "C" unsigned AllocateJob_14045CDF0();
extern "C" void QueueJob_14045A9D0(byte, unsigned);
extern "C" void SignalQueue_14045A700(byte, int);
extern "C" void Prepare_140CCB7C0(NPC*);
extern "C" void RunJob_140E8AEF0(NPC*);
}

// @decomp va=0x140e8af60 symbol=ScheduleNPCJob_140E8AF60 status=cleaned name=ScheduleNPCJob subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ScheduleNPCJob_140E8AF60(NPC* npc)
{
    npc->pending = true;
    if (!(npc->capabilities & 0x200400))
        return;

    static ConVarRef singleCore("sv_single_core_dedi");
    if (!singleCore.variable->value && g_Async_1427C00C8->value)
    {
        Prepare_140CCB7C0(npc);
        byte queue = g_Queue_14D40B3FC;
        unsigned index = AllocateJob_14045CDF0();
        Job& job = g_Jobs_167EE3E00[index];
        job.context = npc;
        job.callback = RunJob_140E8AEF0;
        job.queue = queue;
        job.flags = 0;
        job.reserved = 0;
        job.count = 1;
        job.start = 0;
        job.end = 0;
        job.next = nullptr;
        unsigned serial = unsigned(job.state >> 32);
        _ReadWriteBarrier();
        QueueJob_14045A9D0(queue, index);
        SignalQueue_14045A700(queue, 1);
        npc->job = (serial & 0xfffff000) | index | 0x3000;
    }
}
} // namespace src_u2
