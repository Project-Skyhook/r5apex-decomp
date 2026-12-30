// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "vscript/script_registration.h"
#include <intrin.h>
#include <stdlib.h>
#include <string.h>

// --- Merged from sw4_cbasetrigger_datamap_large.cpp ---
namespace src_u0 {
// Server CBaseTrigger datamap field registration.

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
} // namespace src_u0

// --- Merged from sw4_cbreakableprop_datamap_large.cpp ---
namespace src_u1 {
// Server CBreakableProp datamap field registration.

namespace EntityFields_140DF07D0
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141727E50;
extern "C" Map g_Map_141727ED0;
extern "C" Map g_Map_141728E30;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140D8BBC0();
extern "C" void Input_140DF2100();
extern "C" void Input_140DF2A80();
extern "C" void Input_140DF2AE0();
extern "C" void Input_140DF2B10();
extern "C" void Input_140DF2B30();
extern "C" void Input_140DF2C90();
}
using namespace EntityFields_140DF07D0;

// @decomp va=0x140df07d0 symbol=GetCBreakablePropDataMap status=cleaned name=GetCBreakablePropDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCBreakablePropDataMap(char* storage)
{
    static Names names = { "CBreakableProp", 14, nullptr, 0, 0, 0 };
    g_Map_141728E30.parent = &g_Map_141727E50;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "IBreakableWithPropData", 0x11f0, 0, 0, nullptr, nullptr, nullptr, nullptr, 8, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnBreak", 0x11f8, 1, 22, "OnBreak", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnHealthChanged", 0x1220, 1, 22, "OnHealthChanged", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnDamaged", 0x1248, 1, 22, "OnDamaged", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_impactEnergyScale", 0x1270, 1, 14, "physdamagescale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iMinHealthDmg", 0x1274, 1, 6, "minhealthdmg", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iPhysicsMode", 0x1278, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_createTick", 0x127c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flPressureDelay", 0x1280, 1, 6, "PressureDelay", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hBreaker", 0x1284, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_PerformanceMode", 0x1288, 1, 6, "PerformanceMode", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDmgModBullet", 0x128c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDmgModClub", 0x1290, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDmgModExplosive", 0x1294, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDmgModFire", 0x1298, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszPhysicsDamageTableName", 0x12a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszBreakableModel", 0x12a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iBreakableSkin", 0x12b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iBreakableCount", 0x12b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iMaxBreakableSize", 0x12b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszBasePropData", 0x12c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iInteractions", 0x12c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_explodeDamage", 0x12cc, 1, 6, "ExplodeDamage", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_explodeRadius", 0x12d0, 1, 6, "ExplodeRadius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_scriptDamageInfo", 0x12d4, 1, 2, nullptr, nullptr, nullptr, &g_Map_141727ED0, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iNumBreakableChunks", 0x12dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bBlockLOSSetByPropData", 0x12e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bOriginalBlockLOS", 0x12e1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_mpBreakMode", 0x12e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hLastAttacker", 0x12e8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hFlareEnt", 0x12ec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputBreak", 0x0, 1, 8, "Break", nullptr, Input_140DF2A80 },
        { 5, "InputSetHealth", 0x0, 1, 8, "SetHealth", nullptr, Input_140DF2B30 },
        { 5, "InputAddHealth", 0x0, 1, 8, "AddHealth", nullptr, Input_140DF2AE0 },
        { 5, "InputRemoveHealth", 0x0, 1, 8, "RemoveHealth", nullptr, Input_140DF2B10 },
        { 0, "InputBecomeDebris", 0x0, 1, 8, "BecomeDebris", nullptr, Input_140D8BBC0 },
        { 0, names.Get(storage, "BreakThink"), 0x0, 1, 32, nullptr, nullptr, Input_140DF2C90 },
        { 0, names.Get(storage, "BreakablePropTouch"), 0x0, 1, 32, nullptr, nullptr, Input_140DF2100 },
    };
    g_Map_141728E30.count = 38;
    g_Map_141728E30.fields = fields + 1;
    return &g_Map_141728E30;
}
} // namespace src_u1

// --- Merged from sw4_cenvsoundscape_datamap_large.cpp ---
namespace src_u2 {
// Server CEnvSoundscape datamap field registration.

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
} // namespace src_u2

// --- Merged from sw4_cphysicsprop_datamap_large.cpp ---
namespace src_u3 {
// Server CPhysicsProp datamap field registration.

namespace EntityFields_140DFC500
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141728E30;
extern "C" Map g_Map_14172ACC0;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140D8BB50();
extern "C" void Input_140D8BB70();
extern "C" void Input_140DFF030();
extern "C" void Input_140DFF050();
extern "C" void Input_140DFF070();
extern "C" void Input_140DFF640();
}
using namespace EntityFields_140DFC500;

// @decomp va=0x140dfc500 symbol=GetCPhysicsPropDataMap status=cleaned name=GetCPhysicsPropDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCPhysicsPropDataMap(char* storage)
{
    static Names names = { "CPhysicsProp", 12, nullptr, 0, 0, 0 };
    g_Map_14172ACC0.parent = &g_Map_141728E30;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "IMultiplayerPhysics", 0x12f0, 0, 0, nullptr, nullptr, nullptr, nullptr, 8, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_MotionEnabled", 0x12f8, 1, 22, "OnMotionEnabled", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnAwakened", 0x1320, 1, 22, "OnAwakened", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPhysGunPunt", 0x1348, 1, 22, "OnPhysGunPunt", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPhysGunOnlyPickup", 0x1370, 1, 22, "OnPhysGunOnlyPickup", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPlayerPickup", 0x1398, 1, 22, "OnPlayerPickup", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnOutOfWorld", 0x13c0, 1, 22, "OnOutOfWorld", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_massScale", 0x13e8, 1, 6, "massscale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_gravityScale", 0x13ec, 1, 6, "GravityScale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_angularDamping", 0x13f0, 1, 6, "AngularDamping", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_linearDamping", 0x13f4, 1, 6, "LinearDamping", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_inertiaScale", 0x13f8, 1, 6, "inertiascale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_damageType", 0x13fc, 1, 6, "Damagetype", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszOverrideScript", 0x1400, 1, 6, "overridescript", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_damageToEnableMotion", 0x1408, 1, 6, "damagetoenablemotion", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flForceToEnableMotion", 0x140c, 1, 6, "forcetoenablemotion", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bThrownByPlayer", 0x1410, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bFirstCollisionAfterLaunch", 0x1411, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iExploitableByPlayer", 0x1414, 1, 6, "ExploitableByPlayer", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bHasBeenAwakened", 0x1418, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_fNextCheckDisableMotionContactsTime", 0x141c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastRollingCollisionTime", 0x1420, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bAwake", 0x1424, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_ignoresCollisionWithPlayers", 0x1425, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_isRolling", 0x1426, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_networkTableRollSoundId", 0x1428, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fMass", 0x142c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_usingCustomCollisionBounds", 0x1430, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_collisionMins", 0x1434, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_collisionMaxs", 0x1440, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bAllowPortalFunnel", 0x144c, 1, 6, "allowfunnel", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iPhysicsMode", 0x1278, 1, 4, "physicsmode", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputEnableMotion", 0x0, 1, 8, "EnableMotion", nullptr, Input_140DFF070 },
        { 0, "InputDisableMotion", 0x0, 1, 8, "DisableMotion", nullptr, Input_140D8BB50 },
        { 0, "InputWake", 0x0, 1, 8, "Wake", nullptr, Input_140DFF030 },
        { 0, "InputSleep", 0x0, 1, 8, "Sleep", nullptr, Input_140DFF050 },
        { 0, "InputDisableFloating", 0x0, 1, 8, "DisableFloating", nullptr, Input_140D8BB70 },
        { 0, names.Get(storage, "ClearFlagsThink"), 0x0, 1, 32, nullptr, nullptr, Input_140DFF640 },
    };
    g_Map_14172ACC0.count = 38;
    g_Map_14172ACC0.fields = fields + 1;
    return &g_Map_14172ACC0;
}
} // namespace src_u3

// --- Merged from sw4_cteam_datamap_large.cpp ---
namespace src_u4 {
// Server CTeam datamap field registration.

namespace EntityFields_140E12830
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

extern "C" byte g_SpawnTable_141543148[];
extern "C" byte g_PlayerTable_141539E30[];
struct VectorOps
{
    explicit VectorOps(void* table) { (void)__readeflags(); methods = table; }
    void* methods;
};

static FORCEINLINE void* SpawnOps()
{
    (void)__readeflags();
    static VectorOps ops(g_SpawnTable_141543148);
    return &ops;
}

static FORCEINLINE void* PlayerOps()
{
    (void)__readeflags();
    static VectorOps ops(g_PlayerTable_141539E30);
    return &ops;
}

extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172A8E0;
extern "C" byte g_SaveOps_16A3364C0[];
extern "C" byte g_SaveOps_16A338B60[];
extern "C" void CleanupMap_141287570();

struct Registration
{
    Registration() { atexit(CleanupMap_141287570); }
};
}
using namespace EntityFields_140E12830;

// @decomp va=0x140e12830 symbol=GetCTeamDataMap status=cleaned name=GetCTeamDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCTeamDataMap(void* entity)
{
    static Registration registration;
    g_Map_14172A8E0.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_aSpawnPoints", 0xb10, 1, 2, nullptr, SpawnOps(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_aPlayers", 0xb30, 1, 2, nullptr, PlayerOps(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_matchmakingParamsAsInt", 0xb50, 5, 2, nullptr, nullptr, nullptr, nullptr, 20, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_szTeamname", 0xb64, 256, 2, nullptr, nullptr, nullptr, nullptr, 256, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_score", 0xc64, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_score2", 0xc68, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_kills", 0xc6c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_deaths", 0xc70, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iRoundsWon", 0xc74, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_reservedPlayerCount", 0xc78, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_connectingPlayerCount", 0xc7c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_loadingPlayerCount", 0xc80, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iDeaths", 0xc84, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_mu", 0xc88, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iLastSpawn", 0xc8c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_playersAdded", 0xc90, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_playersRemoved", 0xc94, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 29, "m_statPlayerCounts", 0xc98, 50, 2, nullptr, nullptr, nullptr, nullptr, 400, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 29, "m_statSnapshotCount", 0xe28, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iTeamTeamNum", 0xe30, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172A8E0.count = 20;
    g_Map_14172A8E0.fields = fields + 1;
    return &g_Map_14172A8E0;
}
} // namespace src_u4

// --- Merged from sw4_cteamspawnpoint_datamap_large.cpp ---
namespace src_u5 {
// Server CTeamSpawnPoint datamap field registration.

namespace EntityFields_140E13D90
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
extern "C" Map g_Map_141729CF0;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140E161E0();
extern "C" void Input_140E161F0();
extern "C" void CleanupMap_141287700();

struct Registration
{
    Registration() { atexit(CleanupMap_141287700); }
};
}
using namespace EntityFields_140E13D90;

// @decomp va=0x140e13d90 symbol=GetCTeamSpawnPointDataMap status=cleaned name=GetCTeamSpawnPointDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCTeamSpawnPointDataMap(void* entity)
{
    static Registration registration;
    g_Map_141729CF0.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPlayerSpawn", 0xb10, 1, 22, "OnPlayerSpawn", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bStartOnlySpawn", 0xb38, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fRating", 0xb3c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iDisabled", 0xb40, 1, 6, "StartDisabled", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_petTitanScore", 0xb44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastTeamUpdateTime", 0xb48, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastRecentlySpawnedPlayerIndex", 0xb4c, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_teamData", 0xb50, 1, 0, nullptr, nullptr, nullptr, nullptr, 6144, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputEnable", 0x0, 1, 8, "Enable", nullptr, Input_140E161E0 },
        { 0, "InputDisable", 0x0, 1, 8, "Disable", nullptr, Input_140E161F0 },
    };
    g_Map_141729CF0.count = 10;
    g_Map_141729CF0.fields = fields + 1;
    return &g_Map_141729CF0;
}
} // namespace src_u5

// --- Merged from sw4_ctriggercamera_datamap_large.cpp ---
namespace src_u6 {
// Server CTriggerCamera datamap field registration.

namespace EntityFields_140E2B3E0
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172A590;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140E2BDF0();
extern "C" void Input_140E2BE20();
extern "C" void Input_140E2BE30();
extern "C" void Input_140E2BE50();
extern "C" void Input_140E2BE70();
extern "C" void Input_140E2BF40();
extern "C" void Input_140E2BF80();
extern "C" void Input_140E2CD60();
extern "C" void Input_140E2D260();
extern "C" void Input_140E2D520();
}
using namespace EntityFields_140E2B3E0;

// @decomp va=0x140e2b3e0 symbol=GetCTriggerCameraDataMap status=cleaned name=GetCTriggerCameraDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCTriggerCameraDataMap(char* storage)
{
    static Names names = { "CTriggerCamera", 14, nullptr, 0, 0, 0 };
    g_Map_14172A590.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hPlayer", 0xb10, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hTarget", 0xb14, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_pPath", 0xb18, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_sPath", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flWait", 0xb28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flReturnTime", 0xb2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flStopTime", 0xb30, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_moveDistance", 0xb34, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_targetSpeed", 0xb38, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_initialSpeed", 0xb3c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_acceleration", 0xb40, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_deceleration", 0xb44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_state", 0xb48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecMoveDir", 0xb4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fov", 0xb58, 1, 6, "fov", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fovSpeed", 0xb5c, 1, 6, "fov_rate", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_trackSpeed", 0xb60, 1, 6, "trackspeed", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszTargetAttachment", 0xb68, 1, 6, "targetattachment", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iAttachmentIndex", 0xb70, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bSnapToGoal", 0xb74, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nPlayerButtons", 0xb78, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_oldTakeDamage", 0xb7c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_oldLifeState", 0xb7d, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_oldSolidFlags", 0xb80, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_oldPlayerFlags", 0xb84, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnEndFollow", 0xb88, 1, 22, "OnEndFollow", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputEnable", 0x0, 1, 8, "Enable", nullptr, Input_140E2BDF0 },
        { 0, "InputDisable", 0x0, 1, 8, "Disable", nullptr, Input_140E2BE20 },
        { 2, "InputSetTarget", 0x0, 1, 8, "SetTarget", nullptr, Input_140E2BE70 },
        { 2, "InputSetTargetAttachment", 0x0, 1, 8, "SetTargetAttachment", nullptr, Input_140E2BF40 },
        { 0, "InputReturnToEyes", 0x0, 1, 8, "ReturnToEyes", nullptr, Input_140E2BE30 },
        { 0, "InputTeleportToView", 0x0, 1, 8, "TeleportToView", nullptr, Input_140E2CD60 },
        { 2, "InputSetPath", 0x0, 1, 8, "SetPath", nullptr, Input_140E2BF80 },
        { 1, "InputSetTrackSpeed", 0x0, 1, 8, "SetTrackSpeed", nullptr, Input_140E2BE50 },
        { 0, names.Get(storage, "FollowTarget"), 0x0, 1, 32, nullptr, nullptr, Input_140E2D520 },
        { 0, names.Get(storage, "ReturnToEyes"), 0x0, 1, 32, nullptr, nullptr, Input_140E2D260 },
    };
    g_Map_14172A590.count = 36;
    g_Map_14172A590.fields = fields + 1;
    return &g_Map_14172A590;
}
} // namespace src_u6

// --- Merged from sw4_ctriggercylinderheavy_datamap_large.cpp ---
namespace src_u7 {
// Server CTriggerCylinderHeavy datamap field registration.

namespace EntityFields_140E34570
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141728DB0;
extern "C" Map g_Map_14172A7E0;
extern "C" void Input_140E337D0();
extern "C" void Input_140E33810();
}
using namespace EntityFields_140E34570;

// @decomp va=0x140e34570 symbol=GetCTriggerCylinderHeavyDataMap status=cleaned name=GetCTriggerCylinderHeavyDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCTriggerCylinderHeavyDataMap(char* storage)
{
    static Names names = { "CTriggerCylinderHeavy", 21, nullptr, 0, 0, 0 };
    g_Map_14172A7E0.parent = &g_Map_141728DB0;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_teslaTrapBaseHeight", 0xd20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_vertOverride", 0xd24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_launchPower", 0xd28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_punchSoftAmount", 0xd2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_punchHardAmount", 0xd30, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_punchRandomBoost", 0xd34, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_triggerType", 0xd38, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_teslaTrapFXVisible", 0xd3c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_teslaTrapObstructedEndTime", 0xd40, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_teslaTrapStart", 0xd44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_teslaTrapEnd", 0xd48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_teslaTrapUp", 0xd4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_launchDir", 0xd58, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "UpdateFXVisibility"), 0x0, 1, 32, nullptr, nullptr, Input_140E337D0 },
        { 0, names.Get(storage, "TriggerCylinderHeavyThink"), 0x0, 1, 32, nullptr, nullptr, Input_140E33810 },
    };
    g_Map_14172A7E0.count = 15;
    g_Map_14172A7E0.fields = fields + 1;
    return &g_Map_14172A7E0;
}
} // namespace src_u7

// --- Merged from sw4_ctriggerhurt_datamap_large.cpp ---
namespace src_u8 {
// Server CTriggerHurt datamap field registration.

namespace EntityFields_140E28390
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141727ED0;
extern "C" Map g_Map_141729F30;
extern "C" Map g_Map_14172AE80;
extern "C" void* Ops_140D10520();
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140E29050();
}
using namespace EntityFields_140E28390;

// @decomp va=0x140e28390 symbol=GetCTriggerHurtDataMap status=cleaned name=GetCTriggerHurtDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCTriggerHurtDataMap(char* storage)
{
    static Names names = { "CTriggerHurt", 12, nullptr, 0, 0, 0 };
    g_Map_141729F30.parent = &g_Map_14172AE80;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "HurtThink"), 0x0, 1, 32, nullptr, nullptr, Input_140E29050 },
        { 1, "m_flOriginalDamage", 0xce0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDamage", 0xce4, 1, 6, "damage", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDamageCap", 0xce8, 1, 6, "damagecap", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flLastDmgTime", 0xcec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flDmgResetTime", 0xcf0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_bitsDamageInflict", 0xcf4, 1, 6, "damagetype", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_damageModel", 0xcf8, 1, 6, "damagemodel", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnHurt", 0xd00, 1, 22, "OnHurt", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnHurtPlayer", 0xd28, 1, 22, "OnHurtPlayer", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_hurtEntities", 0xd50, 1, 2, nullptr, Ops_140D10520(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_scriptDamageInfo", 0xd70, 1, 2, nullptr, nullptr, nullptr, &g_Map_141727ED0, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_scriptDamageInfo.m_scriptDamageType", 0xd70, 1, 12, "scriptDamageType", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_scriptDamageInfo.m_damageSourceIdentifier", 0xd74, 1, 12, "damageSourceId", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDamage", 0xce4, 1, 12, "SetDamage", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_141729F30.count = 15;
    g_Map_141729F30.fields = fields + 1;
    return &g_Map_141729F30;
}
} // namespace src_u8

// --- Merged from sw4_ctriggermultiple_datamap_large.cpp ---
namespace src_u9 {
// Server CTriggerMultiple datamap field registration.

namespace EntityFields_140E293E0
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141729BF0;
extern "C" Map g_Map_14172AE80;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_1404EC4A8();
extern "C" void Input_140E298C0();
extern "C" void Input_140E29A60();
}
using namespace EntityFields_140E293E0;

// @decomp va=0x140e293e0 symbol=GetCTriggerMultipleDataMap status=cleaned name=GetCTriggerMultipleDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCTriggerMultipleDataMap(char* storage)
{
    static Names names = { "CTriggerMultiple", 16, nullptr, 0, 0, 0 };
    g_Map_141729BF0.parent = &g_Map_14172AE80;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "MultiTouch"), 0x0, 1, 32, nullptr, nullptr, Input_140E298C0 },
        { 0, names.Get(storage, "MultiWaitOver"), 0x0, 1, 32, nullptr, nullptr, Input_140E29A60 },
        { 11, "m_OnTrigger", 0xce0, 1, 22, "OnTrigger", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputTrigger", 0x0, 1, 8, "Trigger", nullptr, Input_1404EC4A8 },
    };
    g_Map_141729BF0.count = 4;
    g_Map_141729BF0.fields = fields + 1;
    return &g_Map_141729BF0;
}
} // namespace src_u9

// --- Merged from sw4_ctriggerproximity_datamap_large.cpp ---
namespace src_u10 {
// Server CTriggerProximity datamap field registration.

namespace EntityFields_140E2F610
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_14172AA80;
extern "C" Map g_Map_14172AE80;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140E2FBF0();
}
using namespace EntityFields_140E2F610;

// @decomp va=0x140e2f610 symbol=GetCTriggerProximityDataMap status=cleaned name=GetCTriggerProximityDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCTriggerProximityDataMap(char* storage)
{
    static Names names = { "CTriggerProximity", 17, nullptr, 0, 0, 0 };
    g_Map_14172AA80.parent = &g_Map_14172AE80;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "MeasureThink"), 0x0, 1, 32, nullptr, nullptr, Input_140E2FBF0 },
        { 13, "m_hMeasureTarget", 0xce0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszMeasureTarget", 0xce8, 1, 6, "measuretarget", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fRadius", 0xcf0, 1, 6, "radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nTouchers", 0xcf4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_NearestEntityDistance", 0xcf8, 1, 22, "NearestEntityDistance", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172AA80.count = 6;
    g_Map_14172AA80.fields = fields + 1;
    return &g_Map_14172AA80;
}
} // namespace src_u10

// --- Merged from sw4_ctriggerwind_datamap_large.cpp ---
namespace src_u11 {
// Server CTriggerWind datamap field registration.

namespace EntityFields_140E30100
{
struct Memory
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t size) = 0;
};
extern "C" Memory* g_pMemAlloc;
extern "C" Memory* CreateGlobalMemAlloc();
extern "C" void AppendName_1401B4AA0(char*** list, char** name);

struct Names
{
    const char* className;
    u64 length;
    char** entries;
    s64 capacity;
    s64 growSize;
    int count;

    ~Names();

    template<size_t N>
    __forceinline const char* Get(char*& value, const char (&name)[N])
    {
        u64 size = length + N;
        if (!g_pMemAlloc)
            g_pMemAlloc = CreateGlobalMemAlloc();
        value = static_cast<char*>(g_pMemAlloc->Alloc(size));
        char* out = value;
        strcpy(out, className);
        strcat(out, name);
        AppendName_1401B4AA0(&entries, &value);
        return value;
    }
};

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

extern "C" bool g_Initialized_16A31D900;
extern "C" int g_First_142392EB8;
extern "C" int g_Second_142392EC8;
extern "C" int g_Third_142392ED8;

static FORCEINLINE void* SaveOps(void* ops)
{
    (void)__readeflags();
    if (!g_Initialized_16A31D900)
    {
        g_Initialized_16A31D900 = true;
        g_First_142392EB8 = 0;
        g_Second_142392EC8 = 1;
        g_Third_142392ED8 = 2;
    }
    return ops;
}
extern "C" Map g_Map_141728EB0;
extern "C" Map g_Map_141729BB0;
extern "C" Map g_Map_14172A210;
extern "C" byte g_SaveOps_142392ED0[];
extern "C" void Input_140E30920();
extern "C" void Input_140E30C60();
}
using namespace EntityFields_140E30100;

// @decomp va=0x140e30100 symbol=GetCTriggerWindDataMap status=cleaned name=GetCTriggerWindDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetCTriggerWindDataMap(char* storage)
{
    static Names names = { "CTriggerWind", 12, nullptr, 0, 0, 0 };
    g_Map_141728EB0.parent = &g_Map_14172A210;
    static Field fields[] = {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nSpeedBase", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nSpeedNoise", 0xb24, 1, 6, "SpeedNoise", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nSpeedCurrent", 0xb28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nSpeedTarget", 0xb2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nDirBase", 0xb30, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nDirNoise", 0xb34, 1, 6, "DirectionNoise", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nDirCurrent", 0xb38, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nDirTarget", 0xb3c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nHoldBase", 0xb40, 1, 6, "HoldTime", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nHoldNoise", 0xb44, 1, 6, "HoldNoise", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bSwitch", 0xb48, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pWindController", 0xb50, 1, 2, nullptr, SaveOps(g_SaveOps_142392ED0), nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_WindCallback", 0xb58, 1, 2, nullptr, nullptr, nullptr, &g_Map_141729BB0, 16, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "WindThink"), 0x0, 1, 32, nullptr, nullptr, Input_140E30920 },
        { 5, "InputSetSpeed", 0x0, 1, 8, "SetSpeed", nullptr, Input_140E30C60 },
    };
    g_Map_141728EB0.count = 15;
    g_Map_141728EB0.fields = fields + 1;
    return &g_Map_141728EB0;
}
} // namespace src_u11

// --- Merged from sw4_initialize_server_script_large.cpp ---
namespace src_u12 {
// Server initialize server v script.

namespace ServerVScript
{
using Entry = ScriptRegistration::ScriptFuncBinding;


struct VM;
struct Context
{
    void* methods;
    VM* vm;
    byte pad[0x60];
    void* entity;
    byte reserved[0x2b8];
    void (*start)();
    void (*end)();
};
struct ServerState
{
    byte reserved[0x10];
    float time;
    byte pad[0x5c];
    int mode;
};
struct Settings
{
    byte reserved[0x6c];
    int enabled;
};

extern "C" bool g_Started_1427B69E4;
extern "C" bool g_Ready_1427B69E6;
extern "C" bool g_Loaded_168590E82;
extern "C" byte g_Data_165C56A00[];
extern "C" void Clear_140E5DE60(void*);
extern "C" int g_Count_14D4ECBA8;
extern "C" int g_Total_14D4ECAEC;
extern "C" int g_Index_14D4ECBAC;
extern "C" ServerState* g_Server_14D4EC368;
extern "C" Settings* g_Settings_142327D88;
extern "C" Context* g_Context_14D4EA680;
extern "C" Context* Create_14105A820();
extern "C" void Initialize_141053D30(Context*, int, float);
extern "C" void Register_140C459F0(Context*);
extern "C" void Configure_14104D850(Context*, VM*);
extern "C" void SetMode_140716360(Context*, int);
extern "C" void AddStruct_141062CB0(VM*, const char*, const char*, void*, void*);
extern "C" void RegisterHash_1410987F0(u64, void(*)());
extern "C" void Destroy_140CBE9B0();
extern "C" void Register_140C44BC0(VM*, int);
extern "C" void Register_141056040(Context*, Entry*, bool);
extern "C" void Constant_1410572A0(Context*, const char*, int);
extern "C" void Start_140D0EB40();
extern "C" void End_140D0EC00();
extern "C" void* g_System_141724338;
extern "C" byte g_Scripts_1427B28E0[];
extern "C" void Load_140E42300(void*, Context*);
extern "C" void FinalizeVM_1410656A0(VM*);
extern "C" void Finalize_141055290(Context*);
extern "C" void Precompile_1410559F0(Context*, const char*);
extern "C" byte Descriptor_1423A29D0[];
extern "C" byte Descriptor_1427BC400[];
extern "C" byte Descriptor_1427C3F70[];
extern "C" byte Descriptor_1427D4840[];
extern "C" byte Descriptor_1427D11C0[];
extern "C" byte Descriptor_1427D6790[];
extern "C" byte Descriptor_142392920[];
extern "C" byte Descriptor_1427BC380[];
extern "C" byte Descriptor_1427D1340[];
extern "C" void Register_140E48370(Context*);
extern "C" void Register_140C713E0();
extern "C" void Register_140C61E50(Context*);
extern "C" void Register_140C671C0(Context*);
extern "C" void Register_140E40530(Context*);
extern "C" void Register_141042340(Context*);
extern "C" void Register_140B71370(Context*);
extern "C" void Register_140C0BB80(Context*);
extern "C" void Register_140C06B20(Context*);
extern "C" void Register_140D0BAF0(Context*);
extern "C" void Register_140E43BD0(VM*);
extern "C" void Register_140E44A80(VM*);
extern "C" void Register_140E45150(VM*);
extern "C" void Bind_1406981B0(Entry*, void(*)());
extern "C" void Method_140E48FF0();
extern "C" void Callback_0_140E645C0();
extern "C" void Bind_140E5DFA0(Entry*, void(*)());
extern "C" void Method_140E45D30();
extern "C" void Callback_1_140E644B0();
extern "C" void Callback_2_140E5E070();
extern "C" void Callback_3_140E5E140();
extern "C" void Callback_4_140E5E180();
extern "C" void Callback_5_140E5E1C0();
extern "C" void Callback_6_140E5E200();
extern "C" void Callback_7_140E5E240();
extern "C" void Callback_8_140E5E280();
extern "C" void Callback_9_140E5E2C0();
extern "C" void Bind_14069A750(Entry*, void(*)());
extern "C" void Method_140E469D0();
extern "C" void Callback_10_140E64450();
extern "C" void Bind_1407A30F0(Entry*, void(*)());
extern "C" void Method_140E46B90();
extern "C" void Callback_11_140E643F0();
extern "C" void Callback_12_140E5E300();
extern "C" void Bind_140E5E490(Entry*, void(*)());
extern "C" void Method_140E47290();
extern "C" void Callback_13_140E64390();
extern "C" void Method_140E47310();
extern "C" void Callback_14_140E64330();
extern "C" void Method_140E47390();
extern "C" void Callback_15_140E642D0();
extern "C" void Callback_16_140E64240();
extern "C" void Bind_140698290(Entry*, void(*)());
extern "C" void Method_140E475B0();
extern "C" void Callback_17_140E641E0();
extern "C" void Bind_140699960(Entry*, void(*)());
extern "C" void Method_140E47630();
extern "C" void Callback_18_140E64160();
extern "C" void Method_140E476F0();
extern "C" void Callback_19_140E640E0();
extern "C" void Bind_140698D50(Entry*, void(*)());
extern "C" void Method_140E47860();
extern "C" void Callback_20_140E64030();
extern "C" void Callback_21_140E5E560();
extern "C" void Callback_22_140E5E6F0();
extern "C" void Bind_140E5E730(Entry*, void(*)());
extern "C" void Method_140E13CA0();
extern "C" void Callback_23_140E63F80();
extern "C" void Method_140E13CD0();
extern "C" void Callback_24_140E63ED0();
extern "C" void Bind_1406993D0(Entry*, void(*)());
extern "C" void Method_140E13CF0();
extern "C" void Callback_25_140E63E70();
extern "C" void Callback_26_140E5E830();
extern "C" void Callback_27_140E5E870();
extern "C" void Callback_28_140E5E8B0();
extern "C" void Callback_29_140E5E8F0();
extern "C" void Callback_30_140E5E930();
extern "C" void Callback_31_140E5E970();
extern "C" void Callback_32_140E63DE0();
extern "C" void Callback_33_140E63D50();
extern "C" void Callback_34_140E63CC0();
extern "C" void Callback_35_140E63C30();
extern "C" void Callback_36_140E63BA0();
extern "C" void Callback_37_140E63B10();
extern "C" void Bind_140A61C80(Entry*, void(*)());
extern "C" void Method_140E19F60();
extern "C" void Callback_38_140E63990();
extern "C" void Callback_39_140E63920();
extern "C" void Bind_140E5E9B0(Entry*, void(*)());
extern "C" void Method_140E1A080();
extern "C" void Callback_40_140E638B0();
extern "C" void Bind_1406997E0(Entry*, void(*)());
extern "C" void Method_140E48510();
extern "C" void Callback_41_140E63850();
extern "C" void Method_140E487B0();
extern "C" void Callback_42_140E637E0();
extern "C" void Method_140E48860();
extern "C" void Callback_43_140E63710();
extern "C" void Bind_140699C20(Entry*, void(*)());
extern "C" void Method_140E487C0();
extern "C" void Callback_44_140E63650();
extern "C" void Method_140E48810();
extern "C" void Callback_45_140E63590();
extern "C" void Callback_46_1407AD660();
extern "C" void Bind_1407A2C40(Entry*, void(*)());
extern "C" void Method_140E46160();
extern "C" void Callback_50_140E63520();
extern "C" void Method_140E46170();
extern "C" void Callback_51_140E634B0();
extern "C" void Method_140E46180();
extern "C" void Callback_52_140E63440();
extern "C" void Method_140E46190();
extern "C" void Callback_53_140E633D0();
extern "C" void Method_140E461A0();
extern "C" void Callback_54_140E63360();
extern "C" void Method_140E46320();
extern "C" void Callback_55_140E632E0();
extern "C" void Method_140E46340();
extern "C" void Callback_56_140E63260();
extern "C" void Method_140E46360();
extern "C" void Callback_57_140E631E0();
extern "C" void Method_140E46380();
extern "C" void Callback_58_140E63160();
extern "C" void Method_140E463A0();
extern "C" void Callback_59_140E630E0();
extern "C" void Method_140E463C0();
extern "C" void Callback_60_140E63060();
extern "C" void Bind_14070AFD0(Entry*, void(*)());
extern "C" void Method_140E49040();
extern "C" void Callback_61_140E62FF0();
extern "C" void Callback_65_1407AEC60();
extern "C" void Callback_70_1407AEC60();
extern "C" void Callback_71_1407AEC60();
extern "C" void Callback_72_1407AEC60();
extern "C" void Bind_140E5EAD0(Entry*, void(*)());
extern "C" void Method_140E48070();
extern "C" void Callback_73_140E62EB0();
extern "C" void Bind_140698FB0(Entry*, void(*)());
extern "C" void Method_140E48140();
extern "C" void Callback_74_140E62E40();
extern "C" void Callback_80_140E62DF0();
extern "C" void Bind_1407A6960(Entry*, void(*)());
extern "C" void Method_140E48160();
extern "C" void Callback_81_140E62D80();
extern "C" void Method_140E48180();
extern "C" void Callback_82_140E62CE0();
extern "C" void Method_140E481D0();
extern "C" void Callback_83_140E62C40();
extern "C" void Bind_140D114F0(Entry*, void(*)());
extern "C" void Method_140E48220();
extern "C" void Callback_84_140E62B80();
extern "C" void Method_140E48280();
extern "C" void Callback_85_140E62AC0();
extern "C" void Method_140E482E0();
extern "C" void Callback_86_140E62A00();
extern "C" void Method_140E48340();
extern "C" void Callback_87_140E62960();
extern "C" void Bind_140698E30(Entry*, void(*)());
extern "C" void Method_140E49290();
extern "C" void Callback_88_140E628F0();
extern "C" void Method_1401B3280();
extern "C" void Callback_89_1407AEC60();
extern "C" void Callback_90_1407AEC60();
extern "C" void Callback_91_140E62890();
extern "C" void Callback_92_1407AEC60();
extern "C" void Callback_93_140E62820();
extern "C" void Bind_140E5ECB0(Entry*, void(*)());
extern "C" void Method_140D49AE0();
extern "C" void Callback_94_140E62630();
extern "C" void Bind_140E5EF50(Entry*, void(*)());
extern "C" void Method_140D49DB0();
extern "C" void Callback_95_140E62580();
extern "C" void Bind_140E5F070(Entry*, void(*)());
extern "C" void Method_140D49C40();
extern "C" void Callback_96_140E62440();
extern "C" void Bind_140E5F250(Entry*, void(*)());
extern "C" void Method_140D49F00();
extern "C" void Callback_97_140E62270();
extern "C" void Bind_140E5F4C0(Entry*, void(*)());
extern "C" void Method_140D4A2F0();
extern "C" void Callback_98_140E621B0();
extern "C" void Bind_140E5F5E0(Entry*, void(*)());
extern "C" void Method_140D4A0E0();
extern "C" void Callback_99_140E62060();
extern "C" void Bind_140699850(Entry*, void(*)());
extern "C" void Method_140E488A0();
extern "C" void Callback_100_140E61FE0();
extern "C" void Callback_101_140E61F70();
extern "C" void Callback_102_140E61EF0();
extern "C" void Method_140E43B20();
extern "C" void Callback_103_140E61E10();
extern "C" void Callback_104_140E5F7C0();
extern "C" void Callback_105_140E5F7C0();
extern "C" void Callback_106_140E5F800();
extern "C" void Callback_107_140E5F800();
extern "C" void Callback_108_140E61D80();
extern "C" void Callback_109_140E61CF0();
extern "C" void Callback_110_140E5F840();
extern "C" void Callback_111_140E5F880();
extern "C" void Callback_112_140E5F8C0();
extern "C" void Callback_113_140E5F900();
extern "C" void Callback_114_140E5FA70();
extern "C" void Callback_115_140E5FAF0();
extern "C" void Bind_140E5FB30(Entry*, void(*)());
extern "C" void Callback_116_1407AEC60();
extern "C" void Bind_140E5FC00(Entry*, void(*)());
extern "C" void Callback_117_1407AEC60();
extern "C" void Callback_118_1407AEC60();
extern "C" void Callback_119_1407AEC60();
extern "C" void Callback_120_1407AEC60();
extern "C" void Bind_140317360(Entry*, void(*)());
extern "C" void Method_1401F9930();
extern "C" void Callback_121_1407AD660();
extern "C" void Callback_122_1407AD660();
extern "C" void Method_1403B4850();
extern "C" void Callback_123_1407AD5D0();
extern "C" void Callback_124_1407AD5D0();
extern "C" void Bind_140699E40(Entry*, void(*)());
extern "C" void Method_1401FF240();
extern "C" void Callback_125_1407AD4F0();
extern "C" void Callback_126_140E5FD20();
extern "C" void Callback_127_140E5FD60();
extern "C" void Callback_128_140E61C70();
extern "C" void Callback_129_140E61BF0();
extern "C" void Method_140E488C0();
extern "C" void Callback_130_140E61B60();
extern "C" void Bind_140E5FDA0(Entry*, void(*)());
extern "C" void Method_140E48910();
extern "C" void Callback_131_140E61AB0();
extern "C" void Callback_132_140E61A20();
extern "C" void Method_140E48AC0();
extern "C" void Callback_133_140E619B0();
extern "C" void Method_140E48AE0();
extern "C" void Callback_134_140E61950();
extern "C" void Callback_135_140E5FEC0();
extern "C" void Bind_14069A050(Entry*, void(*)());
extern "C" void Method_140E48FA0();
extern "C" void Callback_136_140E61870();
extern "C" void Callback_137_140E61810();
extern "C" void Method_140E492C0();
extern "C" void Callback_138_140E61790();
extern "C" void Bind_140E5FF00(Entry*, void(*)());
extern "C" void Method_140D56A80();
extern "C" void Callback_139_140E61730();
extern "C" void Bind_140E5FFD0(Entry*, void(*)());
extern "C" void Method_140E49300();
extern "C" void Callback_140_140E616A0();
extern "C" void Callback_141_1407AEC60();
extern "C" void Method_140B598F0();
extern "C" void Callback_142_140E61640();
extern "C" void Method_140E49250();
extern "C" void Callback_143_140E615D0();
extern "C" void Method_140E49270();
extern "C" void Callback_144_140E61560();
extern "C" void Bind_14069C0E0(Entry*, void(*)());
extern "C" void Method_140FB0380();
extern "C" void Callback_145_140E61500();
extern "C" void Bind_140699C90(Entry*, void(*)());
extern "C" void Callback_146_1407AEC60();
extern "C" void Register_140BBA540(void*);
extern "C" void Register_140CB8EF0();
extern "C" void Register_140FEA950();
extern "C" void Register_1410464A0(Context*);
extern "C" void Register_140BFEAB0();
extern "C" void Register_140FBD4F0(Context*);
extern "C" void Register_140E0BDE0(Context*);
extern "C" void Register_140E23AF0(Context*);
extern "C" void Method_140DDB740();
extern "C" void Callback_170_140E61490();
extern "C" void Method_140BFD220();
extern "C" void Callback_171_140E613D0();
extern "C" void Method_140DDB7B0();
extern "C" void Callback_172_140E61360();
extern "C" void Method_140BFD2E0();
extern "C" void Callback_173_140E612F0();
extern "C" void Bind_140E60070(Entry*, void(*)());
extern "C" void Method_140DDBD40();
extern "C" void Callback_174_140E61280();
extern "C" void Method_140BFD340();
extern "C" void Callback_175_140E611C0();
extern "C" void Bind_140E60140(Entry*, void(*)());
extern "C" void Method_140DDC1A0();
extern "C" void Callback_176_140E61100();
extern "C" void Method_140BFD400();
extern "C" void Callback_177_140E61040();
extern "C" void Method_140DDC7A0();
extern "C" void Callback_178_140E60FE0();
extern "C" void Method_140DDD040();
extern "C" void Callback_179_140E60F20();
extern "C" void Method_140DDD0A0();
extern "C" void Callback_180_140E60E80();
}

// @decomp va=0x140e496c0 symbol=InitializeServerVScript_140E496C0 status=cleaned name=VScriptRegisterClientServerScriptFunctions_Client subsys=server_and_world
extern "C" DECOMP_NOINLINE bool InitializeServerVScript_140E496C0()
{
    using namespace ServerVScript;
    g_Started_1427B69E4 = false;
    g_Ready_1427B69E6 = false;
    Clear_140E5DE60(g_Data_165C56A00);
    g_Count_14D4ECBA8 = 0;
    g_Total_14D4ECAEC = 0;
    g_Index_14D4ECBAC = 0;
    float time = g_Server_14D4EC368->time;
    Context* context = Create_14105A820();
    if (context)
        Initialize_141053D30(context, 0, time);
    g_Context_14D4EA680 = context;
    if (!context)
        return false;

    Register_140C459F0(context);
    g_Loaded_168590E82 = false;
    Context* active = g_Context_14D4EA680;
    active->entity = Descriptor_1423A29D0;
    Configure_14104D850(active, active->vm);
    SetMode_140716360(g_Context_14D4EA680, 1);
    VM* vm = g_Context_14D4EA680->vm;
    AddStruct_141062CB0(vm, "ServerEntityStruct", "e", Descriptor_1423A29D0, nullptr);
    AddStruct_141062CB0(vm, "ServerPlayerStruct", "p", Descriptor_1427BC400, Descriptor_1423A29D0);
    AddStruct_141062CB0(vm, "ServerAIStruct", "ai", Descriptor_1427C3F70, Descriptor_1423A29D0);
    AddStruct_141062CB0(vm, "ServerWeaponStruct", "w", Descriptor_1427D4840, Descriptor_1423A29D0);
    AddStruct_141062CB0(vm, "ServerProjectileStruct", "proj", Descriptor_1427D11C0, Descriptor_1423A29D0);
    AddStruct_141062CB0(vm, "ServerTitanSoulStruct", "soul", Descriptor_1427D6790, Descriptor_1423A29D0);
    AddStruct_141062CB0(vm, "ServerPlayerDecoyStruct", "decoy", Descriptor_142392920, Descriptor_1423A29D0);
    AddStruct_141062CB0(vm, "ServerSpawnpointStruct", "sp", Descriptor_1427BC380, Descriptor_1423A29D0);
    AddStruct_141062CB0(vm, "ServerFirstPersonProxyStruct", "firstpersonproxy", Descriptor_1427D1340, Descriptor_1423A29D0);

    u64 hash = 0;
    for (const char* p = "Script_DestroyRecordedAnimation"; *p; ++p)
    {
        hash += *p;
        hash += hash << 10;
        hash ^= hash >> 6;
    }
    RegisterHash_1410987F0(hash, Destroy_140CBE9B0);
    Register_140C44BC0(vm, 0);
    Register_140E48370(g_Context_14D4EA680);
    Register_140C713E0();
    Register_140C61E50(g_Context_14D4EA680);
    Register_140C671C0(g_Context_14D4EA680);
    Register_140E40530(g_Context_14D4EA680);
    Register_141042340(g_Context_14D4EA680);
    Register_140B71370(g_Context_14D4EA680);
    Register_140C0BB80(g_Context_14D4EA680);
    Register_140C06B20(g_Context_14D4EA680);
    Register_140D0BAF0(g_Context_14D4EA680);
    Register_140E43BD0(vm);
    Register_140E44A80(vm);
    Register_140E45150(vm);
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "int";
        entry.m_pszArgTypes = "string aiSettingsName";
        entry.m_pszScriptName = "GetAISettingHullType";
        entry.m_pszFunction = "Script_GetAISettingHullType";
        entry.m_nFlags = 0;
        Bind_1406981B0(&entry, Method_140E48FF0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_0_140E645C0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given (ent, rayStart, rayDir), return an approximate point closest to the ray, based on hitbox centers.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetApproxClosestHitboxToRay";
        entry.m_pszFunction = "ScriptGetApproxClosestHitboxToRay";
        entry.m_nFlags = 0;
        Bind_140E5DFA0(&entry, Method_140E45D30);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_1_140E644B0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Send a HUD message to the given player.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = "..snniiiinnn";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "";
        entry.m_pszArgTypes = "player, text, xPos, yPos, r1, g1, b1, a1, r2, g2, b2, a2, fadeTimeIn, holdTime, fadeTimeOut";
        entry.m_pszScriptName = "SendHudMessage";
        entry.m_pszFunction = "ScriptSendHudMessage";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_2_140E5E070);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Send a HUD message to the given player.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = ".snniiiinnn";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "";
        entry.m_pszArgTypes = "player, text, xPos, yPos, r1, g1, b1, a1, r2, g2, b2, a2, fadeTimeIn, holdTime, fadeTimeOut";
        entry.m_pszScriptName = "SendHudMessageToAll";
        entry.m_pszFunction = "ScriptSendHudMessageToAll";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_3_140E5E140);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of entities matching a name";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "string name";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "GetEntArrayByName_Expensive";
        entry.m_pszFunction = "ScriptGetEntArrayByName";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_4_140E5E180);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of entities matching a name with support for *";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "string name";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "GetEntArrayByNameWildCard_Expensive";
        entry.m_pszFunction = "ScriptGetEntArrayByNameWildCard";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_5_140E5E1C0);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of entities matching a class";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "string classname";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "GetEntArrayByClass_Expensive";
        entry.m_pszFunction = "ScriptGetEntArrayByClass";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_6_140E5E200);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of entities matching a class with support for *";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "string classname";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "GetEntArrayByClassWildCard_Expensive";
        entry.m_pszFunction = "ScriptGetEntArrayByClassWildCard";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_7_140E5E240);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of entities matching a script name";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "string name";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "GetEntArrayByScriptName";
        entry.m_pszFunction = "ScriptServerGetEntArrayByScriptName";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_8_140E5E280);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get array of entities matching a script name and instance";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "string scriptName, string instanceName";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "GetEntArrayByScriptNameInInstance";
        entry.m_pszFunction = "ScriptServerGetEntArrayByScriptNameInInstance";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_9_140E5E2C0);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get entity matching the given script name. It will script error if no entity is found or more than one entity is found.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetEntByScriptName";
        entry.m_pszFunction = "ScriptServerGetEntByScriptName";
        entry.m_nFlags = 0;
        Bind_14069A750(&entry, Method_140E469D0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_10_140E64450);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get entity matching the given script name and instance. It will script error if no entity is found or more than one entity is found.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetEntByScriptNameInInstance";
        entry.m_pszFunction = "ScriptServerGetEntByScriptNameInInstance";
        entry.m_nFlags = 0;
        Bind_1407A30F0(&entry, Method_140E46B90);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_11_140E643F0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get weapons in the world";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "bool onlyNotOwned";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "GetWeaponArray";
        entry.m_pszFunction = "ScriptGetWeaponArray";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_12_140E5E300);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Create a weapon entity.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CreateWeaponEntityByName";
        entry.m_pszFunction = "Script_CreateWeaponEntByName";
        entry.m_nFlags = 0;
        Bind_140E5E490(&entry, Method_140E47290);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_13_140E64390);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Create a constrained weapon entity that will stay in place at spawn.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CreateWeaponEntityByNameConstrained";
        entry.m_pszFunction = "Script_CreateWeaponEntByNameConstrained";
        entry.m_nFlags = 0;
        Bind_140E5E490(&entry, Method_140E47310);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_14_140E64330);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Create a constrained weapon entity that will move at spawn.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CreateWeaponEntityByNameWithPhysics";
        entry.m_pszFunction = "Script_CreateWeaponEntByNameWithPhysics";
        entry.m_nFlags = 0;
        Bind_140E5E490(&entry, Method_140E47390);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_15_140E642D0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Return array ID index";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CreateScriptManagedEntArray";
        entry.m_pszFunction = "CreateScriptManagedEntArray";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 5;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_16_140E64240);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Destroys the given array";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DestroyScriptManagedEntArray";
        entry.m_pszFunction = "DestroyScriptManagedEntArray";
        entry.m_nFlags = 0;
        Bind_140698290(&entry, Method_140E475B0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_17_140E641E0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Add an entity to script managed array";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "AddToScriptManagedEntArray";
        entry.m_pszFunction = "AddToScriptManagedEntArray";
        entry.m_nFlags = 0;
        Bind_140699960(&entry, Method_140E47630);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_18_140E64160);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Remove entity from script managed array";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "RemoveFromScriptManagedEntArray";
        entry.m_pszFunction = "RemoveFromScriptManagedEntArray";
        entry.m_nFlags = 0;
        Bind_140699960(&entry, Method_140E476F0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_19_140E640E0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get the size of the script managed ent array";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetScriptManagedEntArrayLen";
        entry.m_pszFunction = "GetScriptManagedEntArrayLen";
        entry.m_nFlags = 0;
        Bind_140698D50(&entry, Method_140E47860);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_20_140E64030);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get the script managed ent array for the given index";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int index";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "GetScriptManagedEntArray";
        entry.m_pszFunction = "GetScriptManagedEntArray";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_21_140E5E560);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get the script managed ent array for the given index within distance of a point";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int index, int notTeam, vector origin, float dist";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "GetScriptManagedEntArrayWithinCenter";
        entry.m_pszFunction = "GetScriptManagedEntArrayWithinCenter";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_22_140E5E6F0);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "For a class, set enemy rating multipliers for titan, pilot, ai";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SpawnPoints_SetRatingMultipliers_Enemy";
        entry.m_pszFunction = "SpawnPoints_SetRatingMultipliers_Enemy";
        entry.m_nFlags = 0;
        Bind_140E5E730(&entry, Method_140E13CA0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_23_140E63F80);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "For a class, set friendly rating multipliers for titan, pilot, ai";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SpawnPoints_SetRatingMultipliers_Friendly";
        entry.m_pszFunction = "SpawnPoints_SetRatingMultipliers_Friendly";
        entry.m_nFlags = 0;
        Bind_140E5E730(&entry, Method_140E13CD0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_24_140E63ED0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Set pet Titan rating multiplier";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SpawnPoints_SetRatingMultiplier_PetTitan";
        entry.m_pszFunction = "SpawnPoints_SetRatingMultiplier_PetTitan";
        entry.m_nFlags = 0;
        Bind_1406993D0(&entry, Method_140E13CF0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_25_140E63E70);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get pilot spawn points";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "SpawnPoints_GetPilot";
        entry.m_pszFunction = "SpawnPoints_GetPilot";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_26_140E5E830);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get titan spawn points";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "SpawnPoints_GetTitan";
        entry.m_pszFunction = "SpawnPoints_GetTitan";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_27_140E5E870);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get droppod spawn points";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "SpawnPoints_GetDropPod";
        entry.m_pszFunction = "SpawnPoints_GetDropPod";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_28_140E5E8B0);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get pilot start spawn points for a team";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int team";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "SpawnPoints_GetPilotStart";
        entry.m_pszFunction = "SpawnPoints_GetPilotStart";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_29_140E5E8F0);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get titan start spawn points for a team";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int team";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "SpawnPoints_GetTitanStart";
        entry.m_pszFunction = "SpawnPoints_GetTitanStart";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_30_140E5E930);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Get droppod start spawn points for a team";
        entry.m_pszReturnType = "array< entity >";
        entry.m_pszArgTypes = "int team";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "SpawnPoints_GetDropPodStart";
        entry.m_pszFunction = "SpawnPoints_GetDropPodStart";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_31_140E5E970);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Sort spawn points for pilot";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SpawnPoints_SortPilot";
        entry.m_pszFunction = "SpawnPoints_SortPilot";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_32_140E63DE0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Sort spawn points for titan";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SpawnPoints_SortTitan";
        entry.m_pszFunction = "SpawnPoints_SortTitan";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_33_140E63D50);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Sort spawn points for droppod";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SpawnPoints_SortDropPod";
        entry.m_pszFunction = "SpawnPoints_SortDropPod";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_34_140E63CC0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Sort start spawn points for pilot";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SpawnPoints_SortPilotStart";
        entry.m_pszFunction = "SpawnPoints_SortPilotStart";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_35_140E63C30);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Sort start spawn points for titan";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SpawnPoints_SortTitanStart";
        entry.m_pszFunction = "SpawnPoints_SortTitanStart";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_36_140E63BA0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Sort start spawn points for droppod";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SpawnPoints_SortDropPodStart";
        entry.m_pszFunction = "SpawnPoints_SortDropPodStart";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_37_140E63B10);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Initialize rating spawn points";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SpawnPoints_InitRatings";
        entry.m_pszFunction = "SpawnPoints_InitRatings";
        entry.m_nFlags = 0;
        Bind_140A61C80(&entry, Method_140E19F60);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_38_140E63990);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "End rating spawn points without sorting";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SpawnPoints_DiscardRatings";
        entry.m_pszFunction = "SpawnPoints_DiscardRatings";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_39_140E63920);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Initialize rating spawn points for frontlines";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SpawnPoints_InitFrontlineData";
        entry.m_pszFunction = "SpawnPoints_InitFrontlineData";
        entry.m_nFlags = 0;
        Bind_140E5E9B0(&entry, Method_140E1A080);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_40_140E638B0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Check the given entity has no player children's attached. If so, it will raise a script error.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "AssertNoPlayerChildren";
        entry.m_pszFunction = "AssertNoPlayerChildren";
        entry.m_nFlags = 0;
        Bind_1406997E0(&entry, Method_140E48510);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_41_140E63850);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Tell code to try clear the move parent for the given entity, even if the entity is currently marked for deletion. This is a hack for shipping only and should not be used.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "TryClearParent";
        entry.m_pszFunction = "TryClearParent";
        entry.m_nFlags = 0;
        Bind_1406997E0(&entry, Method_140E487B0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_42_140E637E0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CalculateHashForString";
        entry.m_pszFunction = "Script_CalculateHashForString";
        entry.m_nFlags = 0;
        Bind_1406981B0(&entry, Method_140E48860);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_43_140E63710);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsEAAccessMember";
        entry.m_pszFunction = "Script_IsEAAccessMember";
        entry.m_nFlags = 0;
        Bind_140699C20(&entry, Method_140E487C0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_44_140E63650);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsEAAccessPremiumMember";
        entry.m_pszFunction = "Script_IsEAAccessPremiumMember";
        entry.m_nFlags = 0;
        Bind_140699C20(&entry, Method_140E48810);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_45_140E63590);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns the value of tweak var 'replay_forced'.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "ShouldDoReplayIsForcedByCode";
        entry.m_pszFunction = "Script_ShouldDoReplayIsForcedByCode";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_46_1407AD660);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    Constant_1410572A0(g_Context_14D4EA680, "TD_TITAN", 0);
    Constant_1410572A0(g_Context_14D4EA680, "TD_PILOT", 1);
    Constant_1410572A0(g_Context_14D4EA680, "TD_AI", 2);
    {
        static Entry entry;
        entry.m_pszDescription = "Given (entity, enabled) should this entity be a candidate to be returned from FindVisibleEntitiesInCone";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetVisibleEntitiesInConeQueriableEnabled";
        entry.m_pszFunction = "ScriptSetVisibleEntitiesInConeQueriableEnabled";
        entry.m_nFlags = 0;
        Bind_1407A2C40(&entry, Method_140E46160);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_50_140E63520);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given (entity, disabled) should this entity be disabled from doing team color crosshair logic";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetCrosshairTeamColoringDisabled";
        entry.m_pszFunction = "ScriptSetCrosshairTeamColoringDisabled";
        entry.m_nFlags = 0;
        Bind_1407A2C40(&entry, Method_140E46170);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_51_140E634B0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Force entity to be drawn even while parented to an invisible entity (such as the first person player)";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetForceDrawWhileParented";
        entry.m_pszFunction = "ScriptForceDrawWhileParented";
        entry.m_nFlags = 0;
        Bind_1407A2C40(&entry, Method_140E46180);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_52_140E63440);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Fully hide when cloaked";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetHideOnCloak";
        entry.m_pszFunction = "ScriptSetHideOnCloak";
        entry.m_nFlags = 0;
        Bind_1407A2C40(&entry, Method_140E46190);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_53_140E633D0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Sets an entity to be a smart ammo target.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetCustomSmartAmmoTarget";
        entry.m_pszFunction = "ScriptSetCustomSmartAmmoTarget";
        entry.m_nFlags = 0;
        Bind_1407A2C40(&entry, Method_140E461A0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_54_140E63360);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Whether an entity is immune to smart ammo lock or not";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetPreventSmartAmmoLock";
        entry.m_pszFunction = "ScriptSetPreventSmartAmmoLock";
        entry.m_nFlags = 0;
        Bind_1407A2C40(&entry, Method_140E46320);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_55_140E632E0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Whether an entity is immune to smart ammo lock from humans";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetSmartAmmoLockFromTitansOnly";
        entry.m_pszFunction = "ScriptSetSmartAmmoLockFromTitansOnly";
        entry.m_nFlags = 0;
        Bind_1407A2C40(&entry, Method_140E46340);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_56_140E63260);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Whether a script mover is a hover tank one";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetHoverTankMover";
        entry.m_pszFunction = "ScriptSetHoverTankMover";
        entry.m_nFlags = 0;
        Bind_1407A2C40(&entry, Method_140E46360);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_57_140E631E0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Whether a script mover is a hover tank one";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsHoverTankMover";
        entry.m_pszFunction = "ScriptIsHoverTankMover";
        entry.m_nFlags = 0;
        Bind_140699C20(&entry, Method_140E46380);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_58_140E63160);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Whether a script mover is a leviathan one";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SetLeviathanMover";
        entry.m_pszFunction = "ScriptSetLeviathanMover";
        entry.m_nFlags = 0;
        Bind_1407A2C40(&entry, Method_140E463A0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_59_140E630E0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Whether a script mover is a leviathan one";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsLeviathanMover";
        entry.m_pszFunction = "ScriptIsLeviathanMover";
        entry.m_nFlags = 0;
        Bind_140699C20(&entry, Method_140E463C0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_60_140E63060);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Validates that a data table is the same on server and client";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "ValidateDataTable";
        entry.m_pszFunction = "Script_ValidateDataTable";
        entry.m_nFlags = 0;
        Bind_14070AFD0(&entry, Method_140E49040);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_61_140E62FF0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    Constant_1410572A0(g_Context_14D4EA680, "MATCHRANKEDMODE_NONE", 0);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHRANKEDMODE_ELITE", 1);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHRANKEDMODE_RANKED", 2);
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "int MATCHRANKEDMODE_";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "SetMatchRankedMode";
        entry.m_pszFunction = "Script_SetMatchRankedMode";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_65_1407AEC60);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    Constant_1410572A0(g_Context_14D4EA680, "MATCHBANREASON_NONE", 0);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHBANREASON_AFK", 1);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHBANREASON_ABANDONED", 2);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHBANREASON_OTHER", 3);
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "entity player, int MATCHBANREASON_, int banSeconds";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "SetPlayerBan";
        entry.m_pszFunction = "Script_SetPlayerBan";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_70_1407AEC60);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "entity player, int rankScoreDiff, int rankScore, int killScore, int placementScore";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "SetPlayerRankScoreDiff";
        entry.m_pszFunction = "Script_SetPlayerRankScoreDiff";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_71_1407AEC60);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "entity player, int lossForgiveness, int rank, int kills";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "SetPlayerMatchResult";
        entry.m_pszFunction = "Script_SetPlayerMatchResult";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_72_1407AEC60);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "( MATCHPHASE_?, maxRounds, roundsIMC, roundsMilitia, timeLimit, timePassed, maxScore, scoreIMC, scoreMilitia )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "NoteMatchState";
        entry.m_pszFunction = "NoteMatchState";
        entry.m_nFlags = 0;
        Bind_140E5EAD0(&entry, Method_140E48070);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_73_140E62EB0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "( countdownRemaining [< 0 if no countdown] )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "NoteLobbyState";
        entry.m_pszFunction = "NoteLobbyState";
        entry.m_nFlags = 0;
        Bind_140698FB0(&entry, Method_140E48140);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_74_140E62E40);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    Constant_1410572A0(g_Context_14D4EA680, "MATCHPHASE_UNSPECIFIED", 0);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHPHASE_LOBBY", 1);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHPHASE_PREMATCH", 2);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHPHASE_MATCH", 3);
    Constant_1410572A0(g_Context_14D4EA680, "MATCHPHASE_EPILOGUE", 4);
    {
        static Entry entry;
        entry.m_pszDescription = "Is high performance dev server";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsHighPerfDevServer";
        entry.m_pszFunction = "IsHighPerfDevServer";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 6;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_80_140E62DF0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Send a telemetry event to stryder - please talk to MikeK/Slothy before you add a new one or call it more often";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "TelemetryEvent";
        entry.m_pszFunction = "TelemetryEvent";
        entry.m_nFlags = 0;
        Bind_1407A6960(&entry, Method_140E48160);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_81_140E62D80);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "LogPlayerMatchStat_KilledAPilot";
        entry.m_pszFunction = "LogPlayerMatchStat_KilledAPilot";
        entry.m_nFlags = 0;
        Bind_1406997E0(&entry, Method_140E48180);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_82_140E62CE0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "LogPlayerMatchStat_Death";
        entry.m_pszFunction = "LogPlayerMatchStat_Death";
        entry.m_nFlags = 0;
        Bind_1406997E0(&entry, Method_140E481D0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_83_140E62C40);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "LogPlayerMatchStat_EarnedXP";
        entry.m_pszFunction = "LogPlayerMatchStat_EarnedXP";
        entry.m_nFlags = 0;
        Bind_140D114F0(&entry, Method_140E48220);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_84_140E62B80);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "LogPlayerMatchStat_UsedBurncard";
        entry.m_pszFunction = "LogPlayerMatchStat_UsedBurncard";
        entry.m_nFlags = 0;
        Bind_140D114F0(&entry, Method_140E48280);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_85_140E62AC0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "LogPlayerMatchStat_HappyHourMeritsGiven";
        entry.m_pszFunction = "LogPlayerMatchStat_HappyHourMeritsGiven";
        entry.m_nFlags = 0;
        Bind_140D114F0(&entry, Method_140E482E0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_86_140E62A00);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "ShouldAwardHappyHourBonus";
        entry.m_pszFunction = "ShouldAwardHappyHourBonus";
        entry.m_nFlags = 0;
        Bind_140699C20(&entry, Method_140E48340);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_87_140E62960);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SvDemo_ConsistencyCheckString";
        entry.m_pszFunction = "Script_SvDemo_ConsistencyCheckString";
        entry.m_nFlags = 0;
        Bind_140698E30(&entry, Method_140E49290);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_88_140E628F0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SvDemo_ConsistencyCheckInt";
        entry.m_pszFunction = "Script_SvDemo_ConsistencyCheckInt";
        entry.m_nFlags = 0;
        Bind_140698290(&entry, Method_1401B3280);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_89_1407AEC60);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SvDemo_ConsistencyCheckFloat";
        entry.m_pszFunction = "Script_SvDemo_ConsistencyCheckFloat";
        entry.m_nFlags = 0;
        Bind_1406993D0(&entry, Method_1401B3280);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_90_1407AEC60);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SvDemo_ConsistencyCheckEnt";
        entry.m_pszFunction = "SvDemo_ConsistencyCheckEntIndex";
        entry.m_nFlags = 0;
        Bind_1406997E0(&entry, Method_1401B3280);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_91_140E62890);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Look up a list of players in the specified ranked period name";
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "string rankedPeriodName, array<entity>";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "LookupRankedPosForPlayers";
        entry.m_pszFunction = "Script_LookupRankPosForPlayers";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_92_1407AEC60);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Send all players on the server back to the party server / screen";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SendAllPlayersBackToPartyScreen";
        entry.m_pszFunction = "Script_SendAllPlayersBackToPartyScreen";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_93_140E62820);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Creates an explosion. Does damage in an area, moves physics objects, plays effects. Explosion( center, attacker, inflictor, damage, damageHeavyArmor, innerRadius, outerRadius, flags, projectileLaunchOrigin, explosionForce, scriptDamageFlags, scriptDamageSourceIdentifier, impactEffectTableName )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Explosion";
        entry.m_pszFunction = "Script_Explosion";
        entry.m_nFlags = 0;
        Bind_140E5ECB0(&entry, Method_140D49AE0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_94_140E62630);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Creates an explosion. Does damage in an area, moves physics objects, plays effects. Explosion_DamageDefSimple( damageDefID, center, attacker, inflictor, projectileLaunchOrigin )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Explosion_DamageDefSimple";
        entry.m_pszFunction = "Script_Explosion_DamageDefSimple";
        entry.m_nFlags = 0;
        Bind_140E5EF50(&entry, Method_140D49DB0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_95_140E62580);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Same as Explosion_DamageDefSimple but specify damage and radius. Explosion_DamageDef( damageDefID, center, attacker, inflictor, damage, damageHeavyArmor, innerRadius, outerRadius, projectileLaunchOrigin )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Explosion_DamageDef";
        entry.m_pszFunction = "Script_Explosion_DamageDef";
        entry.m_nFlags = 0;
        Bind_140E5F070(&entry, Method_140D49C40);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_96_140E62440);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Does silent, invisible damage in a spherical area. RadiusDamage( center, attacker, inflictor, damage, damageHeavyArmor, innerRadius, outerRadius, flags, distanceFromAttacker, explosionForce, scriptDamageFlags, scriptDamageSourceIdentifier )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "RadiusDamage";
        entry.m_pszFunction = "Script_RadiusDamage";
        entry.m_nFlags = 0;
        Bind_140E5F250(&entry, Method_140D49F00);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_97_140E62270);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Does silent, invisible damage in a spherical area. RadiusDamage_DamageDefSimple( damagedefID, center, attacker, inflictor, distanceFromAttacker )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "RadiusDamage_DamageDefSimple";
        entry.m_pszFunction = "RadiusDamage_DamageDefSimple";
        entry.m_nFlags = 0;
        Bind_140E5F4C0(&entry, Method_140D4A2F0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_98_140E621B0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Same as RadiusDamage_DamageDefSimple but specify damage and radius. RadiusDamage_DamageDef( damagedefID, center, attacker, inflictor, damage, damageHeavyArmor, innerRadius, outerRadius, distanceFromAttacker )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "RadiusDamage_DamageDef";
        entry.m_pszFunction = "RadiusDamage_DamageDef";
        entry.m_nFlags = 0;
        Bind_140E5F5E0(&entry, Method_140D4A0E0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_99_140E62060);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns an entity representing the specified team";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetTeamEnt";
        entry.m_pszFunction = "Script_GetTeamEnt";
        entry.m_nFlags = 0;
        Bind_140699850(&entry, Method_140E488A0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_100_140E61FE0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Begin registration of remote functions and script network vars.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Remote_BeginRegisteringFunctions";
        entry.m_pszFunction = "Script_Remote_BeginRegisteringFunctions_Server";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_101_140E61F70);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Begin registration of remote functions and script network vars for the level script.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Remote_BeginRegisteringLevelFunctions";
        entry.m_pszFunction = "Script_Remote_BeginRegisteringLevelFunctions_Server";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_102_140E61EF0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Register a function name to be used in remote calls.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Remote_RegisterUntypedFunction_deprecated";
        entry.m_pszFunction = "Script_Remote_RegisterUntypedFunction_Server";
        entry.m_nFlags = 0;
        Bind_140698E30(&entry, Method_140E43B20);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_103_140E61E10);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Register a function name to be used in remote calls. Specify argument types with \"bool\", \"int\", \"float\", \"vector\", and \"entity\". \"int\" must be followed by min, max + 1. \"float\" and \"vector\" must be followed by min, max, bit count. The value will be rounded to the nearest 1/2^(bit count) fraction of the specified range. Use 32 to send perfectly precise values.";
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "string functionName, ...";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "Remote_RegisterUIFunction";
        entry.m_pszFunction = "Script_Remote_RegisterUIFunction_Server";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_104_140E5F7C0);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Same as Remote_RegisterUIFunction, but the function is not required to exist. Useful for dev-only functions.";
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "string functionName, ...";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "Remote_RegisterUIFunction_Optional";
        entry.m_pszFunction = "Script_Remote_RegisterUIFunction_Optional_Server";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_105_140E5F7C0);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Register a function name to be used in remote calls. Specify argument types with \"bool\", \"int\", \"float\", \"vector\", and \"entity\". \"int\" must be followed by min, max + 1. \"float\" and \"vector\" must be followed by min, max, bit count. The value will be rounded to the nearest 1/2^(bit count) fraction of the specified range. Use 32 to send perfectly precise values.";
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "string functionName, ...";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "Remote_RegisterClientFunction";
        entry.m_pszFunction = "Script_Remote_RegisterClientFunction_Server";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_106_140E5F800);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Same as Remote_RegisterClientFunction, but the function is not required to exist. Useful for dev-only functions.";
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "string functionName, ...";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "Remote_RegisterClientFunction_Optional";
        entry.m_pszFunction = "Script_Remote_RegisterClientFunction_Optional_Server";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_107_140E5F800);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Finish registration of remote functions and script network vars.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Remote_EndRegisteringFunctions";
        entry.m_pszFunction = "Script_Remote_EndRegisteringFunctions_Server";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_108_140E61D80);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Finish registration of remote functions and script network vars for the level script.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "Remote_EndRegisteringLevelFunctions";
        entry.m_pszFunction = "Script_Remote_EndRegisteringLevelFunctions_Server";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_109_140E61CF0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a player, function name, and optional parameters, call function in client script. Then call it again if we rewind and play a kill replay. The command will not reach the client at all if called during a span of time the player skips because they were watching a replay. Allowed var types are null, bool, int, and float.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = ".es";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 1;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "player, functionName, [param1], [param2], [param3], ...";
        entry.m_pszScriptName = "Remote_CallFunction_Replay";
        entry.m_pszFunction = "Script_Remote_CallFunction_Replay";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_110_140E5F840);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a player, function name, and optional parameters, call function in client script. Does not get called again in replays. Allowed var types are null, bool, int, and float.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = ".es";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 1;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "player, functionName, [param1], [param2], [param3], ...";
        entry.m_pszScriptName = "Remote_CallFunction_NonReplay";
        entry.m_pszFunction = "Script_Remote_CallFunction_NonReplay";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_111_140E5F880);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Given a player, function name, and optional parameters, call function in UI script. Allowed var types are null, bool, int, and float.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = ".es";
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 1;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "player, functionName, [param1], [param2], [param3], ...";
        entry.m_pszScriptName = "Remote_CallFunction_UI";
        entry.m_pszFunction = "Script_Remote_CallFunction_UI";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_112_140E5F8C0);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Loads an anim_recording asset generated by bakery.";
        entry.m_pszReturnType = "var";
        entry.m_pszArgTypes = "asset recordedAnimPath";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "LoadRecordedAnimation";
        entry.m_pszFunction = "Script_LoadRecordedAnimation";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_113_140E5F900);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns the duration in seconds of the recorded anim.";
        entry.m_pszReturnType = "float";
        entry.m_pszArgTypes = "var recordedAnim";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "GetRecordedAnimationDuration";
        entry.m_pszFunction = "Script_GetRecordedAnimationDuration";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_114_140E5FA70);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Calculates the position of the first frame of the recorded animation if it were played so that its reference origin/angles line up with the given origin/angles.";
        entry.m_pszReturnType = "vector";
        entry.m_pszArgTypes = "var recordedAnim, vector refOrg, vector refAng";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "GetRecordedAnimationStartForRefPoint";
        entry.m_pszFunction = "Script_GetRecordedAnimationStartForRefPoint";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_115_140E5FAF0);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Do a save,  SaveGame_Create( string saveName, int saveVersion, int start_point ) ";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SaveGame_Create";
        entry.m_pszFunction = "Script_SaveGame_Create";
        entry.m_nFlags = 0;
        Bind_140E5FB30(&entry, Method_1401B3280);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_116_1407AEC60);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Do a save,  SaveGame_Create( string saveName, int saveVersion, float delay, int trycount ) , will call back  'bool CodeCallback_SaveGameIsSafeToCommit()' to validate it is ok to commit the save file.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SaveGame_CreateWithCommitDelay";
        entry.m_pszFunction = "Script_SaveGame_CreateWithCommitDelay";
        entry.m_nFlags = 0;
        Bind_140E5FC00(&entry, Method_1401B3280);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_117_1407AEC60);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "If their is an outstanding save commit, accept it asap.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SaveGame_Commit";
        entry.m_pszFunction = "Script_SaveGame_Commit";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_118_1407AEC60);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "If their is an outstanding save commit, reject it asap.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SaveGame_Reject";
        entry.m_pszFunction = "Script_SaveGame_Reject";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_119_1407AEC60);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Do a restore,  SaveGame_Load( string saveName )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SaveGame_Load";
        entry.m_pszFunction = "Script_SaveGame_Load";
        entry.m_nFlags = 0;
        Bind_140698E30(&entry, Method_1401B3280);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_120_1407AEC60);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Checks if a file is ok to use. SaveGame_IsValid( string saveName )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SaveGame_IsLoadable";
        entry.m_pszFunction = "Script_SaveGame_IsLoadable";
        entry.m_nFlags = 0;
        Bind_140317360(&entry, Method_1401F9930);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_121_1407AD660);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Checks if a file is ok to get map/version/.. from . SaveGame_IsReadable( string saveName )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SaveGame_IsReadable";
        entry.m_pszFunction = "Script_SaveGame_IsReadable";
        entry.m_nFlags = 0;
        Bind_140317360(&entry, Method_1401F9930);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_122_1407AD660);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Return the script version of a save load. SaveGame_GetVersion( string saveName ) ";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SaveGame_GetVersion";
        entry.m_pszFunction = "Script_SaveGame_GetVersion";
        entry.m_nFlags = 0;
        Bind_1406981B0(&entry, Method_1403B4850);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_123_1407AD5D0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Return the script start point of a save load. SaveGame_GetStartPoint( string saveName )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SaveGame_GetStartPoint";
        entry.m_pszFunction = "Script_SaveGame_GetStartPoint";
        entry.m_nFlags = 0;
        Bind_1406981B0(&entry, Method_1403B4850);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_124_1407AD5D0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Return the map name of a save load. SaveGame_GetMapName( string saveName ) ";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "SaveGame_GetMapName";
        entry.m_pszFunction = "Script_SaveGame_GetMapName";
        entry.m_nFlags = 0;
        Bind_140699E40(&entry, Method_1401FF240);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_125_1407AD4F0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Loads a new level. The data in transitionStruct can be read in the next level with GetLevelTransitionStruct().";
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "string mapname, LevelTransitionStruct transitionStruct";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "ChangeLevel";
        entry.m_pszFunction = "Script_ChangeLevel";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_126_140E5FD20);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Reads the transition data set by ChangeLevel() on the previous map. Returns null if this is the first map or the previous map didn't supply any data.";
        entry.m_pszReturnType = "LevelTransitionStruct ornull";
        entry.m_pszArgTypes = "";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "GetLevelTransitionStruct";
        entry.m_pszFunction = "Script_GetLevelTransitionStruct";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_127_140E5FD60);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "SetTimeshiftTimeOfDay_Night";
        entry.m_pszFunction = "Script_SetTimeshiftTimeOfDay_Night";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_128_140E61C70);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "SetTimeshiftTimeOfDay_Day";
        entry.m_pszFunction = "Script_SetTimeshiftTimeOfDay_Day";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_129_140E61BF0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "int skinIndex";
        entry.m_pszScriptName = "SetTimeshiftArmDeviceSkin";
        entry.m_pszFunction = "Script_SetTimeshiftArmDeviceSkin";
        entry.m_nFlags = 0;
        Bind_140698290(&entry, Method_140E488C0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_130_140E61B60);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "vector center, float radiusStart, float radiusEnd, float timeStart, float timeEnd";
        entry.m_pszScriptName = "SetDeathFieldParams";
        entry.m_pszFunction = "Script_SetDeathFieldParams";
        entry.m_nFlags = 0;
        Bind_140E5FDA0(&entry, Method_140E48910);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_131_140E61AB0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "SetTeamRelationshipRulesForPVE";
        entry.m_pszFunction = "Script_SetTeamRelationshipRulesForPVE";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_132_140E61A20);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "string weaponName";
        entry.m_pszScriptName = "WeaponIsPrecached";
        entry.m_pszFunction = "Script_WeaponIsPrecached";
        entry.m_nFlags = 0;
        Bind_140317360(&entry, Method_140E48AC0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_133_140E619B0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "asset modelAssetName";
        entry.m_pszScriptName = "ModelIsPrecached";
        entry.m_pszFunction = "Script_ModelIsPrecached";
        entry.m_nFlags = 0;
        Bind_140317360(&entry, Method_140E48AE0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_134_140E61950);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Creates a rope between two points or entities.";
        entry.m_pszReturnType = "entity";
        entry.m_pszArgTypes = "vector start, vector end, float length = 0, entity startEnt = null, entity endEnt = null, int startAttachment = 0, int endAttachment = 0, int width = 2, string material = \"\", int segmentCount = 0";
        entry.m_b28 = 0;
        entry.m_pszScriptName = "CreateRope";
        entry.m_pszFunction = "Script_CreateRope";
        entry.m_nFlags = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_135_140E5FEC0);
        Register_141056040(g_Context_14D4EA680, &entry, true);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Gets the overall skill of the given team";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetTeamSkill";
        entry.m_pszFunction = "Script_GetTeamSkill";
        entry.m_nFlags = 0;
        Bind_14069A050(&entry, Method_140E48FA0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_136_140E61870);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Gets the name of this server's datacenter";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "GetDatacenterName";
        entry.m_pszFunction = "Script_GetDatacenterName";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 34;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_137_140E61810);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Executes a server console cmd.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "ServerCommand";
        entry.m_pszFunction = "Script_ServerCommand";
        entry.m_nFlags = 0;
        Bind_140698E30(&entry, Method_140E492C0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_138_140E61790);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "string className, string scriptName, string editorClass";
        entry.m_pszScriptName = "BlockMapEntityParseCreationOf";
        entry.m_pszFunction = "Script_BlockMapEntityParseCreationOf";
        entry.m_nFlags = 0;
        Bind_140E5FF00(&entry, Method_140D56A80);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_139_140E61730);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "bool";
        entry.m_pszArgTypes = "entity player, entity target";
        entry.m_pszScriptName = "ValidateSpottedEnemyForPlayer";
        entry.m_pszFunction = "Script_ValidateSpottedEnemyForPlayer";
        entry.m_nFlags = 0;
        Bind_140E5FFD0(&entry, Method_140E49300);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_140_140E616A0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "";
        entry.m_pszScriptName = "PersistenceRequestGlobalSave";
        entry.m_pszFunction = "Script_PersistenceRequestGlobalSave";
        entry.m_nFlags = 0;
        entry.m_nReturnType = 0;
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_141_1407AEC60);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "entity";
        entry.m_pszArgTypes = "string guid";
        entry.m_pszScriptName = "GetEntityForGUID";
        entry.m_pszFunction = "Script_GetEntityForGUID";
        entry.m_nFlags = 0;
        Bind_14069A750(&entry, Method_140B598F0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_142_140E61640);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "One player reports cheater to anti-cheat system. ReportCheater( string reportedGUID, string reportingGUID, string descr )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "ReportCheater";
        entry.m_pszFunction = "Script_ReportCheater";
        entry.m_nFlags = 0;
        Bind_140E5FF00(&entry, Method_140E49250);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_143_140E615D0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "One player reports another player for text chat abuse. ReportCheater( string targetUid, string petitionerUid, string category )";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "ReportAbusiveChat";
        entry.m_pszFunction = "Script_ReportAbusiveChat";
        entry.m_nFlags = 0;
        Bind_140E5FF00(&entry, Method_140E49270);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_144_140E61560);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "MayAttachZiplineAtPoint";
        entry.m_pszFunction = "MayAttachZiplineAtPoint";
        entry.m_nFlags = 0;
        Bind_14069C0E0(&entry, Method_140FB0380);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_145_140E61500);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = "void";
        entry.m_pszArgTypes = "vector targetPos";
        entry.m_pszScriptName = "BotsSetSkydiveTargetPos";
        entry.m_pszFunction = "Script_BotsSetSkydiveTargetPos";
        entry.m_nFlags = 0;
        Bind_140699C90(&entry, Method_1401B3280);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_146_1407AEC60);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NO_DAMAGEOWNER", 1);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_MASK_BRUSHONLY", 2);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_INCLUDE_ENTITIES", 4);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NOSOUND_FOR_ALLIES", 8);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NO_NPC_SOUND_EVENT", 16);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_SKEW_FORCE_UPWARD", 32);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NODAMAGE", 64);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_REPEATABLE", 128);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NOFIREBALL", 256);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NOCLAMPMIN", 512);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NOCLAMPMAX", 1024);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_GENERIC_DAMAGE", 2048);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_NOWEAPONS", 4096);
    Constant_1410572A0(g_Context_14D4EA680, "SF_ENVEXPLOSION_ALIVE_ONLY", 8192);
    Constant_1410572A0(g_Context_14D4EA680, "IEF_SERVER_SIDE_EFFECT", 512);
    Context* callbacks = g_Context_14D4EA680;
    callbacks->start = Start_140D0EB40;
    callbacks->end = End_140D0EC00;
    Register_140BBA540(g_System_141724338);
    Register_140CB8EF0();
    Register_140FEA950();
    Register_1410464A0(g_Context_14D4EA680);
    Register_140BFEAB0();
    Register_140FBD4F0(g_Context_14D4EA680);
    Register_140E0BDE0(g_Context_14D4EA680);
    Register_140E23AF0(g_Context_14D4EA680);
    {
        static Entry entry;
        entry.m_pszDescription = "Play a first-person animation.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PlayFirstPersonAnimation";
        entry.m_pszFunction = "ScriptPlayFirstPersonAnimation";
        entry.m_nFlags = 0;
        Bind_14070AFD0(&entry, Method_140DDB740);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_170_140E61490);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if given player is playing a first-person animation only.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsPlayingFirstPersonAnimation";
        entry.m_pszFunction = "ScriptIsPlayingFirstPersonAnimation";
        entry.m_nFlags = 0;
        Bind_140699C20(&entry, Method_140BFD220);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_171_140E613D0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Play a first-person animation.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PlayThirdPersonAnimation";
        entry.m_pszFunction = "ScriptPlayThirdPersonAnimation";
        entry.m_nFlags = 0;
        Bind_14070AFD0(&entry, Method_140DDB7B0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_172_140E61360);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if given player is playing a third-person animation only.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsPlayingThirdPersonAnimation";
        entry.m_pszFunction = "ScriptIsPlayingThirdPersonAnimation";
        entry.m_nFlags = 0;
        Bind_140699C20(&entry, Method_140BFD2E0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_173_140E612F0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Play a first-person and third-person animation.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PlayFirstAndThirdPersonAnimation";
        entry.m_pszFunction = "ScriptPlayFirstAndThirdPersonAnimation";
        entry.m_nFlags = 0;
        Bind_140E60070(&entry, Method_140DDBD40);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_174_140E61280);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if given player is playing a first-person and third-person animation.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsPlayingFirstAndThirdPersonAnimation";
        entry.m_pszFunction = "ScriptIsPlayingFirstAndThirdPersonAnimation";
        entry.m_nFlags = 0;
        Bind_140699C20(&entry, Method_140BFD340);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_175_140E611C0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Play a first-person and third-person animation while parented to something.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "PlayParentedFirstAndThirdPersonAnimation";
        entry.m_pszFunction = "ScriptPlayParentedFirstAndThirdPersonAnimation";
        entry.m_nFlags = 0;
        Bind_140E60140(&entry, Method_140DDC1A0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_176_140E61100);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Returns true if given player is playing a first-person and third-person animation while parented to something.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "IsPlayingParentedFirstAndThirdPersonAnimation";
        entry.m_pszFunction = "ScriptIsPlayingParentedFirstAndThirdPersonAnimation";
        entry.m_nFlags = 0;
        Bind_140699C20(&entry, Method_140BFD400);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_177_140E61040);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "Stop playing scripted first-person and/or third-person animation on the player.";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "StopPlayingAnimation";
        entry.m_pszFunction = "ScriptStopPlayingAnimation";
        entry.m_nFlags = 0;
        Bind_1406997E0(&entry, Method_140DDC7A0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_178_140E60FE0);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "CreatePlayAnimationEntityBlocker";
        entry.m_pszFunction = "ScriptCreatePlayAnimationEntityBlocker";
        entry.m_nFlags = 0;
        Bind_1407A2C40(&entry, Method_140DDD040);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_179_140E60F20);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }
    {
        static Entry entry;
        entry.m_pszDescription = "";
        entry.m_ParamVec.Clear();
        entry.m_pParamTypes = nullptr;
        entry.m_nParamCount = 0;
        entry.m_bIsStatic = 0;
        entry.m_pszReturnType = nullptr;
        entry.m_pszArgTypes = nullptr;
        entry.m_pszScriptName = "DestroyPlayAnimationEntityBlocker";
        entry.m_pszFunction = "ScriptDestroyPlayAnimationEntityBlocker";
        entry.m_nFlags = 0;
        Bind_1406997E0(&entry, Method_140DDD0A0);
        entry.m_pAdapter = reinterpret_cast<void*>(Callback_180_140E60E80);
        Register_141056040(g_Context_14D4EA680, &entry, false);
    }

    if (g_Server_14D4EC368->mode == 1 && g_Settings_142327D88->enabled)
    {
        Load_140E42300(g_Scripts_1427B28E0, g_Context_14D4EA680);
        FinalizeVM_1410656A0(g_Context_14D4EA680->vm);
        Finalize_141055290(g_Context_14D4EA680);
    }
    else
        Precompile_1410559F0(g_Context_14D4EA680, "CodeCallback_Precompile");
    return true;
}
} // namespace src_u12

// --- Merged from sw4_register_entity_iteration_large.cpp ---
namespace src_u13 {
// Server entity iteration registration.

namespace EntityIterationScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags = 1;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type = 33;
    Arguments args;
    void (*callback)();
};

extern "C" void* g_ServerVM_14D4EA680;
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[index] = value;
}
}

extern "C" void Constant_1410572A0(void*, const char*, int);
extern "C" void Callback_140E64F40();
extern "C" void Callback_140E64E90();
extern "C" void Callback_140E64E30();
extern "C" void Callback_140E64DD0();
extern "C" void Callback_140E64C70();
extern "C" void Callback_140E5DC30();
extern "C" void Callback_140E5DCA0();
extern "C" void Callback_140E64BF0();
extern "C" void Callback_140E64B60();
extern "C" void Callback_140E64AD0();
extern "C" void Callback_140E649E0();
extern "C" void Callback_140E648E0();
extern "C" void Callback_140E64860();
extern "C" void Callback_140E647C0();
extern "C" void Callback_140E64740();
extern "C" void Callback_140E646A0();

// @decomp va=0x140e40530 symbol=RegisterEntityIteration_140E40530 status=cleaned name=RegisterEntityIteration subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterEntityIteration_140E40530()
{
    using namespace EntityIterationScript;
    void* vm = g_ServerVM_14D4EA680;
    {
        static Entry entry;
        entry.type = 13;
        entry.args.count = 0;
        entry.help = "Begin an iteration over the list of entities";
        entry.name = "Entities_First";
        entry.native = "Entities_First";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.callback = Callback_140E64F40;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Continue an iteration over the list of entities, providing reference to a previously found entity";
        entry.name = "Entities_Next";
        entry.native = "Entities_Next";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140E64E90;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Creates an entity by classname but does not spawn it.  Call DispatchSpawn( ent ) to spawn the entity into the level.";
        entry.name = "Entities_CreateByClassname";
        entry.native = "Entities_CreateByClassname";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 34);
        entry.callback = Callback_140E64E30;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "";
        entry.name = "Entities_CreateProjectileByClassname";
        entry.native = "Entities_CreateProjectileByClassname";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 34);
        Append(entry.args, 34);
        entry.callback = Callback_140E64DD0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Create an entity based on the named template.  If no template found, returns null.";
        entry.name = "Entities_CreateByTemplate";
        entry.native = "Entities_CreateByTemplate";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 34);
        entry.callback = Callback_140E64C70;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Create zero or more entities from templates that match the given string, and return them as an array. Wildcards allowed.";
        entry.returnType = "array< entity >";
        entry.params = "string pointTemplate";
        entry.flags = 0;
        entry.name = "Entities_CreateByTemplateMultiple";
        entry.native = "Entities_CreateByTemplateMultiple";
        entry.paramCount = 0;
        entry.callback = Callback_140E5DC30;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Create zero or more entities from point-templates that match the given string, and return them as an array. Wildcards allowed.";
        entry.returnType = "array< entity >";
        entry.params = "string pointTemplate, vector origin, vector angles";
        entry.flags = 0;
        entry.name = "Entities_CreateByPointTemplates";
        entry.native = "Entities_CreateByPointTemplates";
        entry.paramCount = 0;
        entry.callback = Callback_140E5DCA0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by class name. Pass 'null' to start an iteration, or reference to a previously found entity to continue a search";
        entry.name = "Entities_FindByClassname";
        entry.native = "Entities_FindByClassname";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_140E64BF0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by name. Pass 'null' to start an iteration, or reference to a previously found entity to continue a search";
        entry.name = "Entities_FindByName";
        entry.native = "Entities_FindByName";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_140E64B60;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities within a radius. Pass 'null' to start an iteration, or reference to a previously found entity to continue a search";
        entry.name = "Entities_FindInSphere";
        entry.native = "Entities_FindInSphere";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 3);
        Append(entry.args, 1);
        entry.callback = Callback_140E64AD0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by targetname. Pass 'null' to start an iteration, or reference to a previously found entity to continue a search";
        entry.name = "Entities_FindByTarget";
        entry.native = "Entities_FindByTarget";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_140E649E0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by model name. Pass 'null' to start an iteration, or reference to a previously found entity to continue a search";
        entry.name = "Entities_FindByModel";
        entry.native = "Entities_FindByModel";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 34);
        entry.callback = Callback_140E648E0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by name nearest to a point.";
        entry.name = "Entities_FindByNameNearest";
        entry.native = "Entities_FindByNameNearest";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 34);
        Append(entry.args, 3);
        Append(entry.args, 1);
        entry.callback = Callback_140E64860;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by name within a radius. Pass 'null' to start an iteration, or reference to a previously found entity to continue a search";
        entry.name = "Entities_FindByNameWithin";
        entry.native = "Entities_FindByNameWithin";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 4);
        Append(entry.args, 13);
        Append(entry.args, 34);
        Append(entry.args, 3);
        Append(entry.args, 1);
        entry.callback = Callback_140E647C0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by class name nearest to a point.";
        entry.name = "Entities_FindByClassnameNearest";
        entry.native = "Entities_FindByClassnameNearest";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 34);
        Append(entry.args, 3);
        Append(entry.args, 1);
        entry.callback = Callback_140E64740;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Find entities by class name within a radius. Pass 'null' to start an iteration, or reference to a previously found entity to continue a search";
        entry.name = "Entities_FindByClassnameWithin";
        entry.native = "Entities_FindByClassnameWithin";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 4);
        Append(entry.args, 13);
        Append(entry.args, 34);
        Append(entry.args, 3);
        Append(entry.args, 1);
        entry.callback = Callback_140E646A0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
} // namespace src_u13

// --- Merged from sw4_register_spawner_large.cpp ---
namespace src_u14 {
// Server spawner registration.

namespace SpawnerScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags = 1;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type = 33;
    Arguments args;
    void (*callback)();
};

extern "C" void* g_ServerVM_14D4EA680;
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[index] = value;
}
}

extern "C" void Callback_140E5D0E0();
extern "C" void Callback_140E5D280();
extern "C" void Callback_140E67F40();

// @decomp va=0x140e0bde0 symbol=RegisterSpawner_140E0BDE0 status=cleaned name=RegisterSpawner subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterSpawner_140E0BDE0()
{
    using namespace SpawnerScript;
    void* vm = g_ServerVM_14D4EA680;
    {
        static Entry entry;
        entry.flags = 0;
        entry.help = "Get array of spawners matching a class name";
        entry.returnType = "array< entity >";
        entry.params = "string name";
        entry.name = "GetSpawnerArrayByClassName";
        entry.native = "GetSpawnerArrayByClassName";
        entry.paramCount = 0;
        entry.callback = Callback_140E5D0E0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Get array of spawners matching a script name";
        entry.returnType = "array< entity >";
        entry.params = "string name";
        entry.flags = 0;
        entry.name = "GetSpawnerArrayByScriptName";
        entry.native = "GetSpawnerArrayByScriptName";
        entry.paramCount = 0;
        entry.callback = Callback_140E5D280;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Get spawner matching the given script name. It will script error if no spawner is found or more than one entity is found.";
        entry.name = "GetSpawnerByScriptName";
        entry.native = "GetSpawnerByScriptName";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 34);
        entry.callback = Callback_140E67F40;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
} // namespace src_u14

// --- Merged from sw4_register_threat_detection_large.cpp ---
namespace src_u15 {
// Server threat detection registration.

namespace ThreatDetectionScript
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags = 1;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type = 33;
    Arguments args;
    void (*callback)();
};

extern "C" void* g_ServerVM_14D4EA680;
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[index] = value;
}
}

extern "C" void Constant_1410572A0(void*, const char*, int);
extern "C" void Callback_140E5D5C0();
extern "C" void Callback_140E5D600();
extern "C" void Callback_140E5D790();
extern "C" void Callback_140E5D7D0();
extern "C" void Callback_140E5D980();

// @decomp va=0x140e23af0 symbol=RegisterThreatDetection_140E23AF0 status=cleaned name=RegisterThreatDetection subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterThreatDetection_140E23AF0()
{
    using namespace ThreatDetectionScript;
    void* vm = g_ServerVM_14D4EA680;
    {
        static Entry entry;
        entry.help = "Start monitoring a player for threat against them and generating script callbacks when threatened. If exclusiveThreatTypes array is empty then consider all threats, otherwise only consider the threat types in the array";
        entry.returnType = "void";
        entry.params = "entity player, array< int > exclusiveThreatTypes";
        entry.flags = 0;
        entry.name = "ThreatDetection_StartMonitoringPlayer";
        entry.native = "StartMonitoringPlayer";
        entry.paramCount = 0;
        entry.callback = Callback_140E5D5C0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "void";
        entry.params = "entity player";
        entry.flags = 0;
        entry.name = "ThreatDetection_StopMonitoringPlayer";
        entry.native = "StopMonitoringPlayer";
        entry.paramCount = 0;
        entry.callback = Callback_140E5D600;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "If lifespan is 0 then it must be removed manually";
        entry.returnType = "int";
        entry.params = "int threatType, vector origin, float height, float radius, float durationUntilActive, float decayScalar, int team, float lifespan, entity owner";
        entry.flags = 0;
        entry.name = "ThreatDetection_CreateThreatZoneCylinder";
        entry.native = "CreateThreatZoneCylinder";
        entry.paramCount = 0;
        entry.callback = Callback_140E5D790;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "";
        entry.returnType = "void";
        entry.params = "int zoneID, vector origin";
        entry.flags = 0;
        entry.name = "ThreatDetection_UpdateThreatZoneOrigin";
        entry.native = "UpdateThreatZoneOrigin";
        entry.paramCount = 0;
        entry.callback = Callback_140E5D7D0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.help = "Can only remove zones with 0 lifespan";
        entry.returnType = "void";
        entry.params = "int zoneID";
        entry.flags = 0;
        entry.name = "ThreatDetection_RemoveThreatZone";
        entry.native = "RemoveThreatZone";
        entry.paramCount = 0;
        entry.callback = Callback_140E5D980;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    Constant_1410572A0(vm, "TDT_INVALID", 4294967295);
    Constant_1410572A0(vm, "TDT_HOSTILE_ENTITY_PROXIMITY", 1);
    Constant_1410572A0(vm, "TDT_HOSTILE_ENTITY_VIEW", 0);
    Constant_1410572A0(vm, "TDT_FIRST_ZONE", 2);
    Constant_1410572A0(vm, "TDT_MAX", 30);
    Constant_1410572A0(vm, "TDS_NONE", 0);
    Constant_1410572A0(vm, "TDS_VIEW_WATCH", 1);
    Constant_1410572A0(vm, "TDS_VIEW_AIM", 2);
    Constant_1410572A0(vm, "TDS_VIEW_SNIPE", 3);
    Constant_1410572A0(vm, "TDS_PROXIMITY_FAR", 4);
    Constant_1410572A0(vm, "TDS_PROXIMITY_MED", 5);
    Constant_1410572A0(vm, "TDS_PROXIMITY_NEAR", 6);
    Constant_1410572A0(vm, "TDF_NONE", 0);
    Constant_1410572A0(vm, "TDF_MULTIPLE", 1);
    Constant_1410572A0(vm, "TDF_ABOVE", 2);
    Constant_1410572A0(vm, "TDF_BELOW", 4);
    Constant_1410572A0(vm, "TDF_AHEAD", 8);
    Constant_1410572A0(vm, "TDF_BEHIND", 16);
    Constant_1410572A0(vm, "TDF_FLANK", 32);
    Constant_1410572A0(vm, "TDF_SURROUND", 64);
    Constant_1410572A0(vm, "TDF_ADVANCE", 1024);
    Constant_1410572A0(vm, "TDF_WITHDRAW", 2048);
    Constant_1410572A0(vm, "TDF_CHASE", 4096);
    Constant_1410572A0(vm, "TDF_STATIC", 8192);
    Constant_1410572A0(vm, "TDZ_INVALID", 0);
}
} // namespace src_u15

// --- Merged from sw4_script_params_large.cpp ---
namespace src_u16 {
// Server set script arguments.

namespace ServerParameters
{
struct Arguments
{
    int* memory;
    s64 capacity;
    s64 growth;
    int count;
    ~Arguments();
};

struct Entry
{
    const char* name;
    const char* native;
    const char* help;
    const char* returnType;
    const char* params;
    byte flags = 1;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type = 0x21;
    Arguments args;
    void (*callback)();
};

extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
static FORCEINLINE void Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[index] = value;
}
}

using namespace ServerParameters;

// @decomp va=0x140e5f250 symbol=SetScriptArguments_140E5F250 status=cleaned name=SetScriptArguments subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetScriptArguments_140E5F250(Entry* entry)
{
    entry->type = 0;
    entry->args.growth = 1;
    Reserve_140317430(&entry->args, 12);
    Append(entry->args, 3);
    Append(entry->args, 13);
    Append(entry->args, 13);
    Append(entry->args, 1);
    Append(entry->args, 1);
    Append(entry->args, 1);
    Append(entry->args, 1);
    Append(entry->args, 5);
    Append(entry->args, 1);
    Append(entry->args, 1);
    Append(entry->args, 5);
    Append(entry->args, 5);
}
} // namespace src_u16
