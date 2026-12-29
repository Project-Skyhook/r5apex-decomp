// @decomp-flags /GA
// Server SendTable serializer initialization for DT_CascadeLight.
#include "tier0/platform.h"

namespace Send_DT_CascadeLight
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

extern "C" void Proxy_14034F790();
extern "C" void Proxy_14034F7C0();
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
            if (codec == 1)
                size = width;
            bits = nbits;
            if (codec != 1)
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

        if (nbits == 24 || (nbits == 32 && width == 4))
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
extern "C" Property SendVector_14034FA00(const char*, int, int, int, int, float, float, Proxy, byte);
extern "C" Table SendTable_1423DB7E0;
}
using namespace Send_DT_CascadeLight;

// @decomp va=0x140d45950 symbol=SendInit_DT_CascadeLight status=cleaned name=DT_CascadeLight::SendInit subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_CascadeLight()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        SendVector_14034FA00("m_shadowDirection", 0x100b10, 12, -1, 4, 0.0f, -121121.125f, nullptr, 128),
        SendVector_14034FA00("m_envLightShadowDirection", 0x100b1c, 12, -1, 4, 0.0f, -121121.125f, nullptr, 128),
        { "m_bEnabled", 0xb28, 1, 1, 0x1, Proxy_14034F770 },
        { "m_LightColor", 0xb2b, 4, 32, 0x1, Proxy_14034F790 },
        { "m_bEnableShadows", 0xb2a, 1, 1, 0x1, Proxy_14034F770 },
        { "m_cloudMaskName", 0xb2f, 0, 0, 0x0, Proxy_14034F7C0, 4, 128 },
        SendVector_14034FA00("m_cloudOffset", 0x100c34, 12, -1, 4, 0.0f, -121121.125f, nullptr, 128),
        { "m_cloudScale", 0xc40, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f }
    };
    auto& table = SendTable_1423DB7E0;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 8;
    table.name = "DT_CascadeLight";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 9; ++i)
        props[i].owner = &table;
    return 1;
}
