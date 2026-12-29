// Server send init dt player waypoint.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace Send_DT_PlayerWaypoint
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
    FORCEINLINE Property(const char* label, Table* child)
    {
        Reset();
        type = 10;
        name = label;
        offset = 0;
        tableProxy = Proxy_14034F7D0;
        table = child;
        flags |= 0x500;
        encoding = 128;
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
extern "C" void Proxy_14034F7C0();
extern "C" void Proxy_140CE0880();
extern "C" void Proxy_140CE0910();
extern "C" void Proxy_140CE09A0();
extern "C" void Proxy_140CE0A30();
extern "C" void Proxy_140E06000();
extern "C" Table SendTable_14238E4A0;
}
using namespace Send_DT_PlayerWaypoint;

// @decomp va=0x140c081e0 symbol=SendInit_DT_PlayerWaypoint status=cleaned name=SendInit_DT_PlayerWaypoint subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_PlayerWaypoint()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_cellX", 0x548, 4, 6, 0x1, Proxy_140CE0880, 0, 32),
        Property("m_cellY", 0x54c, 4, 6, 0x1, Proxy_140CE0910, 0, 32),
        Property("m_cellZ", 0x550, 4, 6, 0x1, Proxy_140CE09A0, 0, 32),
        Property("m_localOrigin", 0x500554, 12, 11, 0x2000, Proxy_140CE0A30, 2, 32, 0.0f, -121121.125f, 2047.0f),
        Property("m_iTeamNum", 0x594, 4, 7, 0x1, nullptr, 0, 128),
        Property("m_teamMemberIndex", 0x598, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_hOwnerEntity", 0x3a0, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("moveparent", 0x310, 4, 24, 0x1, Proxy_140E05E90, 0, 96),
        Property("m_parentAttachmentIndex", 0x2fc, 4, 8, 0x1, nullptr, 0, 128),
        Property("m_parentAttachmentModel", 0x304, 4, 13, 0x0, nullptr, 0, 128),
        Property("m_iSignifierName", 0x5c8, 0, 0, 0x0, Proxy_140E06000, 4, 128),
        Property("m_visibilityFlags", 0x4c4, 4, 6, 0x1, nullptr, 0, 128),
        Property("m_networkedFlags", 0xd8, 4, 25, 0x1, nullptr, 0, 128),
        Property("m_realmsBitMask", 0xae8, 8, 64, 0x1, nullptr, 7, 128),
        Property("m_waypointType", 0xb10, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_waypointBitfield", 0xb14, 4, 32, 0x0, nullptr, 0, 128),
        SendArray_140350190("m_waypointEnts", 0xb18, 4, 8, Property("m_waypointEnts", 0xb18, 4, 24, 0x1, Proxy_140E05E90, 0, 96), Proxy_14034F7D0, 128),
        SendArray_140350190("m_waypointVectors", 0xb38, 12, 8, Property("m_waypointVectors", 0xb38, 12, 0, 0x4, nullptr, 2, 128, 0.0f, -121121.125f, 4294967296.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_waypointGameTimes", 0xb98, 4, 8, Property("m_waypointGameTimes", 0xb98, 4, 32, 0x0, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_waypointInts", 0xbb8, 4, 8, Property("m_waypointInts", 0xbb8, 4, 32, 0x0, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_waypointFloats", 0xbd8, 4, 8, Property("m_waypointFloats", 0xbd8, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128),
        Property("m_objectivePackedInt", 0xbf8, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_waypointGroupName", 0xbfc, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_waypointGroupFlags", 0xc1c, 4, 32, 0x0, nullptr, 0, 128),
        Property("m_waypointCustomType", 0xc20, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_waypointStringA", 0xc40, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_waypointStringB", 0xc80, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_waypointAssetA", 0xcc0, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_waypointAssetB", 0xd40, 0, 0, 0x0, Proxy_14034F7C0, 4, 128)
    };
    auto& table = SendTable_14238E4A0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 29;
    table.name = "DT_PlayerWaypoint";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 30; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
