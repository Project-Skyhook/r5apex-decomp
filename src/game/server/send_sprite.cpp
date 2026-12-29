// @decomp-flags /GA
// SendTable property initializer for DT_Sprite.
#include "tier0/platform.h"

namespace Send_DT_Sprite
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
extern "C" void Proxy_14034F790();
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
extern "C" Table SendTable_142391260;
}
using namespace Send_DT_Sprite;

// @decomp va=0x140c30f70 symbol=SendInit_DT_Sprite status=cleaned name=DT_Sprite::InitSendTable subsys=server_and_world
extern "C" DECOMP_NOINLINE int SendInit_DT_Sprite()
{
    static Property props[] = {
        { "should_never_see_this", 0x0, 4, 32, 0x0, nullptr },
        { "DT_Sprite" },
        { "m_hAttachedToEntity", 0xb10, 4, 24, 0x1, Proxy_140E05E90, 0, 96 },
        { "m_nAttachment", 0xb14, 4, 8, 0x0, nullptr },
        { "m_flScaleDuration", 0xb34, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_flSpriteScale", 0xb30, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_flGlowProxySize", 0xb3c, 4, 6, 0x10, nullptr, 1, 128, 1.0f, 64.0f, 1.0f },
        { "m_flHDRColorScale", 0xb40, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_flSpriteFramerate", 0xb18, 4, 8, 0x10, nullptr, 1, 128, 0.234375f, 60.0f, 4.266666889190674f },
        { "m_flFrame", 0xb1c, 4, 20, 0x8, nullptr, 1, 128, 0.0f, 255.999755859375f, 4096.0f },
        { "m_flBrightnessDuration", 0xb2c, 4, 0, 0x4, nullptr, 1, 128, 0.0f, 0.0f, 0.0f },
        { "m_nBrightness", 0xb28, 4, 8, 0x1, nullptr },
        { "m_clrRenderFriendly", 0xb24, 4, 32, 0x1, Proxy_14034F790 },
        { "m_iTeamNum", 0x594, 4, 7, 0x1, nullptr },
        { "m_bWorldSpaceScale", 0xb38, 1, 1, 0x1, Proxy_14034F770 }
    };
    auto& table = SendTable_142391260;
    table.data = nullptr;
    table.properties = props + 1;
    table.count = 14;
    table.name = "DT_Sprite";
    table.precalc = nullptr;
    table.state = 0;
    table.index = -1;
    table.flags &= ~3;
    for (int i = 1; i < 15; ++i)
        props[i].owner = &table;
    table.storage[2] = table.storage[0] = table.storage[1] = 0;
    table.storage[5] = table.storage[3] = table.storage[4] = 0;
    return 1;
}
