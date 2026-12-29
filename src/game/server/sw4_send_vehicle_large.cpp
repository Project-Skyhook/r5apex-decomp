// Server send init dt player vehicle.
// @decomp-flags /GA
#include "tier0/platform.h"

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
