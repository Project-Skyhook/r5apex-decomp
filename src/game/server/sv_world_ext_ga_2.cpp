// @decomp-flags /GA
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from sw4_send_vehicle_large.cpp ---
namespace src_u0 {
// Server send init dt player vehicle.

namespace Send_DT_PlayerVehicle
{
struct Table;
using Proxy = void (*)();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" Table Base_1423A44F0;
extern "C" Table Driver_1427ADA00;
extern "C" Table NonDriver_1427ADFB0;
extern "C" void Proxy_14034F7E0();
extern "C" void Proxy_140E39990();
extern "C" void Proxy_140E399E0();
extern "C" void Proxy_14034F6E0();
extern "C" void Proxy_140E39A30();
struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    const char* exclude;
    u8 reserved[8];
    const char* name;
    int size;
    u32 pad;
    float mode;
    byte encoding;
    int flags;
    Proxy proxy;
    Proxy tableProxy;
    Table* table;
    int offset, unused, index;

    FORCEINLINE void Reset()
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        index = -1;
    }
    FORCEINLINE Property(const char* label, int at, int width, int nbits, int options, Proxy fn, int kind = 0, byte codec = 128, float lo = 0, float hi = 0, float scale = 0)
    {
        Reset();
        if (kind == 2)
        {
            type = kind;
            name = label;
            offset = at;
            size = width;
            bits = nbits;
            flags = options;
            low = lo;
            high = hi;
            mode = scale;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 1)
        {
            mode = scale;
            type = kind;
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            low = lo;
            high = hi;
            proxy = fn;
            encoding = codec;
            return;
        }
        if (kind == 4)
        {
            name = label;
            type = kind;
            offset = at;
            flags = options;
            proxy = fn;
            encoding = codec;
            return;
        }
        type = kind;
        if (kind == 9)
        {
            name = label;
            offset = at;
            bits = nbits;
            size = width;
            flags = options;
            encoding = codec;
            return;
        }

        size = width;
        name = label;
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        if (options) encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
        if (!options) encoding = codec;
    }
    FORCEINLINE Property(const char* label, const char* source)
    {
        Clear_14119FFD0(this, 0, 128);
        count = 1;
        stride = -1;
        encoding = 128;
        index = -1;
        exclude = source;
        name = label;
        flags |= 0x40;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, int options)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = Proxy_14034F7D0;
        flags |= options;
        encoding = 128;
    }
    FORCEINLINE Property(const char* label, Table* base, int at, Proxy fn)
    {
        Reset();
        int options = flags;
        name = label;
        type = 10;
        offset = at;
        table = base;
        tableProxy = fn;
        encoding = 128;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            options |= 0x100;
        if (fn == Proxy_14034F7D0)
            options |= 0x400;
        flags = options;
    }
    FORCEINLINE Property(const char* label, int elements, int step)
    {
        Reset();
        name = label;
        type = 5;
        proxy = Proxy_1401B3280;
        count = elements;
        stride = step;
        extra = nullptr;
        length = nullptr;
        encoding = 128;
    }
};
static_assert(sizeof(Property) == 136, "Send property layout");
struct Table
{
    Property* properties;
    int count;
    u8 pad[0x4b0 - 12];
    int state;
    const char* name;
    void* precalc;
    u64 storage[6];
    int index;
    int unused;
    byte flags;
    void* data;
};
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" Table SendTable_1427A8FE0;
}
using namespace Send_DT_PlayerVehicle;

// @decomp va=0x140e3a300 symbol=SendInit_DT_PlayerVehicle status=cleaned name=SendInit_DT_PlayerVehicle subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_PlayerVehicle()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_PlayerVehicle", &Base_1423A44F0, 0x0, 0x500 },
        { "vehicledriverdata", &Driver_1427ADA00, 0, Proxy_140E39990 },
        { "vehiclenondriverdata", &NonDriver_1427ADFB0, 0, Proxy_140E399E0 },
        { "m_vehicleDriver", 0x11f0, 4, 24, 1, Proxy_140E05E90, 0, 96 },
        { "m_vehiclePlayers", 0x11f8, 4, 24, 1, Proxy_140E05E90, 0, 96 },
        { "m_vehiclePlayers", 4, 4 },
        { "m_vehiclePlayerCount", 0x1208, 4, 32, 1, nullptr },
        { "m_vehicleActivated", 0x120c, 1, 1, 1, Proxy_14034F770 },
        { "m_blockDuckInput", 0x120d, 1, 1, 1, Proxy_14034F770 },
        { "m_vehicleFlags", 0x1210, 4, 2, 1, nullptr },
        { "m_vehicleType", 0x1214, 4, 2, 1, nullptr },
        { "m_vehicleLaunchTime", 0x1218, 4, 0, 4, nullptr, 1 },
        SendVector_14034FA00("m_vehicleVelocity", 0x121c, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        { "m_overrideVehicleAngles", 0x1268, 12, 32, 0x4000c, Proxy_14034F6E0, 2, 128, 0.0f, 360.0f, 11930465.0f },
        { "m_overrideVehicleAnglesUntilTick", 0x1274, 4, 32, 0, nullptr },
        { "m_pushingEnt", 0x1284, 4, 24, 1, Proxy_140E05E90, 0, 96 },
        { "m_localAngles", 0x300560, 12, 32, 0x4000c, Proxy_140E39A30, 2, 1, 0.0f, 360.0f, 11930465.0f },
        { "m_vecViewOffset.x", 0x30056c, 4, 10, 8, nullptr, 1, 128, -128.0f, 127.75f, 4.0f },
        { "m_vecViewOffset.y", 0x300570, 4, 10, 8, nullptr, 1, 128, -128.0f, 127.75f, 4.0f },
        { "m_vecViewOffset.z", 0x300574, 4, 11, 8, nullptr, 1, 128, 0.0f, 255.875f, 8.0f },
        { "m_localAngles", "DT_BaseEntity" },
        { "m_localOrigin", "DT_BaseEntity" },
        { "m_cellX", "DT_BaseEntity" },
        { "m_cellY", "DT_BaseEntity" },
        { "m_cellZ", "DT_BaseEntity" }
    };
    auto& table = SendTable_1427A8FE0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 25;
    table.name = "DT_PlayerVehicle";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 26; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace src_u0

// --- Merged from sw4_server_constants_large.cpp ---
namespace src_u1 {
// Server server constants registration.

namespace ServerConstants
{

struct SQRefCounted
{
    virtual void Dtor0() = 0;
    virtual void Release() = 0;
    u32 m_nRefCount; // +0x08
};

struct SQString : SQRefCounted
{
    u8    pad0c[0x14];
    void* m_pSharedState; // +0x28
};

struct SQObject
{
    u32   m_Type;   // +0x00
    s32   m_Pad04;  // +0x04
    union
    {
        s64           m_Raw64;
        s32           m_nInt;
        SQRefCounted* m_pRef;
    };              // +0x08
};

static_assert(sizeof(SQObject) == 0x10, "SQObject must be 0x10 bytes");

struct SQSharedState
{
    u8       pad00[0x4048];
    void*    m_pStringTable; // +0x4048
    u8       pad4050[0x98];
    SQObject m_Consts;       // +0x40e8
};

struct SQVM
{
    u8             pad00[0x60];
    SQSharedState* m_pSharedState; // +0x60
    u8             pad68[0x10];
    u32            m_nTop;         // +0x78
    u8             pad7c[0x0c];
    SQObject*      m_pStack;       // +0x88
};

extern "C" SQString* SQString_Create_140B34C60(void* pStringTable, const char* pszStr, s32 nLen);
extern "C" int SQ_NewSlot_141064250(SQVM* v, s32 idx);

FORCEINLINE void AssignObj(SQObject& dst, const SQObject& src)
{
    if (src.m_Type & 0x08000000)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_Type & 0x08000000)
    {
        SQRefCounted* pOld = dst.m_pRef;
        dst = src;
        if (!--pOld->m_nRefCount)
            pOld->Release();
    }
    else
    {
        dst = src;
    }
}

FORCEINLINE void PushObj(SQVM* v, const SQObject& obj)
{
    u32 idx = v->m_nTop;
    v->m_nTop = idx + 1;
    AssignObj(v->m_pStack[idx], obj);
}

FORCEINLINE void PushStringInline(SQVM* v, const char* pszStr)
{
    SQSharedState* ss = v->m_pSharedState;
    SQString* str = SQString_Create_140B34C60(ss->m_pStringTable, pszStr, -1);
    SQObject obj;
    obj.m_Type = 0x08000010;
    obj.m_Pad04 = 0;
    obj.m_pRef = str;
    str->m_pSharedState = ss;
    ++obj.m_pRef->m_nRefCount;
    PushObj(v, obj);
    if (!--obj.m_pRef->m_nRefCount)
        obj.m_pRef->Release();
}

FORCEINLINE void PushIntInline(SQVM* v, s32 val)
{
    SQObject obj;
    obj.m_Type = 0x05000002;
    obj.m_Pad04 = 0;
    obj.m_Raw64 = 0;
    obj.m_nInt = val;
    PushObj(v, obj);
}

FORCEINLINE void RegEnumInline(SQVM* v, const char* name, s32 val)
{
    PushStringInline(v, name);
    PushIntInline(v, val);
    SQ_NewSlot_141064250(v, -3);
}

}
using namespace ServerConstants;

extern "C" void SQ_PushString_141061A50(SQVM*, const char*, int);
extern "C" void SQ_PushInteger_141061C70(SQVM*, int);
extern "C" void RegisterShakeConstants(SQVM*);
struct ScriptVM
{
    void* methods;
    SQVM* vm;
};

// @decomp va=0x140e53030 symbol=RegisterServerConstants_140E53030 status=cleaned name=RegisterServerConstants subsys=server_and_world
extern "C" DECOMP_NOINLINE void RegisterServerConstants_140E53030(ScriptVM* context)
{
    SQVM* vm = context->vm;
    RegEnumInline(vm, "MAX_HEALTH", 524287);
    RegEnumInline(vm, "HULL_HUMAN", 0);
    RegEnumInline(vm, "HULL_MEDIUM", 1);
    RegEnumInline(vm, "HULL_FLYING_VEHICLE", 2);
    RegEnumInline(vm, "HULL_SMALL", 3);
    RegEnumInline(vm, "HULL_TITAN", 4);
    RegEnumInline(vm, "HULL_GOLIATH", 5);
    RegEnumInline(vm, "HULL_PROWLER", 6);
    RegEnumInline(vm, "NPC_ALLOW_PATROL", 1);
    RegEnumInline(vm, "NPC_ALLOW_INVESTIGATE", 2);
    RegEnumInline(vm, "NPC_ALLOW_FLEE", 4);
    RegEnumInline(vm, "NPC_ALLOW_HAND_SIGNALS", 8);
    RegEnumInline(vm, "NPC_STAY_CLOSE_TO_SQUAD", 16);
    PushStringInline(vm, "NPC_ANIM_FOV");
    SQ_PushInteger_141061C70(vm, 64);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_ANIM_ADVANCE_CYCLE_EVERY_FRAME", -1);
    SQ_PushInteger_141061C70(vm, 128);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_LOOK_FOR_CORPSE", -1);
    SQ_PushInteger_141061C70(vm, 256);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_RAGDOLL_IMMEDIATE", -1);
    SQ_PushInteger_141061C70(vm, 1024);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_DIE_ON_ANY_DAMAGE", -1);
    SQ_PushInteger_141061C70(vm, 2048);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_AIM_DIRECT_AT_ENEMY", -1);
    SQ_PushInteger_141061C70(vm, 4096);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_MUTE_TEAMMATE", -1);
    SQ_PushInteger_141061C70(vm, 8192);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_NO_LISTEN_TEAMMATE", -1);
    SQ_PushInteger_141061C70(vm, 16384);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_IGNORE_FRIENDLY_SOUND", -1);
    SQ_PushInteger_141061C70(vm, 32768);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_NEW_ENEMY_FROM_SOUND", -1);
    SQ_PushInteger_141061C70(vm, 65536);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_TEAM_SPOTTED_ENEMY", -1);
    SQ_PushInteger_141061C70(vm, 131072);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_PAIN_IN_SCRIPTED_ANIM", -1);
    SQ_PushInteger_141061C70(vm, 262144);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_NO_PAIN", -1);
    SQ_PushInteger_141061C70(vm, 524288);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_NO_GESTURE_PAIN", -1);
    SQ_PushInteger_141061C70(vm, 1048576);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_CROUCH_COMBAT", -1);
    SQ_PushInteger_141061C70(vm, 8388608);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_IGNORE_ALL", -1);
    SQ_PushInteger_141061C70(vm, 2097152);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_DISABLE_SENSING", -1);
    SQ_PushInteger_141061C70(vm, 4194304);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_USE_SHOOTING_COVER", -1);
    SQ_PushInteger_141061C70(vm, 33554432);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_NO_WEAPON_DROP", -1);
    SQ_PushInteger_141061C70(vm, 67108864);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_NO_MOVING_PLATFORM_DEATH", -1);
    SQ_PushInteger_141061C70(vm, 134217728);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPC_COMPLETE_ASSAULT_ON_FOUND_ENEMY", -1);
    SQ_PushInteger_141061C70(vm, 268435456);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_WAIT_TILL_SEEN", -1);
    SQ_PushInteger_141061C70(vm, 1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_FALL_TO_GROUND", -1);
    SQ_PushInteger_141061C70(vm, 4);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_ALLOW_SPAWN_SOLID", -1);
    SQ_PushInteger_141061C70(vm, 8);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_START_EFFICIENT", -1);
    SQ_PushInteger_141061C70(vm, 16);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_NO_AIMASSIST", -1);
    SQ_PushInteger_141061C70(vm, 32);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_FADE_CORPSE", -1);
    SQ_PushInteger_141061C70(vm, 512);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_TEMPLATE", -1);
    SQ_PushInteger_141061C70(vm, 2048);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_ALTCOLLISION", -1);
    SQ_PushInteger_141061C70(vm, 4096);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_NPC_NO_PLAYER_PUSHAWAY", -1);
    SQ_PushInteger_141061C70(vm, 16384);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_PHYSPROP_DEBRIS", -1);
    SQ_PushInteger_141061C70(vm, 4);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_TITAN_SOUL_NO_DOOMED_EVASSIVE_COMBAT", -1);
    SQ_PushInteger_141061C70(vm, 65536);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_IGNORE_CLUSTER_DANGER_TIME", -1);
    SQ_PushInteger_141061C70(vm, -2147483647);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_FOLLOW_SAFE_PATHS", -1);
    SQ_PushInteger_141061C70(vm, -2147483646);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_PREFER_SPRINT", -1);
    SQ_PushInteger_141061C70(vm, -2147483644);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_WALK_ALWAYS", -1);
    SQ_PushInteger_141061C70(vm, -2147483640);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_WALK_NONCOMBAT", -1);
    SQ_PushInteger_141061C70(vm, -2147483632);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_DISABLE_MOVE_TRANSITIONS", -1);
    SQ_PushInteger_141061C70(vm, -2147483520);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_DISABLE_ARRIVALS", -1);
    SQ_PushInteger_141061C70(vm, -2147483392);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_SQUAD_PRIORITY_CHASER", -1);
    SQ_PushInteger_141061C70(vm, -2147482624);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "NPCMF_DISABLE_DANGEROUS_AREA_DISPLACEMENT", -1);
    SQ_PushInteger_141061C70(vm, -2147481600);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SQUAD_MODE_NONE", -1);
    SQ_PushInteger_141061C70(vm, 0);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SQUAD_MODE_ASSIGN_NODES", -1);
    SQ_PushInteger_141061C70(vm, 1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SQUAD_MODE_MULTIPRONGED_ATTACK", -1);
    SQ_PushInteger_141061C70(vm, 2);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_MOVE_TRAVERSE", -1);
    SQ_PushInteger_141061C70(vm, 32);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_MOVE_SHOOT", -1);
    SQ_PushInteger_141061C70(vm, 128);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_TURN_HEAD", -1);
    SQ_PushInteger_141061C70(vm, 1024);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_WEAPON_RANGE_ATTACK1", -1);
    SQ_PushInteger_141061C70(vm, 2048);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_INNATE_MELEE_ATTACK1", -1);
    SQ_PushInteger_141061C70(vm, 8192);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_INNATE_MELEE_ATTACK2", -1);
    SQ_PushInteger_141061C70(vm, 16384);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_SYNCED_MELEE_ATTACK", -1);
    SQ_PushInteger_141061C70(vm, 32768);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_INITIATE_SYNCED_MELEE", -1);
    SQ_PushInteger_141061C70(vm, 65536);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_NO_HIT_PLAYER", -1);
    SQ_PushInteger_141061C70(vm, 524288);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_NO_HIT_SQUADMATES", -1);
    SQ_PushInteger_141061C70(vm, 1048576);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "bits_CAP_AIM_GUN", -1);
    SQ_PushInteger_141061C70(vm, 2097152);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "ACT_MODIFIER_STAGGER", -1);
    SQ_PushInteger_141061C70(vm, 6);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "ACT_MODIFIER_CRAWL", -1);
    SQ_PushInteger_141061C70(vm, 7);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "ACT_MODIFIER_ONEHANDED", -1);
    SQ_PushInteger_141061C70(vm, 10);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "ACT_MODIFIER_UNARMED", -1);
    SQ_PushInteger_141061C70(vm, 13);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_DEFAULT_SIZE", -1);
    SQ_PushInteger_141061C70(vm, -1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_NONE", -1);
    SQ_PushInteger_141061C70(vm, 0);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_PILOTS", -1);
    SQ_PushInteger_141061C70(vm, 1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_TITANS", -1);
    SQ_PushInteger_141061C70(vm, 2);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_ALL_CLASSES", -1);
    SQ_PushInteger_141061C70(vm, 3);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_OWNER", -1);
    SQ_PushInteger_141061C70(vm, 4);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_TEAMMATES", -1);
    SQ_PushInteger_141061C70(vm, 8);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_ENEMIES", -1);
    SQ_PushInteger_141061C70(vm, 16);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_FORCE_PILOT_DIRECT", -1);
    SQ_PushInteger_141061C70(vm, 32);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_FORCE_TITAN_DIRECT", -1);
    SQ_PushInteger_141061C70(vm, 64);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_FORCE_DIRECT", -1);
    SQ_PushInteger_141061C70(vm, 128);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_NO_FOV_REQUIREMENTS", -1);
    SQ_PushInteger_141061C70(vm, 256);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_HINT_ONLY", -1);
    SQ_PushInteger_141061C70(vm, 512);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_DISABLE_DISEMBARK", -1);
    SQ_PushInteger_141061C70(vm, 1024);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_CUSTOM_HINTS", -1);
    SQ_PushInteger_141061C70(vm, 2048);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_ALL_TEAMS", -1);
    SQ_PushInteger_141061C70(vm, 24);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BY_ALL", -1);
    SQ_PushInteger_141061C70(vm, 27);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_USE_DISTANCE_OVERRIDE", -1);
    SQ_PushInteger_141061C70(vm, 8192);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_USE_COLLISION_ORIGIN", -1);
    SQ_PushInteger_141061C70(vm, 16384);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_USE_VERTICAL_LINE", -1);
    SQ_PushInteger_141061C70(vm, 32768);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_SHRINK_USEABLE_BOX", -1);
    SQ_PushInteger_141061C70(vm, 65536);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_HIGH_DETAIL_TRACE", -1);
    SQ_PushInteger_141061C70(vm, 131072);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_BLOCK_CONTINUOUS_USE", -1);
    SQ_PushInteger_141061C70(vm, 262144);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_HORIZONTAL_FOV", -1);
    SQ_PushInteger_141061C70(vm, 524288);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "USABLE_CAN_USE_OVERRIDE", -1);
    SQ_PushInteger_141061C70(vm, 1048576);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "VEHICLE_NONE", -1);
    SQ_PushInteger_141061C70(vm, 0);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "VEHICLE_DROP_POD", -1);
    SQ_PushInteger_141061C70(vm, 1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "VEHICLE_FLYING_CAMERA", -1);
    SQ_PushInteger_141061C70(vm, 2);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "AI_PRIORITY_NO_THREAT", -1);
    SQ_PushInteger_141061C70(vm, -1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "AI_AP_FLAG_NONE", -1);
    SQ_PushInteger_141061C70(vm, 0);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "AI_AP_FLAG_TITAN_ONLY", -1);
    SQ_PushInteger_141061C70(vm, 1);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "AI_AP_FLAG_BIG_AI_ADD_EXTRA", -1);
    SQ_PushInteger_141061C70(vm, 2);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "AI_AP_FLAG_TICKS_ADD_EXTRA", -1);
    SQ_PushInteger_141061C70(vm, 4);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_SENTRY_TURRET_STARTINACTIVE", -1);
    SQ_PushInteger_141061C70(vm, 32);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "SF_SENTRY_TURRET_DUMBFIREMODE", -1);
    SQ_PushInteger_141061C70(vm, 64);
    SQ_NewSlot_141064250(vm, -3);
    SQ_PushString_141061A50(vm, "ENTITY_HEAL_RESOURCE_INVALID", -1);
    SQ_PushInteger_141061C70(vm, -1);
    SQ_NewSlot_141064250(vm, -3);
    RegisterShakeConstants(vm);
}
} // namespace src_u1
