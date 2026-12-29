// @decomp-flags /GA
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from wc3_send_dt_npc_titan_large.cpp ---
namespace src_u0 {
// Source Engine game/shared: SendInit_DT_NPC_Titan implementation.

namespace Send_DT_NPC_Titan
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_14034F7E0();
extern "C" void Proxy_141032090();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" Table Base_1427A72F0;
extern "C" Table Base_1427C3240;
extern "C" Table Base_1427D0AB0;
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
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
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
    FORCEINLINE Property(const char* label, Table* base, int at, int options, Proxy fn = Proxy_14034F7D0)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = fn;
        encoding = 128;
        int f = flags | options;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            f |= 0x100;
        flags = f;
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
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_1427D53C0;
}
using namespace Send_DT_NPC_Titan;

// @decomp va=0x1410320b0 symbol=SendInit_DT_NPC_Titan status=cleaned name=SendInit_DT_NPC_Titan subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SendInit_DT_NPC_Titan()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_NPC_Titan", &Base_1427C3240, 0x0, 0x500 },
        { "m_inventory", "DT_AI_BaseNPC" },
        { "m_inventory", &Base_1427A72F0, 0x1688, 0x100 },
        { "m_grapple", &Base_1427D0AB0, 0x6ae8, 0, Proxy_141032090 },
        SendArray_140350190("m_selectedOffhands", 0x16ee, 1, 3, Property("m_selectedOffhands", 0x16ee, 1, 8, 0x0, Proxy_14034F770), Proxy_14034F7D0, 128),
        { "m_titanSoul", 0x1770, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_grappleHook", 0x6ae0, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_grappleActive", 0x6b68, 1, 1, 0x1, Proxy_14034F770 },
        { "m_canStand", 0x6b69, 1, 1, 0x1, Proxy_14034F770 }
    };
    auto& table = SendTable_1427D53C0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 9;
    table.name = "DT_NPC_Titan";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 10; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace src_u0

// --- Merged from wc3_send_dt_smartammo_weapondata_large.cpp ---
namespace src_u1 {
// Source Engine game/shared: SendInit_DT_SmartAmmo_WeaponData implementation.

namespace Send_DT_SmartAmmo_WeaponData
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();

struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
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
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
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
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_1427CE8C0;
}
using namespace Send_DT_SmartAmmo_WeaponData;

// @decomp va=0x140fb4570 symbol=SendInit_DT_SmartAmmo_WeaponData status=cleaned name=SendInit_DT_SmartAmmo_WeaponData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SendInit_DT_SmartAmmo_WeaponData()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "numTargetEntities", 0x8, 4, 16, 0x1, nullptr },
        SendArray_140350190("targetEntities", 0xc, 4, 8, Property("targetEntities", 0xc, 4, 24, 0x1, Proxy_140E05E90, 0, 96), Proxy_14034F7D0, 128),
        SendArray_140350190("fractions", 0x2c, 4, 8, Property("fractions", 0x2c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("visiblePoints", 0x8c, 4, 8, Property("visiblePoints", 0x8c, 4, 32, 0x0, nullptr), Proxy_14034F7D0, 128),
        SendArray_140350190("lastVisibleTimes", 0xac, 4, 8, Property("lastVisibleTimes", 0xac, 4, 32, 0x80000, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("lastFullLockTimes", 0xcc, 4, 8, Property("lastFullLockTimes", 0xcc, 4, 32, 0x80000, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("storedTargets", 0xec, 4, 8, Property("storedTargets", 0xec, 4, 24, 0x1, Proxy_140E05E90, 0, 96), Proxy_14034F7D0, 128),
        { "lastNewTargetTime", 0x10c, 4, 32, 0x80000, nullptr, 9, 128 },
        { "trackerCount", 0x110, 4, 32, 0x0, nullptr },
        SendArray_140350190("trackerEntities", 0x114, 4, 8, Property("trackerEntities", 0x114, 4, 24, 0x1, Proxy_140E05E90, 0, 96), Proxy_14034F7D0, 128),
        SendArray_140350190("trackerLocks", 0x134, 4, 8, Property("trackerLocks", 0x134, 4, 32, 0x0, nullptr), Proxy_14034F7D0, 128),
        SendArray_140350190("trackerTimes", 0x154, 4, 8, Property("trackerTimes", 0x154, 4, 32, 0x80000, nullptr, 9, 128), Proxy_14034F7D0, 128)
    };
    auto& table = SendTable_1427CE8C0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 12;
    table.name = "DT_SmartAmmo_WeaponData";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 13; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace src_u1

// --- Merged from wc3_send_dt_titansoul_statuseffects_large.cpp ---
namespace src_u2 {
// Source Engine game/shared: SendInit_DT_TitanSoul_StatusEffects implementation.

namespace Send_DT_TitanSoul_StatusEffects
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" Table Base_14238C200;
extern "C" Table Base_142390C40;
struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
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
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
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
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_1427D58D0;
}
using namespace Send_DT_TitanSoul_StatusEffects;

// @decomp va=0x141034a30 symbol=SendInit_DT_TitanSoul_StatusEffects status=cleaned name=SendInit_DT_TitanSoul_StatusEffects subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SendInit_DT_TitanSoul_StatusEffects()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        SendArray_140350190("m_statusEffectsTimedTitanSoulNV", 0xb70, 24, 10, Property(nullptr, &Base_142390C40, 0x0, 0x500), Proxy_14034F7D0, 128),
        SendArray_140350190("m_statusEffectsEndlessTitanSoulNV", 0xc60, 16, 10, Property(nullptr, &Base_14238C200, 0x0, 0x500), Proxy_14034F7D0, 128)
    };
    auto& table = SendTable_1427D58D0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 2;
    table.name = "DT_TitanSoul_StatusEffects";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 3; ++i)
        props[i].owner = &table;
    return 1;
}
} // namespace src_u2

// --- Merged from wc3_send_dt_zipline_large.cpp ---
namespace src_u3 {
// Source Engine game/shared: SendInit_DT_Zipline implementation.

namespace Send_DT_Zipline
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_14034F7E0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" Table Base_1423A3C20;
extern "C" Table Base_1427CEDD0;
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
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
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
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_1427CF3A0;
}
using namespace Send_DT_Zipline;

// @decomp va=0x140fcdd80 symbol=SendInit_DT_Zipline status=cleaned name=SendInit_DT_Zipline subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SendInit_DT_Zipline()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_Zipline", &Base_1423A3C20, 0x0, 0x500 },
        { "m_fadeDist", "DT_BaseEntity" },
        { "m_ziplinePhysics", &Base_1427CEDD0, 0xb10, 0x100 },
        { "m_ziplineMaterialIndex", 0xe60, 4, 32, 0x0, nullptr },
        { "m_prevZipline", 0xe64, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_nextZipline", 0xe68, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_detachEndOnUse", 0xe6c, 1, 1, 0x1, Proxy_14034F770 },
        { "m_dropToBottom", 0xe6d, 1, 1, 0x1, Proxy_14034F770 },
        { "m_ziplineAutoDetachDistance", 0xe70, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_ziplineVerticalPushOffInDirectionX", 0xe74, 1, 1, 0x1, Proxy_14034F770 },
        { "m_ziplineVerticalPreserveVelocity", 0xe75, 1, 1, 0x1, Proxy_14034F770 },
        { "m_ziplineWidth", 0xe78, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_ziplineEnabled", 0xe7c, 1, 1, 0x1, Proxy_14034F770 },
        SendArray_140350190("m_ziplineRestPositions", 0xe80, 12, 16, Property("m_ziplineRestPositions", 0xe80, 12, 0, 0x4, nullptr, 2, 128, 0.0f, -121121.125f, 4294967296.0f), Proxy_14034F7D0, 128),
        { "m_numZiplineRestPositions", 0xf40, 4, 32, 0x0, nullptr },
        { "m_ziplineFadeDist", 0xf44, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_ziplineSpeedScale", 0xf48, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_numZiplinePoints", 0xf50, 4, 32, 0x0, nullptr },
        SendArray_140350190("m_ziplinePositions", 0xf54, 12, 16, Property("m_ziplinePositions", 0xf54, 12, 18, 0x0, nullptr, 2, 128, -65536.0f, 65536.0f, 1.9999923706054688f), Proxy_14034F7E0, 64)
    };
    auto& table = SendTable_1427CF3A0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 19;
    table.name = "DT_Zipline";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 20; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace src_u3

// --- Merged from wc3_send_dt_ziplinephysicsexlusive_large.cpp ---
namespace src_u4 {
// Source Engine game/shared: SendInit_DT_ZiplinePhysicsExlusive implementation.

namespace Send_DT_ZiplinePhysicsExlusive
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" Table Base_1427C7F70;
struct Property
{
    int type, bits;
    Table* owner;
    float low, high;
    void* extra;
    Proxy length;
    int count, stride;
    u8 reserved[16];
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
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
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
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_1427C8520;
}
using namespace Send_DT_ZiplinePhysicsExlusive;

// @decomp va=0x140fcce80 symbol=SendInit_DT_ZiplinePhysicsExlusive status=cleaned name=SendInit_DT_ZiplinePhysicsExlusive subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SendInit_DT_ZiplinePhysicsExlusive()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        SendArray_140350190("m_nodes", 0x28, 32, 16, Property(nullptr, &Base_1427C7F70, 0x0, 0x500), Proxy_14034F7D0, 128),
        { "m_numNodes", 0x228, 4, 32, 0x0, nullptr },
        { "m_remainingUnsimulatedTime", 0x234, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f }
    };
    auto& table = SendTable_1427C8520;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 3;
    table.name = "DT_ZiplinePhysicsExlusive";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 4; ++i)
        props[i].owner = &table;
    return 1;
}
} // namespace src_u4

// --- Merged from wc3_send_zipline_physics_large.cpp ---
namespace src_u5 {
// Source Engine game/shared: SendInit_DT_ZiplinePhysics implementation.

namespace Send_DT_ZiplinePhysics
{
struct Table;
using Proxy = void (*)();
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void Proxy_14034F7A0();
extern "C" void Proxy_14034F770();
extern "C" void Proxy_14034F780();
extern "C" void Proxy_14034F7B0();
extern "C" void Proxy_14034F7D0();
extern "C" void Proxy_14034F7E0();
extern "C" void Proxy_140FCCE10();
extern "C" void Proxy_140E05E90();
extern "C" void Proxy_1401B3280();
extern "C" Table Base_1427C8520;
extern "C" Table Base_1427CDDB0;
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
            if (codec <= 2)
                size = width;
            bits = nbits;
            if (codec > 2)
                size = width;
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
    FORCEINLINE Property(const char* label, Table* base, int at, int options, Proxy fn = Proxy_14034F7D0)
    {
        Reset();
        type = 10;
        name = label;
        offset = at;
        table = base;
        tableProxy = fn;
        encoding = 128;
        int f = flags | options;
        if (fn == Proxy_14034F7D0 || fn == Proxy_14034F7E0)
            f |= 0x100;
        if (!at && fn == Proxy_14034F7D0)
            f |= 0x400;
        flags = f;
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
extern "C" Property SendArray_140350190(const char*, int, int, int, Property, Proxy, byte);
extern "C" Table SendTable_1427CEDD0;
}
using namespace Send_DT_ZiplinePhysics;

// @decomp va=0x140fcd1e0 symbol=SendInit_DT_ZiplinePhysics status=cleaned name=SendInit_DT_ZiplinePhysics subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int SendInit_DT_ZiplinePhysics()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_isInit", 0x8, 1, 1, 0x1, Proxy_14034F770 },
        { "m_ziplineType", 0xc, 4, 32, 0, nullptr },
        SendVector_14034FA00("m_ziplineStart", 0x10, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_ziplineEnd", 0x1c, 12, 32, 4, 0.0f, -121121.125f, nullptr, 128),
        { "ziplinephysicsexclusive", &Base_1427C8520, 0, 0, Proxy_140FCCE10 },
        { "m_springDistance", 0x22c, 4, 0, 4, nullptr, 1 },
        { "m_springDistanceScale", 0x230, 4, 0, 4, nullptr, 1 },
        { "m_outerZiplineEntity", 0x238, 4, 24, 1, Proxy_140E05E90, 0, 96 },
        SendArray_140350190("m_attachedEntities", 0x240, 32, 8, Property(nullptr, &Base_1427CDDB0, 0, 0x500), Proxy_14034F7D0, 128),
        { "m_numAttachedEntities", 0x340, 4, 32, 0, nullptr },
        { "m_ziplineOwner", 0x344, 4, 24, 1, Proxy_140E05E90, 0, 96 }
    };
    auto& table = SendTable_1427CEDD0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 11;
    table.name = "DT_ZiplinePhysics";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 12; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
} // namespace src_u5
