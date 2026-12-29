// Server CBaseTrigger datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140E24930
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
extern "C" Map g_Map_14172AE80;
extern "C" Map g_Map_14172AEC0;
extern "C" void* Ops_140D10520();
extern "C" byte g_SaveOps_14238CE08[];
extern "C" byte g_SaveOps_14238F3F8[];
extern "C" void Input_1404AE3C4();
extern "C" void Input_1404AE3D0();
extern "C" void Input_1404AE3DC();
extern "C" void Input_1404E1C9C();
extern "C" void Input_1406BD854();
extern "C" void Input_140D88B64();
extern "C" void CleanupMap_141288450();

struct Registration
{
    Registration() { atexit(CleanupMap_141288450); }
};
}
using namespace EntityFields_140E24930;

// @decomp va=0x140e24930 symbol=GetCBaseTriggerDataMap status=cleaned name=GetCBaseTriggerDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCBaseTriggerDataMap(void* entity)
{
    static Registration registration;
    g_Map_14172AE80.parent = &g_Map_14172AEC0;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bDisabled", 0xb90, 1, 6, "StartDisabled", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnStartTouch", 0xb98, 1, 22, "OnStartTouch", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnStartTouchAll", 0xbc0, 1, 22, "OnStartTouchAll", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnEndTouch", 0xbe8, 1, 22, "OnEndTouch", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnEndTouchAll", 0xc10, 1, 22, "OnEndTouchAll", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnTouching", 0xc38, 1, 22, "OnTouching", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnNotTouching", 0xc60, 1, 22, "OnNotTouching", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_hTouchingEntities", 0xc88, 1, 2, nullptr, Ops_140D10520(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bClientSidePredicted", 0xca8, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputEnable", 0x0, 1, 8, "Enable", nullptr, Input_1404AE3C4 },
        { 0, "InputDisable", 0x0, 1, 8, "Disable", nullptr, Input_140D88B64 },
        { 0, "InputToggle", 0x0, 1, 8, "Toggle", nullptr, Input_1404AE3D0 },
        { 0, "InputTouchTest", 0x0, 1, 8, "TouchTest", nullptr, Input_1406BD854 },
        { 0, "InputStartTouch", 0x0, 1, 8, "StartTouch", nullptr, Input_1404AE3DC },
        { 0, "InputEndTouch", 0x0, 1, 8, "EndTouch", nullptr, Input_1404E1C9C },
        { 6, "m_triggerFilterUseNew", 0xca9, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_triggerFilterNpcFlip", 0xcaa, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 29, "m_triggerFilterMask", 0xcb0, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_enterCallback", 0xcb8, 1, 2, nullptr, g_SaveOps_14238F3F8, nullptr, nullptr, 16, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_leaveCallback", 0xcc8, 1, 2, nullptr, g_SaveOps_14238F3F8, nullptr, nullptr, 16, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172AE80.count = 20;
    g_Map_14172AE80.fields = fields + 1;
    return &g_Map_14172AE80;
}
