// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140F2B8D0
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

extern "C" Map g_Map_14172AF40;
extern "C" Map g_Map_14172BAA0;
extern "C" byte g_ClusterOpsTable_141595920[];
extern "C" void CleanupMap_141291670();

struct Registration
{
    Registration() { atexit(CleanupMap_141291670); }
};

struct ClusterOps
{
    byte* table;
    ClusterOps() { _WriteBarrier(); table = g_ClusterOpsTable_141595920; }
};

static FORCEINLINE void* GetClusterOps()
{
    static ClusterOps ops;
    return &ops;
}
}
using namespace EntityFields_140F2B8D0;


// @decomp va=0x140f2b8d0 symbol=GetPathfinderDataMap_140F2B8D0 status=cleaned name=GetPathfinderDataMap subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Map* GetPathfinderDataMap_140F2B8D0()
{
    static Registration registration;
    g_Map_14172BAA0.parent = &g_Map_14172AF40;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_TriDebugOverlay", 0x10, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flLimitDistFactor", 0x18, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flLastStaleLinkCheckTime", 0x1c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_bIgnoreStaleLinks", 0x20, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pNetwork", 0x28, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_navQuery", 0x30, 1, 0, nullptr, nullptr, nullptr, nullptr, 96, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_navFilter", 0x90, 1, 0, nullptr, nullptr, nullptr, nullptr, 136, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_useClusterExclusions", 0x118, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_clusterPathMaxDetourBase", 0x11c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_clusterPathMaxDetourMultiplier", 0x120, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_excludedClusterNodes", 0x128, 1, 2, nullptr, GetClusterOps(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },

        { 11, "m_excludedClusterLinks", 0x148, 1, 2, nullptr, GetClusterOps(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pClusterPath", 0x168, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pClusterNoExclusionPath", 0x170, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_buildFlags", 0x178, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_failReason", 0x17c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172BAA0.count = 16;
    g_Map_14172BAA0.fields = fields + 1;
    return &g_Map_14172BAA0;
}

