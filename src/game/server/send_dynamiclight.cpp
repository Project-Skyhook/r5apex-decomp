// @decomp-flags /GA
// Server SendTable serializer initialization for DT_DynamicLight.
#include "tier0/platform.h"

namespace Send_DT_DynamicLight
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
extern "C" Table Base_1423A3C20;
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
        if (kind == 1 || kind == 2)
        {
            name = label;
            mode = scale;
            type = kind;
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

        if (nbits == 24)
        {
            size = width;
            name = label;
        }
        else
        {
            name = label;
            size = width;
        }
        offset = at;
        bits = nbits;
        flags = options;
        if (!fn)
        {
            proxy = nullptr;
            encoding = codec;
            return;
        }

        encoding = codec;
        if (fn == Proxy_14034F770 && options)
            proxy = Proxy_14034F7A0;
        else if (fn == Proxy_14034F780 && options)
            proxy = Proxy_14034F7B0;
        else
            proxy = fn;
    }
    FORCEINLINE Property(const char* label)
    {
        Reset();
        type = 10;
        name = label;
        offset = 0;
        table = &Base_1423A3C20;
        tableProxy = Proxy_14034F7D0;
        flags |= 0x500;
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
extern "C" Table SendTable_1423C8DA0;
}
using namespace Send_DT_DynamicLight;

// @decomp va=0x140d335e0 symbol=SendInit_DT_DynamicLight status=cleaned name=DT_DynamicLight::SendInit subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_DynamicLight()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_DynamicLight" },
        { "m_Flags", 0xb11, 1, 4, 0x1, Proxy_14034F770 },
        { "m_LightStyle", 0xb12, 1, 4, 0x1, Proxy_14034F770 },
        { "m_Radius", 0xb14, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_Exponent", 0xb18, 4, 8, 0x0, nullptr },
        { "m_InnerAngle", 0xb1c, 4, 8, 0x0, nullptr, 1, 128, 0.0f, 360.0f, 0.7083333134651184f },
        { "m_OuterAngle", 0xb20, 4, 8, 0x0, nullptr, 1, 128, 0.0f, 360.0f, 0.7083333134651184f },
        { "m_SpotRadius", 0xb24, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f }
    };
    auto& table = SendTable_1423C8DA0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 8;
    table.name = "DT_DynamicLight";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 9; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
