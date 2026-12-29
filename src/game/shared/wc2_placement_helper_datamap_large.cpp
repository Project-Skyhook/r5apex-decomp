// @decomp-remove-flags /GT
// @decomp-flags /GA
// Source Engine game/shared: GetInfoPlacementHelperDataMap implementation.
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140F80530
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
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172C230;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140F81400();
extern "C" void Input_140F81440();
extern "C" void CleanupMap_141291CB0();

struct Registration
{
    Registration() { atexit(CleanupMap_141291CB0); }
};
}
using namespace EntityFields_140F80530;

// @decomp va=0x140f80530 symbol=GetInfoPlacementHelperDataMap status=cleaned name=GetInfoPlacementHelperDataMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Map* GetInfoPlacementHelperDataMap(void* entity)
{
    static Registration registration;
    g_Map_14172C230.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnObjectPlaced", 0xb10, 1, 22, "OnObjectPlaced", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_ObjectPlacedSize", 0xb38, 1, 22, "OnObjectPlacedSize", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_strTargetProxy", 0xb60, 1, 6, "proxy_name", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_strTargetEntity", 0xb68, 1, 6, "attach_target_name", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flRadius", 0xb70, 1, 6, "radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bSnapToHelperAngles", 0xb74, 1, 6, "snap_to_helper_angles", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bForcePlacement", 0xb75, 1, 6, "force_placement", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bDisabled", 0xb76, 1, 6, "StartDisabled", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flDisableTime", 0xb78, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputEnable", 0, 1, 8, "Enable", nullptr, Input_140F81400 },
        { 0, "InputDisable", 0, 1, 8, "Disable", nullptr, Input_140F81440 },
    };
    g_Map_14172C230.count = 11;
    g_Map_14172C230.fields = fields + 1;
    return &g_Map_14172C230;
}
