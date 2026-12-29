// @decomp-flags /GA
// Source Engine game/shared: SendInit_DT_Zipline implementation.
#include "tier0/platform.h"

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
