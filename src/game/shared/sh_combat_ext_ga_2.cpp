// @decomp-flags /GA
// @decomp-remove-flags /GT
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <stdlib.h>
#include <string.h>

// --- Merged from wc2_grapple_large.cpp ---
namespace src_u0 {
// Source Engine game/shared: GrappleAutoAim_RegisterScriptFunctions implementation.

namespace ServerGrappleAutoAimScript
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
    byte flags;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type;
    Arguments args;
    void (*callback)();
};

extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_140FE36F0();
extern "C" void Callback_140FE3690();
extern "C" void Callback_140FE3600();
extern "C" void Callback_140FE3550();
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

// @decomp va=0x140fa05c0 symbol=GrappleAutoAim_RegisterScriptFunctions_140FA05C0 status=cleaned name=GrappleAutoAim_RegisterScriptFunctions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GrappleAutoAim_RegisterScriptFunctions_140FA05C0(void* vm)
{
    using namespace ServerGrappleAutoAimScript;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Mark given entity as a target for grapple auto-aim.";
        entry.signature = nullptr;
        entry.code = 0;
        entry.type = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "entity target";
        entry.name = "GrappleAutoAim_AddTarget";
        entry.native = "GrappleAutoAim_AddTarget";
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE36F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Unmark given entity as a target for grapple auto-aim.";
        entry.signature = nullptr;
        entry.name = "GrappleAutoAim_RemoveTarget";
        entry.native = "GrappleAutoAim_RemoveTarget";
        entry.code = 0;
        entry.type = 0;
        entry.optional = 0;
        entry.returnType = "void";
        entry.params = "entity target";
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE3690;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns true if the given entity is marked as a grapple auto-aim target.";
        entry.signature = nullptr;
        entry.returnType = "bool";
        entry.code = 0;
        entry.name = "GrappleAutoAim_IsTarget";
        entry.native = "GrappleAutoAim_IsTarget";
        entry.optional = 0;
        entry.params = "entity target";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE3600;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Searches for the closest, grapple auto-aim target. Returns null if not found.";
        entry.signature = nullptr;
        entry.returnType = "entity";
        entry.code = 0;
        entry.params = "entity player";
        entry.name = "GrappleAutoAim_FindTarget";
        entry.native = "GrappleAutoAim_FindTargetScript";
        entry.optional = 0;
        entry.paramCount = 0;
        entry.type = 13;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE3550;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
} // namespace src_u0

// --- Merged from wc2_leech_large.cpp ---
namespace src_u1 {
// Source Engine game/shared: Leech_RegisterScriptFunctions implementation.

namespace ServerLeechScript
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
    byte flags;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type;
    Arguments args;
    void (*callback)();
};

extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_140FE34B0();
extern "C" void Callback_140FE3450();
extern "C" void Callback_140FE33F0();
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

// @decomp va=0x140fa15c0 symbol=Leech_RegisterScriptFunctions_140FA15C0 status=cleaned name=Leech_RegisterScriptFunctions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Leech_RegisterScriptFunctions_140FA15C0(void* vm)
{
    using namespace ServerLeechScript;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.name = "Leech_IsLeechable";
        entry.help = "Mark the entity as able to be leeched";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.native = "Leech_IsLeechable_Script";
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE34B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.help = "Mark the entity as able to be leeched";
        entry.name = "Leech_SetLeechable";
        entry.args.count = 0;
        entry.native = "Leech_SetLeechable_Script";
        entry.signature = nullptr;
        entry.code = 0;
        entry.type = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE3450;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Clear the flag that makes this entity leechable";
        entry.signature = nullptr;
        entry.name = "Leech_ClearLeechable";
        entry.code = 0;
        entry.type = 0;
        entry.native = "Leech_ClearLeechable_Script";
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE33F0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
} // namespace src_u1

// --- Merged from wc2_melee_large.cpp ---
namespace src_u2 {
// Source Engine game/shared: PlayerMelee_RegisterScriptFunctions implementation.

namespace ServerMeleeScript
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
    byte flags;
    byte optional;
    int paramCount;
    void* signature;
    int code;
    int type;
    Arguments args;
    void (*callback)();
};

extern "C" void Constant_1410572A0(void*, const char*, int);
extern "C" void Reserve_140317430(Arguments*, s64);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_140FE3340();
extern "C" void Callback_140FDFBC0();
extern "C" void Callback_140FDFC00();
extern "C" void Callback_140FE3290();
extern "C" void Callback_140FE3200();
extern "C" void Callback_140FE3170();
extern "C" void Register_141058EA0(void*, Entry*, const void*, bool, bool);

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

// @decomp va=0x140fa53d0 symbol=PlayerMelee_RegisterScriptFunctions_140FA53D0 status=cleaned name=PlayerMelee_RegisterScriptFunctions subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PlayerMelee_RegisterScriptFunctions_140FA53D0(void* vm)
{
    using namespace ServerMeleeScript;
    {
        static Entry entry;
        entry.type = 13;
        entry.args.count = 0;
        entry.help = "Do a lunge cone trace returning the target closest to center of screen";
        entry.returnType = "entity";
        entry.params = "entity player, entity meleeWeapon, int callback";
        entry.name = "PlayerMelee_LungeConeTrace";
        entry.native = "PlayerMelee_LungeConeTrace";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 13);
        Append(entry.args, 5);
        entry.callback = Callback_140FE3340;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.flags = 0;
        entry.help = "Returns an array of entities that are inside a cone and visible to the player";
        entry.returnType = "array< VisibleEntityInCone >";
        entry.params = "entity playerTitan, entity meleeWeapon";
        entry.name = "PlayerMelee_FindVisibleEntitiesInCone";
        entry.native = "SHARED_SCRIPT( PlayerMelee_FindVisibleEntitiesInCone )";
        entry.paramCount = 0;
        entry.callback = Callback_140FDFBC0;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.flags = 0;
        entry.help = "Do a trace for potential melee targets in front of player. Returns a table with keys 'entity' and 'position', which is the hit entity and position";
        entry.returnType = "table";
        entry.params = "entity player, float range, bool functionref( entity attacker, entity target ) isValidTargetFunc";
        entry.name = "PlayerMelee_AttackTrace";
        entry.native = "SHARED_SCRIPT( Script_PlayerMelee_AttackTrace )";
        entry.paramCount = 0;
        entry.callback = Callback_140FDFC00;
        Register_141058EA0(vm, &entry, nullptr, true, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Casts a slightly smaller version of the player's bounding box to see if they can reach target";
        entry.name = "PlayerMelee_IsExecutionReachable";
        entry.native = "Script_PlayerMelee_IsExecutionReachable";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 3);
        Append(entry.args, 13);
        Append(entry.args, 13);
        Append(entry.args, 1);
        entry.callback = Callback_140FE3290;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }

    Constant_1410572A0(vm, "LUNGE_IGNORE", 0);
    Constant_1410572A0(vm, "LUNGE_FORWARD", 1);
    Constant_1410572A0(vm, "LUNGE_STOP", 2);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_NONE", 0);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_HUMAN_KICK_ATTACK", 1);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_HUMAN_EVISCERATE_ATTACK", 2);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_HUMAN_EXECUTION_PREDICTED", 3);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_HUMAN_EXECUTION", 4);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_TITAN_MELEE_JAB", 5);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_TITAN_DASH_PUNCH", 6);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_TITAN_EXECUTION_PREDICTED", 7);
    Constant_1410572A0(vm, "PLAYER_MELEE_STATE_TITAN_EXECUTION", 8);
    Constant_1410572A0(vm, "SHARED_CB_IS_VALID_MELEE_EXECUTION_TARGET", 33);
    Constant_1410572A0(vm, "SHARED_CB_IS_VALID_MELEE_ATTACK_TARGET", 34);

    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Start lag compensation for a specific target only";
        entry.signature = nullptr;
        entry.name = "PlayerMelee_StartLagCompensateTarget";
        entry.native = "PlayerMelee_StartLagCompensateTarget";
        entry.code = 0;
        entry.type = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 13);
        entry.callback = Callback_140FE3200;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }

    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "End lag compensation";
        entry.signature = nullptr;
        entry.name = "PlayerMelee_FinishLagCompensateTarget";
        entry.native = "PlayerMelee_FinishLagCompensateTarget";
        entry.code = 0;
        entry.type = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE3170;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
} // namespace src_u2

// --- Merged from wc2_placement_helper_datamap_large.cpp ---
namespace src_u3 {
// Source Engine game/shared: GetInfoPlacementHelperDataMap implementation.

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
} // namespace src_u3

// --- Merged from wc2_point_push_datamap_large.cpp ---
namespace src_u4 {
// Source Engine game/shared: GetPortal_PointPushDataMap implementation.

namespace EntityFields_140F81760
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
    _ReadWriteBarrier();
    return ops;
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172C270;
extern "C" void Input_140F802D0();
extern "C" void Input_140F82670();
extern "C" void Input_140F826D0();
}
using namespace EntityFields_140F81760;

// @decomp va=0x140f81760 symbol=GetPortal_PointPushDataMap status=cleaned name=GetPortal_PointPushDataMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Map* GetPortal_PointPushDataMap(char* storage)
{
    static Names names = { "CPortal_PointPush", 17, nullptr, 0, 0, 0 };
    g_Map_14172C270.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "PushThink"), 0, 1, 32, nullptr, nullptr, Input_140F802D0 },
        { 6, "m_bEnabled", 0xb10, 1, 6, "enabled", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flMagnitude", 0xb14, 1, 6, "magnitude", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flRadius", 0xb18, 1, 6, "radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flInnerRadius", 0xb1c, 1, 6, "inner_radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flConeOfInfluence", 0xb20, 1, 6, "influence_cone", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "InputEnable", 0, 1, 8, "Enable", nullptr, Input_140F82670 },
        { 0, "InputDisable", 0, 1, 8, "Disable", nullptr, Input_140F826D0 },
    };
    g_Map_14172C270.count = 8;
    g_Map_14172C270.fields = fields + 1;
    return &g_Map_14172C270;
}
} // namespace src_u4

// --- Merged from wc3_map_ccrossbowbolt_large.cpp ---
namespace src_u5 {
// Source Engine game/shared: GetCrossbowBoltDataMap implementation.

namespace EntityFields_140FC3290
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
    _ReadWriteBarrier();
    return ops;
}
extern "C" Map g_Map_14172C330;
extern "C" Map g_Map_14172C730;
extern "C" void Input_140FC3FF0();
extern "C" void Input_140FC4210();
extern "C" byte g_SaveOps_14238CE08[];
}
using namespace EntityFields_140FC3290;

// @decomp va=0x140fc3290 symbol=GetCrossbowBoltDataMap status=cleaned name=GetCrossbowBoltDataMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Map* GetCrossbowBoltDataMap(char* storage)
{
    static Names names = { "CCrossbowBolt", 13, nullptr, 0, 0, 0 };
    g_Map_14172C730.parent = &g_Map_14172C330;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_bounceCount", 0x24a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_maxBounceCount", 0x24a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_doesGrow", 0x24a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_growStartSize", 0x24ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 17, "m_growStage1Tick", 0x24b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_growStage1Size", 0x24b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 17, "m_growStage2Tick", 0x24b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_growStage2Size", 0x24bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 17, "m_growStageFinalTick", 0x24c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_growStageFinalSize", 0x24c4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDamage", 0x24c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "BoltThink"), 0, 1, 32, nullptr, nullptr, Input_140FC3FF0 },
        { 0, names.Get(storage, "BoltTouch"), 0, 1, 32, nullptr, nullptr, Input_140FC4210 },
        { 11, "m_OnWeaponBoltHit", 0x24d0, 1, 22, "OnWeaponBoltHit", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_oldMins", 0x24f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_oldMaxs", 0x2504, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172C730.count = 16;
    g_Map_14172C730.fields = fields + 1;
    return &g_Map_14172C730;
}
} // namespace src_u5

// --- Merged from wc3_map_cmissile_large.cpp ---
namespace src_u6 {
// Source Engine game/shared: GetMissileDataMap implementation.

namespace EntityFields_140FC7A80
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
    _ReadWriteBarrier();
    return ops;
}
extern "C" Map g_Map_14172C330;
extern "C" Map g_Map_14172C6F0;
extern "C" Map g_Map_14172C6B0;
extern "C" void Input_140FC8DC0();
extern "C" void Input_140FCA470();
extern "C" void Input_140FCA5F0();
extern "C" void Input_140FC8DB0();
extern "C" void Input_140FC8720();
extern "C" void Input_140FC9010();
extern "C" void Input_140FC9BE0();
}
using namespace EntityFields_140FC7A80;

// @decomp va=0x140fc7a80 symbol=GetMissileDataMap status=cleaned name=GetMissileDataMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Map* GetMissileDataMap(char* storage)
{
    static Names names = { "CMissile", 8, nullptr, 0, 0, 0 };
    g_Map_14172C6F0.parent = &g_Map_14172C330;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flAugerTime", 0x24a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flMarkDeadTime", 0x24a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_flDamage", 0x24a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fExplosionInnerRadius", 0x24ac, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_fExplosionOuterRadius", 0x24b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_homingSpeed", 0x24b4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_homingSpeedDodgingPlayer", 0x24b8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_launchDir", 0x24bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_hSpecificTarget", 0x24c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_targetOffset", 0x24cc, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_targetPosition", 0x24d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_useTargetPosition", 0x24e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_postIgnitionSpeed", 0x24e8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flGracePeriodEndsAt", 0x24ec, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_pathSettingsInitialized", 0x24f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_expandContractMissile", 0x24f1, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_spiralMissile", 0x24f2, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_spiralSettings", 0x24f4, 1, 0, nullptr, nullptr, nullptr, nullptr, 36, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_expandContractSettings", 0x2518, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172C6B0, 56, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastThinkTime", 0x2550, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_explosionIgnoreEntity", 0x2554, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_scriptDamageInfo.m_damageSourceIdentifier", 0x247c, 1, 12, "damageSourceId", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "MissileTouch"), 0, 1, 32, nullptr, nullptr, Input_140FC8DC0 },
        { 0, names.Get(storage, "MissileVelocityThink"), 0, 1, 32, nullptr, nullptr, Input_140FCA470 },
        { 0, names.Get(storage, "MissilePositionThink"), 0, 1, 32, nullptr, nullptr, Input_140FCA5F0 },
        { 0, names.Get(storage, "MissileExplodeThink"), 0, 1, 32, nullptr, nullptr, Input_140FC8DB0 },
        { 0, names.Get(storage, "AugerThink"), 0, 1, 32, nullptr, nullptr, Input_140FC8720 },
        { 0, names.Get(storage, "IgniteThink"), 0, 1, 32, nullptr, nullptr, Input_140FC9010 },
        { 0, names.Get(storage, "SeekThink"), 0, 1, 32, nullptr, nullptr, Input_140FC9BE0 },
    };
    g_Map_14172C6F0.count = 29;
    g_Map_14172C6F0.fields = fields + 1;
    return &g_Map_14172C6F0;
}
} // namespace src_u6

// --- Merged from wc3_map_cnpc_sentryturret_large.cpp ---
namespace src_u7 {
// Source Engine game/shared: GetNPC_SentryTurretDataMap implementation.

namespace EntityFields_1410382C0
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
extern "C" Map g_Map_14172AF80;
extern "C" Map g_Map_14172CF30;
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_14103B350();
extern "C" void Input_14103B470();
extern "C" void Input_14103B880();
extern "C" void Input_14103C3D0();
extern "C" void Input_14103C700();
extern "C" void Input_14103C820();
}
using namespace EntityFields_1410382C0;

// @decomp va=0x1410382c0 symbol=GetNPC_SentryTurretDataMap status=cleaned name=GetNPC_SentryTurretDataMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Map* GetNPC_SentryTurretDataMap(char* storage)
{
    static Names names = { "CNPC_SentryTurret", 17, nullptr, 0, 0, 0 };
    g_Map_14172CF30.parent = &g_Map_14172AF80;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_preScriptAnimTurretState", 0x6650, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_turretState", 0x6654, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_killCount", 0x6658, 1, 6, "killCount", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_titanKillCount", 0x665c, 1, 6, "titanKillCount", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_eyeAttach", 0x6660, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_controlPanel", 0x6664, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bActive", 0x6668, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bEnabled", 0x6669, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_wantsReload", 0x666a, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bPitchSound", 0x666b, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bYawSound", 0x666c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_firstMuzzleAttachment", 0x6670, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numMuzzles", 0x6674, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_lobShotPos", 0x6678, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecGoalAngles", 0x6684, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecLastEnemyAngles", 0x6690, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vecLastDir", 0x669c, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnDeploy", 0x66a8, 1, 22, "OnDeploy", SaveOps(g_SaveOps_14238CE08), nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnRetire", 0x66d0, 1, 22, "OnRetire", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnTurretStateChange", 0x66f8, 1, 22, "OnTurretStateChange", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_MaxYaw", 0x6720, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "RetireThink"), 0, 1, 32, nullptr, nullptr, Input_14103B350 },
        { 0, names.Get(storage, "DeployThink"), 0, 1, 32, nullptr, nullptr, Input_14103B470 },
        { 0, names.Get(storage, "ActiveThink"), 0, 1, 32, nullptr, nullptr, Input_14103B880 },
        { 0, names.Get(storage, "SearchThink"), 0, 1, 32, nullptr, nullptr, Input_14103C3D0 },
        { 0, names.Get(storage, "AutoSearchThink"), 0, 1, 32, nullptr, nullptr, Input_14103C700 },
        { 0, names.Get(storage, "DeathThink"), 0, 1, 32, nullptr, nullptr, Input_14103C820 },
    };
    g_Map_14172CF30.count = 27;
    g_Map_14172CF30.fields = fields + 1;
    return &g_Map_14172CF30;
}
} // namespace src_u7

// --- Merged from wc3_map_cvortexsphere_large.cpp ---
namespace src_u8 {
// Source Engine game/shared: GetVortexSphereDataMap implementation.

namespace EntityFields_140FBE8E0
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
    _ReadWriteBarrier();
    return ops;
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172C830;
extern "C" void Input_140FBFB40();
extern "C" void Input_140FC1410();
extern "C" void Input_140FC1950();
extern "C" void Input_140F826D0();
}
using namespace EntityFields_140FBE8E0;

// @decomp va=0x140fbe8e0 symbol=GetVortexSphereDataMap status=cleaned name=GetVortexSphereDataMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Map* GetVortexSphereDataMap(char* storage)
{
    static Names names = { "CVortexSphere", 13, nullptr, 0, 0, 0 };
    g_Map_14172C830.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "VortexThink"), 0, 1, 32, nullptr, nullptr, Input_140FBFB40 },
        { 0, names.Get(storage, "VortexTouch"), 0, 1, 32, nullptr, nullptr, Input_140FC1410 },
        { 0, "InputEnable", 0, 1, 8, "Enable", nullptr, Input_140FC1950 },
        { 0, "InputDisable", 0, 1, 8, "Disable", nullptr, Input_140F826D0 },
        { 6, "m_enabled", 0xb10, 1, 6, "enabled", nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_radius", 0xb14, 1, 6, "radius", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_height", 0xb18, 1, 6, "height", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_bulletFov", 0xb1c, 1, 6, "bullet_fov", nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_bulletAbsorbedCount", 0xb20, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_projectileAbsorbedCount", 0xb24, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_ownerWeapon", 0xb28, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_vortexEffect", 0xb2c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_vortexLocalAngles", 0xb30, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 2, "m_gunAttachment", 0xb40, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_listPrev", 0xb48, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_listNext", 0xb50, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_startTime", 0xb58, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_prevRadius", 0xb5c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_prevHeight", 0xb60, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
    };
    g_Map_14172C830.count = 19;
    g_Map_14172C830.fields = fields + 1;
    return &g_Map_14172C830;
}
} // namespace src_u8

// --- Merged from wc3_map_cweaponx_large.cpp ---
namespace src_u9 {
// Source Engine game/shared: GetWeaponXDataMap implementation.

namespace EntityFields_140FEB500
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
extern "C" Map g_Map_14172C8F0;
extern "C" Map g_Map_14172CD70;
extern "C" Map g_Map_14172C470;
extern "C" byte g_SaveOps_1423A4D88[];
extern "C" byte g_SaveOps_1423A54C8[];
extern "C" byte g_SaveOps_14238CE08[];
extern "C" void Input_140FFC660();
extern "C" void Input_140FFE0F0();
extern "C" void Input_140FFE630();
extern "C" void Input_140FFC650();
extern "C" void Input_140FFFCB0();
extern "C" void Input_14101F1D0();
}
using namespace EntityFields_140FEB500;

// @decomp va=0x140feb500 symbol=GetWeaponXDataMap status=cleaned name=GetWeaponXDataMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Map* GetWeaponXDataMap(char* storage)
{
    static Names names = { "CWeaponX", 8, nullptr, 0, 0, 0 };
    g_Map_14172C8F0.parent = &g_Map_141727E50;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_weaponOwner", 0x11f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastPrimaryAttack", 0x11f4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_nextReadyTime", 0x11f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_nextPrimaryAttackTime", 0x11fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_attackTimeThisFrame", 0x1200, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_worldModelIndexOverride", 0x1204, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_iWorldModelIndex", 0x1208, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_holsterModelIndex", 0x120c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_droppedModelIndex", 0x1210, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_nIdealSequence", 0x1214, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_IdealActivity", 0x1218, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_weaponActivity", 0x121c, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ActiveState", 0x1220, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ammoInClip", 0x1224, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ammoInStockpile", 0x1228, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_lifetimeShots", 0x122c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flTimeWeaponIdle", 0x1230, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_weapState", 0x1234, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_allowedToUse", 0x1238, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_discarded", 0x1239, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bInReload", 0x123a, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_forcedADS", 0x123c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_tossRelease", 0x1240, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_customActivity", 0x1244, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_customActivitySequence", 0x1248, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_customActivityOwner", 0x124c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_customActivityEndTime", 0x1250, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_customActivityFlags", 0x1254, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_playerData", 0x1258, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172CD70, 224, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_smartAmmoEnable", 0x1338, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_smartAmmo", 0x1340, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172C470, 496, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_needsReloadCheck", 0x1530, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_needsEmptyCycleCheck", 0x1531, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_skinOverride", 0x1534, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_skinOverrideIsValid", 0x1538, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_chargeStartTime", 0x153c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_chargeEndTime", 0x1540, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_lastChargeFrac", 0x1544, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_lastRegenTime", 0x1548, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_cooldownEndTime", 0x154c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_stockPileWasDraining", 0x1550, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_weaponIsCharging", 0x1551, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_weaponChargeLevelIncreasedAnimPlaying", 0x1552, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_lastChargeLevel", 0x1554, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_chargeEnergyDepleteStepCounter", 0x1558, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_burstFireCount", 0x155c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_burstFireIndex", 0x1560, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_shotCount", 0x1564, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_sustainedDischargeEndTime", 0x1568, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_sustainedLaserCurrentSpread", 0x156c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_sustainedDischargeIsInPrimaryAttack", 0x1570, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_sustainedLaserNextRandomSeed", 0x1571, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_modBitfieldFromPlayer", 0x1574, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_modBitfieldInternal", 0x1578, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_modBitfieldCurrent", 0x157c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_curSharedEnergyCost", 0x1580, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_grappleWeaponNeedsDryfire", 0x1584, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_scriptActivated", 0x1585, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_isLoadoutPickup", 0x1586, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_utilityEnt", 0x1588, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_projectileModelIndex", 0x158c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_weaponNameIndex", 0x1590, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_animModelIndexPredictingClientOnly", 0x1594, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_animSequencePredictingClientOnly", 0x1598, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_shouldPlayIdleAnims", 0x159c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_oaActiveOverride", 0x15a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 31, "m_weaponData", 0x15a8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_weaponName", 0x15b0, 1, 0, nullptr, nullptr, nullptr, nullptr, 65, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_oaScriptOverrideIndices", 0x15f4, 32, 2, nullptr, nullptr, nullptr, nullptr, 128, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_weaponScriptCB_", 0x1678, 1, 2, nullptr, SaveOps(g_SaveOps_1423A4D88), nullptr, nullptr, 360, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, "m_modVars", 0x17e0, 1, 0, nullptr, nullptr, nullptr, nullptr, 4432, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_latestActiveInventorySlot", 0x2930, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_tracerAttachment", 0x2934, 2, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_damageSourceIdentifier", 0x293c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_flNextEmptySoundTime", 0x2940, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ownerMuzzleAttachment", 0x2944, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 7, "m_weaponInfoFileHandle", 0x2948, 1, 2, nullptr, nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_activityModifierSymbolForName", 0x294a, 1, 2, nullptr, g_SaveOps_1423A54C8, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_activityModifierSymbolForNameIsSet", 0x294c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_adsIn", 0x294d, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_adsOut", 0x2950, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_idle", 0x2953, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_attack", 0x2956, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_oneHandedAdsIn", 0x2959, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_oneHandedAdsOut", 0x295c, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_oneHandedIdle", 0x295f, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_hasAltAnim_oneHandedAttack", 0x2962, 3, 2, nullptr, nullptr, nullptr, nullptr, 3, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_cookWarningSoundActive", 0x2965, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_bRemoveable", 0x2966, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_loopSoundActive_1p", 0x2967, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_loopSoundActive_3p", 0x2968, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_loopSoundActive_3pAsNPC", 0x2969, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_loopSoundLastAttackClockTime", 0x296c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_loopSoundLastAttackClockTimeWithFireDelay", 0x2970, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_loopSoundCurrentParity", 0x2974, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_loopSoundActiveParity_1p", 0x2978, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_tossPrepStartTime", 0x297c, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_prevViewModelWpnStr", 0x2980, 1, 0, nullptr, nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_prevWorldModelWpnStr", 0x2982, 1, 0, nullptr, nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_prevHolsterModelWpnStr", 0x2984, 1, 0, nullptr, nullptr, nullptr, nullptr, 2, 0, 2, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_ziplineWeaponHasAdjust", 0x2986, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_ziplineWeaponAdjustInitialPosition", 0x2988, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_ziplineWeaponAdjustInitialVelocity", 0x2994, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_ziplineWeaponAdjustHitTime", 0x29a0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_ziplineWeaponAdjustHitPosition", 0x29a4, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_ziplineWeaponAdjustHitNormal", 0x29b0, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_shotCountAtFrameStart", 0x29bc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_isHolstering", 0x29c0, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_sustainedDischargeStartTime", 0x29c4, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_sustainedDischargeNextPulseTime", 0x29c8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_sustainedLaserNextSpreadPatternX", 0x29cc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_sustainedLaserNextSpreadPatternY", 0x29d0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 8, "m_sustainedLaserNextSpreadPatternIndex", 0x29d4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_weaponOwnerPrevious", 0x29d8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_weaponOwnerPreviousWasNPC", 0x29dc, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_physicsAttacker", 0x29e0, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_forceReleaseFromServer", 0x29e4, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_smartAmmoNextWeapon", 0x29e8, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 12, "m_smartAmmoPrevWeapon", 0x29f0, 1, 2, nullptr, nullptr, nullptr, nullptr, 8, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_npcUseCheckTime", 0x29f8, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_npcUseCheckDist", 0x29fc, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnPlayerPickup", 0x2a00, 1, 22, "OnPlayerPickup", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnNPCPickup", 0x2a28, 1, 22, "OnNPCPickup", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_OnCacheInteraction", 0x2a50, 1, 22, "OnCacheInteraction", g_SaveOps_14238CE08, nullptr, nullptr, 40, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "DefaultTouch"), 0, 1, 32, nullptr, nullptr, Input_140FFC660 },
        { 0, names.Get(storage, "FallThink"), 0, 1, 32, nullptr, nullptr, Input_140FFE0F0 },
        { 0, names.Get(storage, "Materialize"), 0, 1, 32, nullptr, nullptr, Input_140FFE630 },
        { 0, names.Get(storage, "SetPickupTouch"), 0, 1, 32, nullptr, nullptr, Input_140FFC650 },
        { 0, "InputHideWeapon", 0, 1, 8, "HideWeapon", nullptr, Input_140FFFCB0 },
        { 0, names.Get(storage, "ThrowWeaponThink"), 0, 1, 32, nullptr, nullptr, Input_14101F1D0 },
    };
    g_Map_14172C8F0.count = 130;
    g_Map_14172C8F0.fields = fields + 1;
    return &g_Map_14172C8F0;
}
} // namespace src_u9

// --- Merged from wc3_map_czipline_large.cpp ---
namespace src_u10 {
// Source Engine game/shared: GetZiplineDataMap implementation.

namespace EntityFields_140FCFB30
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

extern "C" byte methods_1415A2B28[];

struct VectorOps
{
    void* methods;
    VectorOps() : methods(methods_1415A2B28) { (void)__readeflags(); }
};

static FORCEINLINE void* SaveOps()
{
    static VectorOps ops;
    return &ops;
}
extern "C" Map g_Map_141727070;
extern "C" Map g_Map_14172C4B0;
extern "C" Map g_Map_14172C530;
extern "C" void Input_140FD3A50();
}
using namespace EntityFields_140FCFB30;

// @decomp va=0x140fcfb30 symbol=GetZiplineDataMap status=cleaned name=GetZiplineDataMap subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Map* GetZiplineDataMap(char* storage)
{
    static Names names = { "CZipline", 8, nullptr, 0, 0, 0 };
    g_Map_14172C4B0.parent = &g_Map_141727070;
    static Field fields[] = {
        { 0, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0, -1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 10, "m_ziplinePhysics", 0xb10, 1, 2, nullptr, nullptr, nullptr, &g_Map_14172C530, 848, 1, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_ziplineMaterialIndex", 0xe60, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_prevZipline", 0xe64, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 13, "m_nextZipline", 0xe68, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_detachEndOnUse", 0xe6c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_dropToBottom", 0xe6d, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_ziplineAutoDetachDistance", 0xe70, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_ziplineVerticalPushOffInDirectionX", 0xe74, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_ziplineVerticalPreserveVelocity", 0xe75, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_ziplineWidth", 0xe78, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_ziplineEnabled", 0xe7c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_ziplineRestPositions", 0xe80, 16, 2, nullptr, nullptr, nullptr, nullptr, 192, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numZiplineRestPositions", 0xf40, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_ziplineFadeDist", 0xf44, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_ziplineSpeedScale", 0xf48, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_detachEndOnSpawn", 0xf4c, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 5, "m_numZiplinePoints", 0xf50, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_ziplinePositions", 0xf54, 16, 2, nullptr, nullptr, nullptr, nullptr, 192, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 1, "m_ziplineDistances", 0x1014, 15, 2, nullptr, nullptr, nullptr, nullptr, 60, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_ziplineRestingEnabled", 0x1050, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 11, "m_initialZiplineRestPositions", 0x1058, 1, 2, nullptr, SaveOps(), nullptr, nullptr, 232, 0, 8, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 16, "m_restStartTime", 0x1140, 1, 2, nullptr, nullptr, nullptr, nullptr, 4, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 6, "m_breakable", 0x1144, 1, 2, nullptr, nullptr, nullptr, nullptr, 1, 0, 1, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 3, "m_breakableBasePosition", 0x1148, 1, 2, nullptr, nullptr, nullptr, nullptr, 12, 0, 4, nullptr, 0, 0.0f, { 0, 0 }, 0 },
        { 0, names.Get(storage, "ZiplineThink"), 0, 1, 32, nullptr, nullptr, Input_140FD3A50 },
    };
    g_Map_14172C4B0.count = 25;
    g_Map_14172C4B0.fields = fields + 1;
    return &g_Map_14172C4B0;
}
} // namespace src_u10

// --- Merged from wc3_smart_ammo_large.cpp ---
namespace src_u11 {
// Source Engine game/shared: RegisterSmartAmmoFunctions implementation.

namespace SmartAmmoScript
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

extern "C" void Reserve_140317430(Arguments*, int);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_140FE1FE0();
extern "C" void Callback_140FE1F00();
extern "C" void Callback_140FE1E20();
extern "C" void Callback_140FE1D90();
extern "C" void Callback_140FE1D00();
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    args.memory[_mm_cvtsi128_si32(_mm_cvtsi32_si128(index))] = value;
}
}

// @decomp va=0x140fb9620 symbol=RegisterSmartAmmoFunctions status=cleaned name=RegisterSmartAmmoFunctions subsys=weapons_and_combat
extern "C" void RegisterSmartAmmoFunctions(void* vm)
{
    using namespace SmartAmmoScript;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns maximum bursts to fire on a single target";
        entry.name = "SmartAmmo_GetMaxTargetedBurst";
        entry.native = "SmartAmmo_GetMaxTargetedBurst_Script";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 5;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        Append(entry.args, 13);
        entry.callback = Callback_140FE1FE0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns time it will take to lock onto given target";
        entry.name = "SmartAmmo_GetTargetingTime";
        entry.native = "SmartAmmo_GetTargetingTime_Script";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 13);
        entry.callback = Callback_140FE1F00;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns maximum value the lock \"fraction\" can have";
        entry.name = "SmartAmmo_GetTargetMaxLocks";
        entry.native = "SmartAmmo_GetTargetMaxLocks_Script";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 1;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 13);
        entry.callback = Callback_140FE1E20;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns whether the given weapon is tracking the given entity";
        entry.name = "SmartAmmo_IsTrackingEntity";
        entry.native = "SmartAmmo_IsTrackingEntity_Script";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 13);
        entry.callback = Callback_140FE1D90;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Returns true if this is a valid smart ammo target";
        entry.name = "SmartAmmo_IsValidTarget";
        entry.native = "SmartAmmo_IsValidTarget_Script";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 6;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 2);
        Append(entry.args, 13);
        Append(entry.args, 13);
        entry.callback = Callback_140FE1D00;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
} // namespace src_u11

// --- Merged from wc3_weapon_despawn_large.cpp ---
namespace src_u12 {
// Source Engine game/shared: RegisterWeaponDespawnFunctions implementation.

namespace WeaponDespawnScript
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

extern "C" void* g_Script_14D4EA680;
extern "C" void Reserve_140317430(Arguments*, int);
extern "C" void Grow_1401E9C50(Arguments*, s64);
extern "C" void Callback_1410291B0();
extern "C" void Register_141058EA0(void*, Entry*, void*, bool, bool);

static FORCEINLINE void* Append(Arguments& args, int value)
{
    int index = args.count;
    s64 extra = s64(index + 1) - args.capacity;
    if (extra > 0)
        Grow_1401E9C50(&args, extra);
    args.count++;
    void* vm = g_Script_14D4EA680;
    args.memory[index] = value;
    return vm;
}
}

// @decomp va=0x140fea950 symbol=RegisterWeaponDespawnFunctions status=cleaned name=RegisterWeaponDespawnFunctions subsys=weapons_and_combat
extern "C" void RegisterWeaponDespawnFunctions()
{
    using namespace WeaponDespawnScript;
    {
        static Entry entry;
        entry.args.count = 0;
        entry.help = "Dropped weapons disappear after this much time";
        entry.name = "Weapon_SetDespawnTime";
        entry.native = "Weapon_SetDespawnTime";
        entry.signature = nullptr;
        entry.code = 0;
        entry.optional = 0;
        entry.returnType = nullptr;
        entry.params = nullptr;
        entry.paramCount = 0;
        entry.type = 0;
        entry.args.growth = 1;
        Reserve_140317430(&entry.args, 1);
        void* vm = Append(entry.args, 1);
        entry.callback = Callback_1410291B0;
        Register_141058EA0(vm, &entry, nullptr, false, false);
    }
}
} // namespace src_u12
