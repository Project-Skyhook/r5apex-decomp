// @decomp-remove-flags /GT
// @decomp-flags /GA
// Server AI follow entity datamap and save/restore field descriptor initialization.
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140EE1790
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
extern "C" Map g_Map_141726CE0;
extern "C" Map g_Map_141726D20;
extern "C" Map g_Map_141726D60;
extern "C" Map g_Map_141726DA0;
extern "C" Map g_Map_141727320;
extern "C" Map g_Map_14172B290;
extern "C" Map g_Map_14172B3D0;
extern "C" Map g_Map_14172B8E0;
extern "C" Map g_Map_14172BE20;
extern "C" byte g_SaveOps_1422E2478[];
extern "C" void CleanupMap_141290C90();

struct Registration
{
    Registration() { atexit(CleanupMap_141290C90); }
};
}
using namespace EntityFields_140EE1790;

// @decomp va=0x140ee1790 symbol=GetFollowDataMap status=cleaned name=GetFollowDataMap subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Map* GetFollowDataMap(void* entity)
{
    static Registration registration;
    g_Map_14172BE20.parent = &g_Map_14172B8E0;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hFollowTarget", 0x50, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_FollowNavGoal", 0x54, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172B290, 40, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flTimeUpdatedFollowPosition", 0x7c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flTimeFollowTargetVisible", 0x80, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_TargetMonitor", 0x84, 1, 2, nullptr, nullptr, nullptr, &g_Map_141727320, 24, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bTargetUnreachable", 0x9c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bOffsetPosNotValid", 0x9d, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bNavBlockedSkipFollowBehavior", 0x9e, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vFollowMoveAnchor", 0xa0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_successfulFollowTargetMonitorSerialNumber", 0xac, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_successfulFollowMonitorMyPosition", 0xb0, 1, 2, nullptr, nullptr, nullptr, &g_Map_141727320, 24, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_retryCoverTime", 0xc8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_FollowDelay", 0xcc, 1, 2, nullptr, nullptr, nullptr, &g_Map_141726D20, 16, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_RepathOnFollowTimer", 0xdc, 1, 2, nullptr, nullptr, nullptr, &g_Map_141726CE0, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_CurrentFollowActivity", 0xe0, 1, 2, nullptr, SaveOps(g_SaveOps_1422E2478), nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_TimeBlockUseWaitPoint", 0xe4, 1, 2, nullptr, nullptr, nullptr, &g_Map_141726D60, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_TimeCheckForWaitPoint", 0xf0, 1, 2, nullptr, nullptr, nullptr, &g_Map_141726DA0, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_pInterruptWaitPoint", 0xf8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_TimeBeforeSpreadFacing", 0x100, 1, 2, nullptr, nullptr, nullptr, &g_Map_141726D60, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_TimeNextSpreadFacing", 0x10c, 1, 2, nullptr, nullptr, nullptr, &g_Map_141726D60, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_hFollowManagerInfo", 0x118, 1, 0, nullptr, nullptr, nullptr, nullptr, 16, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_followParams", 0x128, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172B3D0, 16, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172BE20.count = 22;
    g_Map_14172BE20.fields = fields + 1;
    return &g_Map_14172BE20;
}
