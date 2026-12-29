// Server CEnvSoundscape datamap field registration.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140E07140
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
extern "C" Map g_Map_141729E70;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140E07EE0();
extern "C" void Input_140E07F00();
extern "C" void Input_140E07F20();
extern "C" void CleanupMap_141287120();

struct Registration
{
    Registration() { atexit(CleanupMap_141287120); }
};
}
using namespace EntityFields_140E07140;

// @decomp va=0x140e07140 symbol=GetCEnvSoundscapeDataMap status=cleaned name=GetCEnvSoundscapeDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCEnvSoundscapeDataMap(void* entity)
{
    static Registration registration;
    g_Map_141729E70.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPlay", 0xb10, 1, 22, "OnPlay", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flRadius", 0xb38, 1, 6, "radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_soundscapeName", 0xb40, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_soundscapeIndex", 0xb48, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_soundscapeEntityId", 0xb4c, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_positionNames[0]", 0xb50, 1, 6, "position0", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_positionNames[1]", 0xb58, 1, 6, "position1", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_positionNames[2]", 0xb60, 1, 6, "position2", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_positionNames[3]", 0xb68, 1, 6, "position3", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_positionNames[4]", 0xb70, 1, 6, "position4", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_positionNames[5]", 0xb78, 1, 6, "position5", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_positionNames[6]", 0xb80, 1, 6, "position6", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_positionNames[7]", 0xb88, 1, 6, "position7", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hProxySoundscape", 0xb90, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bRequireLOS", 0xb94, 1, 6, "requireLOS", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bDisabled", 0xb95, 1, 6, "StartDisabled", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputEnable", 0x0, 1, 8, "Enable", nullptr, Input_140E07EE0 },
        { 0, "InputDisable", 0x0, 1, 8, "Disable", nullptr, Input_140E07F00 },
        { 0, "InputToggleEnabled", 0x0, 1, 8, "ToggleEnabled", nullptr, Input_140E07F20 },
    };
    g_Map_141729E70.count = 19;
    g_Map_141729E70.fields = fields + 1;
    return &g_Map_141729E70;
}
