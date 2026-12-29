// @decomp-remove-flags /GT
// @decomp-flags /GA
// CGameUI typedescription datamap registration for player input outputs and state.
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>

namespace EntityFields_140D5FEB0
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
extern "C" Map g_Map_141728930;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140D618C0();
extern "C" void Input_140D623B0();
extern "C" void CleanupMap_141285A30();

struct Registration
{
    Registration() { atexit(CleanupMap_141285A30); }
};
}
using namespace EntityFields_140D5FEB0;

// @decomp va=0x140d5feb0 symbol=GetGameUIDataMap status=cleaned name=CGameUI::GetDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetGameUIDataMap(void* entity)
{
    static Registration registration;
    g_Map_141728930.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flFieldOfView", 0xb10, 1, 6, "FieldOfView", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hSaveWeapon", 0xb14, 3, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputDeactivate", 0x0, 1, 8, "Deactivate", nullptr, Input_140D618C0, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "InputActivate", 0x0, 1, 8, "Activate", nullptr, Input_140D623B0, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_playerOn", 0xb20, 1, 22, "PlayerOn", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_playerOff", 0xb48, 1, 22, "PlayerOff", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedMoveLeft", 0xb70, 1, 22, "PressedMoveLeft", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedMoveRight", 0xb98, 1, 22, "PressedMoveRight", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedForward", 0xbc0, 1, 22, "PressedForward", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedBack", 0xbe8, 1, 22, "PressedBack", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedAttack", 0xc10, 1, 22, "PressedAttack", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedJump", 0xc38, 1, 22, "PressedJump", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedUse", 0xc60, 1, 22, "PressedUse", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedReload", 0xc88, 1, 22, "PressedReload", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedUseAndReload", 0xcb0, 1, 22, "PressedUseAndReload", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedSpeed", 0xcd8, 1, 22, "PressedSpeed", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedZoom", 0xd00, 1, 22, "PressedZoom", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedOffhand0", 0xd28, 1, 22, "PressedOffhand0", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedOffhand1", 0xd50, 1, 22, "PressedOffhand1", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedOffhand2", 0xd78, 1, 22, "PressedOffhand2", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedOffhand3", 0xda0, 1, 22, "PressedOffhand3", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedOffhand4", 0xdc8, 1, 22, "PressedOffhand4", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedDuck", 0xdf0, 1, 22, "PressedDuck", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedWeaponCycle", 0xe18, 1, 22, "PressedWeaponCycle", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pressedPauseMenu", 0xe40, 1, 22, "PressedPauseMenu", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedMoveLeft", 0xe68, 1, 22, "UnpressedMoveLeft", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedMoveRight", 0xe90, 1, 22, "UnpressedMoveRight", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedForward", 0xeb8, 1, 22, "UnpressedForward", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedBack", 0xee0, 1, 22, "UnpressedBack", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedAttack", 0xf08, 1, 22, "UnpressedAttack", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedJump", 0xf30, 1, 22, "UnpressedJump", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedUse", 0xf58, 1, 22, "UnpressedUse", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedReload", 0xf80, 1, 22, "UnpressedReload", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedUseAndReload", 0xfa8, 1, 22, "UnpressedUseAndReload", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedSpeed", 0xfd0, 1, 22, "UnpressedSpeed", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedZoom", 0xff8, 1, 22, "UnpressedZoom", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedOffhand0", 0x1020, 1, 22, "UnpressedOffhand1", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedOffhand1", 0x1048, 1, 22, "UnpressedOffhand1", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedOffhand2", 0x1070, 1, 22, "UnpressedOffhand2", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedOffhand3", 0x1098, 1, 22, "UnpressedOffhand3", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedOffhand4", 0x10c0, 1, 22, "UnpressedOffhand4", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedDuck", 0x10e8, 1, 22, "UnpressedDuck", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedWeaponCycle", 0x1110, 1, 22, "UnpressedWeaponCycle", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_unpressedPauseMenu", 0x1138, 1, 22, "UnpressedPauseMenu", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_xaxis", 0x1160, 1, 22, "XAxis", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_yaxis", 0x1188, 1, 22, "YAxis", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_attackaxis", 0x11b0, 1, 22, "AttackAxis", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bForceUpdate", 0x11d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nLastButtonState", 0x11dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_player", 0x11e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141728930.count = 50;
    g_Map_141728930.fields = fields + 1;
    return &g_Map_141728930;
}
