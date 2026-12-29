// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>
#include <stdlib.h>

// --- Merged from sw3_cphysforce_datamap_large.cpp ---
namespace src_u0 {
// Server CPhysForce datamap field registration.

namespace CPhysForceDataMap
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
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    void (*input)();
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 flatGroup;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

struct PhysicsOps
{
    void* methods;
    int type;
};
extern "C" bool g_OpsReady_16A31D900;
extern "C" PhysicsOps g_Ops_142392EB0[3];

static FORCEINLINE PhysicsOps* MotionOps()
{
    if (!g_OpsReady_16A31D900)
    {
        g_OpsReady_16A31D900 = true;
        g_Ops_142392EB0[0].type = 0;
        g_Ops_142392EB0[1].type = 1;
        g_Ops_142392EB0[2].type = 2;
    }
    _ReadWriteBarrier();
    return &g_Ops_142392EB0[2];
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172A050;
extern "C" Map g_Map_14172A5D0;
extern "C" void Input_140D8E380();
extern "C" void Input_140D8E390();
extern "C" void Input_140D8E3A0();
extern "C" void Input_140D8E5A0();

// @decomp va=0x140d8dce0 symbol=GetPhysForceDataMap status=cleaned name=GetPhysForceDataMap subsys=server_and_world
extern "C" Map* GetPhysForceDataMap(char* storage)
{
    static Names names = { "CPhysForce", 10, nullptr, 0, 0, 0 };
    g_Map_14172A050.parent = &g_Map_141727070;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pController", 0xb10, 1, 2, nullptr, MotionOps(), nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_nameAttach", 0xb18, 1, 6, "attach1", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_force", 0xb20, 1, 6, "force", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_forceTime", 0xb24, 1, 6, "forcetime", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_attachedObject", 0xb28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_integrator", 0xb30, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172A5D0, 64, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputActivate", 0x0, 1, 8, "Activate", nullptr, Input_140D8E380 },
        { 0, "InputDeactivate", 0x0, 1, 8, "Deactivate", nullptr, Input_140D8E390 },
        { 1, "InputForceScale", 0x0, 1, 8, "scale", nullptr, Input_140D8E3A0 },
        { 0, names.Get(storage, "ForceOff"), 0x0, 1, 32, nullptr, nullptr, Input_140D8E5A0 },
    };
    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_14172A050.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_14172A050.fields = &fields[1];
    }
    else
    {
        g_Map_14172A050.count = 1;
        g_Map_14172A050.fields = fields;
    }
    return &g_Map_14172A050;
}
}
} // namespace src_u0

// --- Merged from sw3_cpointplayermoveconstraint_datamap_large.cpp ---
namespace src_u1 {
// Server CPointPlayerMoveConstraint datamap field registration.

namespace CPointPlayerMoveConstraintDataMap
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
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    void (*input)();
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 flatGroup;
};
static_assert(sizeof(Field) == 112, "Field layout");

struct Map
{
    Field* fields;
    int count;
    byte pad[28];
    Map* parent;
};

extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172A760;
extern "C" byte g_Ops_14238CE08[];
extern "C" void Input_140DEA8B0();
extern "C" void Input_140DEAAE0();
extern "C" void Input_140DEABF0();
extern "C" void* GetSaveOps_140D10520();

// @decomp va=0x140dea4d0 symbol=GetPointPlayerMoveConstraintDataMap status=cleaned name=GetPointPlayerMoveConstraintDataMap subsys=server_and_world
extern "C" Map* GetPointPlayerMoveConstraintDataMap(char* storage)
{
    static Names names = { "CPointPlayerMoveConstraint", 26, nullptr, 0, 0, 0 };
    g_Map_14172A760.parent = &g_Map_141727070;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flRadius", 0xb10, 1, 6, "radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flConstraintWidth", 0xb14, 1, 6, "width", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSpeedFactor", 0xb18, 1, 6, "speedfactor", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_hConstrainedPlayers", 0xb20, 1, 2, nullptr, GetSaveOps_140D10520(), nullptr, nullptr, 32, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "ConstraintThink"), 0x0, 1, 32, nullptr, nullptr, Input_140DEABF0 },
        { 0, "InputTurnOn", 0x0, 1, 8, "TurnOn", nullptr, Input_140DEA8B0 },
        { 0, "InputTurnOff", 0x0, 1, 8, "TurnOff", nullptr, Input_140DEAAE0 },
        { 11, "m_OnConstraintBroken", 0xb40, 1, 22, "OnConstraintBroken", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_14172A760.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_14172A760.fields = &fields[1];
    }
    else
    {
        g_Map_14172A760.count = 1;
        g_Map_14172A760.fields = fields;
    }
    return &g_Map_14172A760;
}
}
} // namespace src_u1

// --- Merged from sw3_cpointspotlight_datamap_large.cpp ---
namespace src_u2 {
// Server CPointSpotlight datamap field registration.

namespace CPointSpotlightDataMap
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
struct alignas(16) Field
{
    int type;
    const char* name;
    int offset;
    u16 count;
    int flags;
    const char* external;
    void* ops;
    void (*input)();
    Map* embedded;
    int bytes;
    byte packed;
    int alignment;
    void* overrideField;
    int overrideCount;
    float tolerance;
    int flatOffsets[2];
    u16 flatGroup;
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
extern "C" Map g_Map_14172AC40;
extern "C" byte g_Ops_14238CE08[];
extern "C" void Input_140DEC1A0();
extern "C" void Input_140DED970();
extern "C" void Input_140DED990();
extern "C" void Input_140DED9B0();
extern "C" void Input_140DEDA10();

// @decomp va=0x140deaf60 symbol=GetPointSpotlightDataMap status=cleaned name=GetPointSpotlightDataMap subsys=server_and_world
extern "C" Map* GetPointSpotlightDataMap(char* storage)
{
    static Names names = { "CPointSpotlight", 15, nullptr, 0, 0, 0 };
    g_Map_14172AC40.parent = &g_Map_141727070;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bSpotlightOn", 0xb10, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bEfficientSpotlight", 0xb11, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vSpotlightTargetPos", 0xb14, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 15, "m_vSpotlightCurrentPos", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vSpotlightDir", 0xb2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nHaloSprite", 0xb38, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hSpotlight", 0xb3c, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hSpotlightTarget", 0xb40, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSpotlightMaxLength", 0xb44, 1, 6, "SpotlightLength", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSpotlightCurLength", 0xb48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flSpotlightGoalWidth", 0xb4c, 1, 6, "SpotlightWidth", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flHDRColorScale", 0xb50, 1, 6, "HDRColorScale", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputLightOn", 0x0, 1, 8, "LightOn", nullptr, Input_140DED970, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputLightOff", 0x0, 1, 8, "LightOff", nullptr, Input_140DED990, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 9, "InputSetColor", 0x0, 1, 8, "SetColor", nullptr, Input_140DED9B0, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputForceUpdate", 0x0, 1, 8, "ForceUpdate", nullptr, Input_140DEDA10, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnOn", 0xb58, 1, 22, "OnLightOn", SaveOps(g_Ops_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnOff", 0xb80, 1, 22, "OnLightOff", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "SpotlightThink"), 0x0, 1, 32, nullptr, nullptr, Input_140DEC1A0 },
    };
    if (sizeof(fields) / sizeof(Field) != 1)
    {
        g_Map_14172AC40.count = sizeof(fields) / sizeof(Field) - 1;
        g_Map_14172AC40.fields = &fields[1];
    }
    else
    {
        g_Map_14172AC40.count = 1;
        g_Map_14172AC40.fields = fields;
    }
    return &g_Map_14172AC40;
}
}
} // namespace src_u2

// --- Merged from sw3_map_140deea80_large.cpp ---
namespace src_u3 {
// Server get data desc map.

namespace EntityFields_140DEEA80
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
extern "C" Map g_Map_14172A190;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_1401B3280();
extern "C" void Input_140DEED50();
extern "C" void CleanupMap_141286CF0();

struct Registration
{
    Registration() { atexit(CleanupMap_141286CF0); }
};
}
using namespace EntityFields_140DEEA80;

// @decomp va=0x140deea80 symbol=GetDataDescMap_140DEEA80 status=cleaned name=GetDataDescMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetDataDescMap_140DEEA80(void* entity)
{
    static Registration registration;
    g_Map_14172A190.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_Radius", 0xb10, 1, 6, "radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_Width", 0xb14, 1, 6, "width", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_iszDropPoints", 0xb18, 1, 6, "droppoints", nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputTurnOn", 0x0, 1, 8, "TurnOn", nullptr, Input_1401B3280, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputTurnOn", 0x0, 1, 8, "TurnOff", nullptr, Input_1401B3280, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 9, "InputSetColor", 0x0, 1, 8, "SetColor", nullptr, Input_1401B3280, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "InputSetWidth", 0x0, 1, 8, "SetWidth", nullptr, Input_1401B3280, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "InputFireOutput", 0x0, 1, 8, "FireOutput", nullptr, Input_140DEED50, nullptr, 0, 0, 0, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pOutputOnDropPodIncoming", 0xb20, 1, 22, "OnDropPodIncoming", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pOutputOnDropPodImpact", 0xb48, 1, 22, "OnDropPodImpact", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pOutputOnDropPointIncoming", 0xb70, 1, 22, "OnDropPointIncoming", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pOutputOnDropPointImpact", 0xb98, 1, 22, "OnDropPointImpact", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172A190.count = 12;
    g_Map_14172A190.fields = fields + 1;
    return &g_Map_14172A190;
}
} // namespace src_u3

// --- Merged from sw3_message_datamap_large.cpp ---
namespace src_u4 {
// Server Message datamap field registration.

namespace EntityFields_140D6AE80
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

extern "C" void CleanupMap_141285E30();

struct Registration
{
    Registration() { atexit(CleanupMap_141285E30); }
};
static FORCEINLINE void* SaveOps(void* ops)
{
    (void)__readeflags();
    return ops;
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_141728860;
extern "C" byte g_Ops_14238CE08[];
extern "C" void Input_140D6ADF0();
extern "C" void Input_140D6AE30();

}
using namespace EntityFields_140D6AE80;

// @decomp va=0x140d6ae80 symbol=GetMessageDataMap status=cleaned name=GetMessageDataMap subsys=server_and_world
extern "C" Map* GetMessageDataMap(void* entity)
{
    static Registration registration;
    g_Map_141728860.parent = &g_Map_141727070;
    static Field fields[] =
    {
        { 0, nullptr, 0x0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnStartTouch", 0xb10, 1, 22, "OnStartTouch", SaveOps(g_Ops_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnEndTouch", 0xb38, 1, 22, "OnEndTouch", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnUse", 0xb60, 1, 22, "OnUse", g_Ops_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iInputFilter", 0xb88, 1, 6, "InputFilter", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iDontMessageParent", 0xb8c, 1, 6, "DontMessageParent", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputDisable", 0x0, 1, 8, "Disable", nullptr, Input_140D6AE30 },
        { 0, "InputEnable", 0x0, 1, 8, "Enable", nullptr, Input_140D6ADF0 },
    };
    g_Map_141728860.fields = fields + 1;
    g_Map_141728860.count = 7;
    return &g_Map_141728860;
}
} // namespace src_u4

// --- Merged from sw3_motion_datamap_large.cpp ---
namespace src_u5 {
// Server Motion datamap field registration.

namespace EntityFields_140D89640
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

struct PhysicsOps
{
    void* methods;
    int type;
};
extern "C" bool g_OpsReady_16A31D900;
extern "C" PhysicsOps g_Ops_142392EB0[3];

static FORCEINLINE PhysicsOps* MotionOps()
{
    if (!g_OpsReady_16A31D900)
    {
        g_OpsReady_16A31D900 = true;
        g_Ops_142392EB0[0].type = 0;
        g_Ops_142392EB0[1].type = 1;
        g_Ops_142392EB0[2].type = 2;
    }
    _ReadWriteBarrier();
    return &g_Ops_142392EB0[2];
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172A150;
extern "C" void CleanupMap_141286590();

struct Registration
{
    Registration() { atexit(CleanupMap_141286590); }
};
}
using namespace EntityFields_140D89640;

// @decomp va=0x140d89640 symbol=GetMotionDataMap_140D89640 status=cleaned name=GetMotionDataMap subsys=server_and_world
extern "C" DECOMP_NOINLINE Map* GetMotionDataMap_140D89640(void* entity)
{
    static Registration registration;
    g_Map_14172A150.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "IMotionEvent", 0xb10, 0, 0, nullptr, nullptr, nullptr, nullptr, 8, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_pNext", 0xb18, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hNPC", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hEntity", 0xb24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_pController", 0xb28, 1, 2, nullptr, MotionOps(), nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_separationDuration", 0xb30, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_cancelTime", 0xb34, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_allowIntersection", 0xb38, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172A150.fields = fields + 1;
    g_Map_14172A150.count = 8;
    return &g_Map_14172A150;
}
} // namespace src_u5
