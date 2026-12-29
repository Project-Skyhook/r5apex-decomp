// Server AISquad datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140CA3810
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

extern "C" byte g_OpsTable_14150FB18[];
struct EnemyInfoOps
{
    void* methods;
    EnemyInfoOps() { _ReadWriteBarrier(); methods = g_OpsTable_14150FB18; }
};
static FORCEINLINE void* GetEnemyInfoOps()
{
    static EnemyInfoOps ops;
    return &ops;
}

extern "C" Map g_Map_141727730;
extern "C" void CleanupMap_1412809E0();

extern "C" Map g_Map_141727580;
struct Registration
{
    Registration() { atexit(CleanupMap_1412809E0); }
};
}
using namespace EntityFields_140CA3810;

// @decomp va=0x140ca3810 symbol=GetAISquadDataMap status=cleaned name=GetAISquadDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetAISquadDataMap(void* entity)
{
    static Registration registration;
    g_Map_141727730.parent = nullptr;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pNextSquad", 0x0, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_Name", 0x8, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_SquadMembers", 0x10, 1, 0, nullptr, nullptr, nullptr, nullptr, 72, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_membersSorted", 0x58, 1, 0, nullptr, nullptr, nullptr, nullptr, 72, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_memberSortPos", 0xa0, 1, 0, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_memberSortTime", 0xac, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_useShortestPathThresholdSqr", 0xb0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_useShortestPathPercent", 0xb4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flSquadSoundWaitTime", 0xb8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nSquadSoundPriority", 0xbc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hSquadInflictor", 0xc0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_squadEnemy", 0xc4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_squadEnemyUpdateTime", 0xc8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_squadEnemySeeTime", 0xcc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_investigatePos", 0xd0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_centroid", 0xdc, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_centroidTime", 0xe8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_attackPathAssignPos", 0xec, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_attackPathAssignCluster", 0xf8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_nextThinkTime", 0xfc, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_slotTimers", 0x100, 2, 2, nullptr, nullptr, nullptr, &g_Map_141727580, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_squadHealthInteruptThreshold", 0x110, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_squadModifierFlags", 0x114, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_mutex", 0x118, 1, 0, nullptr, nullptr, nullptr, nullptr, 40, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pLastFoundEnemyInfo", 0x140, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_EnemyInfos", 0x148, 1, 2, nullptr, GetEnemyInfoOps(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flEnemyInfoCleanupTime", 0x168, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_squadMemberDeathTime", 0x16c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_squadPathData", 0x170, 1, 0, nullptr, nullptr, nullptr, nullptr, 16, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_squadMode", 0x180, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141727730.count = 30;
    g_Map_141727730.fields = fields + 1;
    return &g_Map_141727730;
}
