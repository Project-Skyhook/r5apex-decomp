// Server send init dt player tasklist.
// @decomp-flags /GA
#include "tier0/platform.h"

namespace Send_DT_PlayerTasklist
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
            type = kind;
            name = label;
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
extern "C" Table g_Base_1423A3C20;
extern "C" void Proxy_14034F7C0();
extern "C" Table SendTable_142390730;
}
using namespace Send_DT_PlayerTasklist;

// @decomp va=0x140c03d10 symbol=SendInit_DT_PlayerTasklist status=cleaned name=SendInit_DT_PlayerTasklist subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_PlayerTasklist()
{
    static Property props[] = {
        Property("should_never_see_this", 0x0, 4, 32, 0x0, nullptr, 0, 128),
        Property("DT_PlayerTasklist", &g_Base_1423A3C20),
        Property("m_notifyTime", 0xb10, 4, 32, 0x0, nullptr, 9, 128),
        Property("m_customInt", 0xb14, 4, 32, 0x0, nullptr, 0, 128),
        SendArray_140350190("m_taskStatus", 0xb18, 4, 13, Property("m_taskStatus", 0xb18, 4, 4, 0x1, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskType", 0xb4c, 4, 13, Property("m_taskType", 0xb4c, 4, 4, 0x1, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskCountGoal", 0xb80, 4, 13, Property("m_taskCountGoal", 0xb80, 4, 8, 0x1, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskCountNow", 0xbb4, 4, 13, Property("m_taskCountNow", 0xbb4, 4, 8, 0x1, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskFlags", 0xbe8, 4, 13, Property("m_taskFlags", 0xbe8, 4, 8, 0x1, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskGameTimes", 0xc1c, 4, 13, Property("m_taskGameTimes", 0xc1c, 4, 32, 0x0, nullptr, 9, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskInts", 0xc50, 4, 13, Property("m_taskInts", 0xc50, 4, 32, 0x0, nullptr, 0, 128), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskFloats", 0xc84, 4, 13, Property("m_taskFloats", 0xc84, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f), Proxy_14034F7D0, 128),
        SendArray_140350190("m_taskEnts", 0xcb8, 4, 13, Property("m_taskEnts", 0xcb8, 4, 24, 0x1, Proxy_140E05E90, 0, 96), Proxy_14034F7D0, 128),
        Property("m_taskStringA", 0xcec, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringB", 0xd2c, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringC", 0xd6c, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringD", 0xdac, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringE", 0xdec, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringF", 0xe2c, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringG", 0xe6c, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringH", 0xeac, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringI", 0xeec, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringJ", 0xf2c, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringK", 0xf6c, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringL", 0xfac, 0, 0, 0x0, Proxy_14034F7C0, 4, 128),
        Property("m_taskStringM", 0xfec, 0, 0, 0x0, Proxy_14034F7C0, 4, 128)
    };
    auto& table = SendTable_142390730;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 25;
    table.name = "DT_PlayerTasklist";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 26; ++i)
        props[i].owner = &table;
    return 1;
}
