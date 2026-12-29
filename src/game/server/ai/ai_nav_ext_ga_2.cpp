// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

// --- Merged from an1_melee_datamap_large.cpp ---
namespace src_u0 {
// Server AI PressToInitiate datamap field registration.

namespace EntityFields_140EA5650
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
extern "C" Map g_Map_14172BAE0;
extern "C" void CleanupMap_141290860();

struct Registration
{
    Registration() { atexit(CleanupMap_141290860); }
};
}
using namespace EntityFields_140EA5650;

// @decomp va=0x140ea5650 symbol=GetPressToInitiateDataMap status=cleaned name=GetPressToInitiateDataMap subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Map* GetPressToInitiateDataMap(void* entity)
{
    static Registration registration;
    g_Map_14172BAE0.parent = nullptr;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "desiredMelee", 0x0, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "additionalYaw", 0x8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "meleePartner", 0xc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "ragdollOnInterrupt", 0x10, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "continueAnimToFinish", 0x11, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "debouncedMelees", 0x18, 1, 2, nullptr, GetListOps(), nullptr, nullptr, 48, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "pressToInitiate_debounceExpireTime", 0x48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "pressToInitiate_pos", 0x4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "pressToInitiate_dist", 0x58, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172BAE0.count = 9;
    g_Map_14172BAE0.fields = fields + 1;
    return &g_Map_14172BAE0;
}
} // namespace src_u0

// --- Merged from an2_behavior_base_datamap_large.cpp ---
namespace src_u1 {
// Server AI BehaviorBase datamap field registration.

namespace EntityFields_140EDDB00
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
extern "C" Map g_Map_14172B8E0;
extern "C" byte g_ChannelOpsTable_141599538[];
extern "C" void CleanupMap_1412909D0();

struct Registration
{
    Registration() { atexit(CleanupMap_1412909D0); }
};

struct ChannelOps
{
    byte* table;
    ChannelOps() { _ReadWriteBarrier(); table = g_ChannelOpsTable_141599538; }
};

static FORCEINLINE void* GetChannelOps()
{
    _ReadWriteBarrier();
    static ChannelOps ops;
    return &ops;
}
}
using namespace EntityFields_140EDDB00;

// @decomp va=0x140eddb00 symbol=GetBehaviorBaseDataMap status=cleaned name=GetBehaviorBaseDataMap subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Map* GetBehaviorBaseDataMap(void* entity)
{
    static Registration registration;
    g_Map_14172B8E0.parent = &g_Map_14172AF40;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "IAI_BehaviorBridge", 0x10, 0, 0, nullptr, nullptr, nullptr, nullptr, 8, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_ScheduleChannels", 0x18, 1, 2, nullptr, GetChannelOps(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_fOverrode", 0x38, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_pBackBridge", 0x40, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bAllocated", 0x48, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bBehaviorEnabled", 0x49, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_behaviorType", 0x4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172B8E0.count = 7;
    g_Map_14172B8E0.fields = fields + 1;
    return &g_Map_14172B8E0;
}
} // namespace src_u1
