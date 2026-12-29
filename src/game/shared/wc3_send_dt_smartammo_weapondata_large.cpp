// @decomp-flags /GA
// Source Engine game/shared: SendInit_DT_SmartAmmo_WeaponData implementation.
#include "tier0/platform.h"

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
