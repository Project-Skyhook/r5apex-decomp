// @decomp-flags /GA
// SendTable property initializer for DT_ColorCorrection.
#include "tier0/platform.h"

namespace Send_DT_ColorCorrection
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
extern "C" Table Base_14238CFB0;
extern "C" void Proxy_140CE06B0();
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
            proxy = fn;
            mode = scale;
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
extern "C" Table SendTable_1423A8330;
}
using namespace Send_DT_ColorCorrection;

// @decomp va=0x140d31c60 symbol=SendInit_DT_ColorCorrection status=cleaned name=DT_ColorCorrection::InitSendTable subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_ColorCorrection()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "m_localOrigin", 0x500554, 12, 0, 0x4, Proxy_140CE06B0, 2, 128, 0.0f, -121121.125f, 4294967296.0f },
        { "m_hOwnerEntity", 0x3a0, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_MinFalloff", 0xb34, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_MaxFalloff", 0xb38, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_flCurWeight", 0xb3c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_flMaxWeight", 0xb28, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_flFadeInDuration", 0xb10, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_flFadeOutDuration", 0xb14, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_netLookupFilename", 0xb40, 0, 0, 0x0, Proxy_14034F7C0, 4, 128 },
        { "m_bEnabled", 0xb2d, 1, 1, 0x1, Proxy_14034F770 },
        { "m_bMaster", 0xb2e, 1, 1, 0x1, Proxy_14034F770 },
        { "m_bClientSide", 0xb2f, 1, 1, 0x1, Proxy_14034F770 },
        { "m_bExclusive", 0xb30, 1, 1, 0x1, Proxy_14034F770 }
    };
    auto& table = SendTable_1423A8330;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 13;
    table.name = "DT_ColorCorrection";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    for (int i = 1; i < 14; ++i)
        props[i].owner = &table;
    return 1;
}
